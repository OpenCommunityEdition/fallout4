#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142b5e900
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b5e910 {
// src: RTTI (BSHandleRefObject); the low 10 bits of the reference count are the strong references
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// one slot of a table of 0x200000 handle entries (16 bytes each)
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t bits;
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// drops the reference of every slot in the handle table, last slot first
void destroy_HandleEntries()
{
    int count = 0x200000 - 1;
    HandleTableEntry* entry = DAT_1438cd038 + 0x200000;
    do {
        --entry;
        if (entry->object)
            entry->object->DecRefCount();
    } while (--count >= 0);
}
}   // namespace f4m_142b5e910

// @f4 0x142b5e9e0
// Workshop::`dynamic atexit destructor for 'AllWorkshopsA''
namespace f4m_142b5e9f0 {
extern int DAT_1458e09c0;
extern void* AllWorkshopsA_f;
void BSTArray_DestructItems(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void Workshop_destroy_AllWorkshopsA()
{
    if (AllWorkshopsA_f != 0)
    {
        BSTArray_DestructItems(&AllWorkshopsA_f, 0, DAT_1458e09c0);
        BSTArrayHeapAllocator_Deallocate(&AllWorkshopsA_f);
        DAT_1458e09c0 = 0;
    }
    BSTArrayBase_dtor(&DAT_1458e09c0);
    BSTArrayHeapAllocator_dtor(&AllWorkshopsA_f);
}
}   // namespace f4m_142b5e9f0

// @f4 0x142b5ea40
// Workshop::`dynamic atexit destructor for 'BuildableItemsMap''
namespace f4m_142b5ea50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436dbdb0;
void BSTScatterTableBase_dtor(void *object);

void Workshop_destroy_BuildableItemsMap() { BSTScatterTableBase_dtor(&DAT_1436dbdb0); }
}   // namespace f4m_142b5ea50

// @f4 0x142b5ea50
// `dynamic atexit destructor for 'CanBePowered''
namespace f4m_142b5ea60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CanBePowered_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CanBePowered() { BGSDefaultObject_dtor(&CanBePowered_f); }
}   // namespace f4m_142b5ea60

// @f4 0x142b5ea60
// `dynamic atexit destructor for 'CanBePoweredAV''
namespace f4m_142b5ea70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CanBePoweredAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CanBePoweredAV() { BGSDefaultObject_dtor(&CanBePoweredAV_f); }
}   // namespace f4m_142b5ea70

// @f4 0x142b5ea70
// Workshop::`dynamic atexit destructor for 'ConnectPointArt''
namespace f4m_142b5ea80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_ConnectPointArt;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_ConnectPointArt() { BGSDefaultObject_dtor(&Workshop_ConnectPointArt); }
}   // namespace f4m_142b5ea80

// @f4 0x142b5ea80
// Workshop::`anonymous namespace'::`dynamic atexit destructor for 'CreatedPhysicsA''
namespace f4m_142b5ea90 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1458e0998;
extern void* DAT_1458e0988;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void Workshop_destroy_CreatedPhysicsA()
{
    Object* value7 = (Object*)DAT_1458e0988;
    if (DAT_1458e0988 != 0)
    {
        Object* value6 = (Object*)DAT_1458e0988;
        if (DAT_1458e0998 != 0)
        {
            void* value = DAT_1458e0988;
            int value2 = DAT_1458e0998;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DAT_1458e0988);
        DAT_1458e0998 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_1458e0998);
    BSTArrayHeapAllocator_dtor(&DAT_1458e0988);
}
}   // namespace f4m_142b5ea90

// @f4 0x142b5eb00
// Workshop::`dynamic atexit destructor for 'CurrentPlacementItemData''
namespace f4m_142b5eb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_CurrentPlacementItemData;
void Workshop_PlacementItemData_dtor(void *object);

void Workshop_destroy_CurrentPlacementItemData() { Workshop_PlacementItemData_dtor(&Workshop_CurrentPlacementItemData); }
}   // namespace f4m_142b5eb10

// @f4 0x142b5eb10
// Workshop::`dynamic atexit destructor for 'DropUnsupportedItemsA''
namespace f4m_142b5eb20 {
// The array's element cleanup (a no-op in this build).  src: reasoned name
extern "C" void BSTArray_DestructItems(void* pArray, uint32_t uiFirst, uint32_t uiCount);
// The size and base destructors (also no-ops).  src: reasoned name
extern "C" void BSTArrayBase_dtor(void* pSize);
extern "C" void BSTArrayHeapAllocator_dtor(void* pArray);

// The global array: the heap allocator at +0x00, the element count at +0x10.  src: reasoned name
extern "C" uint8_t Workshop_DropUnsupportedItemsA[];
extern "C" uint32_t DAT_1458e07a8;

// Releases the global array's block and clears its count.  src: reasoned name
void DestroyGlobalArray()
{
    if (((BSTArrayHeapAllocator*)Workshop_DropUnsupportedItemsA)->data != NULL)
    {
        BSTArray_DestructItems(Workshop_DropUnsupportedItemsA, 0, DAT_1458e07a8);
        ((BSTArrayHeapAllocator*)Workshop_DropUnsupportedItemsA)->Deallocate();
        DAT_1458e07a8 = 0;
    }
    BSTArrayBase_dtor(&DAT_1458e07a8);
    BSTArrayHeapAllocator_dtor(Workshop_DropUnsupportedItemsA);
}
}   // namespace f4m_142b5eb20

// @f4 0x142b5eb70
// PowerUtils::`dynamic atexit destructor for 'GeneratesPower''
namespace f4m_142b5eb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_GeneratesPower;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_GeneratesPower() { BGSDefaultObject_dtor(&PowerUtils_GeneratesPower); }
}   // namespace f4m_142b5eb80

// @f4 0x142b5eb80
// Workshop::`dynamic atexit destructor for 'MaterialTypeTerrain''
namespace f4m_142b5eb90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_MaterialTypeTerrain;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_MaterialTypeTerrain() { BGSDefaultObject_dtor(&Workshop_MaterialTypeTerrain); }
}   // namespace f4m_142b5eb90

// @f4 0x142b5eb90
// Workshop::`dynamic atexit destructor for 'MovingStackedItemsA''
namespace f4m_142b5eba0 {
void BSTArray_DestructItems_2(BSTArrayHeapAllocator* array, uint32_t first, uint32_t count); // destroys elements
void BSTArrayBase_dtor(BSTArrayBase* base);                                          // BSTArrayBase destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);                            // BSTArrayHeapAllocator destructor

extern BSTArrayHeapAllocator Workshop_MovingStackedItemsA; // the global array's block
extern BSTArrayBase          DAT_1458e07c0; // its size

// Destroys the global array at exit.
void Workshop_destroy_MovingStackedItemsA()
{
    if (Workshop_MovingStackedItemsA.data)
    {
        BSTArray_DestructItems_2(&Workshop_MovingStackedItemsA, 0, DAT_1458e07c0.size);
        Workshop_MovingStackedItemsA.Deallocate();
        DAT_1458e07c0.size = 0;
    }
    BSTArrayBase_dtor(&DAT_1458e07c0);
    BSTArrayHeapAllocator_dtor(&Workshop_MovingStackedItemsA);
}
}   // namespace f4m_142b5eba0

// @f4 0x142b5ebf0
// Workshop::`dynamic atexit destructor for 'MovingStackedWiresA''
namespace f4m_142b5ec00 {
extern int DAT_1458e07d8;
extern void* Workshop_MovingStackedWiresA;
void BSTArray_DestructItems(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void Workshop_destroy_MovingStackedWiresA()
{
    if (Workshop_MovingStackedWiresA != 0)
    {
        BSTArray_DestructItems(&Workshop_MovingStackedWiresA, 0, DAT_1458e07d8);
        BSTArrayHeapAllocator_Deallocate(&Workshop_MovingStackedWiresA);
        DAT_1458e07d8 = 0;
    }
    BSTArrayBase_dtor(&DAT_1458e07d8);
    BSTArrayHeapAllocator_dtor(&Workshop_MovingStackedWiresA);
}
}   // namespace f4m_142b5ec00

// @f4 0x142b5ec50
// `dynamic atexit destructor for 'MustSnapAVObject''
namespace f4m_142b5ec60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MustSnapAVObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MustSnapAVObject() { BGSDefaultObject_dtor(&MustSnapAVObject_f); }
}   // namespace f4m_142b5ec60

// @f4 0x142b5ec60
// `dynamic atexit destructor for 'MustSnapObject''
namespace f4m_142b5ec70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MustSnapObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MustSnapObject() { BGSDefaultObject_dtor(&MustSnapObject_f); }
}   // namespace f4m_142b5ec70

// @f4 0x142b5ec70
// Workshop::`dynamic atexit destructor for 'ObjectTypeWaterKeyword_DO''
namespace f4m_142b5ec80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_ObjectTypeWaterKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_ObjectTypeWaterKeyword_DO() { BGSDefaultObject_dtor(&Workshop_ObjectTypeWaterKeyword_DO); }
}   // namespace f4m_142b5ec80

// @f4 0x142b5ec80
// PowerUtils::`dynamic atexit destructor for 'PowerConnectionKeyword''
namespace f4m_142b5ec90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerConnectionKeyword;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_PowerConnectionKeyword() { BGSDefaultObject_dtor(&PowerUtils_PowerConnectionKeyword); }
}   // namespace f4m_142b5ec90

// @f4 0x142b5ec90
// PowerUtils::`dynamic atexit destructor for 'PowerLineCableStartSound''
namespace f4m_142b5eca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerLineCableStartSound;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_PowerLineCableStartSound() { BGSDefaultObject_dtor(&PowerUtils_PowerLineCableStartSound); }
}   // namespace f4m_142b5eca0

// @f4 0x142b5eca0
// PowerUtils::`dynamic atexit destructor for 'PowerLineCableStopSound''
namespace f4m_142b5ecb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerLineCableStopSound;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_PowerLineCableStopSound() { BGSDefaultObject_dtor(&PowerUtils_PowerLineCableStopSound); }
}   // namespace f4m_142b5ecb0

// @f4 0x142b5ecb0
// PowerUtils::`dynamic atexit destructor for 'PowerSparks''
namespace f4m_142b5ecc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerSparks;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_PowerSparks() { BGSDefaultObject_dtor(&PowerUtils_PowerSparks); }
}   // namespace f4m_142b5ecc0

// @f4 0x142b5ecc0
// PowerUtils::`dynamic atexit destructor for 'RadiatesPower''
namespace f4m_142b5ecd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_RadiatesPower;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_RadiatesPower() { BGSDefaultObject_dtor(&PowerUtils_RadiatesPower); }
}   // namespace f4m_142b5ecd0

// @f4 0x142b5ecd0
// Workshop::`dynamic atexit destructor for 'RecalculateResourcesA''
namespace f4m_142b5ece0 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b5ece0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b5ece0 Workshop_RecalculateResourcesA;
void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458e0778 at exit: its elements, its block, then the base and the allocator.
void Workshop_destroy_RecalculateResourcesA()
{
    if (Workshop_RecalculateResourcesA.allocator.data) {
        BSTArray_DestructItems(&Workshop_RecalculateResourcesA.allocator, 0, Workshop_RecalculateResourcesA.base.size);
        Workshop_RecalculateResourcesA.allocator.Deallocate();
        Workshop_RecalculateResourcesA.base.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_RecalculateResourcesA.base);
    BSTArrayHeapAllocator_dtor(&Workshop_RecalculateResourcesA.allocator);
}
}   // namespace f4m_142b5ece0

// @f4 0x142b5edc0
// Workshop::`dynamic atexit destructor for 'ScrappableItemsMap''
namespace f4m_142b5edd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436dbd80;
void BSTScatterTableBase_dtor(void *object);

void Workshop_destroy_ScrappableItemsMap() { BSTScatterTableBase_dtor(&DAT_1436dbd80); }
}   // namespace f4m_142b5edd0

// @f4 0x142b5edd0
// PowerUtils::`dynamic atexit destructor for 'SendPoweredOffC''
namespace f4m_142b5ede0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SendPoweredOffC_f;
void BSFixedString_dtor(void *object);

void PowerUtils_destroy_SendPoweredOffC() { BSFixedString_dtor(&SendPoweredOffC_f); }
}   // namespace f4m_142b5ede0

// @f4 0x142b5ede0
// PowerUtils::`dynamic atexit destructor for 'SendPoweredOnC''
namespace f4m_142b5edf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SendPoweredOnC_f;
void BSFixedString_dtor(void *object);

void PowerUtils_destroy_SendPoweredOnC() { BSFixedString_dtor(&SendPoweredOnC_f); }
}   // namespace f4m_142b5edf0

// @f4 0x142b5edf0
// Workshop::`dynamic atexit destructor for 'StatusHandler''
namespace f4m_142b5ee00 {
extern void* Workshop_StatusHandler;
extern void* DAT_142c66298[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void Workshop_destroy_StatusHandler()
{
	Workshop_StatusHandler = DAT_142c66298;
	MainStatus_UnregisterForStageEvents(&Workshop_StatusHandler);
	Workshop_StatusHandler = DAT_142c4df38;
}
}   // namespace f4m_142b5ee00

// @f4 0x142b5ee30
// Workshop::`dynamic atexit destructor for 'UpdatePositionAndMakeStaticItemsA''
namespace f4m_142b5ee40 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b5ee40 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b5ee40 Workshop_UpdatePositionAndMakeStaticItemsA;
void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458df758 at exit: its elements, its block, then the base and the allocator.
void Workshop_destroy_UpdatePositionAndMakeStaticItemsA()
{
    if (Workshop_UpdatePositionAndMakeStaticItemsA.allocator.data) {
        BSTArray_DestructItems(&Workshop_UpdatePositionAndMakeStaticItemsA.allocator, 0, Workshop_UpdatePositionAndMakeStaticItemsA.base.size);
        Workshop_UpdatePositionAndMakeStaticItemsA.allocator.Deallocate();
        Workshop_UpdatePositionAndMakeStaticItemsA.base.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_UpdatePositionAndMakeStaticItemsA.base);
    BSTArrayHeapAllocator_dtor(&Workshop_UpdatePositionAndMakeStaticItemsA.allocator);
}
}   // namespace f4m_142b5ee40

// @f4 0x142b5ee90
// Workshop::`dynamic atexit destructor for 'UpdatePositionItemsA''
namespace f4m_142b5eea0 {
// Teardown of the global array at Workshop_UpdatePositionItemsA: releases its heap block and
// runs the two component destructors.  The array's element count lives at
// DAT_1458df750, immediately after the allocator sub-object.

extern BSTArrayHeapAllocator Workshop_UpdatePositionItemsA;
extern uint32_t DAT_1458df750;

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t flags, uint32_t count);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void Workshop_destroy_UpdatePositionItemsA()
{
    if (Workshop_UpdatePositionItemsA.data) {
        BSTArray_DestructItems(&Workshop_UpdatePositionItemsA, 0, DAT_1458df750);
        Workshop_UpdatePositionItemsA.Deallocate();
        DAT_1458df750 = 0;
    }
    BSTArrayBase_dtor(&DAT_1458df750);
    BSTArrayHeapAllocator_dtor(&Workshop_UpdatePositionItemsA);
}
}   // namespace f4m_142b5eea0

// @f4 0x142b5ef80
// `dynamic atexit destructor for 'WorkshopAcousticSpaceAV_DO''
namespace f4m_142b5ef90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAcousticSpaceAV_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopAcousticSpaceAV_DO() { BGSDefaultObject_dtor(&WorkshopAcousticSpaceAV_DO_f); }
}   // namespace f4m_142b5ef90

// @f4 0x142b5ef90
// `dynamic atexit destructor for 'WorkshopAcousticSpaceKeyword_DO''
namespace f4m_142b5efa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAcousticSpaceKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopAcousticSpaceKeyword_DO() { BGSDefaultObject_dtor(&WorkshopAcousticSpaceKeyword_DO_f); }
}   // namespace f4m_142b5efa0

// @f4 0x142b5efa0
// `dynamic atexit destructor for 'WorkshopAcousticSpace_DO''
namespace f4m_142b5efb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAcousticSpace_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopAcousticSpace_DO() { BGSDefaultObject_dtor(&WorkshopAcousticSpace_DO_f); }
}   // namespace f4m_142b5efb0

// @f4 0x142b5efb0
// Workshop::`dynamic atexit destructor for 'WorkshopAllowFreeBuild_DO''
namespace f4m_142b5efc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopAllowFreeBuild_DO;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopAllowFreeBuild_DO() { BGSDefaultObject_dtor(&Workshop_WorkshopAllowFreeBuild_DO); }
}   // namespace f4m_142b5efc0

// @f4 0x142b5efc0
// `anonymous namespace'::`dynamic atexit destructor for 'WorkshopAlwaysShowIcon''
namespace f4m_142b5efd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df7a8;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopAlwaysShowIcon() { BGSDefaultObject_dtor(&DAT_1458df7a8); }
}   // namespace f4m_142b5efd0

// @f4 0x142b5efd0
// `dynamic atexit destructor for 'WorkshopArmorRackKeyword_DO''
namespace f4m_142b5efe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopArmorRackKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopArmorRackKeyword_DO() { BGSDefaultObject_dtor(&WorkshopArmorRackKeyword_DO_f); }
}   // namespace f4m_142b5efe0

// @f4 0x142b5efe0
// Workshop::`dynamic atexit destructor for 'WorkshopBlockInteractionKeyword''
namespace f4m_142b5eff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopBlockInteractionKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopBlockInteractionKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopBlockInteractionKeyword); }
}   // namespace f4m_142b5eff0
