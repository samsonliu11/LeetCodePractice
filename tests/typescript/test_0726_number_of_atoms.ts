import test from "node:test";

import { Random, equal } from "./helpers.js";
import { countOfAtoms } from "./solution.js";

test("examples", () => {
  equal(countOfAtoms("H2O"), "H2O");
  equal(countOfAtoms("Mg(OH)2"), "H2MgO2");
  equal(countOfAtoms("K4(ON(SO3)2)2"), "K4N2O14S4");
});

function formula(r: Random, depth: number): [string, string[]] {
  let text = "";
  const atoms: string[] = [];
  for (let parts = r.int(1, 4); parts > 0; parts--) {
    const atom = r.pick(["H", "He", "O", "Mg", "Uuo", "C"]);
    const [body, inner] = depth > 0 && r.bool(0.4) ? formula(r, depth - 1) : [atom, [atom]];
    const count = r.pick([1, 1, 2, 3, 12]);
    text += (inner.length === 1 && body === inner[0] && r.bool(0.9) ? body : `(${body})`) + (count > 1 ? count : "");
    for (let i = 0; i < count; i++) atoms.push(...inner);
  }
  return [text, atoms];
}

test("random formulas expanded atom by atom", () => {
  const r = new Random();
  for (let round = 0; round < 800; round++) {
    const [text, atoms] = formula(r, 2);
    let expected = "";
    for (const atom of [...new Set(atoms)].sort()) {
      const count = atoms.filter((other) => other === atom).length;
      expected += atom + (count > 1 ? count : "");
    }
    equal(countOfAtoms(text), expected, text);
  }
});

test("limits", () => {
  equal(countOfAtoms("((((H2)4)8)16)2097151"), "H2147482624");
  equal(countOfAtoms("(".repeat(499) + "Be" + ")".repeat(499)), "Be");
});
