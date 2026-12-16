#include "test_util.h"
#include "../../practice/cpp/coding-interviews-01-assignment-operator.cpp"

static bool same_text(const CMyString& value, const char* expected) {
    if (!value.c_str() || !expected) return value.c_str() == expected;
    return strcmp(value.c_str(), expected) == 0;
}

int main() {
    char hello[] = "hello";
    char world[] = "world";
    char empty[] = "";

    {
        CMyString a(hello);
        CMyString b(world);
        b = a;
        CHECK(same_text(b, "hello"));
        CHECK(b.c_str() != a.c_str());
        hello[0] = 'j';
        CHECK(same_text(a, "hello"));
    }
    {
        CMyString a(world);
        const char* before = a.c_str();
        const CMyString& alias = a;
        a = alias;
        CHECK(same_text(a, "world"));
        CHECK(a.c_str() == before);
    }
    {
        CMyString a(world), b, c;
        c = b = a;
        CHECK(same_text(b, "world"));
        CHECK(same_text(c, "world"));
        CHECK(b.c_str() != c.c_str());
    }
    {
        CMyString a, b(world);
        b = a;
        CHECK(b.c_str() == nullptr);
        CMyString c(b);
        CHECK(c.c_str() == nullptr);
    }
    {
        CMyString a(empty), b(world);
        b = a;
        CHECK(same_text(b, ""));
    }
    return test::finish("practice/coding-interviews-01");
}
