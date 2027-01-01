#include "f4_common.h"
#include <cstdio>
#include <stdio.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140263ae0
// NVFlex::DebrisInstanceManager::DebrisInstanceManager   debrisinstancemanager.cpp:35
namespace f4m_140263af0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41(int, __int64);
};

extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c67588[];
extern unsigned char DAT_1436de024[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern __int64 DAT_1458e1160;
extern unsigned char NiRefObject_ms_uiObjects[];
extern __int64 BSShaderManager_St;
__int64 MemoryManager_Allocate(__int64, int, int, unsigned char);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 NiNode_ctor(__int64, int);

__int64 NVFlex_DebrisInstanceManager_ctor(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 ptr;
    __int64 value = obj + 16;
    if (value != 0) {
        DAT_1458e1160 = value + -16;
    } else {
        DAT_1458e1160 = 0;
    }
    *(int*)((char*)obj + 8) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)obj = (__int64)DAT_142c4cc38;
    _InterlockedIncrement((long*)(__int64)NiRefObject_ms_uiObjects);
    *(__int64*)obj = (__int64)DAT_142c67588;
    if (*(int*)DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    __int64 value2 = MemoryManager_Allocate((__int64)DAT_1438cc980, 320, 16, 1);
    if (value2 != 0) {
        ptr = NiNode_ctor(value2, 64);
    } else {
        ptr = 0;
    }
    *(__int64*)((char*)obj + 0x18) = ptr;
    if (ptr != 0) {
        _InterlockedIncrement((long*)((char*)ptr + 8));
    }
    *(__int64*)((char*)obj + 0x2c) = 0;
    *(int*)((char*)obj + 0x34) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)((char*)obj + 0x48) = 0;
    *(__int64*)((char*)obj + 0x38) = (__int64)DAT_1436de024;
    __int64 ptr2 = *(__int64*)((char*)obj + 0x18);
    *(__int64*)((char*)ptr2 + 0x108) |= (__int64)2048;
    *(int*)((char*)ptr2 + 0xbc) = 1065353216;
    ((VObject*)BSShaderManager_St)->Unk_41(10, *(__int64*)((char*)obj + 0x18));
    return obj;
}
}   // namespace f4m_140263af0

// @f4 0x140263be0
// NVFlex::DebrisInstanceManager::~DebrisInstanceManager   debrisinstancemanager.cpp:44
namespace f4m_140263bf0 {
extern long NiRefObject_ms_uiObjects;
extern void* DAT_1458e1160;

struct NiRefObject {
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
        DAT_1458e1160 = 0;
    }
    virtual void DeleteThis() {}
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
    long refCount;
    int refPad;
};
struct FlexList {
    char data;
};

namespace NVFlex {
struct DebrisInstanceManager : NiRefObject {
    virtual ~DebrisInstanceManager() throw();
    void* reserved10;
    NiRefObject* resource;
    void* reserved20;
    FlexList list;
};
} // namespace NVFlex

void NiNode_DetachAllChildren(NiRefObject* obj);
void BSTScatterTableBase_dtor(FlexList* list);

// src: RTTI DebrisInstanceManager@NVFlex
NVFlex::DebrisInstanceManager::~DebrisInstanceManager() throw()
{
    NiNode_DetachAllChildren(resource);
    BSTScatterTableBase_dtor(&list);
    if (resource)
        resource->DecRef();
}
}   // namespace f4m_140263bf0

// @f4 0x140263c50
// NVFlex::DebrisInstanceManager::Reset   debrisinstancemanager.cpp:52
namespace f4m_140263c60 {
struct DebrisInstanceManager;
struct Object2;
struct Object3;

struct DebrisInstanceManager
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0xc];
    int m2c;
    uint32_t m30;
    int m34;
    bool pad38[0x10];
    void* m48;
    void NVFlex_DebrisInstanceManager_Reset();
};

struct Object2
{
    uint8_t pad0[8];
    Object3* m8;
    void* m10;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void NiNode_DetachAllChildren(void*);

void DebrisInstanceManager::NVFlex_DebrisInstanceManager_Reset()
{
    int cur2;
    Object2* cur;
    Object3* value7;
    if (this->m18)
    {
        NiNode_DetachAllChildren((this->m18));
    }
    Object2* value10;
    if (0 != this->m48) {
        if (!this->m2c)
        {
            goto L_83;
        }
        cur = (Object2*)this->m48;
        cur2 = this->m2c;
        do
        {
            --cur2;
            if (cur->m10 != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor(cur, ((uint8_t*)cur) + 0x8);
                value7 = cur->m8;
                cur->m10 = 0;
                if (value7)
                {
                    long count0;
                    count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (0 == count0)
                    {
                        value7->vf1();
                    }
                }
            }
            cur = (Object2*)(0x18 + ((char*)cur));
        } while ((cur2) != 0);
        value10 = cur;
    } else {
        cur2 = 0;
        this->m2c = cur2;
        L_83: ;
    }
    this->m30 = this->m2c;
    value10 = (Object2*)this->m48;
    this->m34 = this->m2c;
}
}   // namespace f4m_140263c60

// @f4 0x140264040
// NVFlex::DebrisInstanceManager::RemoveDebrisInstance   debrisinstancemanager.cpp:101
namespace f4m_140264050 {
struct Local18;

struct Local18
{
	unsigned __int64 u0;
};

extern unsigned char DAT_1436de2a8;
void BSVisit_TraverseScenegraphNodes(unsigned __int64, void*);

void NVFlex_DebrisInstanceManager_RemoveDebrisInstance(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	if (DAT_1436de2a8)
	{
	kLocal18.u0 = auiArg0;
	BSVisit_TraverseScenegraphNodes(auiArg1, &kLocal18);
	}
}
}   // namespace f4m_140264050

// @f4 0x140264080
// <lambda_8bc22d2011fdcebcbf66c05e8f5edf66>::operator()   debrisinstancemanager.cpp:68
namespace f4m_140264090 {
// An object whose reference count sits after its vtable.
struct RefCountedObject
{
    void* vtable;
    long referenceCount;
};

// Scrap-heap allocator of the array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    RefCountedObject** entries;
    uint32_t capacity;
};

// The array: the scrap allocator followed by the element count.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct ArrayCollector
{
    ScrapArray* results;
};

// Appends the object to the collector's array and takes a reference on it.
uint32_t lambda_8bc22d20_op_call(ArrayCollector* collector, RefCountedObject* object)
{
    ScrapArray* array = collector->results;
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity,
                                             sizeof(RefCountedObject*));
    if (index != UINT32_MAX)
    {
        RefCountedObject** slot = array->entries + index;
        if (slot)
        {
            *slot = object;
            if (object)
            {
                _InterlockedIncrement(&object->referenceCount);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140264090

// @f4 0x140264100
// <lambda_1ae946bbfd6cd9a0091b8d83c51cf854>::operator()   debrisinstancemanager.cpp:105
namespace f4m_140264110 {
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rkPointer)
    {
        if (m_pObject != rkPointer.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = rkPointer.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace NVFlex
{
    class DebrisInstanceNode : public NiAVObject
    {
    public:
        char pad010[0x130];
        unsigned __int64 uiKey;   // 0x140
    };

    class DebrisInstanceGroup : public NiAVObject
    {
    public:
        void Remove(DebrisInstanceNode* apInstance) throw();

        unsigned int GetNumInstances() const { return uiNumInstances; }

        char pad010[0x190];
        unsigned int uiNumInstances;   // 0x1a0
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

// NVFlex::DebrisInstanceNode::ms_RTTI
extern const NiRTTI NVFlex_DebrisInstanceNode_ms_RTTI;

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode) throw();
};

// TaskQueueInterface singleton instance
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct DebrisGroupEntry
{
    unsigned __int64 uiKey;
    NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
    DebrisGroupEntry* pNext;
};

struct AlwaysMatchFunctor
{
};

class DebrisGroupMap;
struct DebrisGroupEntry;

// BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>
bool BSTScatterTableKernel_ConditionalRemoveAt(DebrisGroupMap* apMap, DebrisGroupEntry* apEntries, unsigned int auiCRC, const unsigned __int64& arKey, AlwaysMatchFunctor& arFunctor) throw();

class DebrisGroupMap
{
public:

    __forceinline DebrisGroupEntry* Find(unsigned __int64 auiKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiKey, 0);
        DebrisGroupEntry* pFound = 0;
        if (pEntries)
        {
            DebrisGroupEntry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const unsigned __int64& arKey, NiPointer<NVFlex::DebrisInstanceGroup>& arGroup) const
    {
        DebrisGroupEntry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arGroup = pEntry->spGroup;
        return bFound;
    }

    __forceinline bool Remove(const unsigned __int64& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        AlwaysMatchFunctor kFunctor;
        return BSTScatterTableKernel_ConditionalRemoveAt(this, pEntries, uiCRC, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    DebrisGroupEntry* pSentinel;   // 0x10
    void* pAllocatorPad;        // 0x18
    DebrisGroupEntry* pEntries;    // 0x20
};

class DebrisInstanceManager
{
public:
    char pad000[0x28];
    DebrisGroupMap kGroups;   // 0x28
};

struct lambda_1ae946bbfd6cd9a0091b8d83c51cf854
{
    DebrisInstanceManager* pThis;

    int operator()(NiAVObject* node) const throw();
};

// src: PC_PDB_2019 0x140264110
int lambda_1ae946bbfd6cd9a0091b8d83c51cf854::operator()(NiAVObject* node) const throw()
{
    if (!node || node->GetRTTI() != &NVFlex_DebrisInstanceNode_ms_RTTI)
        return 0;

    NVFlex::DebrisInstanceNode* pInstance = static_cast<NVFlex::DebrisInstanceNode*>(node);
    pInstance->IncRefCount();
    {
        NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
        if (pThis->kGroups.GetAt(pInstance->uiKey, spGroup))
        {
            spGroup->Remove(pInstance);
            if (spGroup->GetNumInstances() == 0)
            {
                unsigned __int64 uiKey = pInstance->uiKey;
                pThis->kGroups.Remove(uiKey);
                TaskQueueInterface_pInstance->QueueNodeDetach(spGroup);
            }
        }
    }
    pInstance->DecRefCount();
    return 2;
}
}   // namespace f4m_140264110

// @f4 0x1402642f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:606
namespace f4m_140264300 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RefObj_140739580 {
    virtual ~RefObj_140739580();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140739580 {
    RefObj_140739580* ptr;

    __forceinline ~NiPtr_140739580() {
        RefObj_140739580* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_140739580 {
    uint64_t key;
    NiPtr_140739580 value;
    ScatterEntry_140739580* next;

    __forceinline ~ScatterEntry_140739580() {
        next = 0;
    }
};

struct AlwaysMatch_140739580 {};

struct ScatterTable_140739580 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140739580* sentinel;

    bool ConditionalRemoveAt_140264300(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred);
};

// src: PC_PDB_2019 0x140264300
bool ScatterTable_140739580::ConditionalRemoveAt_140264300(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140739580* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140739580* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140739580* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140739580();
                    } else {
                        cur->~ScatterEntry_140739580();
                        memcpy_s(cur, sizeof(ScatterEntry_140739580), next, sizeof(ScatterEntry_140739580));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140264300

// @f4 0x140264810
// BSVisit::TraverseScenegraphGeometries<<lambda_8bc22d2011fdcebcbf66c05e8f5edf66> >   bsnodevisitation.h:165
namespace f4m_140264820 {
struct Node_140264820;
struct Leaf_140264820;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140264820 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140264820* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140264820* AsLeaf();
};

struct Node_140264820 {
    uint8_t unk00[0x128];
    Object_140264820** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_8bc22d20_op_call(void* visitor, Leaf_140264820* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_140264820* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140264820* leaf = object->AsLeaf()) {
            result = lambda_8bc22d20_op_call(visitor, leaf);
        } else if (Node_140264820* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140264820* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140264820

// @f4 0x1402648d0
// BSVisit::TraverseScenegraphNodes<<lambda_1ae946bbfd6cd9a0091b8d83c51cf854> >   bsnodevisitation.h:92
namespace f4m_1402648e0 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_1ae946bb_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_1ae946bb_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_1ae946bb_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402648e0

// @f4 0x1402650d0
// NVFlex::DebrisInstanceManager::`scalar deleting destructor'
namespace f4m_1402650e0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142c67588[]; // ??_7DebrisInstanceManager@NVFlex@@6B@
extern void* DAT_142c4cc38[];           // ??_7NiRefObject@@6B@
extern volatile long NiRefObject_ms_uiObjects;              // NiRefObject::ms_uiObjects
extern void*         DAT_1458e1160;              // the manager instance

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1402650e0
{
    virtual ~NiRefObject_1402650e0();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

void NiNode_DetachAllChildren(NiRefObject_1402650e0* solver); // detaches from the solver
void BSTScatterTableBase_dtor(void* member);                  // destroys the instance list

namespace NVFlex
{
// src: RTTI
class DebrisInstanceManager
{
public:
    DebrisInstanceManager* NVFlex_DebrisInstanceManager_scalar_deleting_destructor(uint32_t flags);

    void**                 vtable;     // 0x00
    volatile long          refCount;   // 0x08
    uint64_t               unk10;
    NiRefObject_1402650e0* solver;     // 0x18
    uint64_t               unk20;
    uint8_t                instances[0x20]; // 0x28
};
}

// Virtual slot 0, the scalar deleting destructor: detaches, destroys the members and the NiRefObject part, clears
// the instance pointer and frees the block when asked.
NVFlex::DebrisInstanceManager* NVFlex::DebrisInstanceManager::NVFlex_DebrisInstanceManager_scalar_deleting_destructor(uint32_t flags)
{
    vtable = DAT_142c67588;
    NiNode_DetachAllChildren(solver);
    BSTScatterTableBase_dtor(instances);
    NiRefObject_1402650e0* s = solver;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        s->DeleteThis();
    }
    vtable = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    DAT_1458e1160 = NULL;
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1402650e0

// @f4 0x1402655c0
// NVFlex::DebrisInstanceGroup::QEmpty   debrisinstancegroup.h:55
namespace f4m_1402655d0 {
// NVFlex_DebrisInstanceGroup_QEmpty: whether the 32-bit value at +0x1A0 is zero.
// src: reasoned (name unknown)
struct Object_1402655d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint32_t value;  // 1A0

    bool NVFlex_DebrisInstanceGroup_QEmpty();
};

bool Object_1402655d0::NVFlex_DebrisInstanceGroup_QEmpty()
{
    return value == 0;
}
}   // namespace f4m_1402655d0
