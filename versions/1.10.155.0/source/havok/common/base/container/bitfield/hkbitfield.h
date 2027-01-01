#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBitField;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkOffsetBitField;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class Storage> class hkBitFieldBase;
template <class T, class Allocator> class hkArray;
template <class T, int N, class Allocator> class hkInplaceArray;
template <class T> class hkLocalArray;
template <class Words> struct hkBitFieldStorage;
template <class Words> struct hkOffsetBitFieldStorage;
template <int NUM_WORDS> struct hkBitFieldInplaceStorage;

struct hkBitFieldLoop {
    enum Dir {
        ASCENDING,
        DESCENDING,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBitFieldLoop);
};

struct hkBitFieldBit {
    enum Type {
        CLEARED,
        SET,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBitFieldBit);
};

template <class Words>
struct hkBitFieldStorage {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static const hkClass &staticClass();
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
    static const hkInternalClassMember Members[];
    Words m_words;
    int m_numBits;
};

template <class Words>
struct hkOffsetBitFieldStorage {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static const hkClass &staticClass();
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
    static const hkInternalClassMember Members[];
    Words m_words;
    int m_offset;
};

template <int NUM_WORDS>
struct hkBitFieldInplaceStorage : public hkBitFieldStorage<hkInplaceArray<unsigned int, NUM_WORDS, hkContainerHeapAllocator> > {
    hkBitFieldInplaceStorage(int, int);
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

template <class Storage>
class hkBitFieldBase {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBitFieldBase);
    static const hkClass &staticClass();
    hkBitFieldBase(hkFinishLoadedObjectFlag other);
    hkBitFieldBase(const hkBitFieldBase<Storage> &other);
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
    unsigned int *accessWords();
    const unsigned int *getWords() const;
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
    static const hkInternalClassMember Members[];
protected:
    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > Base;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBitField);
    static const hkClass &staticClass();
    hkBitField(hkFinishLoadedObjectFlag other);
    hkBitField(const hkBitField &other);
    hkBitField(unsigned int *, int, int);
    hkBitField(int, hkBitFieldValue::Initialized);
    hkBitField(int, hkBitFieldValue::Uninitialized);
    hkBitField();
    static const hkInternalClassMember Members[];
};

class hkOffsetBitField : public hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    typedef hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > Base;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkOffsetBitField);
    static const hkClass &staticClass();
    hkOffsetBitField(hkFinishLoadedObjectFlag);
    hkOffsetBitField(const hkOffsetBitField &);
    hkOffsetBitField(unsigned int *, int, int);
    hkOffsetBitField(int, int, hkBitFieldValue::Initialized);
    hkOffsetBitField(int, int, hkBitFieldValue::Uninitialized);
    hkOffsetBitField(int, hkBitFieldValue::Initialized);
    hkOffsetBitField(int, hkBitFieldValue::Uninitialized);
    hkOffsetBitField();
    static const hkInternalClassMember Members[];
};

class hkOffsetBitFieldLocal : public hkBitFieldBase<hkOffsetBitFieldStorage<hkLocalArray<unsigned int> > > {
public:
    typedef hkBitFieldBase<hkOffsetBitFieldStorage<hkLocalArray<unsigned int> > > Base;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkOffsetBitFieldLocal);
    hkOffsetBitFieldLocal(const hkOffsetBitField &);
    hkOffsetBitFieldLocal(int, int, hkBitFieldValue::Initialized);
    hkOffsetBitFieldLocal(int, int, hkBitFieldValue::Uninitialized);
    hkOffsetBitFieldLocal(int, hkBitFieldValue::Initialized);
    hkOffsetBitFieldLocal(int, hkBitFieldValue::Uninitialized);
    hkOffsetBitFieldLocal();
};

template <int NUM_BITS>
class hkInplaceBitField : public hkBitFieldBase<hkBitFieldInplaceStorage<8> > {
public:
    hkInplaceBitField();
};
