#pragma once

class hkFinishLoadedObjectFlag;
class hkStringPtr;

class hkStringPtr {
public:
    enum StringFlags {
        OWNED_FLAG = 1,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStringPtr(hkFinishLoadedObjectFlag);
    hkStringPtr(const hkStringPtr &);
    hkStringPtr(const char *, int);
    hkStringPtr(const char *);
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr & operator=(const hkStringPtr &);
    hkStringPtr & operator=(const char *);
    const char * cString() const;
    operator const char *() const;
    int getLength() const;
    char operator[](int) const;
    void printf(const char *, ...);
    void set(const char *, int);
    void setPointerAligned(const char *);
    unsigned int operator==(const char * cptr) const;
    unsigned int operator!=(const char *) const;
    unsigned int startsWith(const char *) const;
    unsigned int endsWith(const char *) const;
    int compareTo(const char * s) const;
private:
    const char * m_stringAndFlag;  // 0x0
};
