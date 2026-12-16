# Practice

Exercises that do not correspond to an official LeetCode problem. They are validated by
`scripts/validate.py` but are excluded from the solution index and daily targets.

| File | Source | Description |
|---|---|---|
| [coding-interviews-01-assignment-operator.cpp](cpp/coding-interviews-01-assignment-operator.cpp) | Coding Interviews, Question 1 | Assignment operator for `CMyString` |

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

The solution uses the copy-and-swap idiom: the copy is built before the old buffer is released,
so a failed allocation leaves the target unchanged. A read-only `c_str()` accessor was added for testing.
