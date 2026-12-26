import test from "node:test";

import { Random, equal } from "./helpers.js";
import { isValid } from "./solution.js";

// Collapses innermost elements one at a time instead of keeping a stack.
function reduce(code: string): boolean {
  let text = code.replace(/<!\[CDATA\[.*?\]\]>/g, "c");
  for (;;) {
    if (/^<([A-Z]{1,9})>[^<]*<\/\1>$/.test(text)) return true;
    const shorter = text.replace(/<([A-Z]{1,9})>[^<]*<\/\1>/, "c");
    if (shorter === text) return false;
    text = shorter;
  }
}

test("examples", () => {
  equal(isValid("<DIV>This is the first line <![CDATA[<div>]]></DIV>"), true);
  equal(isValid("<DIV>>>  ![cdata[]] <![CDATA[<div>]>]]>]]>>]</DIV>"), true);
  equal(isValid("<A>  <B> </A>   </B>"), false);
});

test("random token sequences", () => {
  const r = new Random();
  const tokens = ["<A>", "</A>", "<B>", "</B>", "x", ">", "]]>", "<![CDATA[", "<![CDATA[<A>]]>", "<", "<a>", "</"];
  for (let round = 0; round < 20000; round++) {
    const inner = Array.from({ length: r.int(0, 6) }, () => r.pick(tokens)).join("");
    const code = r.bool(0.8) ? `<A>${inner}</A>` : inner || "x";
    equal(isValid(code), reduce(code), code);
  }
});

test("name length and nesting", () => {
  equal(isValid("<ABCDEFGHI></ABCDEFGHI>"), true);
  equal(isValid("<ABCDEFGHIJ></ABCDEFGHIJ>"), false);
  equal(isValid("<></>"), false);
  equal(isValid("<A></A><B></B>"), false);
  equal(isValid("<A>".repeat(71) + "</A>".repeat(71)), true);
  equal(isValid("<A><![CDATA[</A>]]>"), false);
});
