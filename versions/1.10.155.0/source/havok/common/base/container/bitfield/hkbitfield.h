#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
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

// The bits from 0 on.
template <class Words>
struct hkBitFieldStorage {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static const hkClass &staticClass();
    hkBitFieldStorage() : m_numBits(0) {}

    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) {
        m_words.setSize((numBits + 31) >> 5);
    }

    hkBitFieldStorage(unsigned int *words, int startBit, int numBits)
        : m_words(words, (numBits + 31) >> 5, (numBits + 31) >> 5), m_numBits(numBits) {}

    hkBitFieldStorage(hkFinishLoadedObjectFlag f) : m_words(f) {}
    int getOffset() const { return 0; }
    void setOffset(int offset) {}
    bool isBitInRange(int index) const { return index >= 0 && index < m_numBits; }
    int getSize() const { return m_numBits; }

    void resize(int startBit, int numBits) {
        m_numBits = numBits;
        m_words.setSize((numBits + 31) >> 5);
    }

    void deallocate() {
        m_numBits = 0;
        m_words.clearAndDeallocate();
    }

    void clearStorage() {
        m_numBits = 0;
        m_words.clear();
    }

    static const hkInternalClassMember Members[];
    Words m_words;
    int m_numBits;
};

// Only the words of a range of bits. Those before the offset are taken as zero.
template <class Words>
struct hkOffsetBitFieldStorage {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static const hkClass &staticClass();
    hkOffsetBitFieldStorage() : m_offset(0) {}

    hkOffsetBitFieldStorage(int startBit, int numBits)
        : m_words(((startBit + numBits + 31) >> 5) - (startBit >> 5)), m_offset(startBit >> 5) {
        m_words.setSize(((startBit + numBits + 31) >> 5) - (startBit >> 5));
    }

    hkOffsetBitFieldStorage(unsigned int *words, int startBit, int numBits)
        : m_words(words, ((startBit + numBits + 31) >> 5) - (startBit >> 5), ((startBit + numBits + 31) >> 5) - (startBit >> 5)),
          m_offset(startBit >> 5) {}

    hkOffsetBitFieldStorage(hkFinishLoadedObjectFlag f) : m_words(f) {}
    int getOffset() const { return m_offset; }
    void setOffset(int offset) { m_offset = offset; }
    bool isBitInRange(int index) const { return index >= m_offset * 32 && index < (m_offset + m_words.getSize()) * 32; }
    int getSize() const { return (m_offset + m_words.getSize()) * 32; }

    void resize(int startBit, int numBits) {
        m_offset = startBit >> 5;
        m_words.setSize(((startBit + numBits + 31) >> 5) - m_offset);
    }

    void deallocate() {
        m_offset = 0;
        m_words.clearAndDeallocate();
    }

    void clearStorage() {
        m_offset = 0;
        m_words.clear();
    }

    static const hkInternalClassMember Members[];
    Words m_words;
    int m_offset;
};

template <int NUM_WORDS>
struct hkBitFieldInplaceStorage : public hkBitFieldStorage<hkInplaceArray<unsigned int, NUM_WORDS, hkContainerHeapAllocator> > {
    __forceinline hkBitFieldInplaceStorage(int startBit, int numBits)
        : hkBitFieldStorage<hkInplaceArray<unsigned int, NUM_WORDS, hkContainerHeapAllocator> >(startBit, numBits) {}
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
    hkBitFieldBase();
    hkBitFieldBase(int numBits, hkBitFieldValue::Uninitialized);
    hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue);
    hkBitFieldBase(unsigned int *words, int startBit, int numBits);
    hkBitFieldBase(const hkBitFieldBase<Storage> &other);
    hkBitFieldBase(hkFinishLoadedObjectFlag f) : m_storage(f) {}
    ~hkBitFieldBase();
    void assignAll(int bitVal);
    template <int BIT_VALUE> void assignAll();
    void assignRange(int startBit, int numBits, int bitVal);
    int getSize() const;
    int getStartBit() const;
    int get(int index) const;
    void assign(int index, int bitVal);
    void set(int index);
    void clear(int index);
    template <class OtherStorage> void orWith(const hkBitFieldBase<OtherStorage> &other);
    template <class OtherStorage> void andWith(const hkBitFieldBase<OtherStorage> &other);
    template <class OtherStorage> void setNot(const hkBitFieldBase<OtherStorage> &other);
    int getNumWords() const;
    int getWordsCapacity() const;
    int getOffset() const;
    unsigned int *accessWords();
    const unsigned int *getWords() const;
    int bitCount() const;
    int bitCount(int startBit, int numBits) const;
    static int countOnes(const unsigned int *words, int numBits);
    bool anyIsSet() const;
    int findFirstSet() const;
    int findLastSet() const;
    void deallocate();
    void clearStorage();
    void copy(const unsigned int *__restrict words, int startWord, int numWords);
    template <class OtherStorage> void copy(const hkBitFieldBase<OtherStorage> &other);
    static int getNumWordsRequired(int numBits);
    void resize(int startBit, int numBits);
    void setSizeAndFill(int startBit, int numNewBits, int fillValue);
    hkResult trySetSize(int startBit, int numBits, int fillValue);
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
    hkBitField() {}
    hkBitField(int numBits, hkBitFieldValue::Uninitialized value) : Base(numBits, value) {}
    hkBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
    hkBitField(unsigned int *words, int startBit, int numBits) : Base(words, startBit, numBits) {}
    hkBitField(const hkBitField &other) : Base(other) {}
    hkBitField(hkFinishLoadedObjectFlag f) : Base(f) {}
    static const hkInternalClassMember Members[];
};

class hkOffsetBitField : public hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    typedef hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > Base;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkOffsetBitField);
    static const hkClass &staticClass();
    hkOffsetBitField(hkFinishLoadedObjectFlag f) : Base(f) {}
    hkOffsetBitField(const hkOffsetBitField &other) : Base(other) {}
    hkOffsetBitField(unsigned int *words, int startBit, int numBits) : Base(words, startBit, numBits) {}
    hkOffsetBitField(int, int, hkBitFieldValue::Initialized);
    hkOffsetBitField(int, int, hkBitFieldValue::Uninitialized);
    hkOffsetBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
    hkOffsetBitField(int numBits, hkBitFieldValue::Uninitialized value) : Base(numBits, value) {}
    hkOffsetBitField() {}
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
    hkInplaceBitField() : hkBitFieldBase<hkBitFieldInplaceStorage<8> >(NUM_BITS, hkBitFieldValue::ZERO) {}
};

#include "havok/common/base/container/bitfield/hkbitfield.inl"
