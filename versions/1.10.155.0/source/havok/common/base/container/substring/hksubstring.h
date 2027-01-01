#pragma once

class hkBool;
struct hkSubString;

struct hkSubString {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSubString();
    hkSubString(const hkSubString &);
    hkSubString(const char *, int);
    hkSubString(const char *, const char *);
    hkSubString(const char *);
    void set(const char *, const char *);
    void set(const char *, int);
    void operator=(const char *);
    void operator=(const hkSubString &);
    int getInt() const;
    hkBool isEmpty() const;
    void empty();
    static unsigned int isValid(const hkSubString &);
    hkBool isValid() const;
    void setInvalid();
    int compareTo(const hkSubString &) const;
    hkBool operator==(const hkSubString &) const;
    hkBool operator==(const char *) const;
    hkBool operator!=(const char *) const;
    hkBool operator!=(const hkSubString &) const;
    int length() const;
    unsigned int calcHash() const;
    static unsigned int hash(const hkSubString &, unsigned int);
    static void invalidate(hkSubString &);
    static unsigned int equal(const hkSubString &, const hkSubString &);
    const char * m_start;  // 0x0
    const char * m_end;  // 0x8
};
