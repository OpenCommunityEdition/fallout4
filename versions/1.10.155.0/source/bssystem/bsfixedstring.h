#pragma once

class BSFixedString;
class BSFixedStringCS;
class BSFixedStringW;
class BSFixedStringWCS;
namespace BSStringPool { class Entry; class IterationCallback; }

namespace BSStringPool {

class IterationCallback {
public:
    virtual void operator()(unsigned short, const char *) = 0;
    virtual void operator()(unsigned short, const wchar_t *) = 0;
    virtual ~IterationCallback();
private:
    IterationCallback(const BSStringPool::IterationCallback &);
public:
    IterationCallback();
private:
    BSStringPool::IterationCallback & operator=(const BSStringPool::IterationCallback &);
};

}  // namespace BSStringPool

class BSFixedString {
public:
    BSFixedString(BSFixedString && aRhs);
    BSFixedString(const BSFixedStringCS & aRhs);
    BSFixedString(const BSFixedString & aRhs);
    BSFixedString(const char * aRhs);
    BSFixedString();
    ~BSFixedString();
    BSFixedString & operator<<(const char * apString);
    BSFixedString & operator=(BSFixedString && aRhs);
    BSFixedString & operator=(const BSFixedStringCS & aRhs);
    BSFixedString & operator=(const BSFixedString & aRhs);
    const char * QString() const;
    operator const char *() const;
    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const;
    static const BSFixedString & QEmptyString();
    int Compare(const BSFixedString &) const;
private:
    BSStringPool::Entry * pData;  // 0x0
};

class BSFixedStringW {
public:
    BSFixedStringW(BSFixedStringW && aRhs);
    BSFixedStringW(const BSFixedStringWCS & aRhs);
    BSFixedStringW(const BSFixedStringW & aRhs);
    BSFixedStringW(const wchar_t * aRhs);
    BSFixedStringW();
    ~BSFixedStringW();
    BSFixedStringW & operator<<(const wchar_t * apString);
    BSFixedStringW & operator=(BSFixedStringW && aRhs);
    BSFixedStringW & operator=(const BSFixedStringWCS & aRhs);
    BSFixedStringW & operator=(const BSFixedStringW & aRhs);
    const wchar_t * QString() const;
    operator const wchar_t *() const;
    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const;
    static const BSFixedStringW & QEmptyString();
private:
    BSStringPool::Entry * pData;  // 0x0
};

class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS && aRhs);
    BSFixedStringCS(const BSFixedStringCS & aRhs);
    BSFixedStringCS(const char * aRhs);
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSFixedStringCS & operator<<(const char * apString);
    BSFixedStringCS & operator=(BSFixedStringCS && aRhs);
    BSFixedStringCS & operator=(const BSFixedStringCS & aRhs);
    const char * QString() const;
    operator const char *() const;
    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const;
    static const BSFixedStringCS & QEmptyString();
private:
    BSStringPool::Entry * pData;  // 0x0
};

class BSFixedStringWCS {
public:
    BSFixedStringWCS(BSFixedStringWCS && aRhs);
    BSFixedStringWCS(const BSFixedStringWCS & aRhs);
    BSFixedStringWCS(const wchar_t * aRhs);
    BSFixedStringWCS();
    ~BSFixedStringWCS();
    BSFixedStringWCS & operator<<(const wchar_t * apString);
    BSFixedStringWCS & operator=(BSFixedStringWCS && aRhs);
    BSFixedStringWCS & operator=(const BSFixedStringWCS & aRhs);
    const wchar_t * QString() const;
    operator const wchar_t *() const;
    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const;
    static const BSFixedStringWCS & QEmptyString();
private:
    BSStringPool::Entry * pData;  // 0x0
};
