#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include <memory>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x14133fc00
// GameScript::Internal::LatentPathingCallback::Save   bgsgamescriptpathingcallbackmgr.cpp:85
namespace f4m_14133fc10 {
extern unsigned __int64 DAT_1458d3308;

// src: PDB 1.10.155  BSStorage::PrepareStreamBuffer
unsigned int __fastcall BSStorage_PrepareStreamBuffer(void* aStorage, unsigned int aSize);

// src: PDB 1.10.155  BSScript::IVirtualMachine, refCount at 8
struct IVirtualMachine {
    virtual ~IVirtualMachine();
    long refCount;
};

// src: PDB 1.10.155  GameVM singleton instance holder
struct GameVMHolder {
    unsigned char pad[0xb0];
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  BSStorageDefs::StreamBuffer
struct StreamBuffer {
    unsigned __int64 Capacity;
    void* Buffer;
    unsigned __int8* pHead;
};

// src: PDB 1.10.155  BSStorage, stream buffer at 0x10, UseStreamBuffer at 0x18
struct BSStorage {
    virtual ~BSStorage();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual unsigned int Write(unsigned __int64 aSize, const void* aData);
    unsigned int uiRefCount;
    StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
};

// src: PDB 1.10.155  GameScript::Internal::LatentPathingCallback
struct LatentPathingCallback {
    unsigned int uiStackID;
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  GameScript::Internal::LatentPathingCallback::Save
bool __fastcall Internal_LatentPathingCallback_Save(LatentPathingCallback* thisptr, BSStorage* arkStorage)
{
    IVirtualMachine* vm = nullptr;
    IVirtualMachine* current = ((GameVMHolder*)DAT_1458d3308)->pVM;
    if (current)
    {
        vm = current;
        _InterlockedIncrement(&current->refCount);
    }

    bool success;
    if (thisptr->pVM != vm)
        goto fail;
    {
        bool useBuffer = arkStorage->UseStreamBuffer;
        unsigned int stackID = thisptr->uiStackID;
        if (useBuffer && arkStorage->pStreamBuffer)
        {
            if (BSStorage_PrepareStreamBuffer(arkStorage, 4) != 0)
                goto fail;
            StreamBuffer* buf = arkStorage->pStreamBuffer;
            success = true;
            *(unsigned int*)buf->pHead = stackID;
            buf->pHead += 4;
        }
        else
        {
            if (arkStorage->Write(4, &stackID) != 0)
                goto fail;
            success = true;
        }
        goto release;
    }
fail:
    success = false;
release:
    if (vm && _InterlockedDecrement(&vm->refCount) == 0)
        delete vm;
    return success;
}
}   // namespace f4m_14133fc10

// @f4 0x14133fcc0
// GameScript::Internal::LatentPathingCallback::Load   bgsgamescriptpathingcallbackmgr.cpp:96
namespace f4m_14133fcd0 {
// Reference-counted object: polymorphic (vptr at +0x00, deleting destructor in
// slot 0) with an interlocked count at +0x08.
class RefObject_14133fcd0
{
public:
    virtual ~RefObject_14133fcd0();
    volatile long refCount; // 0x08
};

// Object reached through the global pointer at DAT_1458d3308; only the
// pointer field at +0xB0 is read here.
struct GlobalHolder_1458d3308
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
    void* unk20;  // 0x20
    void* unk28;  // 0x28
    void* unk30;  // 0x30
    void* unk38;  // 0x38
    void* unk40;  // 0x40
    void* unk48;  // 0x48
    void* unk50;  // 0x50
    void* unk58;  // 0x58
    void* unk60;  // 0x60
    void* unk68;  // 0x68
    void* unk70;  // 0x70
    void* unk78;  // 0x78
    void* unk80;  // 0x80
    void* unk88;  // 0x88
    void* unk90;  // 0x90
    void* unk98;  // 0x98
    void* unkA0;  // 0xA0
    void* unkA8;  // 0xA8
    RefObject_14133fcd0* fieldB0; // 0xB0
};

extern GlobalHolder_1458d3308* DAT_1458d3308;

// Holder: stored int at +0x00, raw counted pointer at +0x08.
struct Holder_14133fcd0
{
    int value;                    // 0x00
    RefObject_14133fcd0* ptr;     // 0x08
};

// Interface passed as arg2; only slot 4 (byte offset 0x20) is reached.
struct Interface_14133fcd0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual int v04(int mode, int* out);
};

// Assigns the global's counted object into self, then asks arg2 for a value.
bool Internal_LatentPathingCallback_Load(Holder_14133fcd0* self, Interface_14133fcd0* arg2)
{
    RefObject_14133fcd0* old = self->ptr;
    RefObject_14133fcd0* np = DAT_1458d3308->fieldB0;

    if (np != old)
    {
        if (np != nullptr)
            _InterlockedIncrement(&np->refCount);
        self->ptr = np;
        if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }

    int out;
    int r = arg2->v04(4, &out);
    if (r == 0)
        self->value = out;
    return r == 0;
}
}   // namespace f4m_14133fcd0

// @f4 0x14133fe00
// GameScript::PathingCallbackMgr::~PathingCallbackMgr   bgsgamescriptpathingcallbackmgr.cpp:115
namespace f4m_14133fe10 {
void BSTEventSource_UnregisterSink(char*, char*);
void BSTScatterTableBase_dtor(char*);
extern char DAT_142d90c70[];
extern char DAT_142d90c88[];
extern char* DAT_145aa4700;
extern char* DAT_145adcf30;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_PathingCallbackMgr_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d90c88;
    char* value1 = DAT_145aa4700;
    if (value1 != 0) {
        BSTEventSource_UnregisterSink((value1 + 0x10), arg0);
    }
    BSTScatterTableBase_dtor((arg0 + 0x20));
    *reinterpret_cast<char**>(arg0) = DAT_142d90c70;
    DAT_145adcf30 = 0;
}
}   // namespace f4m_14133fe10

// @f4 0x14133fff0
// GameScript::PathingCallbackMgr::SaveGame   bgsgamescriptpathingcallbackmgr.cpp:144
namespace f4m_141340000 {
// src: PC_PDB_2019 buffer type and reasoned field names.
namespace BSStorageDefs {
enum SeekMode : int;

enum ErrorCode {
    kSuccess = 0,
    kNotEnoughSpace = 1
};

class StreamBuffer {
public:
    uint64_t uiCapacity;
    unsigned char* pBuffer;
    unsigned char* pCurrentPos;

    uint64_t GetFreeSpace() const { return static_cast<uint64_t>(pBuffer - pCurrentPos) + uiCapacity; }
    uint64_t GetUsed() const { return static_cast<uint64_t>(pCurrentPos - pBuffer); }
};
}

// src: PC_PDB_2019 storage base.
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 storage layout and buffer method names.
class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aOffset, BSStorageDefs::SeekMode aSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t aNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const unsigned char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrentPos) = aValue;
                pBuffer->pCurrentPos += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eError;
    }

protected:
    // Write pending bytes without buffering them again.
    BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetUsed() != 0) {
            UseStreamBuffer = false;
            eError = Write(upStreamBuffer->GetUsed(), upStreamBuffer->pBuffer);
            UseStreamBuffer = true;
            upStreamBuffer->pCurrentPos = upStreamBuffer->pBuffer;
        }
        return eError;
    }

    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiSize);

public:
    // Q14: Expand buffer preparation for writes of callback keys.
    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteInPlace(T aValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBufferInPlace(sizeof(T));
            if (eError == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrentPos) = aValue;
                pBuffer->pCurrentPos += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eError;
    }

    __forceinline BSStorageDefs::ErrorCode PrepareStreamBufferInPlace(uint64_t auiSize)
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetFreeSpace() < auiSize) {
            eError = FlushStreamBuffer();
            if (eError == BSStorageDefs::kSuccess && upStreamBuffer->GetFreeSpace() < auiSize)
                eError = BSStorageDefs::kNotEnoughSpace;
        }
        return eError;
    }

public:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: Reasoned traversal results for the scatter table.
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript {
class IVirtualMachine;
}

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 virtual machine smart-pointer layout.
template <>
class BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> {
    BSScript::IVirtualMachine* pPtr;
};

// src: PC_PDB_2019 scatter table type names and reasoned member names.
struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;

    uint32_t size() const { return uiSize - uiFree; }

    // src: Reasoned name for occupied slots and the end position.
    static bool IsValidEntry(const Entry* apEntry, const Entry* apLast) { return apEntry >= apLast || !apEntry->IsEmpty(); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        Entry* pEntry;
        Entry* pLast;
        GetBegin(pEntry, pLast);
        const Entry* pEnd = pEntries ? pEntries + uiSize : nullptr;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pEntry != pEnd && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pEntry->first, pEntry->second);
            do {
                ++pEntry;
            } while (pEntry < pLast && pEntry->IsEmpty());
        }
    }

private:
    void GetBegin(Entry*& entry, Entry*& limit) const
    {
        entry = nullptr;
        limit = nullptr;
        if (pEntries) {
            entry = pEntries;
            limit = pEntries + uiSize;
            while (!IsValidEntry(entry, limit))
                ++entry;
        }
    }

    uint64_t tableState;
    uint32_t tableFlags;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t allocatorState;
    Entry* pEntries;
};

struct BSPathEvent;

// src: RTTI singleton base and storage policy.
struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class StoragePolicy>
struct BSTSingletonSDM {
    StoragePolicy storagePolicy;
};

namespace GameScript {
namespace Internal {
// src: PC_PDB_2019 0x14133fc10 and the callback layout.
class LatentPathingCallback {
public:
    bool Save(BSStorage& arkStorage) const;

private:
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};
}

// src: PC_PDB_2019 manager layout.
class PathingCallbackMgr
    : public BSTSingletonSDM<PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSPathEvent> {
public:
    bool SaveGame(BSStorage& arkStorage) const;

private:
    mutable BSSpinLock kLatentCallsLock;
    BSTHashMap<unsigned int, Internal::LatentPathingCallback> LatentCalls;
};

static_assert(sizeof(PathingCallbackMgr) == 72, "Pathing callback manager layout");

// src: Reasoned name for the callback serialization visitor.
struct SaveCallFunctor {
    __forceinline BSContainer::ForEachResult operator()(const unsigned int& auiID, const Internal::LatentPathingCallback& arCallback)
    {
        bResult = bResult && rkStorage.WriteInPlace(auiID) == BSStorageDefs::kSuccess && arCallback.Save(rkStorage);
        return bResult ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool bResult;
    BSStorage& rkStorage;
};

// src: PC_PDB_2019 0x141340000
bool PathingCallbackMgr::SaveGame(BSStorage& arkStorage) const
{
    // src: Reasoned name for the lock held during serialization.
    struct SaveLock {
        explicit SaveLock(BSSpinLock& lock) : heldLock(&lock) { lock.Lock(); }

        void Release()
        {
            if (heldLock)
                heldLock->Unlock();
        }

        BSSpinLock* heldLock;
    };
    SaveLock lock(kLatentCallsLock);
    bool bResult = arkStorage.Write(LatentCalls.size()) == BSStorageDefs::kSuccess;
    if (bResult) {
        SaveCallFunctor kFunctor = { true, arkStorage };
        LatentCalls.ForEach(kFunctor);
        bResult = kFunctor.bResult;
    }
    lock.Release();
    return bResult;
}
}
}   // namespace f4m_141340000

// @f4 0x141341370
// GameScript::`anonymous namespace'::SavePathingCallbackFunctor::operator()   bgsgamescriptpathingcallbackmgr.cpp:37
namespace f4m_141341380 {
// GameScript::`anonymous namespace'::SavePathingCallbackFunctor::operator()
// src: PC_PDB_2019 0x141341380
namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

struct StreamBuffer_14140edc0
{
    char pad[0x10];
    char* pCurrent; // +0x10
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes); // slot 5
    template <class T> __forceinline bool Save(T aValue)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            T*& rpCur = (T*&)pStreamBuffer->pCurrent;
            *rpCur++ = aValue;
            return true;
        }
        return Write(sizeof(T), (const char*)&aValue) == BSStorageDefs::kSuccess;
    }
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
public:
    volatile long iRefCount;               // +0x08
    StreamBuffer_14140edc0* pStreamBuffer; // +0x10
    bool bUseStreamBuffer;                 // +0x18
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace GameScript { namespace Internal {
class LatentPathingCallback
{
public:
    bool Save(BSStorage& arStorage) const;
    unsigned int uiStackID;
    void* spVM;
};
} }

struct SavePathingCallbackFunctor_141341380
{
    BSContainer::ForEachResult GameScript_SavePathingCallbackFunctor_op_call(const unsigned int& auiPathingID, GameScript::Internal::LatentPathingCallback& arCallback);
    bool bSuccess;
    BSStorage* pStorage;
};

BSContainer::ForEachResult SavePathingCallbackFunctor_141341380::GameScript_SavePathingCallbackFunctor_op_call(const unsigned int& auiPathingID, GameScript::Internal::LatentPathingCallback& arCallback)
{
    bSuccess = bSuccess && pStorage->Save(auiPathingID);
    bSuccess = bSuccess && arCallback.Save(*pStorage);
    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141341380

// @f4 0x141341500
// GameScript::PathingCallbackMgr::`scalar deleting destructor'
namespace f4m_141341510 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_145aa4700;
extern int DAT_1438cce00;
extern unsigned char DAT_142d90c70[];
extern unsigned char DAT_142d90c88[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adcf30;
void* BSTScatterTableBase_dtor(void*);
void* BSTEventSource_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_PathingCallbackMgr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d90c88;
    if (DAT_145aa4700 != 0)
    {
        BSTEventSource_UnregisterSink(&DAT_145aa4700->m10, apArg1);
    }
    BSTScatterTableBase_dtor(&apArg1->m20);
    apArg1->m0 = DAT_142d90c70;
    DAT_145adcf30 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141341510
