import importlib.util
import unittest
from pathlib import Path

SPEC = importlib.util.spec_from_file_location(
    "daily_runner", Path(__file__).resolve().parents[2] / "scripts" / "daily_runner.py")
runner = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(runner)

LEGACY = {"cpp": {"Medium": 5, "Hard": 2}, "python": {"Medium": 3, "Hard": 2}}
CURRENT = {"cpp": {"Medium": 3, "Hard": 4}, "python": {"Medium": 2, "Hard": 3}}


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
        self.assertEqual((hard, total), (7, 12))
        self.assertGreaterEqual(hard / total, runner.MIN_HARD_SHARE)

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

        record["done"] = done({"cpp": {"Medium": 3, "Hard": 3}, "python": {"Medium": 2, "Hard": 3}})
        self.assertFalse(runner.quota_met(record))

        record["done"] = done({"cpp": {"Medium": 5, "Hard": 4}, "python": {"Medium": 2, "Hard": 3}})
        self.assertFalse(runner.quota_met(record), "extra Medium solutions drop the hard share below 58.3%")

        record["done"] = done({"cpp": {"Medium": 3, "Hard": 6}, "python": {"Medium": 2, "Hard": 3}})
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
        self.assertEqual(len(hard), 2)
        self.assertEqual(hard[0], {"id": 1003, "difficulty": "Hard", "source": "pending plan"})

    def test_reports_shortage(self):
        data = {"days": {}, "completed": {"cpp": {}, "python": {}}}
        record = runner.day_record(data, "2026-12-16")
        _, issues = runner.build_proposal(data, record, self.pool(hard=2), {})
        self.assertTrue(any("Hard" in issue for issue in issues))


if __name__ == "__main__":
    unittest.main()
