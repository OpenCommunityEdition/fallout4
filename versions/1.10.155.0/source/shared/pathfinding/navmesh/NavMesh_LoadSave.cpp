#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <utility>
#include <cstdint>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140749ca0
// NavMesh::Save   navmesh_loadsave.cpp:176
namespace f4m_140749cb0 {
// src: RTTI .?AVNavMesh@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class NavMesh {
public:
    virtual void NavMesh_Save();  // vtable slot 74
    virtual bool NavMesh_SavesBefore();  // vtable slot 75
    virtual bool NavMesh_SavesBefore_2();  // vtable slot 76
    virtual bool NavMesh_ProcessBeforeSave();  // vtable slot 77
};

// Does nothing in this class.
void NavMesh::NavMesh_Save()
{
}
}   // namespace f4m_140749cb0

// @f4 0x140749cb0
// NavMesh::SetDelete   navmesh_loadsave.cpp:652
namespace f4m_140749cc0 {
extern "C" void* TESForm_GetFile(void* self, int a);
extern "C" uint8_t TESFile_GetMaster(const uint8_t* p);
extern "C" void TESForm_SetDelete(void* self, uint32_t a);
extern "C" void* BSNavmesh_QNavmeshInfo(void* self);
extern "C" void NavMesh_FixPortalsFromNavMeshDeletion(void* self);
extern "C" void* TES_GetNavMeshInfoMap(void* self);
extern "C" void NavMeshInfoMap_DeleteNavMeshInfo(void* self, uint32_t a);
extern "C" void* tes_f;

struct Cls_140749cc0 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint32_t unk14;
    uint8_t unk18[0x10];
};

extern "C" void NavMesh_SetDelete(Cls_140749cc0* self, uint8_t flag)
{
    uint32_t bit = (self->flags >> 5) & 1;
    if (flag != (uint8_t)bit) {
        uint8_t sil = 1;
        void* file = TESForm_GetFile(self, 0);
        if (flag != 0) {
            if (file == nullptr || TESFile_GetMaster(static_cast<const uint8_t*>(file)) == 0) {
                sil = 0;
            }
        }
        TESForm_SetDelete(self, flag);
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x29])(self, sil);
    }
    if (flag != 0) {
        void* p = BSNavmesh_QNavmeshInfo(&self->unk18[0x10]);
        NavMesh_FixPortalsFromNavMeshDeletion(p);
        uint32_t v = self->unk14;
        void* q = TES_GetNavMeshInfoMap(tes_f);
        NavMeshInfoMap_DeleteNavMeshInfo(q, v);
    }
}
}   // namespace f4m_140749cc0

// @f4 0x140749d60
// NavMesh::SetAltered   navmesh_loadsave.cpp:676
namespace f4m_140749d70 {
// The object that carries the behaviour.  src: reasoned name
struct Actor {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Do(bool enable);  // slot 0x148
};

// The owner whose flags word lives at +0x10.  src: reasoned name
struct ActorOwner {
    char pad00[0x10];
    uint32_t flags;  // +0x10
};

// Sets the owner's active bit.  src: reasoned name
extern "C" void TESForm_SetAltered(ActorOwner* self, bool active);

// Returns the owner's actor, or NULL.  src: reasoned name
extern "C" Actor* NavMesh_GetParentCell(ActorOwner* self);

// Applies the active state to the owner's actor.  src: reasoned name
void NavMesh_SetAltered(ActorOwner* self, bool active)
{
    TESForm_SetAltered(self, active);

    uint32_t flags = self->flags;
    uint8_t high = (uint8_t)(flags >> 14);
    if ((high & 1) != 0)
        return;

    if (!active)
        return;

    if (NavMesh_GetParentCell(self) != NULL)
        NavMesh_GetParentCell(self)->Do(true);
}
}   // namespace f4m_140749d70

// @f4 0x140749dc0
// NavMesh::SavesBefore   navmesh_loadsave.cpp:732
namespace f4m_140749dd0 {
class NavMesh;

bool NavMesh_SavesBefore_2(const NavMesh*)
{
    return false;
}
}   // namespace f4m_140749dd0

// @f4 0x140749dd0
// NavMesh::SavesBefore   navmesh_loadsave.cpp:790
namespace f4m_140749de0 {
class NavMesh;

bool NavMesh_SavesBefore(const NavMesh*)
{
    return false;
}
}   // namespace f4m_140749de0

// @f4 0x140749e90
// NavMesh::CreateGroupData   navmesh_loadsave.cpp:900
namespace f4m_140749ea0 {
struct Context_140749ea0;

struct Info_140749ea0
{
    uint8_t unk00[0x14];         
    uint32_t unk14;              
};

struct Result_140749ea0
{
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
};

struct Input_140749ea0
{
    uint8_t unk00[8];            
    uint32_t unk08;              
    uint32_t unk0c;              
};

extern Info_140749ea0* NavMesh_GetParentCell(Context_140749ea0* context);
extern uint32_t TESObjectCELL_GetGroupSubBlockKey(Info_140749ea0* info);
extern uint32_t DAT_1436d6810;

void NavMesh_CreateGroupData(Context_140749ea0* context, Result_140749ea0* result, Input_140749ea0* input)
{
    if (!result)
        return;
    result->unk00 = 0;
    if (!input)
        return;

    Info_140749ea0* first = NavMesh_GetParentCell(context);
    Info_140749ea0* second = NavMesh_GetParentCell(context);
    uint32_t type = input->unk0c;
    uint32_t wanted = second->unk14;

    switch (type)
    {
    case 3:
    case 5:
        if (input->unk08 == TESObjectCELL_GetGroupSubBlockKey(first))
        {
            result->unk00 = DAT_1436d6810;
            result->unk0c = 6;
            result->unk10 = 0;
            result->unk08 = wanted;
            result->unk04 = 0;
        }
        break;
    case 6:
        if (input->unk08 == wanted)
        {
            result->unk00 = DAT_1436d6810;
            result->unk0c = 9;
            result->unk08 = NavMesh_GetParentCell(context)->unk14;
            result->unk10 = 0;
            result->unk04 = 0;
        }
        break;
    }
}
}   // namespace f4m_140749ea0

// @f4 0x140749f60
// NavMesh::ProcessBeforeSave   navmesh_loadsave.cpp:972
namespace f4m_140749f70 {
class NavMesh;

bool NavMesh_ProcessBeforeSave(const NavMesh*)
{
    return false;
}
}   // namespace f4m_140749f70

// @f4 0x14074a330
// NavMesh::GetFormDetailedString   navmesh_loadsave.cpp:636
namespace f4m_14074a340 {
extern "C" void* NavMesh_GetParentCell(void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142cfea78[];

struct Cls_14074a340 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x48];
    uint32_t unk60;
};

extern "C" int NavMesh_GetFormDetailedString(Cls_14074a340* self, char* buffer, uint32_t size)
{
    char text[0x200];
    void* obj = NavMesh_GetParentCell(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, uint32_t)>(vtbl[0x1a])(obj, text, 0x200);
    } else {
        text[0] = 0;
    }
    return BSsprintf(buffer, size, DAT_142cfea78,
                         self->unk14, self->unk60, text);
}
}   // namespace f4m_14074a340

// @f4 0x14074a3c0
// NavMesh::FinishLoadGame   navmesh_loadsave.cpp:1466
namespace f4m_14074a3d0 {
void TESForm_FinishLoadGame();

void NavMesh_FinishLoadGame(void)
{
    TESForm_FinishLoadGame();
    return;
}
}   // namespace f4m_14074a3d0

// @f4 0x14074a3d0
// NavMesh::ForceSetFormID   navmesh_loadsave.cpp:1428
namespace f4m_14074a3e0 {
struct Factory_14074a3e0
{
    virtual void  unk00();
    virtual void  unk01();
    virtual void* Create(uint32_t id); // slot 2
};

extern Factory_14074a3e0* DAT_145a05f90;

struct Object_14074a3e0;
void TESForm_SetFormID(Object_14074a3e0* object, uint32_t id, void* extra);

struct Object_14074a3e0
{
    void NavMesh_ForceSetFormID(uint32_t id);

    uint8_t unk000[0x210];
    void*   created; // 0x210
};

void Object_14074a3e0::NavMesh_ForceSetFormID(uint32_t id)
{
    TESForm_SetFormID(this, id, NULL);
    if (id)
    {
        created = DAT_145a05f90->Create(id);
    }
}
}   // namespace f4m_14074a3e0

// @f4 0x14074a7a0
// <lambda_fef6a1d21c9759a3961ba37ebc37cdba>::operator()   navmesh_loadsave.cpp:273
namespace f4m_14074a7b0 {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int lambda_fef6a1d2_op_call(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_14074a7b0

// @f4 0x14074a820
// <lambda_fef6a1d21c9759a3961ba37ebc37cdba>::<helper_func_cdecl>   navmesh_loadsave.cpp:276
namespace f4m_14074a830 {
// lambda_fef6a1d2: deletes a heap array (its block goes back to its allocator, then the array to the heap) and returns
// 1. The first argument is not used. The array uses include/ BSTArray.h; its base destructors (0x141b10fc0,
// 0x141b11250 in BSTArray.h's list) are called as placeholders; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int lambda_fef6a1d2(void* context, HeapArray* array)
{
    delete array;
    return 1;
}
}   // namespace f4m_14074a830

// @f4 0x14074a8c0
// <lambda_faefe99dbdf4079310c122333f292099>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14074a8d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_faefe99d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14074a8d0

// @f4 0x14074a940
// <lambda_5d3ea0ccabf311f5efe45db0c16df782>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14074a950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_5d3ea0cc_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14074a950

// @f4 0x14074aa10
// <lambda_9c339363a3d4208a808b248fbb8ff5d1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14074aa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9c339363_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14074aa20

// @f4 0x14074aa60
// <lambda_9c339363a3d4208a808b248fbb8ff5d1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14074aa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9c339363(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14074aa70

// @f4 0x14074aae0
// <lambda_256f71bc1a8fd935f5703c746768357f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14074aaf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_256f71bc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14074aaf0

// @f4 0x14074ab00
// <lambda_256f71bc1a8fd935f5703c746768357f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14074ab10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_256f71bc(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14074ab10

// @f4 0x14074ab50
// AddUnique<unsigned short,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_14074ab60 {
// The scrap-heap block of a BSTArray: the scrap heap, then the data and its capacity.
class BSScrapArrayAllocator
{
public:
	void* pScrapHeap;
	void* data;
	uint32_t capacity;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return ((T*)this->data)[index]; }

	uint32_t Find(const T& arValue)
	{
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
		{
			if ((*this)[i] == arValue)
				uiIndex = i;
		}
		return uiIndex;
	}

	uint32_t Add(const T& arValue)
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		const uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
		if (uiIndex != (uint32_t)-1)
			new (&(*this)[uiIndex]) T(arValue);
		return uiIndex;
	}
};

// src: PC_PDB_2019 0x14074ab60
template <class T, class Allocator> unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue)
{
	unsigned int uiIndex = arArray.Find(arValue);
	if (uiIndex == (unsigned int)-1)
		uiIndex = arArray.Add(arValue);
	return uiIndex;
}

template unsigned int AddUnique<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator>& arArray,
                                                                       const unsigned short& arValue);
}   // namespace f4m_14074ab60

// @f4 0x14074ac00
// ArrayPartitionRecursive<unsigned short,ArrayQuickSortFunctor<unsigned short>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_14074ac10 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    unsigned char* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned char* QBuffer() const { return this->pBuffer; }
    T& operator[](unsigned index) { return reinterpret_cast<T*>(this->pBuffer)[index]; }
};
template<class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& value, const T& pivot) const;
};

template<class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x14074ac10
unsigned ArrayPartitionRecursive(BSTArray<unsigned short, BSScrapArrayAllocator>& arArray,
                                 const ArrayQuickSortFunctor<unsigned short>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const size_t firstOffset = aiLowIndex * sizeof(unsigned short);
    const unsigned short& pivot = *reinterpret_cast<unsigned short*>(arArray.QBuffer() + firstOffset);
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arArray[last] > pivot)
            --last;
        while (left < last && arArray[left] <= pivot)
            ++left;
        if (left < last)
            std::swap(arArray[left], arArray[last]);
    }
    unsigned char* storage = arArray.QBuffer();
    unsigned short& first = *reinterpret_cast<unsigned short*>(storage + firstOffset);
    unsigned short& end = reinterpret_cast<unsigned short*>(storage)[last];
    std::swap(first, end);
    return last;
}
}   // namespace f4m_14074ac10

// @f4 0x14074acd0
// ArrayQuickSortRecursive<unsigned short,ArrayQuickSortFunctor<unsigned short>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_14074ace0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14074ace0

// @f4 0x14074ad60
// Find<unsigned short,ArrayEqualFunctor<unsigned short,unsigned short>,BSScrapArrayAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_14074ad70 {
struct SearchObject
{
    uint8_t unknown000[0x8];
    uint16_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchKey
{
    uint16_t value;
};

int Find_f(SearchObject* object, SearchKey* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_14074ad70

// @f4 0x14074adb0
// Find<unsigned short,BSScrapArrayAllocator,unsigned short>   bstarrayalg.h:220
namespace f4m_14074adc0 {
uint32_t Find_2(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_14074adc0

// @f4 0x14074ae10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_14074ae20 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int32_t* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A heap-allocated BSTArray of plain elements.
struct OwnedArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

struct TableEntry
{
    void* key;
    OwnedArray* value;
    TableEntry* next;
};

struct EntryIterator
{
    TableEntry* current;
    TableEntry* limit;

    EntryIterator() : current(0), limit(0) {}

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < limit)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    EntryIterator Begin() const
    {
        EntryIterator begin;
        if (entries)
        {
            begin.current = entries;
            begin.limit = entries + capacity;
            begin.SkipEmpty();
        }
        return begin;
    }

    TableEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl();
};

// Frees every array value held in the table.
void EntryTable::BSTScatterTableBase_ForEachImpl()
{
    EntryIterator current = Begin();
    TableEntry* end = End();
    if (current.current != end)
    {
        do
        {
            OwnedArray* value = current.current->value;
            if (value)
                value->Destroy();
            current.Advance();
        } while (current.current != end);
    }
}
}   // namespace f4m_14074ae20

// @f4 0x14074af00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:962
namespace f4m_14074af10 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14074af10

// @f4 0x14074afc0
// QuickSort<unsigned short,ArrayQuickSortFunctor<unsigned short>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_14074afd0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14074afd0

// @f4 0x14074b040
// QuickSort<unsigned short,BSScrapArrayAllocator>   bstarrayalg.inl:107
namespace f4m_14074b050 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void QuickSort_2();
};

uint32_t ArrayPartitionRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_f(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_f(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_f(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_2()
{
    SortAll(this, &Less());
}
}   // namespace f4m_14074b050

// @f4 0x14074b0c0
// BSScrapArray<unsigned short>::BSScrapArray<unsigned short>   bsscraparray.inl:23
namespace f4m_14074b0d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14074b0d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14074b0d0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls14074b0d0* Cls14074b0d0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14074b0d0

// @f4 0x14074b0f0
// BSTArray<unsigned short,BSScrapArrayAllocator>::BSTArray<unsigned short,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14074b100 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14074b100 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14074b100* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls14074b100* Cls14074b100::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14074b100

// @f4 0x14074b120
// BSTArray<NavMeshWarningData,BSTArrayHeapAllocator>::BSTArray<NavMeshWarningData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14074b130 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14074b130

// @f4 0x14074b140
// BSScrapArray<unsigned short>::~BSScrapArray<unsigned short>
namespace f4m_14074b150 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14074b150

// @f4 0x14074b170
// BSTArray<unsigned short,BSScrapArrayAllocator>::~BSTArray<unsigned short,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14074b180 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14074b180

// @f4 0x14074b1a0
// BSTArray<NavMeshWarningData,BSTArrayHeapAllocator>::~BSTArray<NavMeshWarningData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14074b1b0 {
struct NavMeshWarningData;  // NavMeshWarningData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NavMeshWarningDataArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14074b1b0

// @f4 0x14074b240
// BSTArray<unsigned short,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14074b250 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14074b250

// @f4 0x14074b2c0
// BSTScatterTableEntry<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14074b2d0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14074b2d0

// @f4 0x14074b310
// NavMeshWarningData::`scalar deleting destructor'
namespace f4m_14074b320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshWarningData_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_14074b320

// @f4 0x14074b360
// BSTArray<unsigned short,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14074b370 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14074b370

// @f4 0x14074b390
// BSTArray<NavMeshWarningData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14074b3a0 {
struct NavMeshWarningData;  // NavMeshWarningData

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NavMeshWarningDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14074b3a0

// @f4 0x14074b420
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:148
namespace f4m_14074b430 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14074b430

// @f4 0x14074b430
// BSNavmeshCoverEdge::QContinuous   bsnavmeshcoveredge.h:79
namespace f4m_14074b440 {
extern unsigned char BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[];

uint32_t BSNavmeshCoverEdge_QContinuous(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + static_cast<uint64_t>(static_cast<uint32_t>(arg2))) * 8));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    return (value1 & value2);
}
}   // namespace f4m_14074b440

// @f4 0x14074b450
// BSNavmeshCoverEdge::QData   bsnavmeshcoveredge.h:105
namespace f4m_14074b460 {
struct Self14074b460 {
    int f00;
    unsigned int value;
};

// src: reasoned — field ANDed with the value behind the second pointer
unsigned int BSNavmeshCoverEdge_QData(Self14074b460* self, const unsigned int* other)
{
    return self->value & *other;
}
}   // namespace f4m_14074b460

// @f4 0x14074b460
// BSNavmeshCoverEdge::QVertexIndex   bsnavmeshcoveredge.h:73
namespace f4m_14074b470 {
struct FUN_14074b470_Field
{
    uint32_t mask;
    uint32_t unk04[3];
};

extern FUN_14074b470_Field BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[];

// Reasoned: the 16-bit value of a field, 0xffff when its flag (bits at 0x04) is set.
struct FUN_14074b470_Values
{
    uint16_t BSNavmeshCoverEdge_QVertexIndex(uint32_t field) const;

    union
    {
        uint16_t values[2]; // 0x00
        struct
        {
            uint32_t unk00;
            uint32_t flags; // 0x04
        };
    };
};

uint16_t FUN_14074b470_Values::BSNavmeshCoverEdge_QVertexIndex(uint32_t field) const
{
    if (flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[field].mask)
        return 0xffff;
    return values[field];
}
}   // namespace f4m_14074b470

// @f4 0x14074b490
// BSTArray<unsigned short,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_14074b4a0 {
// An object holding a block of 16-bit indices at +0x08.  src: reasoned name
struct IndexList {
    void* owner;
    uint16_t* indices;

    void BSTArray_Swap(uint32_t first, uint32_t second);
};

// Swaps two entries of the index block.
void IndexList::BSTArray_Swap(uint32_t first, uint32_t second)
{
    uint16_t& a = indices[first];
    uint16_t& b = indices[second];
    uint16_t saved = a;
    a = b;
    b = saved;
}
}   // namespace f4m_14074b4a0

// @f4 0x14074b4c0
// BSTArrayInternal::SwapItems<unsigned short,2>::Swap   bstarray.inl:1258
namespace f4m_14074b4d0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
};

struct Object
{
	unsigned short u0;
};



void BSTArrayInternal_SwapItems_Swap(Object* apThis, Arg1* apArg1)
{
	unsigned short v0 = apThis->u0;
	unsigned short v1 = apArg1->u0;
	apThis->u0 = (unsigned short)v1;
	apArg1->u0 = (unsigned short)v0;
}
}   // namespace f4m_14074b4d0

// @f4 0x142a648e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a648f0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a648f0

// @f4 0x142a64910
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a64920 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a64920

// @f4 0x142a64920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a64930 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a64930

// @f4 0x142a64930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a64940 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a64940

// @f4 0x142a64940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a64950 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a64950

// @f4 0x142a64950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a64960 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a64960

// @f4 0x142a64960
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a64970 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a64970

// @f4 0x142a64970
// `anonymous namespace'::`dynamic initializer for 'DeletedNavMeshIDs''   navmesh_loadsave.cpp:312
namespace f4m_142a64980 {
void destroy_DeletedNavMeshIDs();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DeletedNavMeshIDs()
{
    atexit_f(destroy_DeletedNavMeshIDs);
}
}   // namespace f4m_142a64980

// @f4 0x142a64980
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a64990 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a64990

// @f4 0x142a64a50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a64a60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a64a60

// @f4 0x142a64a70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a64a80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05fc4;
extern float DAT_145a05fc8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05fc4 = fBS2HkScaleSC_f;
    DAT_145a05fc8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a64a80

// @f4 0x142a64aa0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a64ab0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05fb4;
extern float DAT_145a05fb8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05fb4 = fHk2BSScaleSC;
    DAT_145a05fb8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a64ab0

// @f4 0x142bbd960
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbd970 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbd970() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbd970

// @f4 0x142bbd9c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd9d0

// @f4 0x142bbd9d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbd9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbd9e0

// @f4 0x142bbd9e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbd9f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbd9f0

// @f4 0x142bbd9f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbda00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbda00

// @f4 0x142bbda00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbda10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbda10

// @f4 0x142bbda10
// `anonymous namespace'::`dynamic atexit destructor for 'DeletedNavMeshIDs''
namespace f4m_142bbda20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143743fe8;
void BSTScatterTableBase_dtor(void *object);

void destroy_DeletedNavMeshIDs() { BSTScatterTableBase_dtor(&DAT_143743fe8); }
}   // namespace f4m_142bbda20
