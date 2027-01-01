#pragma once

class hkBitField;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkOffsetBitField;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkBitFieldBase;
template <class T> class hkLocalArray;
template <class T> struct hkBitFieldStorage;
template <class T> struct hkOffsetBitFieldStorage;

struct hkBitFieldLoop {
    enum Dir {
        ASCENDING,
        DESCENDING,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

struct hkBitFieldBit {
    enum Type {
        CLEARED,
        SET,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

template <class T>
struct hkBitFieldStorage {
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    static const hkClass & staticClass();
    hkBitFieldStorage(hkFinishLoadedObjectFlag);
    hkBitFieldStorage(unsigned int *, int, int);
    hkBitFieldStorage(int, int);
    hkBitFieldStorage();
    int getOffset() const;
    void setOffset(int);
    bool isBitInRange(int) const;
    int getSize() const;
    void resize(int startBit, int numBits);
    void deallocate();
    void clearStorage();
    static const hkInternalClassMember Members[0];
    T m_words;
    int m_numBits;
};

template <class T>
struct hkOffsetBitFieldStorage {
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    static const hkClass & staticClass();
    hkOffsetBitFieldStorage(hkFinishLoadedObjectFlag);
    hkOffsetBitFieldStorage(unsigned int *, int, int);
    hkOffsetBitFieldStorage(int, int);
    hkOffsetBitFieldStorage();
    int getOffset() const;
    void setOffset(int);
    bool isBitInRange(int) const;
    int getSize() const;
    void resize(int, int);
    void deallocate();
    void clearStorage();
    static const hkInternalClassMember Members[0];
    T m_words;
    int m_offset;
};

struct hkBitFieldValue {
    enum Initialized {
        ZERO,
        ONE,
    };
    enum Uninitialized {
        UNINITIALIZED,
    };
};

template <class T>
class hkBitFieldBase {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkBitFieldBase(hkFinishLoadedObjectFlag other);
    hkBitFieldBase(const hkBitFieldBase<T> & other);
    hkBitFieldBase(unsigned int *, int, int);
    hkBitFieldBase(int, hkBitFieldValue::Initialized);
    hkBitFieldBase(int, hkBitFieldValue::Uninitialized);
    hkBitFieldBase();
    ~hkBitFieldBase();
    void assignAll(int);
    void assignRange(int startBit, int numBits, int bitVal);
    int getSize() const;
    int getStartBit() const;
    int get(int index) const;
    void assign(int, int);
    void clear(int);
    void set(int index);
    int getNumWords() const;
    int getWordsCapacity() const;
    int getOffset() const;
    unsigned int * accessWords();
    const unsigned int * getWords() const;
    int bitCount(int, int) const;
    int bitCount() const;
    static int countOnes(const unsigned int *, int);
    bool anyIsSet() const;
    int findFirstSet() const;
    int findLastSet() const;
    void copy(const unsigned int *, int, int);
    void resize(int startBit, int numBits);
    void setSizeAndFill(int startBit, int numNewBits, int fillValue);
    hkResult trySetSize(int startBit, int numBits, int fillValue);
    void deallocate();
    void clearStorage();
    static int getNumWordsRequired(int);
private:
    void fillUnusedBits(int fillValue);
public:
    static const hkInternalClassMember Members[0];
protected:
    T m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > Base;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkBitField(hkFinishLoadedObjectFlag other);
    hkBitField(const hkBitField & other);
    hkBitField(unsigned int *, int, int);
    hkBitField(int, hkBitFieldValue::Initialized);
    hkBitField(int, hkBitFieldValue::Uninitialized);
    hkBitField();
    static const hkInternalClassMember Members[0];
};

class hkOffsetBitField : public hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    typedef hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > Base;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkOffsetBitField(hkFinishLoadedObjectFlag);
    hkOffsetBitField(const hkOffsetBitField &);
    hkOffsetBitField(unsigned int *, int, int);
    hkOffsetBitField(int, int, hkBitFieldValue::Initialized);
    hkOffsetBitField(int, int, hkBitFieldValue::Uninitialized);
    hkOffsetBitField(int, hkBitFieldValue::Initialized);
    hkOffsetBitField(int, hkBitFieldValue::Uninitialized);
    hkOffsetBitField();
    static const hkInternalClassMember Members[0];
};

class hkOffsetBitFieldLocal : public hkBitFieldBase<hkOffsetBitFieldStorage<hkLocalArray<unsigned int> > > {
public:
    typedef hkBitFieldBase<hkOffsetBitFieldStorage<hkLocalArray<unsigned int> > > Base;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkOffsetBitFieldLocal(const hkOffsetBitField &);
    hkOffsetBitFieldLocal(int, int, hkBitFieldValue::Initialized);
    hkOffsetBitFieldLocal(int, int, hkBitFieldValue::Uninitialized);
    hkOffsetBitFieldLocal(int, hkBitFieldValue::Initialized);
    hkOffsetBitFieldLocal(int, hkBitFieldValue::Uninitialized);
    hkOffsetBitFieldLocal();
};
