#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <string.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <string>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x141290020
// <lambda_ece5f08e6e15ed2c796bbb882f85132a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141290030 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_4(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ece5f08e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_4((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141290030

// @f4 0x1412900a0
// <lambda_3fbd210b0816bb0d726e05a1ef23147e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412900b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3fbd210b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412900b0

// @f4 0x141290280
// <lambda_6f19b897713a509ecedffb263dc2b1ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141290290 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_6f19b897_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141290290

// @f4 0x1412902a0
// <lambda_6f19b897713a509ecedffb263dc2b1ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412902b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_6f19b897(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412902b0

// @f4 0x1412902f0
// <lambda_c0b9a22489f288d9472bb0b904afbc43>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141290300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c0b9a224_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141290300

// @f4 0x141290340
// <lambda_c0b9a22489f288d9472bb0b904afbc43>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141290350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c0b9a224(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141290350

// @f4 0x141293130
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask::NewInventoryMenuItemMaterialSwapMaterialLoadTask   inventory3dmanager.h:336
namespace f4m_141293140 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);

enum IO_TASK_PRIORITY {
    kPriority_3 = 3
};

class QueuedFile {
public:
    virtual void vfn0();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual void vfn0();
    };
};

template <class T>
class EntryDB {};
}

namespace BSMaterialDB {
struct DBTraits {};
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);

    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

struct SmallArrayStandin {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSTArrayBase base;
    uint32_t unk24;

    SmallArrayStandin() : capacityAndFlags(0x80000000) {
        BSTArrayBase_ctor(&base);
    }
};

struct HeapArrayStandin {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArrayStandin() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

template <class T, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abFlag),
          unkb0(0xffffffff) {}

    SmallArrayStandin entries;
    uint32_t unkb0;
    uint32_t unkb4;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemMaterialSwapTextureLoadTask : public QueuedFile {};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask
    : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent);

    HeapArrayStandin MaterialsToLoadA;
};

// src: PC_PDB_2019 0x141293140
NewInventoryMenuItemMaterialSwapMaterialLoadTask::NewInventoryMenuItemMaterialSwapMaterialLoadTask(
    NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent)
    : BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>(kPriority_3, apParent, true) {}
}
}   // namespace f4m_141293140

// @f4 0x141293840
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask::~NewInventoryMenuItemMaterialSwapMaterialLoadTask
namespace f4m_141293850 {
// Fixed string element stored in the array.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Heap array of fixed strings.  src: reasoned name
struct FixedStringArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Resets the string array's size field.  src: reasoned name
void BSTArrayBase_dtor(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void BSTArrayHeapAllocator_dtor(void* array);

// Destroys the object at +0x88.  src: reasoned name
void BSTArray_Clear(void* object, uint8_t mode);

// Destroys the object at +0x60.  src: reasoned name
void IEntryDB_PostFlushNotify_dtor(void* object);

// Base destructor.  src: reasoned name
void QueuedFile_dtor(void* self);

// Object teardown.  src: reasoned name
struct TeardownOwner {
    char pad000[0x60];
    char member060[0x28];   // +0x60
    char member088[0x20];   // +0x88
    char member0a8[0x10];   // +0xa8
    FixedStringArray strings;   // +0xb8
};

// Destroys the object and its string array.  src: reasoned name
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(TeardownOwner* self)
{
    FixedStringArray* strings = &self->strings;
    if (strings->allocator.data) {
        uint32_t count = strings->size;
        if (count) {
            BSFixedString* element = (BSFixedString*)strings->allocator.data;
            for (uint32_t i = 0; i < count; ++i)
                element[i].~BSFixedString();
        }
        strings->allocator.Deallocate();
        strings->size = 0;
    }

    BSTArrayBase_dtor(&strings->size);
    BSTArrayHeapAllocator_dtor(strings);
    BSTArray_Clear(self->member088, 1);
    BSTArrayBase_dtor((uint32_t*)self->member0a8);
    IEntryDB_PostFlushNotify_dtor(self->member060);
    QueuedFile_dtor(self);
}
}   // namespace f4m_141293850

// @f4 0x1412938e0
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask::~NewInventoryMenuItemMaterialSwapTextureLoadTask
namespace f4m_1412938f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x27];
    unsigned char m88; // +0x88
    uint8_t pad89[0x1f];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0xf];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x17];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};


void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object3*);
void BSTArrayHeapAllocator_dtor(Object3*);
void BSFixedString_dtor(void*);
void IEntryDB_PostFlushNotify_dtor(void*);
void QueuedFile_dtor(void*);

void nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(Object* apArg1)
{
    if (apArg1->md0 != 0)
    {
        Object2* value = apArg1->md0;
        long count0 = _InterlockedDecrement((long*)&apArg1->md0->m30);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    Object3* sub = (Object3*)&apArg1->mb8;
    void* value8 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value3 = sub->m0;
            int value4 = sub->m10;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value4;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x10;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value8 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    BSTArray_Clear_2(&apArg1->m88, 1);
    BSTArrayBase_dtor(&apArg1->ma8);
    IEntryDB_PostFlushNotify_dtor(&apArg1->m60);
    QueuedFile_dtor(apArg1);
}
}   // namespace f4m_1412938f0

// @f4 0x1412941f0
// Inventory3DManager::`scalar deleting destructor'
namespace f4m_141294200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Inventory3DManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Inventory3DManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Inventory3DManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141294200

// @f4 0x141294250
// LoadedInventoryModel::`scalar deleting destructor'
namespace f4m_141294260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BaseLoadedInventoryModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedInventoryModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BaseLoadedInventoryModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_141294260

// @f4 0x1412942b0
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask::`scalar deleting destructor'
namespace f4m_1412942c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_scalar_deleting_dest(void* apArg1, int apArg2)
{
    nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412942c0

// @f4 0x141294310
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask::`scalar deleting destructor'
namespace f4m_141294320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_scalar_deleting_destr(void* apArg1, int apArg2)
{
    nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(apArg1, apArg2);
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
}   // namespace f4m_141294320

// @f4 0x141295780
// Interface3D::Renderer::Offscreen_Enable3D   interface3drenderer.h:167
namespace f4m_141295790 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    unsigned char unk4c;
    unsigned char unk4d;
};
void Interface3D_Renderer_Offscreen_Enable3D(UnknownRecord* record, unsigned char value)
{
    record->unk4d = value;
}
}   // namespace f4m_141295790

// @f4 0x1412957b0
// Inventory3DManager::QActive   inventory3dmanager.h:94
namespace f4m_1412957c0 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

bool Inventory3DManager_QActive(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1412957c0

// @f4 0x1412957c0
// nsInventory3DManager::NewInventoryMenuItemLoadTask::QBound   inventory3dmanager.h:266
namespace f4m_1412957d0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* nsInventory3DManager_NewInventoryMenuItemLoadTask_QBound(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1412957d0

// @f4 0x1412957d0
// BGSTransform::QData   bgstransform.h:72
namespace f4m_1412957e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BGSTransform_QData(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1412957e0

// @f4 0x1412957f0
// Inventory3DManager::QInputEnabled   inventory3dmanager.h:122
namespace f4m_141295800 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Inventory3DManager_QInputEnabled(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0xE8));
    bool value2 = value1 == 0;
    return value2;
}
}   // namespace f4m_141295800

// @f4 0x142ac9f20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac9f30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac9f30

// @f4 0x142ac9f90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac9fa0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac9fa0

// @f4 0x142acb4b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142acb4c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142acb4c0

// @f4 0x142acb5b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142acb5c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142acb5c0

// @f4 0x142acb5d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142acb5e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142acb5e0

// @f4 0x142acb5f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142acb600 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adbdf4;
extern float DAT_145adbdf8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adbdf4 = fBS2HkScaleSC_f;
	DAT_145adbdf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142acb600

// @f4 0x142acb620
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142acb630 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adbde4;
extern float DAT_145adbde8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adbde4 = fHk2BSScaleSC;
	DAT_145adbde8 = fHk2BSScaleSC;
}
}   // namespace f4m_142acb630

// @f4 0x142bf2610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf2620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf2620

// @f4 0x142bf2620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bf2630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf2630
