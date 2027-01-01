#pragma once
#include "havok/common/base/container/array/hkarray.h"

class hkBool;
class hkStringBuf;
class hkStringPtr;
struct hkContainerTempAllocator;
template <class T, class U> class hkArray;

class hkStringBuf {
public:
    enum ReplaceType {
        REPLACE_ONE,
        REPLACE_ALL,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hkStringBuf(char *, int, int);
public:
    hkStringBuf(const hkStringBuf &);
    hkStringBuf(const char *, int);
    hkStringBuf(const char *, const char *, const char *, const char *, const char *, const char *);
    hkStringBuf(const hkStringPtr &);
    hkStringBuf(const char *);
    hkStringBuf();
    hkStringBuf & operator=(const char *);
    hkStringBuf & operator=(const hkStringBuf &);
private:
    void setLength(int);
public:
    operator const char *() const;
    const char * cString() const;
    int getLength() const;
    char operator[](int) const;
    int indexOf(const char *, int, int) const;
    int indexOf(char, int, int) const;
    int indexOfCase(const char *) const;
    int lastIndexOf(const char *, int, int) const;
    int lastIndexOf(char, int, int) const;
    int compareTo(const char *) const;
    int compareToIgnoreCase(const char *) const;
    hkBool operator<(const char *) const;
    unsigned int operator==(const char *) const;
    unsigned int startsWith(const char *) const;
    unsigned int startsWithCase(const char *) const;
    unsigned int endsWith(const char *) const;
    unsigned int endsWithCase(const char *) const;
    int split(int, hkArray<const char *, hkContainerTempAllocator> &);
    void clear();
    void printf(const char *, ...);
    void appendPrintf(const char *, ...);
    hkStringBuf & operator+=(const char *);
    hkStringBuf & appendJoin(const char *, const char *, const char *, const char *, const char *, const char *);
    hkStringBuf & setJoin(const char *, const char *, const char *, const char *, const char *, const char *);
    void chompStart(int);
    void chompEnd(int);
    void slice(int, int);
    void set(const char *, int);
    void append(const char *, int);
    void prepend(const char *, int);
    void insert(int, const char *, int);
    void pathBasename();
    void pathDirname();
    void pathChildname();
    void pathNormalize();
    void pathExtension();
    hkStringBuf & pathAppend(const char *, const char *, const char *);
    unsigned int replace(const char *, const char *, hkStringBuf::ReplaceType);
    unsigned int replace(char, char, hkStringBuf::ReplaceType);
    void lowerCase();
    void upperCase();
    hkArray<char, hkContainerTempAllocator> & getArray();
private:
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // 0x0
};
