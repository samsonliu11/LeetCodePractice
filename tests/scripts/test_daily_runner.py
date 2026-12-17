import argparse
import contextlib
import importlib.util
import io
import tempfile
import unittest
from pathlib import Path
from unittest import mock

SPEC = importlib.util.spec_from_file_location(
    "daily_runner", Path(__file__).resolve().parents[2] / "scripts" / "daily_runner.py")
runner = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(runner)

LEGACY = {"cpp": {"Medium": 5, "Hard": 2}, "python": {"Medium": 3, "Hard": 2}}
CURRENT = {"cpp": {"Medium": 5, "Hard": 7}, "python": {"Medium": 5, "Hard": 7}}


def question(pid, difficulty, tags, ac=40.0, paid=False, title=None):
    return {"questionFrontendId": str(pid), "title": title or f"Problem {pid}", "titleSlug": f"problem-{pid}",
            "difficulty": difficulty, "isPaidOnly": paid, "acRate": ac,
            "topicTags": [{"name": t, "slug": t} for t in tags]}


def index_of(*questions):
    # Padding with high IDs keeps the newest-contest cutoff away from the test problems.
    padding = [question(90000 + i, "Easy", []) for i in range(runner.NEWEST_EXCLUDED)]
    return runner.question_index(list(questions) + padding)


def done(counts):
    ids = iter(range(1, 1000))
    return {lang: {d: [next(ids) for _ in range(n)] for d, n in by_d.items()} for lang, by_d in counts.items()}


class TestQuota(unittest.TestCase):
    def test_schedule(self):
        self.assertEqual(runner.quota_for("2026-12-15"), (LEGACY, None))
        for day in ("2026-12-16", "2027-06-01"):
            quota, share = runner.quota_for(day)
            self.assertEqual(quota, CURRENT)
            self.assertAlmostEqual(share, 7 / 12)
        self.assertEqual(runner.QUOTA, CURRENT)
        hard, total = runner.hard_share(CURRENT)
        self.assertEqual((hard, total), (14, 24))
        self.assertGreaterEqual(hard / total, runner.MIN_HARD_SHARE)

    def test_single_daily_fire_in_morning_window(self):
        low, high = runner.START_WINDOW
        for minute_of_day in (low, (low + high) // 2, high - 1):
            plan = runner.daily_cron(minute_of_day)
            minute, hour, *rest = plan["cron"].split()
            self.assertEqual(rest, ["*", "*", "*"])
            self.assertNotIn(",", hour, "exactly one fire per day")
            self.assertTrue(5 <= int(hour) and int(hour) * 60 + int(minute) + 15 < 10 * 60)
        self.assertEqual(runner.daily_cron(5 * 60), {"start": "05:00", "cron": "0 5 * * *"})

    def test_completed_legacy_day_stays_complete(self):
        data = {"days": {"2026-12-15": {"status": "complete", "done": done(LEGACY)}}}
        record = runner.day_record(data, "2026-12-15")
        self.assertEqual(record["quota"], LEGACY)
        self.assertIsNone(record["min_hard_share"])
        self.assertTrue(runner.quota_met(record))
        self.assertEqual(record["status"], "complete")

    def test_new_day_requires_quota_and_hard_share(self):
        record = runner.day_record({"days": {}}, "2026-12-16")
        record["done"] = done(CURRENT)
        self.assertTrue(runner.quota_met(record))

        record["done"] = done({"cpp": {"Medium": 5, "Hard": 7}, "python": {"Medium": 5, "Hard": 6}})
        self.assertFalse(runner.quota_met(record), "one Python Hard short")

        record["done"] = done({"cpp": {"Medium": 5, "Hard": 14}, "python": {"Medium": 5, "Hard": 0}})
        self.assertFalse(runner.quota_met(record), "one language cannot cover the other")

        record["done"] = done({"cpp": {"Medium": 7, "Hard": 7}, "python": {"Medium": 5, "Hard": 7}})
        self.assertFalse(runner.quota_met(record), "extra Medium solutions drop the hard share below 58.3%")

        record["done"] = done({"cpp": {"Medium": 5, "Hard": 9}, "python": {"Medium": 5, "Hard": 7}})
        self.assertTrue(runner.quota_met(record))


class TestSelection(unittest.TestCase):
    def rank(self, index, difficulty="Hard", completed=(), planned=()):
        return runner.rank_candidates(index, difficulty, set(completed), list(planned), {},
                                      runner.newest_cutoff(index))

    def test_filters(self):
        index = index_of(
            question(1, "Easy", ["dynamic-programming"]),
            question(2, "Hard", ["dynamic-programming"], paid=True),
            question(3, "Hard", ["graph", "interactive"]),
            question(7, "Hard", ["geometry", "randomized"]),
            question(4, "Hard", ["array", "sorting"]),
            question(5, "Hard", ["dynamic-programming"]),
            question(6, "Hard", ["segment-tree"]),
        )
        self.assertEqual([c["id"] for c in self.rank(index, completed=[5])], [6])
        self.assertEqual(self.rank(index, difficulty="Medium"), [])

    def test_newest_problems_excluded(self):
        questions = [question(i, "Hard", ["graph"]) for i in range(1, 21)]
        index = runner.question_index(questions)
        ids = [c["id"] for c in self.rank(index)]
        self.assertNotIn(20, ids)
        self.assertEqual(max(ids), 20 - runner.NEWEST_EXCLUDED)

    def test_preferences(self):
        index = index_of(
            question(10, "Hard", ["dynamic-programming", "simulation"], ac=20),
            question(11, "Hard", ["greedy", "design"], ac=20),
            question(12, "Hard", ["dynamic-programming"], ac=70),
            question(13, "Hard", ["dynamic-programming"], ac=30),
            question(14, "Hard", ["dynamic-programming"], ac=30),
            question(15, "Hard", ["ordered-set", "design"], ac=30),
        )
        ranked = [c["id"] for c in self.rank(index)]
        self.assertLess(ranked.index(13), ranked.index(12), "challenging before high acceptance")
        self.assertLess(ranked.index(13), ranked.index(14), "lower ID on ties")
        self.assertLess(ranked.index(12), ranked.index(10), "implementation-heavy last")
        self.assertFalse(next(c for c in self.rank(index) if c["id"] == 15)["heavy"], "data-structure design")
        self.assertTrue(next(c for c in self.rank(index) if c["id"] == 11)["heavy"])

    def test_sequels_penalized(self):
        index = index_of(
            question(20, "Hard", ["greedy"], title="Jump Game"),
            question(21, "Hard", ["greedy"], title="Jump Game II"),
            question(22, "Hard", ["greedy"], title="Candy"),
        )
        ranked = [c["id"] for c in self.rank(index, completed=[20])]
        self.assertEqual(ranked, [22, 21])

    def test_same_day_near_duplicates_penalized(self):
        index = index_of(
            question(10, "Hard", ["string", "dynamic-programming", "recursion"], ac=30),
            question(44, "Hard", ["string", "dynamic-programming", "greedy", "recursion"], ac=30),
            question(97, "Hard", ["string", "dynamic-programming"], ac=60),
            question(149, "Hard", ["geometry", "math"], ac=30),
        )
        ranked = [c["id"] for c in self.rank(index, planned=[10])]
        self.assertEqual(ranked[0], 149)
        self.assertGreater(ranked.index(44), ranked.index(149))

    def test_select_balances_groups(self):
        pool = [question(i, "Hard", ["dynamic-programming"], ac=30) for i in range(100, 110)]
        pool += [question(200, "Hard", ["graph"]), question(201, "Hard", ["segment-tree"]),
                 question(202, "Hard", ["geometry"]), question(203, "Hard", ["number-theory"])]
        index = index_of(*pool)
        picks = runner.select(index, "Hard", 4, set(), [], {}, runner.newest_cutoff(index))
        self.assertEqual(len({p["primary"] for p in picks}), 4)


class TestOfficialCheck(unittest.TestCase):
    def official(self, **overrides):
        base = {"difficulty": "Hard", "isPaidOnly": False, "content": "<p>Constraints:</p>",
                "codeSnippets": [{"langSlug": "cpp"}, {"langSlug": "python3"}]}
        return {**base, **overrides}

    def test_accepts_complete_record(self):
        self.assertEqual(runner.official_issues(self.official(), "Hard"), [])

    def test_rejects_problems(self):
        self.assertEqual(runner.official_issues(None, "Hard"), ["not found"])
        self.assertIn("official difficulty is Medium", runner.official_issues(self.official(difficulty="Medium"), "Hard"))
        self.assertIn("premium or no statement", runner.official_issues(self.official(isPaidOnly=True), "Hard"))
        self.assertIn("no official python3 interface",
                      runner.official_issues(self.official(codeSnippets=[{"langSlug": "cpp"}]), "Hard"))
        self.assertIn("no constraints section", runner.official_issues(self.official(content="<p>x</p>"), "Hard"))


class TestProposal(unittest.TestCase):
    def pool(self, hard=12, medium=12):
        groups = list(runner.PRIORITY_GROUPS.values())
        tags = [sorted(g)[0] for g in groups]
        questions = [question(1000 + i, "Hard", [tags[i % len(tags)]]) for i in range(hard)]
        questions += [question(2000 + i, "Medium", [tags[i % len(tags)]]) for i in range(medium)]
        return index_of(*questions)

    def test_meets_new_quota(self):
        data = {"days": {}, "completed": {"cpp": {"1000": {}}, "python": {}}}
        record = runner.day_record(data, "2026-12-16")
        proposal, issues = runner.build_proposal(data, record, self.pool(), {})
        self.assertEqual(issues, [])
        for lang, quota in CURRENT.items():
            for difficulty, need in quota.items():
                self.assertEqual(sum(1 for p in proposal[lang] if p["difficulty"] == difficulty), need)
        self.assertNotIn(1000, [p["id"] for p in proposal["cpp"]])
        self.assertIn(1000, [p["id"] for p in proposal["python"]], "languages progress independently")

    def test_counts_progress_and_pending_plan(self):
        data = {"days": {}, "completed": {"cpp": {"1001": {}, "1002": {}}, "python": {}}}
        record = runner.day_record(data, "2026-12-16")
        record["done"]["cpp"]["Hard"] = [1001, 1002]
        record["plan"]["cpp"] = [1001, 1002, 1003]
        index = self.pool()
        proposal, issues = runner.build_proposal(data, record, index, {})
        self.assertEqual(issues, [])
        hard = [p for p in proposal["cpp"] if p["difficulty"] == "Hard"]
        self.assertEqual(len(hard), CURRENT["cpp"]["Hard"] - len(record["done"]["cpp"]["Hard"]))
        self.assertEqual(hard[0], {"id": 1003, "difficulty": "Hard", "source": "pending plan"})

    def test_runway(self):
        data = {"days": {}, "completed": {"cpp": {"1000": {}, "1001": {}}, "python": {}}}
        record = runner.day_record(data, "2026-12-16")
        runway = runner.pool_runway(data, record, self.pool(hard=21, medium=10), {})
        self.assertEqual(runway[("cpp", "Hard")], (19, 2))
        self.assertEqual(runway[("python", "Hard")], (21, 3))
        self.assertEqual(runway[("python", "Medium")], (10, 2))

    def test_languages_prefer_different_problems_same_day(self):
        data = {"days": {}, "completed": {"cpp": {}, "python": {}}}
        record = runner.day_record(data, "2026-12-16")
        proposal, issues = runner.build_proposal(data, record, self.pool(hard=14, medium=10), {})
        self.assertEqual(issues, [])
        self.assertFalse({p["id"] for p in proposal["cpp"]} & {p["id"] for p in proposal["python"]})

    def test_small_pool_shares_problems_across_languages(self):
        data = {"days": {}, "completed": {"cpp": {}, "python": {}}}
        record = runner.day_record(data, "2026-12-16")
        proposal, issues = runner.build_proposal(data, record, self.pool(hard=7, medium=5), {})
        self.assertEqual(issues, [])
        self.assertEqual({p["id"] for p in proposal["cpp"]}, {p["id"] for p in proposal["python"]})

    def test_reports_shortage(self):
        data = {"days": {}, "completed": {"cpp": {}, "python": {}}}
        record = runner.day_record(data, "2026-12-16")
        _, issues = runner.build_proposal(data, record, self.pool(hard=2), {})
        self.assertIn("cpp Hard: only 2/7 available", issues)
        self.assertIn("python Hard: only 2/7 available", issues)
        self.assertTrue(any(issue.startswith("hard share") for issue in issues))


class TestScheduledStart(unittest.TestCase):
    def start(self, scheduled):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = runner.cmd_start(argparse.Namespace(force=False, scheduled=scheduled))
        return code, out.getvalue()

    def test_scheduled_run_starts_once_per_day(self):
        with tempfile.TemporaryDirectory() as tmp, \
                mock.patch.object(runner, "PROGRESS", Path(tmp) / "progress.json"), \
                mock.patch.object(runner, "LOCK", Path(tmp) / ".runner.lock"), \
                mock.patch.object(runner, "today", return_value="2026-12-20"), \
                mock.patch.object(runner, "identity_problems", return_value=[]), \
                mock.patch.object(runner, "git", return_value=(0, "")), \
                mock.patch.object(runner, "git_state", return_value={}), \
                mock.patch.object(runner, "last_ci", return_value="CI: success on abc1234"):
            code, out = self.start(scheduled=True)
            self.assertEqual(code, 0)
            self.assertIn("STARTED", out)

            # The run was interrupted with its lock held; an automatic retry hours later must stop at once.
            runner.LOCK.unlink()
            code, out = self.start(scheduled=True)
            self.assertEqual(code, 0)
            self.assertTrue(out.startswith("ALREADY_RAN"), out)

            code, out = self.start(scheduled=False)
            self.assertIn("STARTED", out, "a manual resume still works")
            self.assertEqual(len(runner.load(runner.PROGRESS, {})["days"]["2026-12-20"]["runs"]), 2)


if __name__ == "__main__":
    unittest.main()
