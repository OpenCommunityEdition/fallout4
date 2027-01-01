#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1412fa1d0
// GameScript::LoadMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::`anonymous namespace'::HitFilterSet,<lambda_83f71752c0811403acdf5c51a8803a42> >   bgsgamescriptutils.h:221
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412fa1e0 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (pOld->DecRef() == 0)
                DeleteRefCounted(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<HitFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::HitFilterSet
class HitFilterSet {
public:
    HitFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // Load
    bool GameScript_HitFilterSet_Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       const BSStorage& aStorage, bool& arbLoadOk);
    bool IsEmpty() const { return kFilters.size == 0; }
    // AddFilter
    void GameScript_HitFilterSet_AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_HitFilterSet_scalar_deleting_destructor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(HitFilterSet* apSet)
{
    apSet->GameScript_HitFilterSet_scalar_deleting_destructor(1);
}

typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t DAT_14380b520;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash();
    // BSTScatterTableBase::Reserve
    void BSTScatterTableBase_ReserveImpl(uint32_t auiCount);

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void reserve(uint32_t auiCount) { kTable.BSTScatterTableBase_ReserveImpl(auiCount); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of the key-loading lambda
struct LoadKeyFunctor {
    // <lambda_83f71752c0811403acdf5c51a8803a42>::operator()
    bool lambda_83f71752_op_call(ObjectPtr& arspKey, bool& arbLoadOk) const;
    bool operator()(ObjectPtr& arspKey, bool& arbLoadOk) const { return lambda_83f71752_op_call(arspKey, arbLoadOk); }
};

// src: PC_PDB_2019 0x1412fa1e0
bool GameScript_LoadMap(FilterSetMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiSize = 0;
    bool bretVal = aStorage.ReadValue(uiSize) == BSStorageDefs::kSuccess;
    aMapToLoad.reserve(uiSize);
    ObjectPtr spKey;

    for (uint32_t i = 0; bretVal && i < uiSize; ++i)
    {
        bool bLoadOk = true;
        bretVal = aLoadKeyFunctor(spKey, bLoadOk);
        if (bretVal)
        {
            FilterSetPtr spValue(new HitFilterSet);
            bretVal = spValue->GameScript_HitFilterSet_Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, bLoadOk);
            if (bretVal && bLoadOk && !spValue->IsEmpty())
                aMapToLoad.SetAt(spKey, spValue);
        }
        arDataValid = arDataValid && bLoadOk;
    }
    return bretVal;
}
}   // namespace f4m_1412fa1e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412fa480
// GameScript::LoadMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,<lambda_f271e37b70535d58a10d408853bd63cc> >   bgsgamescriptutils.h:221
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412fa490 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (pOld->DecRef() == 0)
                DeleteRefCounted(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<MagicEffectApplyFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::MagicEffectApplyFilterSet
class MagicEffectApplyFilterSet {
public:
    MagicEffectApplyFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // Load
    bool GameScript_MagicEffectApplyFilterSet_Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       const BSStorage& aStorage, bool& arbLoadOk);
    bool IsEmpty() const { return kFilters.size == 0; }
    // AddFilter
    void GameScript_HitFilterSet_AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(MagicEffectApplyFilterSet* apSet)
{
    apSet->GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(1);
}

typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t DAT_14380b520;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_2();
    // BSTScatterTableBase::Reserve
    void BSTScatterTableBase_ReserveImpl_2(uint32_t auiCount);

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_2(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_2();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void reserve(uint32_t auiCount) { kTable.BSTScatterTableBase_ReserveImpl_2(auiCount); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of the key-loading lambda
struct LoadKeyFunctor {
    // <lambda_83f71752c0811403acdf5c51a8803a42>::operator()
    bool lambda_f271e37b_op_call(ObjectPtr& arspKey, bool& arbLoadOk) const;
    bool operator()(ObjectPtr& arspKey, bool& arbLoadOk) const { return lambda_f271e37b_op_call(arspKey, arbLoadOk); }
};

// src: PC_PDB_2019 0x1412fa1e0
bool GameScript_LoadMap_2(FilterSetMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiSize = 0;
    bool bretVal = aStorage.ReadValue(uiSize) == BSStorageDefs::kSuccess;
    aMapToLoad.reserve(uiSize);
    ObjectPtr spKey;

    for (uint32_t i = 0; bretVal && i < uiSize; ++i)
    {
        bool bLoadOk = true;
        bretVal = aLoadKeyFunctor(spKey, bLoadOk);
        if (bretVal)
        {
            FilterSetPtr spValue(new MagicEffectApplyFilterSet);
            bretVal = spValue->GameScript_MagicEffectApplyFilterSet_Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, bLoadOk);
            if (bretVal && bLoadOk && !spValue->IsEmpty())
                aMapToLoad.SetAt(spKey, spValue);
        }
        arDataValid = arDataValid && bLoadOk;
    }
    return bretVal;
}
}   // namespace f4m_1412fa490
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
