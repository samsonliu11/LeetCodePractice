# LeetCodePractice

C++17 and Python 3 solutions to coding problems.

| Problem | Solution |
|---|---|
| Coding Interviews 1: Assignment Operator Functions | [C++](C++/Q1MyString.cpp) |

## Coding Interviews 1: Assignment Operator Functions

Add an assignment operator function to the following type.

```cpp
class CMyString
{
public:
  CMyString(char* pData = nullptr);
  CMyString(const CMyString& str);
  ~CMyString(void);

private:
  char* m_pData;
};
```

## Layout

- `C++/`, `Python/`: solutions, named `XXXX-problem-slug.cpp` or `.py`, starting with `Time: O(...)` and `Space: O(...)` comments
- `tests/cpp/`, `tests/python/`: tests, named `test_XXXX_problem_slug`, plus shared helpers
- `scripts/validate.py`: compiles and tests solutions, with ASan and UBSan for C++

```bash
python3 scripts/validate.py        # everything
python3 scripts/validate.py 1986   # selected problem IDs
```

The validation script, test helpers, and CI workflow were written with AI assistance.
