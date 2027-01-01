#pragma once

class BSSafeSleep;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockReadLockPolicy;
template <class T> struct BSAutoLockWriteLockPolicy;
namespace BSStringPool { class Entry; }

namespace {

struct BucketTable {
    struct AlignedLock {
    private:
        AlignedLock(const AlignedLock &);
    public:
        AlignedLock();
        ~AlignedLock();
        void AcquireRead(BSSafeSleep &);
        void ReleaseRead();
        void LockForRead();
        void UnlockRead();
        bool TryPromoteToWrite();
        void LockForWrite();
        void UnlockWrite();
    private:
        AlignedLock &operator=(const AlignedLock &);
    public:
        static const unsigned int uiWriteMarkC;
    private:
        volatile unsigned int uiVal;
    };
    typedef AlignedLock LockType;
    typedef BSAutoLock<AlignedLock, BSAutoLockReadLockPolicy> AutoReadLock;
    typedef BSAutoLock<AlignedLock, BSAutoLockWriteLockPolicy> AutoWriteLock;
    BucketTable();
    ~BucketTable();
    AlignedLock &GetLock(unsigned short);
    BSStringPool::Entry *pBuckets[65536];
    AlignedLock Locks[128];
    bool bInitialized;
};

}

namespace BSStringPool {

class Entry {
public:
    Entry *QLeft();
    const Entry *QLeft() const;
    bool QIsWChar() const;
    unsigned int GetLength() const;
    const char *GetStringC() const;
    const wchar_t *GetStringW() const;
    static Entry *Acquire(Entry *apEntry);
    static void Release(Entry *&arpEntry);
    static void Create(Entry *&apResult, const void *apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);
    static void CreateAfter(Entry *&apResult, Entry *apPrevEntry, const void *apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);
    static void CreateIndirect(Entry *&apResult, Entry *apTarget, unsigned short ausCRC);
private:
    Entry(const Entry &);
    Entry();
    Entry &operator=(const Entry &);
    unsigned short QCRC() const;
    bool QLengthIsPtr() const;
    unsigned __int64 GetSizeInBytes() const;
    static Entry *Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);
    static void CreateNoLink(Entry *&apResult, const void *apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);
    static void Free(Entry *apEntry);
    static const unsigned int uiWCharShiftC;
    static const unsigned int uiIsWCharFlagC;
    static const unsigned int uiLenIsPointerFlagC;
    static const unsigned int uiRefcountMaskC;
    static const unsigned int uiCRCShiftC;
    static const unsigned int uiCRCMaskC;
    Entry *pLeft;
    volatile unsigned int uiFlags;
    unsigned __int64 uiLengthOrPtr;
};

}
