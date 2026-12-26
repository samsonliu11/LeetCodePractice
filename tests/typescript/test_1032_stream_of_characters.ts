import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { StreamChecker } from "./solution.js";

test("examples", () => {
  const target = new StreamChecker(["cd", "f", "kl"]);
  equal(target.query("a"), false);
  equal(target.query("b"), false);
  equal(target.query("c"), false);
  equal(target.query("d"), true);
  equal(target.query("e"), false);
  equal(target.query("f"), true);
  equal(target.query("g"), false);
  equal(target.query("h"), false);
  equal(target.query("i"), false);
  equal(target.query("j"), false);
  equal(target.query("k"), false);
  equal(target.query("l"), true);
});

test("random streams", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const words = Array.from({ length: r.int(1, 8) }, () => r.string("abc", r.int(1, 6)));
    const checker = new StreamChecker(words);
    let stream = "";
    for (let i = 0; i < 80; i++) {
      stream += r.pick("abc");
      equal(checker.query(stream[i]), words.some((word) => stream.endsWith(word)), [words, stream]);
    }
  }
});

test("large", () => {
  const words = range(2000).map((i) => "a".repeat(198) + String.fromCharCode(98 + (i % 25)) + String.fromCharCode(97 + (i % 26)));
  within(1200, () => {
    const checker = new StreamChecker(words);
    for (let i = 0; i < 40000; i++) equal(checker.query("a"), false);
    equal([checker.query("b"), checker.query("a")], [false, true]);
  });
});
