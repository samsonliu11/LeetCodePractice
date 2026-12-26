// Time: O(n)
// Space: O(n)
// Topic: String, Stack, Parsing
function isValid(code: string): boolean {
  const open: string[] = [];
  let i = 0;
  while (i < code.length) {
    if (i > 0 && open.length === 0) return false;
    if (code[i] !== "<") {
      if (open.length === 0) return false;
      i++;
    } else if (code.startsWith("<![CDATA[", i)) {
      const end = code.indexOf("]]>", i + 9);
      if (open.length === 0 || end < 0) return false;
      i = end + 3;
    } else {
      const end = code.indexOf(">", i);
      if (end < 0) return false;
      const closing = code[i + 1] === "/";
      const name = code.slice(i + (closing ? 2 : 1), end);
      if (closing) {
        if (open.pop() !== name) return false;
      } else {
        if (!/^[A-Z]{1,9}$/.test(name)) return false;
        open.push(name);
      }
      i = end + 1;
    }
  }
  return open.length === 0;
}
