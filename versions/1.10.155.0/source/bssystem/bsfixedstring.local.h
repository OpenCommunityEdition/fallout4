#pragma once

class BSSafeSleep;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockReadLockPolicy;
template <class T> struct BSAutoLockWriteLockPolicy;
namespace BSStringPool { class Entry; }

namespace `anonymous-namespace' {

struct BucketTable {
    struct AlignedLock {
    private:
        AlignedLock(const `anonymous-namespace'::BucketTable::AlignedLock &);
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
        `anonymous-namespace'::BucketTable::AlignedLock & operator=(const `anonymous-namespace'::BucketTable::AlignedLock &);
    public:
        static const unsigned int uiWriteMarkC;
    private:
        volatile unsigned int uiVal;  // 0x0
    };
    typedef `anonymous-namespace'::BucketTable::AlignedLock LockType;
    typedef BSAutoLock<BucketTable::AlignedLock, BSAutoLockReadLockPolicy> AutoReadLock;
    typedef BSAutoLock<BucketTable::AlignedLock, BSAutoLockWriteLockPolicy> AutoWriteLock;
    BucketTable();
    ~BucketTable();
    `anonymous-namespace'::BucketTable::AlignedLock & GetLock(unsigned short);
    BSStringPool::Entry * pBuckets[65536];  // 0x0
    `anonymous-namespace'::BucketTable::AlignedLock Locks[128];  // 0x80000
    bool bInitialized;  // 0x80800
};

}  // namespace `anonymous-namespace'

namespace BSStringPool {

class Entry {
public:
    BSStringPool::Entry * QLeft();
    const BSStringPool::Entry * QLeft() const;
    bool QIsWChar() const;
    unsigned int GetLength() const;
    const char * GetStringC() const;
    const wchar_t * GetStringW() const;
    static BSStringPool::Entry * Acquire(BSStringPool::Entry * apEntry);
    static void Release(BSStringPool::Entry *& arpEntry);
    static void Create(BSStringPool::Entry *& apResult, const void * apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);
    static void CreateAfter(BSStringPool::Entry *& apResult, BSStringPool::Entry * apPrevEntry, const void * apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);
    static void CreateIndirect(BSStringPool::Entry *& apResult, BSStringPool::Entry * apTarget, unsigned short ausCRC);
private:
    Entry(const BSStringPool::Entry &);
    Entry();
    BSStringPool::Entry & operator=(const BSStringPool::Entry &);
    unsigned short QCRC() const;
    bool QLengthIsPtr() const;
    unsigned __int64 GetSizeInBytes() const;
    static BSStringPool::Entry * Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);
    static void CreateNoLink(BSStringPool::Entry *& apResult, const void * apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);
    static void Free(BSStringPool::Entry * apEntry);
    static const unsigned int uiWCharShiftC;
    static const unsigned int uiIsWCharFlagC;
    static const unsigned int uiLenIsPointerFlagC;
    static const unsigned int uiRefcountMaskC;
    static const unsigned int uiCRCShiftC;
    static const unsigned int uiCRCMaskC;
    BSStringPool::Entry * pLeft;  // 0x0
    volatile unsigned int uiFlags;  // 0x8
    unsigned __int64 uiLengthOrPtr;  // 0x10
};

}  // namespace BSStringPool
