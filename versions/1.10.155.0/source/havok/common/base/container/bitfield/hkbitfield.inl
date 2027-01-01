#pragma once

template <class Storage>
__forceinline hkBitFieldBase<Storage>::hkBitFieldBase() {}

template <class Storage>
__forceinline hkBitFieldBase<Storage>::hkBitFieldBase(int numBits, hkBitFieldValue::Uninitialized) : m_storage(0, numBits) {}

template <class Storage>
__forceinline hkBitFieldBase<Storage>::hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue) : m_storage(0, numBits) {
    assignAll(initialValue);
}

template <class Storage>
__forceinline hkBitFieldBase<Storage>::hkBitFieldBase(unsigned int *words, int startBit, int numBits) : m_storage(words, startBit, numBits) {}

template <class Storage>
__forceinline hkBitFieldBase<Storage>::hkBitFieldBase(const hkBitFieldBase<Storage> &other)
    : m_storage(other.getStartBit(), other.getSize() - other.getStartBit()) {
    copy(other);
}

template <class Storage>
__forceinline hkBitFieldBase<Storage>::~hkBitFieldBase() {}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::assignAll(int bitVal) {
    hkString::memSet4(accessWords(), -bitVal, getNumWords());
}

template <class Storage>
template <int BIT_VALUE>
__forceinline void hkBitFieldBase<Storage>::assignAll() {
    hkString::memSet4(accessWords(), -BIT_VALUE, getNumWords());
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::assignRange(int startBit, int numBits, int bitVal) {
    unsigned int *words = accessWords();
    startBit -= getOffset() * 32;
    const int endBit = startBit + numBits;
    const int firstWord = startBit >> 5;
    const int lastWord = endBit >> 5;
    const unsigned int firstMask = 0xffffffff << (startBit & 31);
    const unsigned int lastMask = ~(0xffffffff << (endBit & 31));
    const unsigned int fill = -bitVal;
    if (firstWord != lastWord) {
        words[firstWord] = (words[firstWord] & ~firstMask) | (fill & firstMask);
        if (lastMask) {
            words[lastWord] = (words[lastWord] & ~lastMask) | (fill & lastMask);
        }
        hkString::memSet4(&words[firstWord + 1], fill, lastWord - firstWord - 1);
    } else {
        const unsigned int mask = firstMask & lastMask;
        if (mask) {
            words[firstWord] = (words[firstWord] & ~mask) | (fill & mask);
        }
    }
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::getSize() const {
    return m_storage.getSize();
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::getStartBit() const {
    return m_storage.getOffset() * 32;
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::get(int index) const {
    const int word = (index >> 5) - getOffset();
    return (getWords()[word] >> (index & 31)) & 1;
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::assign(int index, int bitVal) {
    unsigned int &word = accessWords()[(index >> 5) - getOffset()];
    const unsigned int mask = 1 << (index & 31);
    word = bitVal ? (word | mask) : (word & ~mask);
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::set(int index) {
    const int word = (index >> 5) - getOffset();
    accessWords()[word] |= 1 << (index & 31);
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::clear(int index) {
    const int word = (index >> 5) - getOffset();
    accessWords()[word] &= ~(1 << (index & 31));
}

namespace hkBitFieldImpl {

static inline unsigned int op_and(unsigned int a, unsigned int b) { return a & b; }
static inline unsigned int op_or(unsigned int a, unsigned int b) { return a | b; }
static inline unsigned int op_not_b(unsigned int a, unsigned int b) { return ~b; }

template <class StorageA, class StorageB, class Operation>
static inline void inplaceBitwiseOp(hkBitFieldBase<StorageA> &a, const hkBitFieldBase<StorageB> &b, Operation op) {
    unsigned int *wordsA = a.accessWords();
    const unsigned int *wordsB = b.getWords();
    unsigned __int64 i = b.getNumWords();
    while (i != 0) {
        --i;
        wordsA[i] = op(wordsA[i], wordsB[i]);
    }
}

}  // namespace hkBitFieldImpl

template <class Storage>
template <class OtherStorage>
__forceinline void hkBitFieldBase<Storage>::orWith(const hkBitFieldBase<OtherStorage> &other) {
    hkBitFieldImpl::inplaceBitwiseOp(*this, other, hkBitFieldImpl::op_or);
}

template <class Storage>
template <class OtherStorage>
__forceinline void hkBitFieldBase<Storage>::andWith(const hkBitFieldBase<OtherStorage> &other) {
    hkBitFieldImpl::inplaceBitwiseOp(*this, other, hkBitFieldImpl::op_and);
}

template <class Storage>
template <class OtherStorage>
__forceinline void hkBitFieldBase<Storage>::setNot(const hkBitFieldBase<OtherStorage> &other) {
    hkBitFieldImpl::inplaceBitwiseOp(*this, other, hkBitFieldImpl::op_not_b);
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::getNumWords() const {
    return m_storage.m_words.getSize();
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::getWordsCapacity() const {
    return m_storage.m_words.getCapacity();
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::getOffset() const {
    return m_storage.getOffset();
}

template <class Storage>
__forceinline unsigned int *hkBitFieldBase<Storage>::accessWords() {
    return m_storage.m_words.begin();
}

template <class Storage>
__forceinline const unsigned int *hkBitFieldBase<Storage>::getWords() const {
    return m_storage.m_words.begin();
}

// The bits that the last word has beyond the size do not count.
template <class Storage>
int hkBitFieldBase<Storage>::bitCount() const {
    const unsigned int *words = getWords();
    int count = 0;
    unsigned int mask = (~(0xffffffff << ((getSize() - 1) & 31)) << 1) | 1;
    for (int i = getNumWords() - 1; i >= 0; --i) {
        count += hkMath::countBitsSet(words[i] & mask);
        mask = 0xffffffff;
    }
    return count;
}

template <class Storage>
int hkBitFieldBase<Storage>::countOnes(const unsigned int *words, int numBits) {
    int count = 0;
    unsigned int mask = (~(0xffffffff << ((numBits - 1) & 31)) << 1) | 1;
    for (int i = getNumWordsRequired(numBits) - 1; i >= 0; --i) {
        count += hkMath::countBitsSet(words[i] & mask);
        mask = 0xffffffff;
    }
    return count;
}

template <class Storage>
bool hkBitFieldBase<Storage>::anyIsSet() const {
    const unsigned int *words = getWords();
    unsigned int mask = (~(0xffffffff << ((getSize() - 1) & 31)) << 1) | 1;
    for (int i = getNumWords() - 1; i >= 0; --i) {
        if (words[i] & mask) {
            return true;
        }
        mask = 0xffffffff;
    }
    return false;
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::deallocate() {
    m_storage.deallocate();
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::clearStorage() {
    m_storage.clearStorage();
}

// Takes what both have of the words that begin at startWord.
template <class Storage>
__forceinline void hkBitFieldBase<Storage>::copy(const unsigned int *__restrict words, int startWord, int numWords) {
    const int first = startWord - getOffset();
    const int start = hkMath::max2(first, 0);
    const int end = hkMath::min2(getNumWords(), first + numWords);
    unsigned int *__restrict dst = accessWords() + start;
    const unsigned int *__restrict src = words + (start - first);
    for (int i = 0; i < end - start; ++i) {
        dst[i] = src[i];
    }
}

template <class Storage>
template <class OtherStorage>
__forceinline void hkBitFieldBase<Storage>::copy(const hkBitFieldBase<OtherStorage> &other) {
    hkString::memCpy4(accessWords(), other.getWords(), hkMath::min2(getNumWords(), other.getNumWords()));
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::getNumWordsRequired(int numBits) {
    return (numBits + 31) >> 5;
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::resize(int startBit, int numBits) {
    m_storage.resize(startBit, numBits);
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::setSizeAndFill(int startBit, int numNewBits, int fillValue) {
    const int numOldBits = getSize();
    if (numOldBits > 0 && numOldBits < numNewBits) {
        fillUnusedBits(fillValue);
    }
    m_storage.resize(startBit, numNewBits);
    if (numNewBits > numOldBits) {
        assignRange(numOldBits, numNewBits - numOldBits, fillValue);
    }
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::fillUnusedBits(int fillValue) {
    const int lastWord = (getSize() - 1) >> 5;
    unsigned int &word = accessWords()[lastWord - getOffset()];
    const int numUsed = getSize() - (lastWord << 5);
    if (numUsed < 32) {
        const unsigned int unused = 0xffffffff << numUsed;
        if (fillValue == 0) {
            word &= ~unused;
        } else {
            word |= unused;
        }
    }
}

template <class Storage>
__forceinline hkResult hkBitFieldBase<Storage>::trySetSize(int startBit, int numBits, int fillValue) {
    if (m_storage.m_words.reserve(getNumWordsRequired(numBits)) != HK_SUCCESS) {
        return HK_FAILURE;
    }
    setSizeAndFill(startBit, numBits, fillValue);
    return HK_SUCCESS;
}
