# Time: O(n)
# Space: O(n)
# Topic: Stack, String, Parsing
class Solution:
    def isValid(self, code: str) -> bool:
        opened, at = [], 0
        while at < len(code):
            # Everything after the first character must lie inside the single root tag.
            if at and not opened:
                return False
            if code.startswith("<![CDATA[", at):
                end = code.find("]]>", at + 9)
                if not opened or end < 0:
                    return False
                at = end + 3
            elif code[at] == "<":
                end = code.find(">", at)
                closing = code.startswith("</", at)
                name = code[at + 1 + closing:end]
                if end < 0:
                    return False
                if closing:
                    if not opened or opened.pop() != name:
                        return False
                elif 1 <= len(name) <= 9 and name.isalpha() and name.isupper():
                    opened.append(name)
                else:
                    return False
                at = end + 1
            elif not opened:
                return False
            else:
                at += 1
        return not opened
