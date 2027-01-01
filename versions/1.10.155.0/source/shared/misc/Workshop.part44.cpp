#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401f5320
// Workshop::RequestScrapPlacementItem   workshop.cpp:8342
namespace f4m_1401f5330 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" bool Workshop_WorkshopCanScrapRef(void* self, uint32_t flags);
extern "C" void Workshop_RequestScrapRef(void* self, void* arg);
extern "C" char Workshop_hPlacementItem;
extern "C" uint8_t Workshop_MultiSelect;

struct RefCounted_1401f5330 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool Workshop_RequestScrapPlacementItem(void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hPlacementItem, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (Workshop_MultiSelect == 0) {
            if (Workshop_WorkshopCanScrapRef(ptr, 0)) {
                Workshop_RequestScrapRef(ptr, arg);
            }
        }
        RefCounted_1401f5330* rc = reinterpret_cast<RefCounted_1401f5330*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return false;
}
}   // namespace f4m_1401f5330

// @f4 0x1401f54e0
// Workshop::AdjustScrapComponentCount   workshop.cpp:7918
namespace f4m_1401f54f0 {
// The fallback getter.  src: traced callee
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* p);

// The forwarding target.  src: traced callee
extern "C" void Workshop_AdjustScrapComponentCount(void* x, void* a2, uint32_t a3);

// The effect.  src: reasoned name
struct Effect {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;     // +0x1a
    uint8_t m_pad01b[0xc5];
    void* m_pField0e0;      // +0xe0
};

// Resolves the effect and forwards the arguments.  src: reasoned name
void Workshop_AdjustScrapComponentCount_2(Effect* self, void* a2, uint32_t a3)
{
    Effect* p = (self->m_ucKind1a == 0x41) ? self : 0;
    void* x;

    if (p)
        x = TESObjectREFR_GetOriginalObjectReference(self);
    else
        x = self->m_pField0e0;

    Workshop_AdjustScrapComponentCount(x, a2, a3);
}
}   // namespace f4m_1401f54f0

// @f4 0x1401f5530
// Workshop::AdjustScrapComponentCount   workshop.cpp:7870
namespace f4m_1401f5540 {
extern unsigned char DAT_1436dbd84[];
extern unsigned char DAT_1436dbd90[];
extern unsigned char DAT_1436dbda0[];
unsigned char TESContainer_ContainerCanHoldForm();
unsigned int GamePlayFormulas_GetAdjustedScrapCount(TESForm const&, unsigned int, bool, bool);
void BSCRC32_GenerateCRC(void*, int, int);

static __forceinline void Help_1(__int64& v1044, __int64& v1043, __int64& v1042, __int64& v1045)
{
    v1044 = (__int64)(v1043 & v1042);
    v1045 = (__int64)(v1044 << (unsigned char)4);
}

unsigned int Workshop_AdjustScrapComponentCount(__int64 a0, __int64 a1, int a2)
{
    unsigned int v1006;
    unsigned char v1013;
    unsigned int v1022;
    bool v1053;
    bool v1050;
    __int64 v1007;
    __int64 v1008;

    v1006 = (unsigned int)(a2);
    v1007 = a1;
    {
        __int64& v1008_in1 = v1008;
        __int64 a0_in1 = a0;
        unsigned char& v1013_in1 = v1013;
        unsigned int& v1022_in1 = v1022;
        v1008_in1 = a0_in1;
        v1013_in1 = (unsigned char)TESContainer_ContainerCanHoldForm();
        v1022_in1 = (unsigned int)v1013_in1;
    }
    if (v1008 != 0) {
        int v_lh2;
        __int64 v1040;
        unsigned int v1023;
        
        unsigned int v1041;
        __int64 v1042;
        __int64 v1043;
        __int64 v1044;
        __int64 v1045;
        __int64 v1046;
        
        unsigned int v1048;

        v1023 = *(unsigned int*)((char*)(v1008) + 20);
        BSCRC32_GenerateCRC((void*)&v_lh2, (int)v1023, 0);
        v1040 = *(__int64*)DAT_1436dbda0;
        __int64 v1047;
        if (v1040 != 0) {
            v1041 = *(unsigned int*)DAT_1436dbd84;
            v1042 = (__int64)(unsigned int)v_lh2;
            v1043 = (__int64)(unsigned int)(v1041 - 1);
            Help_1(v1044, v1043, v1042, v1045);
            v1046 = (__int64)(v1045 + v1040);
            if (v1046 != 0) {
                if (*(__int64*)((char*)(v1046) + 8) != 0) {
                    v1047 = *(__int64*)DAT_1436dbd90;
                    Lloop:;
                    if (*(int*)((char*)(v1046)) == (int)(v1023)) goto Lfound;
                    v1046 = (__int64)(*(__int64*)((char*)(v1046) + 8));
                    if (v1046 != 0) {
                        if (v1046 != v1047) goto Lloop;
                    }
                }
            }
        }
        if ((unsigned char)(v1022) == (unsigned char)0) goto LsetTrue;
        Lfound:;
        v1053 = false;
        if ((unsigned char)(v1022) == (unsigned char)0) goto Ldone;
        v1048 = (unsigned int)(*(unsigned char*)((char*)(v1008) + 26));
        if ((unsigned char)(v1048) != (unsigned char)43) {
            if ((unsigned char)(v1048) != (unsigned char)29) goto Ldone;
        }
        LsetTrue:;
        v1053 = true;
        Ldone:;
        v1050 = (*(unsigned char*)((char*)(v1008) + 26) == (unsigned char)35);
    } else {
        v1053 = false;
        v1050 = false;
    }
    return GamePlayFormulas_GetAdjustedScrapCount(*(TESForm const*)(v1007), v1006, v1053, v1050);
}
}   // namespace f4m_1401f5540

// @f4 0x1401f5600
// Workshop::FindNearestValidWorkshop   workshop.cpp:7596
namespace f4m_1401f5610 {
struct Vec3_1401f5610
{
    float x, y, z;
    Vec3_1401f5610() {}
    Vec3_1401f5610(const Vec3_1401f5610& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Object_1401f5610;

struct Inner_1401f5610
{
    Vec3_1401f5610* pos;
    float* radius;
    Object_1401f5610* self;
    void** result;
};

struct Outer_1401f5610
{
    void** target;
    Inner_1401f5610* inner;
};

extern void* tes_f;
extern float DAT_142c48d68;

void TES_ForEachLoadedCell(void* manager, Outer_1401f5610* functor, int flags);

struct Object_1401f5610
{
    char pad[0xb8];
    void* target;       // 0xb8
    char padc0[0x10];
    Vec3_1401f5610 pos; // 0xd0
    void* Workshop_FindNearestValidWorkshop();
};

void* Object_1401f5610::Workshop_FindNearestValidWorkshop()
{
    void* result = 0;
    void* target = this->target;
    if (target) {
        Vec3_1401f5610 position(pos);
        float radius = DAT_142c48d68;
        Inner_1401f5610 inner = { &position, &radius, this, &result };
        Outer_1401f5610 outer = { &target, &inner };
        TES_ForEachLoadedCell(tes_f, &outer, 0);
    }
    return result;
}
}   // namespace f4m_1401f5610

// @f4 0x1401f56b0
// Workshop::EnumerateLoadedWorkshops   workshop.cpp:7574
namespace f4m_1401f56c0 {
struct Record_1401f56c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t type;
};

struct Object_1401f56c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct Manager_1401f56c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_1401f56c0* collection;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Record_1401f56c0* target;
};

extern Manager_1401f56c0* tes_f;

Record_1401f56c0** GridCellArray_Get(Object_1401f56c0* collection, uint32_t index, uint32_t subIndex);
Record_1401f56c0* TES_GetSkyCell(Manager_1401f56c0* manager);
void TESObjectCELL_ForEachReference(Record_1401f56c0* record, void** output);

void Workshop_EnumerateLoadedWorkshops(void* arg)
{
    Manager_1401f56c0* manager = tes_f;
    void* collected = arg;

    if (manager->target != 0)
    {
        TESObjectCELL_ForEachReference(manager->target, &collected);
        return;
    }

    Object_1401f56c0* collection = manager->collection;
    for (uint32_t index = 0; index < collection->count; ++index)
    {
        for (uint32_t subIndex = 0; subIndex < collection->count; ++subIndex)
        {
            Record_1401f56c0* candidate = *GridCellArray_Get(collection, index, subIndex);
            if (candidate != 0 && candidate->type == 8)
                TESObjectCELL_ForEachReference(candidate, &collected);
        }
    }

    Record_1401f56c0* result = TES_GetSkyCell(manager);
    if (result != 0 && result->type == 8)
        TESObjectCELL_ForEachReference(result, &collected);
}
}   // namespace f4m_1401f56c0

// @f4 0x1401f5760
// Workshop::SetIsWorkshopItem   workshop.cpp:16632
namespace f4m_1401f5770 {
// Workshop_SetIsWorkshopItem: 127 bytes.
// Real name (PC_PDB_2019): Workshop::SetIsWorkshopItem
// Declaration: void Workshop::SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
// Decorated: ?SetIsWorkshopItem@Workshop@@YAXAEAVTESObjectREFR@@_NPEAV2@@Z
// Original source file: Shared/misc/Workshop.cpp
// Tag it: // src: PC_PDB_2019 0x1401f5770   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1401f5770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

class BGSKeyword;
class BGSLocationRefType;
class BGSLocation;

class TESObjectREFR
{
public:
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);
    BGSLocationRefType* GetBaseLocationRefType() const;
    BGSLocation* GetCurrentLocation() const;
};

class BGSLocation
{
public:
    void AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apType);
};

extern BGSKeyword* DAT_1458dff40;

namespace Workshop
{
    // src: PC_PDB_2019 0x1401f5770
    void SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
    {
        if (abValue && apWorkshop) {
            arRefr.SetLinkedRef(apWorkshop, DAT_1458dff40);
        } else {
            arRefr.SetLinkedRef(nullptr, DAT_1458dff40);
        }
        if (apWorkshop) {
            BGSLocationRefType* pRefType = arRefr.GetBaseLocationRefType();
            if (pRefType) {
                apWorkshop->GetCurrentLocation()->AddNewSpecialRef(&arRefr, abValue ? pRefType : nullptr);
            }
        }
    }
}
}   // namespace f4m_1401f5770

// @f4 0x1401f57f0
// Workshop::GetWorkshop   workshop.cpp:16584
namespace f4m_1401f5800 {
extern "C" void* DAT_1458dff40;
extern "C" void ExtraDataList_GetLinkedRef(void* rcx, void* rdx, uint8_t r8b);

void Workshop_GetWorkshop(void* rcx) {
    void* rdx = DAT_1458dff40;
    void* ptr_100 = *(void**)((uint8_t*)rcx + 0x100);
    uint8_t r8b = 1;

    ExtraDataList_GetLinkedRef(ptr_100, rdx, r8b);
}
}   // namespace f4m_1401f5800

// @f4 0x1401f5850
// Workshop::GetMapMarkerFromWorkshop   workshop.cpp:16651
namespace f4m_1401f5860 {
// Finds the object registered for the host.  src: reasoned name
extern "C" void* TESObjectREFR_GetCurrentLocation(void* host);

// Hands the found object to the callback with the result slot.  src: reasoned name
extern "C" void BGSLocation_ForEachSpecialRef(void* object, int** result);

// A global registration table that must exist before the check runs.  src: reasoned name
extern "C" void* DAT_1458dfde8;

// The virtual table of the sub-object at 0x50.  src: reasoned name
struct SubVTable {
    void* unused00;                                          // 0x00
    bool (*check)(void* sub, void* table, int32_t mode);     // 0x08
};

// A sub-object embedded at 0x50 of the host.  src: reasoned name
struct SubObject {
    SubVTable* vtable;  // 0x00
};

// The host owning the sub-object.  src: reasoned name
struct Host {
    uint8_t pad000[0x50];
    SubObject sub;  // 0x50
};

// Looks the host's object up and stores the result through the caller's slot when the
// sub-object accepts the registration table.  src: reasoned name
int* Workshop_GetMapMarkerFromWorkshop(int* result, Host* host)
{
    void* object = TESObjectREFR_GetCurrentLocation(host);
    *result = 0;

    if (object != NULL && DAT_1458dfde8 != NULL) {
        if (host->sub.vtable->check(&host->sub, DAT_1458dfde8, 0)) {
            int* slot = result;
            BGSLocation_ForEachSpecialRef(object, &slot);
        }
    }
    return result;
}
}   // namespace f4m_1401f5860

// @f4 0x1401f58d0
// Workshop::QSharedWorkshopContainer   workshop.cpp:5734
namespace f4m_1401f58e0 {
extern uint32_t Workshop_hSharedWorkshopContainer; // the default value

struct Object_1401f58e0
{
    Object_1401f58e0* Workshop_QSharedWorkshopContainer();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object_1401f58e0* Object_1401f58e0::Workshop_QSharedWorkshopContainer()
{
    value = Workshop_hSharedWorkshopContainer;
    return this;
}
}   // namespace f4m_1401f58e0

// @f4 0x1401f5b70
// Workshop::GetRecipeDisplayName   workshop.cpp:15092
namespace f4m_1401f5b80 {
extern void *pSplineEndpointMarker;
extern void *DAT_1436dbb58;
extern void *TESFullName_GetFullName(void *state);
// src: reasoned — resolves an object's state, using the shared default when
// selected.
void *ResolveObjectStateOrDefault(const void *object) {
  void *state = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0x60);
  if (pSplineEndpointMarker != state) {
    return TESFullName_GetFullName(state);
  }
  return DAT_1436dbb58;
}
}   // namespace f4m_1401f5b80

// @f4 0x1401f5b90
// Workshop::GetRecipe   workshop.cpp:14910
namespace f4m_1401f5ba0 {
struct Obj
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uField14;
};

struct Self
{
    uint8_t  m_auGap00[0x1a];
    uint8_t  m_byte1a;
    uint8_t  m_auGap1b[0xc5];
    Obj*     m_pFieldE0;
};

extern "C" Obj* TESObjectREFR_GetOriginalObjectReference(Self* self);
extern "C" void* Workshop_GetRecipe(uint32_t x);

void* Workshop_GetRecipe_2(Self* self)
{
    Self* q = (self->m_byte1a == 0x41) ? self : NULL;
    Obj* p = q ? TESObjectREFR_GetOriginalObjectReference(self) : self->m_pFieldE0;
    return Workshop_GetRecipe(p->m_uField14);
}
}   // namespace f4m_1401f5ba0

// @f4 0x1401f5bd0
// Workshop::GetRecipe   workshop.cpp:14920
namespace f4m_1401f5be0 {
// src: PC_PDB_2019 0x1401f5be0
// Shared/misc/Workshop.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

class BGSConstructibleObject : public TESForm
{
};

namespace Workshop
{
    BGSConstructibleObject* GetRecipe(unsigned int aFormID);
}

// the recipe form ID of each workshop object, by form ID
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_BuildableItemsMap;

BGSConstructibleObject* Workshop::GetRecipe(unsigned int aFormID)
{
    BGSConstructibleObject* pRecipe = 0;
    unsigned int uiRecipeID;
    if (Workshop_BuildableItemsMap.GetValue(aFormID, uiRecipeID))
        pRecipe = static_cast<BGSConstructibleObject*>(TESForm::GetFormByNumericID(uiRecipeID));
    return pRecipe;
}
}   // namespace f4m_1401f5be0

// @f4 0x1401f5c60
// Workshop::IsRecalculateResourcesQueued   workshop.cpp:5777
namespace f4m_1401f5c70 {
// addr: 0x1401f5c70
// src: reasoned


struct BSReadWriteLock_1401f5c70
{
	uint32_t writerThread;
	uint32_t lockValue;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock_1401f5c70* a_lock) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_1401f5c70* a_lock) throw();

struct BSAutoReadLock_1401f5c70
{
	explicit BSAutoReadLock_1401f5c70(BSReadWriteLock_1401f5c70* a_lock) : lock(a_lock)
	{
		if (lock) {
			BSReadWriteLock_LockForRead(lock);
		}
	}

	~BSAutoReadLock_1401f5c70()
	{
		if (lock) {
			BSReadWriteLock_UnlockRead(lock);
		}
	}

	BSReadWriteLock_1401f5c70* lock;
};

struct IDList_1401f5c70
{
	BSReadWriteLock_1401f5c70 lock;
	BSTArrayHeapAllocator alloc;
	BSTArrayBase base;
};

extern IDList_1401f5c70 Workshop_RecalculateResourcesALock;

class Form_1401f5c70
{
public:
	const uint32_t* TESObjectREFR_GetHandle(uint32_t& a_buffer) throw();
	bool Workshop_IsRecalculateResourcesQueued();
};

bool Form_1401f5c70::Workshop_IsRecalculateResourcesQueued()
{
	BSAutoReadLock_1401f5c70 guard(&Workshop_RecalculateResourcesALock.lock);
	uint32_t buffer;
	const uint32_t* key = TESObjectREFR_GetHandle(buffer);
	uint32_t index = static_cast<uint32_t>(-1);
	const uint32_t count = Workshop_RecalculateResourcesALock.base.size;
	for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
		if (static_cast<const uint32_t*>(Workshop_RecalculateResourcesALock.alloc.data)[i] == *key) {
			index = i;
		}
	}
	return index < static_cast<uint32_t>(-1);
}
}   // namespace f4m_1401f5c70

// @f4 0x1401f5ce0
// Workshop::IsRecalculateResourcesProcessing   workshop.cpp:5788
namespace f4m_1401f5cf0 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

class TESObjectREFR;
extern BSSpinLock Workshop_RecalculateResourcesALock;
extern uint32_t Workshop_RecalculateResourcesCurrentlyProcessing;
uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* reference, uint32_t* handle);

// src: locked comparison of a reference handle with the stored handle.
bool MatchesStoredReferenceHandle(TESObjectREFR* reference)
{
    BSReadWriteLock_LockForRead(&Workshop_RecalculateResourcesALock);
    uint32_t handle;
    bool matches = Workshop_RecalculateResourcesCurrentlyProcessing == *TESObjectREFR_GetHandle(reference, &handle);
    BSReadWriteLock_UnlockRead(&Workshop_RecalculateResourcesALock);
    return matches;
}
}   // namespace f4m_1401f5cf0
