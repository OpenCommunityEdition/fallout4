#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <string.h>
#include <cstdint>

// @f4 0x14078a8c0
// NavMeshSearchLOS::NavMeshSearchLOS   navmeshsearchlos.cpp:46
namespace f4m_14078a8d0 {
// Base search object built by NavmeshSearchBase_FUN_140782b70 (an AStarSearch over navmesh triangles); fields named by offset.
class NavmeshSearchBase_FUN_140782b70
{
public:
    NavmeshSearchBase_FUN_140782b70();
    virtual ~NavmeshSearchBase_FUN_140782b70();

    int unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    void* unk48;
    int unk50;
    int unk54;
    void* unk58;
    void* unk60;
    float unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    int unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    bool unk160;
};

struct NullPtr { NullPtr() : ptr(0) {} void* ptr; };

struct SubC0
{
    SubC0() : unk08(0), unk10(0), unk18(0) { unk00 = -3; unk20 = 3.402823466e+38f; }
    signed char unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

// src: RTTI (??_7NavMeshSearchLOS@@6B@)
class NavMeshSearchLOS : public NavmeshSearchBase_FUN_140782b70
{
public:
    NavMeshSearchLOS();
    virtual ~NavMeshSearchLOS();

    NullPtr unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    NullPtr unk190;
    bool unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    SubC0 unk1C0;
};

NavMeshSearchLOS::NavMeshSearchLOS()
    : unk198(false)
{
}
}   // namespace f4m_14078a8d0

// @f4 0x14078a930
// NavMeshSearchLOS::~NavMeshSearchLOS   navmeshsearchlos.cpp:51
namespace f4m_14078a940 {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void AStarSearch_dtor(void* self);
extern "C" void* DAT_142d00338;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14078a940 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct Cls_14078a940 {
    void* vtable;
    uint8_t unk08[0x160];
    void* unk168;
    uint8_t unk170[0x20];
    RefCounted_14078a940* unk190;
};

struct RefCounted2_14078a940 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void NavMeshSearchLOS_dtor(Cls_14078a940* self)
{
    RefCounted_14078a940* rdi = self->unk190;
    self->vtable = &DAT_142d00338;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            BSPathingLOSMap_dtor(rdi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
        }
    }
    void* rcx = self->unk168;
    if (rcx != nullptr) {
        RefCounted2_14078a940* rc = reinterpret_cast<RefCounted2_14078a940*>(rcx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    AStarSearch_dtor(self);
}
}   // namespace f4m_14078a940

// @f4 0x14078bbb0
// BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14078bbc0 {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14078bbc0 {
    void* ptr;
};

struct RefObj_14078bbc0 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

extern "C" void BSTSmartPointer_dtor(Cls_14078bbc0* self)
{
    RefObj_14078bbc0* obj = static_cast<RefObj_14078bbc0*>(self->ptr);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSPathingLOSMap_dtor(obj);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14078bbc0

// @f4 0x14078bc30
// BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14078bc40 {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14078bc40 {
    void* ptr;
};

struct RefCounted_14078bc40 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

extern "C" Cls_14078bc40* BSTSmartPointer_op_assign(Cls_14078bc40* self, void* value)
{
    void* old = self->ptr;
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14078bc40*>(value)->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14078bc40*>(old)->refCount) == 0) {
                BSPathingLOSMap_dtor(old);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14078bc40

// @f4 0x14078bca0
// BSTSmartPointer<PathingRequestLOS,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14078bcb0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14078bcb0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14078bcb0 {
    RefCounted14078bcb0* object;

    SmartPointer14078bcb0* BSTSmartPointer_op_assign_2(const SmartPointer14078bcb0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14078bcb0* SmartPointer14078bcb0::BSTSmartPointer_op_assign_2(const SmartPointer14078bcb0& other)
{
    RefCounted14078bcb0* newObject = other.object;
    RefCounted14078bcb0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14078bcb0

// @f4 0x14078bd30
// BSPathingLOSMap::`scalar deleting destructor'
namespace f4m_14078bd40 {
// BSPathingLOSMap::`scalar deleting destructor' // src: PDB 1.10.155

struct BSPathingLOSMap; // src: PDB 1.10.155

void __fastcall BSPathingLOSMap_dtor(BSPathingLOSMap* thisptr);
void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uiInitFence);
void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

BSPathingLOSMap* __fastcall BSPathingLOSMap_scalar_deleting_destructor(BSPathingLOSMap* thisptr, int deallocate) {
  BSPathingLOSMap_dtor(thisptr);
  if (deallocate & 1) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, thisptr, 0);
  }
  return thisptr;
}
}   // namespace f4m_14078bd40

// @f4 0x14078bd90
// NavMeshSearchLOS::`scalar deleting destructor'
namespace f4m_14078bda0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NavMeshSearchLOS_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshSearchLOS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMeshSearchLOS_dtor(apArg1, apArg2);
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
}   // namespace f4m_14078bda0

// @f4 0x14078bf20
// BSPathingLOSMap::GetAt   bspathinglosmap.h:165
namespace f4m_14078bf30 {
// src: PC_PDB_2019 0x14078bf30
// Shared/Pathfinding/Searches/NavMeshSearchLOS.cpp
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

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;
class BSNavmesh;

class BSPathingLOSMap
{
public:
    char GetAt(unsigned int aNavMeshID, unsigned short ausTriangle) const;

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> NavMeshToOffsetMap;
    char* pTriangleScores;
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;
    unsigned int iTotalTriangleCount;
    unsigned int iTotalTrianglesSeen;
    unsigned int iTotalTrianglesUnseen;
    char iMaxScore;
    char iMinScore;
    NiPoint3 Center;
    float fRadius;
    unsigned int iRefCount;
};

char BSPathingLOSMap::GetAt(unsigned int aNavMeshID, unsigned short ausTriangle) const
{
    unsigned int uiOffset;
    if (NavMeshToOffsetMap.GetValue(aNavMeshID, uiOffset) && uiOffset + ausTriangle < iTotalTriangleCount)
        return pTriangleScores[uiOffset + ausTriangle];
    return 0x7F;
}
}   // namespace f4m_14078bf30

// @f4 0x14078c0b0
// BSTSmartPointerIntrusiveRefCount<BSPathingLOSMap>::Release   bstsmartpointer.h:428
namespace f4m_14078c0c0 {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14078c0c0 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(Cls_14078c0c0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        BSPathingLOSMap_dtor(self);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_14078c0c0

// @f4 0x142a65de0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a65df0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a65df0

// @f4 0x142a65e00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a65e10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a65e10

// @f4 0x142a65e20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65e30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65e30
