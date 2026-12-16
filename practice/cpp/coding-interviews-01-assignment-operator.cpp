// Time:  O(n)
// Space: O(n)
// Topic: Copy-and-Swap Idiom

#include <cstring>
#include <utility>

class CMyString {
public:
    CMyString(char* pData = nullptr) {
        if (pData) {
            m_pData = new char[strlen(pData) + 1];
            strcpy(m_pData, pData);
        } else {
            m_pData = nullptr;
        }
    }

    CMyString(const CMyString& str) {
        if (str.m_pData) {
            m_pData = new char[strlen(str.m_pData) + 1];
            strcpy(m_pData, str.m_pData);
        } else {
            m_pData = nullptr;
        }
    }

    ~CMyString(void) {
        delete[] m_pData;
    }

    CMyString& operator=(const CMyString& str) {
        if (this != &str) {
            CMyString strTemp(str);
            std::swap(m_pData, strTemp.m_pData);
        }
        return *this;
    }

    const char* c_str() const {
        return m_pData;
    }

private:
    char* m_pData;
};
