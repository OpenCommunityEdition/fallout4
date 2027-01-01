#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <new>
#include "TESForm.h"

// @f4 0x140c05ad0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c05ae0 {
// src: modding community -- global handle-manager table
extern char* DAT_1458cd0a0;
// src: modding community -- unregister a form handle from the manager
void BSResource_Streamer_RescheduleEntry(char* manager, void* form, int handle);

class FormHandle {
public:
    int handle;
    bool lambda_3917b636_op_call(void** formOut);
};

bool FormHandle::lambda_3917b636_op_call(void** formOut) {
    void* form = *formOut;
    if (form) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, form, handle);
    }
    return false;
}
}   // namespace f4m_140c05ae0

// @f4 0x140c05b20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c05b30 {
struct QueuedObject
{
    const void* const* vtable;  // 00
    uint32_t refCount;  // 08
    volatile uint32_t flags;  // 0C (atomic state flags)

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ObjectQueue;

void BSResource_EntryDBBase_ForceLoadEntry(ObjectQueue* queue, QueuedObject* object);

struct QueueOwner
{
    const void* const* vtable;  // 00

    // The pending-object queue at +0x100.
    ObjectQueue* GetQueue() { return reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

extern QueueOwner* DAT_1458cd0a0;

struct QueueVisitor
{
    bool lambda_4b841932_op_call(QueuedObject* const& object);
};

// Queues the object on the owner when it is waiting (state 1 or 2); always continues.
bool QueueVisitor::lambda_4b841932_op_call(QueuedObject* const& object)
{
    QueuedObject* item = object;
    QueueOwner* owner = DAT_1458cd0a0;
    uint32_t state = item->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(owner->GetQueue(), item);
        // The state is read again once queued; the value is not used.
        item->GetState();
    }
    return true;
}
}   // namespace f4m_140c05b30

// @f4 0x140c05b70
// PipboyDataManager::PipboyDataManager   pipboydatamanager.cpp:64
namespace f4m_140c05b80 {
// Builds a data manager: registers it as the singleton, creates its root object and, for each of its eleven data
// sections, a child value under a fixed key, then initialises the section with it and lists the sections.

// The heap allocator singleton and its initialisation state (2 once created).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);

// A value in the manager's tree (objects and arrays).
struct DataValue;

// An object value: a keyed set of child values.
struct DataObject
{
    uint64_t unk00[0x13];  // 00
};

// An array value.
struct DataArray
{
    uint64_t unk00[0x10];  // 00
};

struct DataSectionEvents
{
    uint64_t unk00;  // 00
};

struct DataManager
{
    void* unk000;                // 000
    DataObject root;             // 008
    uint64_t section0[0x27];     // 0A0
    uint64_t section1[0x15];     // 1D8
    uint64_t section2[0x1b];     // 280
    uint64_t section3[0x33];     // 358
    uint64_t section4[0x1d];     // 4F0
    uint64_t section5[0x28];     // 5D8
    uint64_t section6[0x1b];     // 718
    uint64_t section7[0x47];     // 7F0
    uint64_t section8[0x16];     // A28
    uint64_t section9[0x21];     // AD8
    uint64_t section10[0x1c];    // BE0
    void* sections[11];          // CC0
    DataSectionEvents events;    // D18
};

extern DataManager* DAT_1458d0af0;

extern BSFixedString PipboyDataManager_LogObjectKeySC;
extern BSFixedString PipboyDataManager_MapObjectKeySC;
extern BSFixedString PipboyDataManager_RadioObjectKeySC;
extern BSFixedString PipboyDataManager_QuestObjectKeySC;
extern BSFixedString PipboyDataManager_StatsObjectKeySC;
extern BSFixedString PipboyDataManager_PlayerInfoObjectKeySC;
extern BSFixedString PipboyDataManager_PlayerInventoryObjectKeySC;
extern BSFixedString PipboyDataManager_WorkshopObjectKeySC;
extern BSFixedString PipboyDataManager_PerksObjectKeySC;
extern BSFixedString PipboyDataManager_SpecialObjectKeySC;
extern BSFixedString PipboyDataManager_StatusObjectKeySC;

DataValue* PipboyObject_ctor(void* storage, DataObject* parent);
DataValue* PipboyArray_ctor(void* storage, DataObject* parent);
void PipboyObject_AddMember(DataObject* object, const BSFixedString* key, DataValue* value);
void PipboyStatsData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboySpecialData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyPerksData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyInventoryData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyQuestData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyWorkshopData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyLogData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyMapData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyRadioData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyPlayerInfoData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyStatusData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyThrottleManager_ctor(DataSectionEvents* events);

static inline void* AllocateBlock(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

static inline DataValue* AddObject(DataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(DataObject));
    DataValue* value = storage ? PipboyObject_ctor(storage, &manager->root) : 0;
    PipboyObject_AddMember(&manager->root, key, value);
    return value;
}

static inline DataValue* AddArray(DataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(DataArray));
    DataValue* value = storage ? PipboyArray_ctor(storage, &manager->root) : 0;
    PipboyObject_AddMember(&manager->root, key, value);
    return value;
}

DataManager* PipboyDataManager_ctor(DataManager* manager)
{
    DAT_1458d0af0 = manager;
    PipboyObject_ctor(&manager->root, 0);

    PipboyStatsData_ctor(manager->section0, &manager->events, AddObject(manager, &PipboyDataManager_StatsObjectKeySC));
    PipboySpecialData_ctor(manager->section1, &manager->events, AddArray(manager, &PipboyDataManager_SpecialObjectKeySC));
    PipboyPerksData_ctor(manager->section2, &manager->events, AddArray(manager, &PipboyDataManager_PerksObjectKeySC));
    PipboyInventoryData_ctor(manager->section3, &manager->events, AddObject(manager, &PipboyDataManager_PlayerInventoryObjectKeySC));
    PipboyQuestData_ctor(manager->section4, &manager->events, AddArray(manager, &PipboyDataManager_QuestObjectKeySC));
    PipboyWorkshopData_ctor(manager->section5, &manager->events, AddArray(manager, &PipboyDataManager_WorkshopObjectKeySC));
    PipboyLogData_ctor(manager->section6, &manager->events, AddArray(manager, &PipboyDataManager_LogObjectKeySC));
    PipboyMapData_ctor(manager->section7, &manager->events, AddObject(manager, &PipboyDataManager_MapObjectKeySC));
    PipboyRadioData_ctor(manager->section8, &manager->events, AddArray(manager, &PipboyDataManager_RadioObjectKeySC));
    PipboyPlayerInfoData_ctor(manager->section9, &manager->events, AddObject(manager, &PipboyDataManager_PlayerInfoObjectKeySC));
    PipboyStatusData_ctor(manager->section10, &manager->events, AddObject(manager, &PipboyDataManager_StatusObjectKeySC));
    PipboyThrottleManager_ctor(&manager->events);

    manager->sections[0] = manager->section0;
    manager->sections[1] = manager->section1;
    manager->sections[2] = manager->section2;
    manager->sections[3] = manager->section3;
    manager->sections[4] = manager->section4;
    manager->sections[5] = manager->section5;
    manager->sections[6] = manager->section6;
    manager->sections[7] = manager->section7;
    manager->sections[8] = manager->section8;
    manager->sections[9] = manager->section9;
    manager->sections[10] = manager->section10;
    return manager;
}
}   // namespace f4m_140c05b80

// @f4 0x140c06140
// PipboyDataManager::~PipboyDataManager   pipboydatamanager.cpp:79
namespace f4m_140c06150 {
struct PipboyDataManager;
struct Object2;

struct PipboyDataManager
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x97];
    unsigned char ma0;
    uint8_t pada1[0x137];
    void* m1d8;
    unsigned char m1e0;
    uint8_t pad1e1[0x57];
    unsigned char m238;
    uint8_t pad239[0x37];
    void* m270;
    uint8_t pad278[0x8];
    unsigned char m280;
    uint8_t pad281[0xd7];
    unsigned char m358;
    uint8_t pad359[0x197];
    void* m4f0;
    unsigned char m4f8;
    uint8_t pad4f9[0x57];
    unsigned char m550;
    uint8_t pad551[0x37];
    void* m588;
    void* m590;
    uint8_t pad598[0x18];
    unsigned char m5b0;
    uint8_t pad5b1[0x27];
    unsigned char m5d8;
    uint8_t pad5d9[0x13f];
    void* m718;
    unsigned char m720;
    uint8_t pad721[0x57];
    unsigned char m778;
    uint8_t pad779[0x37];
    void* m7b0;
    uint8_t pad7b8[0x10];
    unsigned char m7c8;
    uint8_t pad7c9[0x27];
    unsigned char m7f0;
    uint8_t pad7f1[0x237];
    void* ma28;
    unsigned char ma30;
    uint8_t pada31[0x57];
    unsigned char ma88;
    uint8_t pada89[0x37];
    void* mac0;
    void* mac8;
    uint8_t padad0[0x8];
    unsigned char mad8;
    uint8_t padad9[0x107];
    unsigned char mbe0;
    uint8_t padbe1[0x12f];
    unsigned char md10;
    uint8_t padd11[0x7];
    unsigned char md18;
};

struct Object2
{
    void* m0;
};

extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_142d2a1a0[];
extern unsigned char DAT_142d2a260[];
extern unsigned char DAT_142d2a2c0[];
extern unsigned char DAT_142d2a2d8[];
extern unsigned char DAT_142d2a3b0[];
extern unsigned char DAT_142d2a3c8[];
extern void* DAT_1458d0af0;
extern void* imp_DeleteCriticalSection;
void PipboyDataGroup_Clear(void*);
void BSTEventSource_dtor(void*);
void BSTScatterTableBase_dtor(void*);
void BSTScatterTableBase_dtor_2(void*);
void PipboyInventoryData_dtor(void*);
void PipboyMapData_dtor(void*);
void PipboyPerksData_dtor(void*);
void PipboyPlayerInfoData_dtor(void*);
void PipboyStatsData_dtor(void*);
void PipboyStatusData_dtor(void*);
void PipboyWorkshopData_dtor(void*);
void PipboyObject_dtor(void*);
void PipboyThrottleManager_dtor(void*);

void PipboyDataManager_dtor(PipboyDataManager* apThis)
{
    Object2* cur;
    __int64 cur2 = 0xa;
    cur = (Object2*)&apThis->md10;
    do
    {
        PipboyDataGroup_Clear(cur->m0);
        cur = (Object2*)((uint8_t*)cur - 8);
        --cur2;
    } while (cur2 >= 0);
    PipboyThrottleManager_dtor(&apThis->md18);
    PipboyStatusData_dtor(&apThis->mbe0);
    PipboyPlayerInfoData_dtor(&apThis->mad8);
    (&apThis->mac8)[0] = DAT_142d2a3c8;
    void* vftable = DAT_142d2a038;
    (&apThis->mac0)[0] = DAT_142d2a3b0;
    (&apThis->ma28)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->ma88);
    BSTEventSource_dtor(&apThis->ma30);
    PipboyMapData_dtor(&apThis->m7f0);
    BSTScatterTableBase_dtor_2(&apThis->m7c8);
    (&apThis->m7b0)[0] = DAT_142d2a260;
    (&apThis->m718)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->m778);
    BSTEventSource_dtor(&apThis->m720);
    PipboyWorkshopData_dtor(&apThis->m5d8);
    BSTScatterTableBase_dtor(&apThis->m5b0);
    (&apThis->m590)[0] = DAT_142d2a2c0;
    (&apThis->m588)[0] = DAT_142d2a2d8;
    (&apThis->m4f0)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->m550);
    BSTEventSource_dtor(&apThis->m4f8);
    PipboyInventoryData_dtor(&apThis->m358);
    PipboyPerksData_dtor(&apThis->m280);
    (&apThis->m270)[0] = DAT_142d2a1a0;
    (&apThis->m1d8)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->m238);
    BSTEventSource_dtor(&apThis->m1e0);
    PipboyStatsData_dtor(&apThis->ma0);
    PipboyObject_dtor(&apThis->m8);
    DAT_1458d0af0 = 0;
}
}   // namespace f4m_140c06150

// @f4 0x140c062f0
// PipboyDataManager::Update   pipboydatamanager.cpp:84
namespace f4m_140c06300 {
struct Sub8;

// The virtual table of the sub-object at +8.  src: reasoned name
struct Sub8Vtbl
{
    void* m_pad0;               // +0x00
    void (*m_pfn8)(Sub8* self); // +0x08
};

// The sub-object at +8: a pod with a virtual table.  src: reasoned name
struct Sub8
{
    void** m_pVtbl;             // +0x00
};

// The object that owns the eleven per-slot things.  src: reasoned name
struct BigObject
{
    uint8_t m_unknown000[8];
    Sub8 m_sub8;                                // +0x008
    uint8_t m_unknown010[0xbe0 - 0x10];         // +0x010
    uint8_t m_subBe0[0xcc0 - 0xbe0];            // +0xbe0
    void* m_apSlots[11];                        // +0xcc0
    uint8_t m_subD18[8];                        // +0xd18
};

extern "C" void* DAT_1458d0898;

extern "C" void PipboyDataGroup_LockDataGroup(void* slot);
extern "C" void PipboyDataGroup_DispatchChanges(void* slot);
extern "C" void PipboyDataGroup_UnlockDataGroup(void* slot);
extern "C" void UI_BeginMenuStateChange(void* manager);
extern "C" void UI_EndMenuStateChange(void* manager);
extern "C" void PipboyStatusData_Update(void* object);
extern "C" void PipboyThrottleManager_Update(void* object);

// Tears down the eleven slots and the owned subsystems.  src: reasoned name
void PipboyDataManager_Update(BigObject* self)
{
    for (int i = 0; i < 11; ++i)
        PipboyDataGroup_LockDataGroup(self->m_apSlots[i]);

    UI_BeginMenuStateChange(DAT_1458d0898);
    PipboyStatusData_Update(self->m_subBe0);
    PipboyThrottleManager_Update(self->m_subD18);

    for (int i = 0; i < 11; ++i)
        PipboyDataGroup_DispatchChanges(self->m_apSlots[i]);

    ((Sub8Vtbl*)self->m_sub8.m_pVtbl)->m_pfn8(&self->m_sub8);

    UI_EndMenuStateChange(DAT_1458d0898);

    for (int i = 0; i < 11; ++i)
        PipboyDataGroup_UnlockDataGroup(self->m_apSlots[i]);
}
}   // namespace f4m_140c06300

// @f4 0x140c063d0
// PipboyDataManager::Clear   pipboydatamanager.cpp:141
namespace f4m_140c063e0 {
extern "C" void PipboyDataGroup_Clear(void* self);

extern "C" void PipboyDataManager_Clear(void* self)
{
    int64_t count = 0xA;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xD10;
    do {
        PipboyDataGroup_Clear(*reinterpret_cast<void**>(p));
        p -= 8;
    } while (--count >= 0);
}
}   // namespace f4m_140c063e0

// @f4 0x140c06410
// PipboyDataManager::Populate   pipboydatamanager.cpp:152
namespace f4m_140c06420 {
struct Vtbl_140c06420 {
    void* unk00;
    void (*func08)(void* self, uint8_t flag);
};

struct Obj_140c06420 {
    Vtbl_140c06420* vtable;
};

extern "C" void PipboyDataManager_Populate(void* self, uint8_t flag)
{
    Obj_140c06420** arr = reinterpret_cast<Obj_140c06420**>(reinterpret_cast<uint8_t*>(self) + 0xCC0);
    for (uint32_t i = 0; i < 0xB; ++i) {
        Obj_140c06420* obj = arr[i];
        obj->vtable->func08(obj, flag);
    }
}
}   // namespace f4m_140c06420

// @f4 0x140c06460
// PipboyDataManager::IsDataAvailable   pipboydatamanager.cpp:164
namespace f4m_140c06470 {
struct Object;

struct Object
{
    uint8_t pad0[0xbe0];
    unsigned char mbe0; // +0xbe0
};

void PipboyStatusData_IsDataAvailable(void*);

void PipboyDataManager_IsDataAvailable(Object* apArg1)
{
    PipboyStatusData_IsDataAvailable(&apArg1->mbe0);
}
}   // namespace f4m_140c06470

// @f4 0x140c06480
// PipboyDataManager::IsReadOnly   pipboydatamanager.cpp:172
namespace f4m_140c06490 {
struct Object;

struct Object
{
    uint8_t pad0[0xbe0];
    unsigned char mbe0; // +0xbe0
};

void PipboyStatusData_IsReadOnly(void*);

void PipboyDataManager_IsReadOnly(Object* apArg1)
{
    PipboyStatusData_IsReadOnly(&apArg1->mbe0);
}
}   // namespace f4m_140c06490

// @f4 0x140c064a0
// PipboyDataManager::RegisterSink   pipboydatamanager.cpp:109
namespace f4m_140c064b0 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Object
{
    uint8_t unknown000[0xcc0];
    Entry* unknowncc0[0xb];
};

void BSTEventSource_RegisterSink(uint8_t* field);

void PipboyDataManager_RegisterSink(Object* object, uint64_t context, int index)
{
    if (index < 0xb)
        BSTEventSource_RegisterSink(&object->unknowncc0[index]->unknown008);
}
}   // namespace f4m_140c064b0

// @f4 0x140c064d0
// PipboyDataManager::UnregisterSink   pipboydatamanager.cpp:121
namespace f4m_140c064e0 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Object
{
    uint8_t unknown000[0xcc0];
    Entry* unknowncc0[0xb];
};

void BSTEventSource_UnregisterSink(uint8_t* field);

void PipboyDataManager_UnregisterSink(Object* object, uint64_t context, int index)
{
    if (index < 0xb)
        BSTEventSource_UnregisterSink(&object->unknowncc0[index]->unknown008);
}
}   // namespace f4m_140c064e0

// @f4 0x140c06500
// PipboyDataManager::SerializeChanges   pipboydatamanager.cpp:198
namespace f4m_140c06510 {
// Holds all eleven locks of the object while the second interface processes the request, then releases them.

struct Lock140c06510
{
	void PipboyDataGroup_LockDataGroup();
	void PipboyDataGroup_UnlockDataGroup();

	uint64_t unk00;  // 00
};

class PrimaryBase140c06510
{
public:
	virtual void Unk00();
};

class SecondaryBase140c06510
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Process(void* a_request, bool a_flag);
};

class LockedProcessor140c06510 : public PrimaryBase140c06510, public SecondaryBase140c06510
{
public:
	void PipboyDataManager_SerializeChanges(void* a_request, bool a_flag);

	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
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
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	uint64_t unk548;  // 548
	uint64_t unk550;  // 550
	uint64_t unk558;  // 558
	uint64_t unk560;  // 560
	uint64_t unk568;  // 568
	uint64_t unk570;  // 570
	uint64_t unk578;  // 578
	uint64_t unk580;  // 580
	uint64_t unk588;  // 588
	uint64_t unk590;  // 590
	uint64_t unk598;  // 598
	uint64_t unk5A0;  // 5A0
	uint64_t unk5A8;  // 5A8
	uint64_t unk5B0;  // 5B0
	uint64_t unk5B8;  // 5B8
	uint64_t unk5C0;  // 5C0
	uint64_t unk5C8;  // 5C8
	uint64_t unk5D0;  // 5D0
	uint64_t unk5D8;  // 5D8
	uint64_t unk5E0;  // 5E0
	uint64_t unk5E8;  // 5E8
	uint64_t unk5F0;  // 5F0
	uint64_t unk5F8;  // 5F8
	uint64_t unk600;  // 600
	uint64_t unk608;  // 608
	uint64_t unk610;  // 610
	uint64_t unk618;  // 618
	uint64_t unk620;  // 620
	uint64_t unk628;  // 628
	uint64_t unk630;  // 630
	uint64_t unk638;  // 638
	uint64_t unk640;  // 640
	uint64_t unk648;  // 648
	uint64_t unk650;  // 650
	uint64_t unk658;  // 658
	uint64_t unk660;  // 660
	uint64_t unk668;  // 668
	uint64_t unk670;  // 670
	uint64_t unk678;  // 678
	uint64_t unk680;  // 680
	uint64_t unk688;  // 688
	uint64_t unk690;  // 690
	uint64_t unk698;  // 698
	uint64_t unk6A0;  // 6A0
	uint64_t unk6A8;  // 6A8
	uint64_t unk6B0;  // 6B0
	uint64_t unk6B8;  // 6B8
	uint64_t unk6C0;  // 6C0
	uint64_t unk6C8;  // 6C8
	uint64_t unk6D0;  // 6D0
	uint64_t unk6D8;  // 6D8
	uint64_t unk6E0;  // 6E0
	uint64_t unk6E8;  // 6E8
	uint64_t unk6F0;  // 6F0
	uint64_t unk6F8;  // 6F8
	uint64_t unk700;  // 700
	uint64_t unk708;  // 708
	uint64_t unk710;  // 710
	uint64_t unk718;  // 718
	uint64_t unk720;  // 720
	uint64_t unk728;  // 728
	uint64_t unk730;  // 730
	uint64_t unk738;  // 738
	uint64_t unk740;  // 740
	uint64_t unk748;  // 748
	uint64_t unk750;  // 750
	uint64_t unk758;  // 758
	uint64_t unk760;  // 760
	uint64_t unk768;  // 768
	uint64_t unk770;  // 770
	uint64_t unk778;  // 778
	uint64_t unk780;  // 780
	uint64_t unk788;  // 788
	uint64_t unk790;  // 790
	uint64_t unk798;  // 798
	uint64_t unk7A0;  // 7A0
	uint64_t unk7A8;  // 7A8
	uint64_t unk7B0;  // 7B0
	uint64_t unk7B8;  // 7B8
	uint64_t unk7C0;  // 7C0
	uint64_t unk7C8;  // 7C8
	uint64_t unk7D0;  // 7D0
	uint64_t unk7D8;  // 7D8
	uint64_t unk7E0;  // 7E0
	uint64_t unk7E8;  // 7E8
	uint64_t unk7F0;  // 7F0
	uint64_t unk7F8;  // 7F8
	uint64_t unk800;  // 800
	uint64_t unk808;  // 808
	uint64_t unk810;  // 810
	uint64_t unk818;  // 818
	uint64_t unk820;  // 820
	uint64_t unk828;  // 828
	uint64_t unk830;  // 830
	uint64_t unk838;  // 838
	uint64_t unk840;  // 840
	uint64_t unk848;  // 848
	uint64_t unk850;  // 850
	uint64_t unk858;  // 858
	uint64_t unk860;  // 860
	uint64_t unk868;  // 868
	uint64_t unk870;  // 870
	uint64_t unk878;  // 878
	uint64_t unk880;  // 880
	uint64_t unk888;  // 888
	uint64_t unk890;  // 890
	uint64_t unk898;  // 898
	uint64_t unk8A0;  // 8A0
	uint64_t unk8A8;  // 8A8
	uint64_t unk8B0;  // 8B0
	uint64_t unk8B8;  // 8B8
	uint64_t unk8C0;  // 8C0
	uint64_t unk8C8;  // 8C8
	uint64_t unk8D0;  // 8D0
	uint64_t unk8D8;  // 8D8
	uint64_t unk8E0;  // 8E0
	uint64_t unk8E8;  // 8E8
	uint64_t unk8F0;  // 8F0
	uint64_t unk8F8;  // 8F8
	uint64_t unk900;  // 900
	uint64_t unk908;  // 908
	uint64_t unk910;  // 910
	uint64_t unk918;  // 918
	uint64_t unk920;  // 920
	uint64_t unk928;  // 928
	uint64_t unk930;  // 930
	uint64_t unk938;  // 938
	uint64_t unk940;  // 940
	uint64_t unk948;  // 948
	uint64_t unk950;  // 950
	uint64_t unk958;  // 958
	uint64_t unk960;  // 960
	uint64_t unk968;  // 968
	uint64_t unk970;  // 970
	uint64_t unk978;  // 978
	uint64_t unk980;  // 980
	uint64_t unk988;  // 988
	uint64_t unk990;  // 990
	uint64_t unk998;  // 998
	uint64_t unk9A0;  // 9A0
	uint64_t unk9A8;  // 9A8
	uint64_t unk9B0;  // 9B0
	uint64_t unk9B8;  // 9B8
	uint64_t unk9C0;  // 9C0
	uint64_t unk9C8;  // 9C8
	uint64_t unk9D0;  // 9D0
	uint64_t unk9D8;  // 9D8
	uint64_t unk9E0;  // 9E0
	uint64_t unk9E8;  // 9E8
	uint64_t unk9F0;  // 9F0
	uint64_t unk9F8;  // 9F8
	uint64_t unkA00;  // A00
	uint64_t unkA08;  // A08
	uint64_t unkA10;  // A10
	uint64_t unkA18;  // A18
	uint64_t unkA20;  // A20
	uint64_t unkA28;  // A28
	uint64_t unkA30;  // A30
	uint64_t unkA38;  // A38
	uint64_t unkA40;  // A40
	uint64_t unkA48;  // A48
	uint64_t unkA50;  // A50
	uint64_t unkA58;  // A58
	uint64_t unkA60;  // A60
	uint64_t unkA68;  // A68
	uint64_t unkA70;  // A70
	uint64_t unkA78;  // A78
	uint64_t unkA80;  // A80
	uint64_t unkA88;  // A88
	uint64_t unkA90;  // A90
	uint64_t unkA98;  // A98
	uint64_t unkAA0;  // AA0
	uint64_t unkAA8;  // AA8
	uint64_t unkAB0;  // AB0
	uint64_t unkAB8;  // AB8
	uint64_t unkAC0;  // AC0
	uint64_t unkAC8;  // AC8
	uint64_t unkAD0;  // AD0
	uint64_t unkAD8;  // AD8
	uint64_t unkAE0;  // AE0
	uint64_t unkAE8;  // AE8
	uint64_t unkAF0;  // AF0
	uint64_t unkAF8;  // AF8
	uint64_t unkB00;  // B00
	uint64_t unkB08;  // B08
	uint64_t unkB10;  // B10
	uint64_t unkB18;  // B18
	uint64_t unkB20;  // B20
	uint64_t unkB28;  // B28
	uint64_t unkB30;  // B30
	uint64_t unkB38;  // B38
	uint64_t unkB40;  // B40
	uint64_t unkB48;  // B48
	uint64_t unkB50;  // B50
	uint64_t unkB58;  // B58
	uint64_t unkB60;  // B60
	uint64_t unkB68;  // B68
	uint64_t unkB70;  // B70
	uint64_t unkB78;  // B78
	uint64_t unkB80;  // B80
	uint64_t unkB88;  // B88
	uint64_t unkB90;  // B90
	uint64_t unkB98;  // B98
	uint64_t unkBA0;  // BA0
	uint64_t unkBA8;  // BA8
	uint64_t unkBB0;  // BB0
	uint64_t unkBB8;  // BB8
	uint64_t unkBC0;  // BC0
	uint64_t unkBC8;  // BC8
	uint64_t unkBD0;  // BD0
	uint64_t unkBD8;  // BD8
	uint64_t unkBE0;  // BE0
	uint64_t unkBE8;  // BE8
	uint64_t unkBF0;  // BF0
	uint64_t unkBF8;  // BF8
	uint64_t unkC00;  // C00
	uint64_t unkC08;  // C08
	uint64_t unkC10;  // C10
	uint64_t unkC18;  // C18
	uint64_t unkC20;  // C20
	uint64_t unkC28;  // C28
	uint64_t unkC30;  // C30
	uint64_t unkC38;  // C38
	uint64_t unkC40;  // C40
	uint64_t unkC48;  // C48
	uint64_t unkC50;  // C50
	uint64_t unkC58;  // C58
	uint64_t unkC60;  // C60
	uint64_t unkC68;  // C68
	uint64_t unkC70;  // C70
	uint64_t unkC78;  // C78
	uint64_t unkC80;  // C80
	uint64_t unkC88;  // C88
	uint64_t unkC90;  // C90
	uint64_t unkC98;  // C98
	uint64_t unkCA0;  // CA0
	uint64_t unkCA8;  // CA8
	uint64_t unkCB0;  // CB0
	uint64_t unkCB8;  // CB8
	Lock140c06510* locks[11];  // CC0
};

void LockedProcessor140c06510::PipboyDataManager_SerializeChanges(void* a_request, bool a_flag)
{
	for (int32_t i = 0; i < 11; ++i)
		locks[i]->PipboyDataGroup_LockDataGroup();
	Process(a_request, a_flag);
	for (int32_t i = 0; i < 11; ++i)
		locks[i]->PipboyDataGroup_UnlockDataGroup();
}
}   // namespace f4m_140c06510

// @f4 0x140c065a0
// PipboyDataManager::LockData   pipboydatamanager.cpp:178
namespace f4m_140c065b0 {
extern "C" void PipboyDataGroup_LockDataGroup(void* ptr);

extern "C" void PipboyDataManager_LockData(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        PipboyDataGroup_LockDataGroup(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace f4m_140c065b0

// @f4 0x140c065e0
// PipboyDataManager::UnlockData   pipboydatamanager.cpp:187
namespace f4m_140c065f0 {
extern "C" void PipboyDataGroup_UnlockDataGroup(void* ptr);

extern "C" void PipboyDataManager_UnlockData(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        PipboyDataGroup_UnlockDataGroup(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace f4m_140c065f0

// @f4 0x140c06720
// <lambda_6c75599d6976d8df5c25acd8626b956b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c06730 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6c75599d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c06730

// @f4 0x140c067a0
// <lambda_b46a55ed713d78ff7c753818dded46e8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c067b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b46a55ed_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c067b0

// @f4 0x140c06830
// <lambda_e13de99458f3839d542c72cd6ca4c335>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c06840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e13de994_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c06840

// @f4 0x140c06850
// <lambda_e13de99458f3839d542c72cd6ca4c335>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c06860 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_e13de994(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c06860

// @f4 0x140c068a0
// <lambda_4b72feabb521096ad631b79580306263>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c068b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c068b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c068b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c068b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c068b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b72feab_op_call(void* context, Entry140c068b0** item)
{
    EntryManager140c068b0* manager = DAT_1438ccfd0;
    Entry140c068b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c068b0

// @f4 0x140c068f0
// <lambda_4b72feabb521096ad631b79580306263>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c06900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b72feab(ManagedObject* const& object)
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
}   // namespace f4m_140c06900

// @f4 0x140c06950
// PipboyObject::CreateMember<PipboyArray>   pipboyobject.h:150
namespace f4m_140c06960 {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint8_t a3, uint8_t a4);
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void* PipboyArray_ctor(void* self, void* a2);
extern "C" void PipboyObject_AddMember(void* self, void* a2, void* a3);
extern "C" void* DAT_1438cc980;
extern "C" int DAT_1438cce00;

extern "C" void* PipboyObject_CreateMember(void* self, void* a2)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x80, 0, 0);
    void* obj;
    if (mem != nullptr) {
        obj = PipboyArray_ctor(mem, self);
    } else {
        obj = nullptr;
    }
    PipboyObject_AddMember(self, a2, obj);
    return obj;
}
}   // namespace f4m_140c06960

// @f4 0x140c069d0
// PipboyObject::CreateMember<PipboyObject>   pipboyobject.h:150
namespace f4m_140c069e0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 PipboyObject_ctor(unsigned __int64, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 PipboyObject_CreateMember_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x98, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = PipboyObject_ctor(r1, auiArg0);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	PipboyObject_AddMember(auiArg0, auiArg1, v0);
	return v0;
}
}   // namespace f4m_140c069e0

// @f4 0x140c06a50
// PipboyDataManager::ForEachDataGroup<<lambda_1fad7721d7199a32a9ccdd316ad0b7df> >   pipboydatamanager.h:200
namespace f4m_140c06a60 {
extern "C" void PipboyDataGroup_DispatchChanges(void* ptr);

extern "C" void PipboyDataManager_ForEachDataGroup(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        PipboyDataGroup_DispatchChanges(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace f4m_140c06a60

// @f4 0x140c06a90
// PipboyDataManager::ForEachDataGroup<<lambda_6c5ff0d6250d90ca53e2e3ca9e5119c4> >   pipboydatamanager.h:200
namespace f4m_140c06aa0 {
void PipboyDataGroup_LockDataGroup(void* entry);

// src: reasoned
struct Owner_140c06aa0
{
    void PipboyDataManager_ForEachDataGroup_2();

    uint8_t unk000[0xCC0];
    void*   entries[11]; // 0xCC0
};

// Runs the entry update on each of the eleven entries.
void Owner_140c06aa0::PipboyDataManager_ForEachDataGroup_2()
{
    void** entry = entries;
    size_t count = 11;
    do
    {
        PipboyDataGroup_LockDataGroup(*entry);
        ++entry;
    } while (--count);
}
}   // namespace f4m_140c06aa0

// @f4 0x140c06ad0
// PipboyDataManager::ForEachDataGroup<<lambda_6fc0900b5306c43dc1f0832f5339f717> >   pipboydatamanager.h:200
namespace f4m_140c06ae0 {
extern "C" void PipboyDataGroup_UnlockDataGroup(void* object);

// The owner keeps eleven object slots starting at +0xcc0.
// src: reasoned name
struct SlotOwner {
    char pad0[0xcc0];
    void* slots[0xb];  // +0xcc0
};

// Destroys every object slot.
// src: reasoned name
void DestroySlots(SlotOwner* self)
{
    void** slot = self->slots;
    uint64_t remaining = 0xb;
    do {
        PipboyDataGroup_UnlockDataGroup(*slot);
        ++slot;
    } while (--remaining);
}
}   // namespace f4m_140c06ae0

// @f4 0x140c06b10
// PipboyDataManager::ForEachDataGroup<<lambda_f8f713aa003e1ce8dad58b616de56346> >   pipboydatamanager.h:200
namespace f4m_140c06b20 {
struct Sub_140c06b20 {
    void* vtable;
    void* unk08;
};

extern "C" void PipboyDataManager_ForEachDataGroup_3(void* self, void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    Sub_140c06b20** arr = reinterpret_cast<Sub_140c06b20**>(p + 0xCC0);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    uint64_t count = 0xB;
    do {
        Sub_140c06b20* obj = *arr;
        uint8_t* sp = *reinterpret_cast<uint8_t**>(s);
        void** vt = *reinterpret_cast<void***>(obj);
        uint8_t value = *sp;
        typedef void (*Fn)(Sub_140c06b20*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj, value);
        ++arr;
    } while (--count);
}
}   // namespace f4m_140c06b20

// @f4 0x140c06b60
// PipboyDataManager::ForEachDataGroupReverse<<lambda_9c3856178291b0dfe7bc38995142dde4> >   pipboydatamanager.h:211
namespace f4m_140c06b70 {
// src: PDB 1.10.155
struct PipboyDataGroup;

// src: PDB 1.10.155 - PipboyDataGroup::Clear
void PipboyDataGroup_Clear(PipboyDataGroup* apGroup);

// src: PDB 1.10.155 - PipboyDataManager (DataGroups follows the data blocks)
struct PipboyDataManager
{
	unsigned char pad_0000[0xcc0];
	PipboyDataGroup* DataGroups[11];
};

// PipboyDataManager::ForEachDataGroupReverse<lambda>  // src: PDB 1.10.155
void PipboyDataManager_ForEachDataGroupReverse(PipboyDataManager* apManager)
{
	for (int i = 10; i >= 0; --i)
	{
		PipboyDataGroup_Clear(apManager->DataGroups[i]);
	}
}
}   // namespace f4m_140c06b70

// @f4 0x140c06ba0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:962
namespace f4m_140c06bb0 {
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
}   // namespace f4m_140c06bb0

// @f4 0x140c06c60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
namespace f4m_140c06c70 {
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

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140c06c70

// @f4 0x140c06d20
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:962
namespace f4m_140c06d30 {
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

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140c06d30

// @f4 0x140c06de0
// BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_140c06df0 {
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

void BSTScatterTableBase_KillTable_4(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140c06df0

// @f4 0x140c06ea0
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:962
namespace f4m_140c06eb0 {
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

void BSTScatterTableBase_KillTable_5(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140c06eb0

// @f4 0x140c06f60
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:962
namespace f4m_140c06f70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_KillTable_6(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 16);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140c06f70

// @f4 0x140c07020
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:962
namespace f4m_140c07030 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_7(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c07030

// @f4 0x140c070e0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer   bstscattertable.h:962
namespace f4m_140c070f0 {
struct ActiveEffect;
struct PipboyObject;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
struct BSTSmartPointer
{
    T* ptr;
};

struct RefCounted140c070f0
{
    void* vf0;
    long refCount;
};

struct BSTScatterTableEntry140c070f0
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> key;
    PipboyObject* value;
    BSTScatterTableEntry140c070f0* next;
};

extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, int flags);

inline void PoolFree140c070f0(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, block, 0);
}

struct BSTScatterTable140c070f0
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    BSTScatterTableEntry140c070f0* entries;
};

// src: PC_PDB_2019 0x140c070f0
void BSTScatterTableBase_KillTable_8(BSTScatterTable140c070f0* table, void (*aFunctor)(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> const&, PipboyObject* const&), bool abFreeMemory)
{
    BSTScatterTableEntry140c070f0* entry = table->entries;
    uint64_t zero = 0;
    bool freeMemory = abFreeMemory;
    void (*functor)(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> const&, PipboyObject* const&) = aFunctor;
    BSTScatterTable140c070f0* self = table;

    if (entry != 0)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->next != (BSTScatterTableEntry140c070f0*)zero)
                {
                    functor(entry->key, entry->value);
                    entry->next = (BSTScatterTableEntry140c070f0*)zero;
                    RefCounted140c070f0* ref = (RefCounted140c070f0*)entry->key.ptr;
                    if (ref != 0)
                    {
                        if (_InterlockedDecrement(&ref->refCount) == 0)
                        {
                            void** vtable = (void**)ref->vf0;
                            ((void (__stdcall *)(RefCounted140c070f0*, int))vtable[0])(ref, 1);
                        }
                    }
                }
                entry = (BSTScatterTableEntry140c070f0*)((uint8_t*)entry + 0x18);
            } while (remaining != 0);
        }

        if (freeMemory)
        {
            PoolFree140c070f0(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->count = 0;
    }

    uint32_t value = table->count;
    table->unk08 = value;
    table->unk0c = value;
}
}   // namespace f4m_140c070f0

// @f4 0x140c071c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:962
namespace f4m_140c071d0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_9(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140c071d0

// @f4 0x140c07280
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAll   bstscattertable.h:962
namespace f4m_140c07290 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedStringCS_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_10(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedStringCS_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140c07290

// @f4 0x140c07340
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTab   bstscattertable.h:962
namespace f4m_140c07350 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedStringCS_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_11(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedStringCS_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140c07350

// @f4 0x140c07400
// BSTScatterTableBase<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:962
namespace f4m_140c07410 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_12(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c07410

// @f4 0x140c07500
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::~BSTArray<PipboyObject *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c07510 {
struct PipboyObject;  // PipboyObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PipboyObjectPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c07510

// @f4 0x140c079f0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1024
namespace f4m_140c07a00 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c07a00

// @f4 0x140c07ab0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1024
namespace f4m_140c07ac0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c07ac0

// @f4 0x140c07b70
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:1024
namespace f4m_140c07b80 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_5(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c07b80

// @f4 0x140c07c30
// BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_140c07c40 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c07c40

// @f4 0x140c07cf0
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1024
namespace f4m_140c07d00 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_7(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c07d00

// @f4 0x140c07db0
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1024
namespace f4m_140c07dc0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_6(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_6(entries, entries + 16);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140c07dc0

// @f4 0x140c07e70
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1024
namespace f4m_140c07e80 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_7(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_8(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_7(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140c07e80

// @f4 0x140c07f40
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer   bstscattertable.h:1024
namespace f4m_140c07f50 {
struct OwnedObject;

struct RefCounted_140c07f50
{
    virtual void unk00(int flags) = 0;

    uint32_t unk08;
    uint32_t refCount;              
};

struct MapEntry_140c07f50
{
    RefCounted_140c07f50* value;    
    uint64_t unk08;                 
    uint64_t unk10;                 
};

struct HashMap_140c07f50
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    void* allocator;                
    MapEntry_140c07f50* buckets;    
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_8(MapEntry_140c07f50* entry, uint64_t* value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BSTScatterTableBase_dtor_9(HashMap_140c07f50* map)
{
    MapEntry_140c07f50* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    BSTScatterTableKernel_NoOpFunctor_8(entry, &entry->unk08);
                    RefCounted_140c07f50* value = entry->value;
                    entry->unk10 = 0;
                    if (value != 0) {
                        if (_InterlockedDecrement((long*)&value->unk08) == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_140c07f50

// @f4 0x140c08020
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1024
namespace f4m_140c08030 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_9(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_9(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140c08030

// @f4 0x140c080f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAll   bstscattertable.h:1024
namespace f4m_140c08100 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_10(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_10(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_10(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140c08100

// @f4 0x140c081c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTab   bstscattertable.h:1024
namespace f4m_140c081d0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_11(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_11(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_11(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140c081d0

// @f4 0x140c08290
// BSTScatterTableBase<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1024
namespace f4m_140c082a0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_12(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_12(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_12(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c082a0

// @f4 0x140c086e0
// PipboyInventoryData::~PipboyInventoryData
namespace f4m_140c086f0 {
void BSTScatterTableBase_dtor_12(char*);
void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);
void BSTScatterTableBase_dtor_6(char*);
void BSTScatterTableBase_dtor_3(char*);
void BSTEventSource_dtor(char*);
extern char DAT_142c87ab0[];
extern char DAT_142d2a038[];
extern char DAT_142d2a188[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a1b8[];
extern char DAT_142d2a1d0[];
extern char DAT_142d2a1e8[];
extern char DAT_142d2a200[];
extern char DAT_142d2a218[];
extern char DAT_142d2a230[];
extern char DAT_142d2a248[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_12((arg0 + 0x170));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x150));
    if (value2 != 0) {
        BSTArrayHeapAllocator_Deallocate((arg0 + 0x150));
        *reinterpret_cast<uint32_t*>((arg0 + 0x160)) = 0;
    }
    BSTArrayBase_dtor((arg0 + 0x160));
    BSTArrayHeapAllocator_dtor((arg0 + 0x150));
    BSTScatterTableBase_dtor_6((arg0 + 0x128));
    BSTScatterTableBase_dtor_3((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d2a248;
    *reinterpret_cast<char**>((arg0 + 0xD8)) = DAT_142d2a230;
    *reinterpret_cast<char**>((arg0 + 0xD0)) = DAT_142d2a218;
    *reinterpret_cast<char**>((arg0 + 0xC8)) = DAT_142d2a200;
    *reinterpret_cast<char**>((arg0 + 0xC0)) = DAT_142d2a1e8;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = DAT_142d2a1d0;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = DAT_142d2a1b8;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a188;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142c87ab0;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c086f0

// @f4 0x140c08800
// PipboyLogData::~PipboyLogData
namespace f4m_140c08810 {
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void BSTEventSource_dtor(void* self);
extern "C" void* DAT_142d2a260;
extern "C" void* DAT_142d2a038;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);

extern "C" void PipboyLogData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_2(p + 0xB0);
    *reinterpret_cast<void**>(p + 0x98) = &DAT_142d2a260;
    *reinterpret_cast<void**>(p) = &DAT_142d2a038;
    DeleteCriticalSection(p + 0x60);
    BSTEventSource_dtor(p + 8);
}
}   // namespace f4m_140c08810

// @f4 0x140c08850
// PipboyMapData::~PipboyMapData
namespace f4m_140c08860 {
void BSTScatterTableBase_dtor_8(char*);
void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);
void BSTScatterTableBase_dtor_13(char*);
void BSTScatterTableBase_dtor_7(char*);
void BSTEventSource_dtor(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a278[];
extern char DAT_142d2a290[];
extern char DAT_142d2a2a8[];
extern char DAT_142d2a2c0[];
extern char DAT_142d2a2d8[];
extern char DAT_142d2a2f0[];
extern char DAT_142d2a308[];
extern char DAT_142d2a320[];
extern char DAT_142d2a338[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMapData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_8((arg0 + 0x1B8));
    BSTScatterTableBase_dtor_8((arg0 + 0x188));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x168));
    if (value3 != 0) {
        BSTArrayHeapAllocator_Deallocate((arg0 + 0x168));
        *reinterpret_cast<uint32_t*>((arg0 + 0x178)) = 0;
    }
    BSTArrayBase_dtor((arg0 + 0x178));
    BSTArrayHeapAllocator_dtor((arg0 + 0x168));
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x150));
    if (value8 != 0) {
        BSTArrayHeapAllocator_Deallocate((arg0 + 0x150));
        *reinterpret_cast<uint32_t*>((arg0 + 0x160)) = 0;
    }
    BSTArrayBase_dtor((arg0 + 0x160));
    BSTArrayHeapAllocator_dtor((arg0 + 0x150));
    BSTScatterTableBase_dtor_13((arg0 + 0x128));
    BSTScatterTableBase_dtor_7((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>((arg0 + 0xD8)) = DAT_142d2a338;
    *reinterpret_cast<char**>((arg0 + 0xD0)) = DAT_142d2a320;
    *reinterpret_cast<char**>((arg0 + 0xC8)) = DAT_142d2a308;
    *reinterpret_cast<char**>((arg0 + 0xC0)) = DAT_142d2a2f0;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = DAT_142d2a2d8;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = DAT_142d2a2c0;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = DAT_142d2a2a8;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a290;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a278;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08860

// @f4 0x140c089b0
// PipboyPerksData::~PipboyPerksData
namespace f4m_140c089c0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray_140c089c0 : BSTArrayHeapAllocator
{
    BSTArrayBase base;                 

    void Destroy()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Owner_140c089c0
{
    void* vtable;                          
    uint8_t unk08[0x58];                   
    CRITICAL_SECTION criticalSection;      
    uint8_t unk88[0x10];                   
    void* eventSinkVtable;                 
    uint8_t unkA0[8];                      
    HeapArray_140c089c0 firstArray;        
    HeapArray_140c089c0 secondArray;       
};

void BSTEventSource_dtor(void* subObject);

extern void* DAT_142d2a1d0[];
extern void* DAT_142d2a038[];
extern void (*imp_DeleteCriticalSection)(CRITICAL_SECTION*);

void PipboyPerksData_dtor(Owner_140c089c0* obj)
{
    obj->secondArray.Destroy();
    obj->firstArray.Destroy();
    obj->eventSinkVtable = DAT_142d2a1d0;
    obj->vtable = DAT_142d2a038;
    imp_DeleteCriticalSection(&obj->criticalSection);
    BSTEventSource_dtor(&obj->unk08);
}
}   // namespace f4m_140c089c0

// @f4 0x140c08a70
// PipboyPlayerInfoData::~PipboyPlayerInfoData
namespace f4m_140c08a80 {
void BSTEventSource_dtor(char*);
extern char DAT_142c87ab0[];
extern char DAT_142d13bc8[];
extern char DAT_142d2a038[];
extern char DAT_142d2a188[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a1b8[];
extern char DAT_142d2a218[];
extern char DAT_142d2a248[];
extern char DAT_142d2a290[];
extern char DAT_142d2a2d8[];
extern char DAT_142d2a350[];
extern char DAT_142d2a368[];
extern char DAT_142d2a380[];
extern char DAT_142d2a398[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyPlayerInfoData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x98)) = DAT_142d2a248;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x90)) = DAT_142d2a2d8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x88)) = DAT_142d13bc8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x80)) = DAT_142d2a218;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x78)) = DAT_142d2a290;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x70)) = DAT_142d2a398;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x68)) = DAT_142d2a380;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x60)) = DAT_142d2a1b8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x58)) = DAT_142d2a368;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x50)) = DAT_142d2a350;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x48)) = DAT_142d2a188;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = DAT_142c87ab0;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08a80

// @f4 0x140c08b40
// PipboyQuestData::~PipboyQuestData
namespace f4m_140c08b50 {
void BSTEventSource_dtor(char*);
void BSTScatterTableBase_dtor(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a2c0[];
extern char DAT_142d2a2d8[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyQuestData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor((arg0 + 0xC0));
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a2c0;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a2d8;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08b50

// @f4 0x140c08ba0
// PipboyRadioData::~PipboyRadioData
namespace f4m_140c08bb0 {
void BSTEventSource_dtor(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a3b0[];
extern char DAT_142d2a3c8[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyRadioData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = DAT_142d2a3c8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a3b0;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08bb0

// @f4 0x140c08bf0
// PipboySpecialData::~PipboySpecialData
namespace f4m_140c08c00 {
void BSTEventSource_dtor(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboySpecialData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08c00

// @f4 0x140c08c30
// PipboyStatsData::~PipboyStatsData
namespace f4m_140c08c40 {
void BSTEventSource_dtor(char*);
void BSTScatterTableBase_dtor_5(char*);
void BSTScatterTableBase_dtor_9(char*);
extern char DAT_142c87ab0[];
extern char DAT_142d13bc8[];
extern char DAT_142d1d490[];
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a218[];
extern char DAT_142d2a3e0[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyStatsData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_9((arg0 + 0x110));
    BSTScatterTableBase_dtor_5((arg0 + 0xE0));
    *reinterpret_cast<char**>((arg0 + 0xC0)) = DAT_142d2a218;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = DAT_142d2a3e0;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = DAT_142d1d490;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = DAT_142d13bc8;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142c87ab0;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08c40

// @f4 0x140c08cd0
// PipboyStatusData::~PipboyStatusData
namespace f4m_140c08ce0 {
void BSTEventSource_dtor(char*);
extern char DAT_142c87ab0[];
extern char DAT_142cb9d28[];
extern char DAT_142d11408[];
extern char DAT_142d28e30[];
extern char DAT_142d2a038[];
extern char DAT_142d2a3f8[];
extern char DAT_142d2a410[];
extern char DAT_142d2a428[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyStatusData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x68)) = DAT_142d28e30;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x60)) = DAT_142d11408;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x58)) = DAT_142d2a428;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x50)) = DAT_142c87ab0;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x48)) = DAT_142cb9d28;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = DAT_142d2a410;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a3f8;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08ce0

// @f4 0x140c08d50
// PipboyWorkshopData::~PipboyWorkshopData
namespace f4m_140c08d60 {
void BSTEventSource_dtor(char*);
void BSTScatterTableBase_dtor_4(char*);
void BSTScatterTableBase_dtor_10(char*);
void BSTScatterTableBase_dtor_11(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a440[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyWorkshopData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_11((arg0 + 0x118));
    BSTScatterTableBase_dtor_10((arg0 + 0xE8));
    BSTScatterTableBase_dtor_4((arg0 + 0xB8));
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a440;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c08d60

// @f4 0x140c08dc0
// BSTEventSink<ActorValueEvents::ActorValueChangedEvent>::`scalar deleting destructor'
namespace f4m_140c08dd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UActorValueChangedEvent@ActorValueEvents@@@@)
template <>
class BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorValueEvents::ActorValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorValueEvents::ActorValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ActorValueEvents::ActorValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08dd0

// @f4 0x140c08e10
// BSTEventSink<BGSActorCellEvent>::`scalar deleting destructor'
namespace f4m_140c08e20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorCellEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorCellEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorCellEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08e20

// @f4 0x140c08e60
// BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>::`scalar deleting destructor'
namespace f4m_140c08e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FavoriteMgr_Events {
    struct ComponentFavoriteEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UComponentFavoriteEvent@FavoriteMgr_Events@@@@)
template <>
class BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>* object, unsigned int flags)
{
    object->BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08e70

// @f4 0x140c08eb0
// BSTEventSink<ActorEquipManagerEvent::Event>::`scalar deleting destructor'
namespace f4m_140c08ec0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorEquipManagerEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorEquipManagerEvent@@@@)
template <>
class BSTEventSink<ActorEquipManagerEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorEquipManagerEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorEquipManagerEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorEquipManagerEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08ec0

// @f4 0x140c08f00
// BSTEventSink<ActorItemEquipped::Event>::`scalar deleting destructor'
namespace f4m_140c08f10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorItemEquipped {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorItemEquipped@@@@)
template <>
class BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorItemEquipped::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorItemEquipped::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorItemEquipped::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08f10

// @f4 0x140c08f50
// BSTEventSink<BGSInventoryItemEvent::Event>::`scalar deleting destructor'
namespace f4m_140c08f60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BGSInventoryItemEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BGSInventoryItemEvent@@@@)
template <>
class BSTEventSink<BGSInventoryItemEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSInventoryItemEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSInventoryItemEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BGSInventoryItemEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08f60

// @f4 0x140c08fa0
// BSTEventSink<CustomMarkerUpdate::Event>::`scalar deleting destructor'
namespace f4m_140c08fb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CustomMarkerUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CustomMarkerUpdate@@@@)
template <>
class BSTEventSink<CustomMarkerUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CustomMarkerUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CustomMarkerUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CustomMarkerUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08fb0

// @f4 0x140c08ff0
// BSTEventSink<HolotapeStateChanged::Event>::`scalar deleting destructor'
namespace f4m_140c09000 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace HolotapeStateChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HolotapeStateChanged@@@@)
template <>
class BSTEventSink<HolotapeStateChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<HolotapeStateChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<HolotapeStateChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<HolotapeStateChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09000

// @f4 0x140c09040
// BSTEventSink<HourPassed::Event>::`scalar deleting destructor'
namespace f4m_140c09050 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace HourPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HourPassed@@@@)
template <>
class BSTEventSink<HourPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<HourPassed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<HourPassed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<HourPassed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09050

// @f4 0x140c09090
// BSTEventSink<LevelIncrease::Event>::`scalar deleting destructor'
namespace f4m_140c090a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LevelIncrease {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LevelIncrease@@@@)
template <>
class BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LevelIncrease::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LevelIncrease::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LevelIncrease::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c090a0

// @f4 0x140c090e0
// BSTEventSink<LoadingStatusChanged::Event>::`scalar deleting destructor'
namespace f4m_140c090f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LoadingStatusChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LoadingStatusChanged@@@@)
template <>
class BSTEventSink<LoadingStatusChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LoadingStatusChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LoadingStatusChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LoadingStatusChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c090f0

// @f4 0x140c09130
// BSTEventSink<LocalMapCameraUpdate::Event>::`scalar deleting destructor'
namespace f4m_140c09140 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LocalMapCameraUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocalMapCameraUpdate@@@@)
template <>
class BSTEventSink<LocalMapCameraUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocalMapCameraUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocalMapCameraUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocalMapCameraUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09140

// @f4 0x140c09180
// BSTEventSink<LocationMarkerArrayUpdate::Event>::`scalar deleting destructor'
namespace f4m_140c09190 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LocationMarkerArrayUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocationMarkerArrayUpdate@@@@)
template <>
class BSTEventSink<LocationMarkerArrayUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocationMarkerArrayUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocationMarkerArrayUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocationMarkerArrayUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09190

// @f4 0x140c091d0
// BSTEventSink<PlayerCharacterQuestEvent::Event>::`scalar deleting destructor'
namespace f4m_140c091e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerCharacterQuestEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerCharacterQuestEvent@@@@)
template <>
class BSTEventSink<PlayerCharacterQuestEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerCharacterQuestEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerCharacterQuestEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerCharacterQuestEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c091e0

// @f4 0x140c09220
// BSTEventSink<PlayerDifficultySettingChanged::Event>::`scalar deleting destructor'
namespace f4m_140c09230 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerDifficultySettingChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerDifficultySettingChanged@@@@)
template <>
class BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerDifficultySettingChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerDifficultySettingChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerDifficultySettingChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09230

// @f4 0x140c09270
// BSTEventSink<PlayerInDialogueChanged::Event>::`scalar deleting destructor'
namespace f4m_140c09280 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerInDialogueChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerInDialogueChanged@@@@)
template <>
class BSTEventSink<PlayerInDialogueChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerInDialogueChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerInDialogueChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerInDialogueChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09280

// @f4 0x140c092c0
// BSTEventSink<PlayerLifeStateChanged::Event>::`scalar deleting destructor'
namespace f4m_140c092d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerLifeStateChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerLifeStateChanged@@@@)
template <>
class BSTEventSink<PlayerLifeStateChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerLifeStateChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerLifeStateChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerLifeStateChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c092d0

// @f4 0x140c09310
// BSTEventSink<TESQuestEvent::Event>::`scalar deleting destructor'
namespace f4m_140c09320 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TESQuestEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TESQuestEvent@@@@)
template <>
class BSTEventSink<TESQuestEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESQuestEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESQuestEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<TESQuestEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09320

// @f4 0x140c09360
// BSTEventSink<TravelMarkerStateChange::Event>::`scalar deleting destructor'
namespace f4m_140c09370 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TravelMarkerStateChange {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TravelMarkerStateChange@@@@)
template <>
class BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TravelMarkerStateChange::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TravelMarkerStateChange::Event>* object, unsigned int flags)
{
    object->BSTEventSink<TravelMarkerStateChange::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09370

// @f4 0x140c093b0
// BSTEventSink<InventoryInterface::FavoriteChangedEvent>::`scalar deleting destructor'
namespace f4m_140c093c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InventoryInterface {
    struct FavoriteChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UFavoriteChangedEvent@InventoryInterface@@@@)
template <>
class BSTEventSink<InventoryInterface::FavoriteChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InventoryInterface::FavoriteChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InventoryInterface::FavoriteChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<InventoryInterface::FavoriteChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c093c0

// @f4 0x140c09400
// BSTEventSink<SPECIALMenuEvent::NameChangedEvent>::`scalar deleting destructor'
namespace f4m_140c09410 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace SPECIALMenuEvent {
    struct NameChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UNameChangedEvent@SPECIALMenuEvent@@@@)
template <>
class BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SPECIALMenuEvent::NameChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<SPECIALMenuEvent::NameChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09410

// @f4 0x140c09450
// BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>::`scalar deleting destructor'
namespace f4m_140c09460 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPerkEntryUpdatedEvent@PerkValueEvents@@@@)
template <>
class BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09460

// @f4 0x140c094a0
// BSTEventSink<PerkPointIncreaseEvent>::`scalar deleting destructor'
namespace f4m_140c094b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PerkPointIncreaseEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPerkPointIncreaseEvent@@@@)
template <>
class BSTEventSink<PerkPointIncreaseEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkPointIncreaseEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkPointIncreaseEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PerkPointIncreaseEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c094b0

// @f4 0x140c094f0
// BSTEventSink<PerkValueEvents::PerkValueChangedEvent>::`scalar deleting destructor'
namespace f4m_140c09500 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PerkValueEvents {
    struct PerkValueChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPerkValueChangedEvent@PerkValueEvents@@@@)
template <>
class BSTEventSink<PerkValueEvents::PerkValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkValueEvents::PerkValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkValueEvents::PerkValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PerkValueEvents::PerkValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09500

// @f4 0x140c09540
// BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>::`scalar deleting destructor'
namespace f4m_140c09550 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace RadioManager {
    struct PipboyFrequencyDetectionEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyFrequencyDetectionEvent@RadioManager@@@@)
template <>
class BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>* object, unsigned int flags)
{
    object->BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09550

// @f4 0x140c09590
// BSTEventSink<RadioManager::PipboyRadioTuningEvent>::`scalar deleting destructor'
namespace f4m_140c095a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace RadioManager {
    struct PipboyRadioTuningEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyRadioTuningEvent@RadioManager@@@@)
template <>
class BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<RadioManager::PipboyRadioTuningEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<RadioManager::PipboyRadioTuningEvent>* object, unsigned int flags)
{
    object->BSTEventSink<RadioManager::PipboyRadioTuningEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c095a0

// @f4 0x140c095e0
// BSTEventSink<PlayerUpdateEvent>::`scalar deleting destructor'
namespace f4m_140c095f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PlayerUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPlayerUpdateEvent@@@@)
template <>
class BSTEventSink<PlayerUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c095f0

// @f4 0x140c09630
// BSTEventSink<TESLocationClearedEvent>::`scalar deleting destructor'
namespace f4m_140c09640 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TESLocationClearedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLocationClearedEvent@@@@)
template <>
class BSTEventSink<TESLocationClearedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLocationClearedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLocationClearedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLocationClearedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09640

// @f4 0x140c09680
// BSTEventSink<TESTrackedStatsEvent>::`scalar deleting destructor'
namespace f4m_140c09690 {
struct TESTrackedStatsEvent;
struct MemoryManager;
struct TrackedStatsEventSink;

struct TrackedStatsSinkVTable
{
    TrackedStatsEventSink* (*destroy)(TrackedStatsEventSink* sink, uint32_t flags);
    uint32_t (*process)(TrackedStatsEventSink* sink, const TESTrackedStatsEvent& event, void* source);
};

struct TrackedStatsEventSink
{
    const TrackedStatsSinkVTable* vtable;
};

extern const TrackedStatsSinkVTable DAT_142d2a260;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

TrackedStatsEventSink* BSTEventSink_scalar_deleting_destructor(TrackedStatsEventSink* sink, uint32_t flags)
{
    sink->vtable = &DAT_142d2a260;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140c09690

// @f4 0x140c096d0
// BSTEventSink<Workshop::WorkshopModeEvent>::`scalar deleting destructor'
namespace f4m_140c096e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct WorkshopModeEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UWorkshopModeEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::WorkshopModeEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::WorkshopModeEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::WorkshopModeEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::WorkshopModeEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c096e0

// @f4 0x140c09720
// BSTScatterTableEntry<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09730 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c09730

// @f4 0x140c09770
// BSTScatterTableEntry<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09780 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_140c09780

// @f4 0x140c097c0
// BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c097d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c097d0

// @f4 0x140c09810
// BSTScatterTableEntry<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09820 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c09820

// @f4 0x140c09860
// BSTScatterTableEntry<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09870 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c09870

// @f4 0x140c098b0
// BSTScatterTableEntry<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c098c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor_6(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140c098c0

// @f4 0x140c09900
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09910 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c09910

// @f4 0x140c09950
// BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09960 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_8(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace f4m_140c09960

// @f4 0x140c099d0
// BSTScatterTableEntry<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c099e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_9(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140c099e0

// @f4 0x140c09a30
// BSTScatterTableEntry<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_10(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace f4m_140c09a40

// @f4 0x140c09a90
// BSTScatterTableEntry<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c09aa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_11(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace f4m_140c09aa0

// @f4 0x140c09af0
// BSTScatterTableEntry<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140c09b00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_12(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c09b00

// @f4 0x140c09b40
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c09b50 {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PipboyObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c09b50

// @f4 0x140c09b70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09b80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09b80

// @f4 0x140c09bb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09bc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09bc0

// @f4 0x140c09bf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09c00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09c00

// @f4 0x140c09c30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09c40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09c40

// @f4 0x140c09c70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09c80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09c80

// @f4 0x140c09cb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09cc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09cc0

// @f4 0x140c09cf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09d00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09d00

// @f4 0x140c09d30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09d40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09d40

// @f4 0x140c09d70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09d80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_9(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09d80

// @f4 0x140c09db0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09dc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09dc0

// @f4 0x140c09df0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09e00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_11(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09e00

// @f4 0x140c09e30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09e40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_12(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c09e40

// @f4 0x140c09f60
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_140c09f70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140c09f70

// @f4 0x140c09f70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_140c09f80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140c09f80

// @f4 0x140c09f80
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:148
namespace f4m_140c09f90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140c09f90

// @f4 0x140c09f90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_140c09fa0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_140c09fa0

// @f4 0x140c09fa0
// BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:148
namespace f4m_140c09fb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_140c09fb0

// @f4 0x140c09fb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:148
namespace f4m_140c09fc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_140c09fc0

// @f4 0x140c09fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:148
namespace f4m_140c09fd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_140c09fd0

// @f4 0x140c09fd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:148
namespace f4m_140c09fe0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_140c09fe0

// @f4 0x140c09fe0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:148
namespace f4m_140c09ff0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_9()
{
}
}   // namespace f4m_140c09ff0

// @f4 0x140c09ff0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapA   bstscattertable.h:148
namespace f4m_140c0a000 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_10()
{
}
}   // namespace f4m_140c0a000

// @f4 0x140c0a000
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterT   bstscattertable.h:148
namespace f4m_140c0a010 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_11()
{
}
}   // namespace f4m_140c0a010

// @f4 0x140c0a010
// BSTScatterTableKernel<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:148
namespace f4m_140c0a020 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_12()
{
}
}   // namespace f4m_140c0a020

// @f4 0x140c0a020
// BSTScatterTableDefaultKVStorage<int,PipboyInventoryData::ItemEntry *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a030 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140c0a030

// @f4 0x140c0a030
// BSTScatterTableDefaultKVStorage<unsigned int,PipboyObject *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a040 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_140c0a040

// @f4 0x140c0a040
// BSTScatterTableDefaultKVStorage<MagicItem *,PipboyObject *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a050 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_140c0a050

// @f4 0x140c0a050
// BSTScatterTableDefaultKVStorage<BGSComponent const *,PipboyObject *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a060 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_4(void* object)
{
    return object;
}
}   // namespace f4m_140c0a060

// @f4 0x140c0a060
// BSTScatterTableDefaultKVStorage<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a070 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_5(void* object)
{
    return object;
}
}   // namespace f4m_140c0a070

// @f4 0x140c0a070
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a080 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_6(void* object)
{
    return object;
}
}   // namespace f4m_140c0a080

// @f4 0x140c0a080
// BSTScatterTableDefaultKVStorage<BSFixedString,PipboyObject *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a090 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_7(void* object)
{
    return object;
}
}   // namespace f4m_140c0a090

// @f4 0x140c0a090
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &)>::QKey   bstscattertable.h:1615
namespace f4m_140c0a0a0 {
// Returns the object it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_8(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0a0

// @f4 0x140c0a0a0
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &)>::QKey   bstscattertable.h:1615
namespace f4m_140c0a0b0 {
// Returns the object it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_9(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0b0

// @f4 0x140c0a0b0
// BSTScatterTableEntry<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a0c0 {
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0c0

// @f4 0x140c0a0c0
// BSTScatterTableEntry<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a0d0 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0d0

// @f4 0x140c0a0d0
// BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a0e0 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0e0

// @f4 0x140c0a0e0
// BSTScatterTableEntry<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a0f0 {
// src: reasoned name: returns the identical pointer value.
void *IdentityValue(void *value) { return value; }
}   // namespace f4m_140c0a0f0

// @f4 0x140c0a0f0
// BSTScatterTableEntry<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a100 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_4(void* object)
{
    return object;
}
}   // namespace f4m_140c0a100

// @f4 0x140c0a100
// BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a110 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_5(void* object)
{
    return object;
}
}   // namespace f4m_140c0a110

// @f4 0x140c0a110
// BSTScatterTableEntry<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a120 {
// Returns the object it was given; no other state is read.
void* BSTScatterTableEntry_QKey_6(void* object)
{
    return object;
}
}   // namespace f4m_140c0a120

// @f4 0x140c0a120
// BSTScatterTableEntry<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a130 {
// Returns its argument unchanged.
void *BSTScatterTableEntry_QKey_7(void *value)
{
    return value;
}
}   // namespace f4m_140c0a130

// @f4 0x140c0a130
// BSTScatterTableEntry<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a140 {
// Returns its argument unchanged.
void *BSTScatterTableEntry_QKey_8(void *value)
{
    return value;
}
}   // namespace f4m_140c0a140

// @f4 0x140c0a140
// BSTScatterTableEntry<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_140c0a150 {
// Returns its argument unchanged.
void *BSTScatterTableEntry_QKey_9(void *value)
{
    return value;
}
}   // namespace f4m_140c0a150

// @f4 0x140c0a150
// BSTSetKeyValuePolicy<enum ENUM_FORM_ID,enum ENUM_FORM_ID>::QKey   bstset.h:32
namespace f4m_140c0a160 {
// Returns its argument unchanged.
void *BSTSetKeyValuePolicy_QKey(void *value)
{
    return value;
}
}   // namespace f4m_140c0a160

// @f4 0x140c0a160
// BSTScatterTableDefaultKVStorage<int,PipboyInventoryData::ItemEntry *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a170

// @f4 0x140c0a170
// BSTScatterTableDefaultKVStorage<unsigned int,PipboyObject *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a180

// @f4 0x140c0a180
// BSTScatterTableDefaultKVStorage<MagicItem *,PipboyObject *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a190 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a190

// @f4 0x140c0a190
// BSTScatterTableDefaultKVStorage<BGSComponent const *,PipboyObject *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a1a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1a0

// @f4 0x140c0a1a0
// BSTScatterTableDefaultKVStorage<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a1b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableDefaultKVStorage_QValue_5(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c0a1b0

// @f4 0x140c0a1b0
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a1c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1c0

// @f4 0x140c0a1c0
// BSTScatterTableDefaultKVStorage<BSFixedString,PipboyObject *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a1d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1d0

// @f4 0x140c0a1d0
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &)>::QValue   bstscattertable.h:1616
namespace f4m_140c0a1e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1e0

// @f4 0x140c0a1e0
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &)>::QValue   bstscattertable.h:1616
namespace f4m_140c0a1f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1f0

// @f4 0x140c0a1f0
// BSTScatterTableEntry<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a200

// @f4 0x140c0a200
// BSTScatterTableEntry<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a210

// @f4 0x140c0a210
// BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a220

// @f4 0x140c0a220
// BSTScatterTableEntry<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a230

// @f4 0x140c0a230
// BSTScatterTableEntry<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableEntry_QValue_5(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c0a240

// @f4 0x140c0a240
// BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a250

// @f4 0x140c0a250
// BSTScatterTableEntry<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a260

// @f4 0x140c0a260
// BSTScatterTableEntry<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a270

// @f4 0x140c0a270
// BSTScatterTableEntry<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a280 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a280

// @f4 0x140c0a280
// BSTScatterTableEntry<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_140c0a290 {
// Returns its argument unchanged.
void *BSTScatterTableEntry_QValue_10(void *value)
{
    return value;
}
}   // namespace f4m_140c0a290

// @f4 0x140c0a290
// BSTSetKeyValuePolicy<enum ENUM_FORM_ID,enum ENUM_FORM_ID>::QValue   bstset.h:33
namespace f4m_140c0a2a0 {
// Returns its argument unchanged.
void *BSTSetKeyValuePolicy_QValue(void *value)
{
    return value;
}
}   // namespace f4m_140c0a2a0

// @f4 0x140c0a2a0
// BSTEventSource<PipboyValueChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c0a2b0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140c0a2b0

// @f4 0x140c0a450
// BSTEventSource<PipboyValueChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c0a460 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140c0a460

// @f4 0x142a8e8d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8e8e0 {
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
}   // namespace f4m_142a8e8e0

// @f4 0x142a8e900
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8e910 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8e910

// @f4 0x142a8e910
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8e920 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8e920()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8e920

// @f4 0x142a8e960
// `dynamic initializer for 'PipboyDataManager::LogObjectKeySC''   pipboydatamanager.cpp:31
namespace f4m_142a8e970 {
class BSFixedString;

extern BSFixedString PipboyDataManager_LogObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LogObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLogFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_LogObjectKeySC, "Log");
    atexit_f(destroy_LogObjectKeySC);
}
}   // namespace f4m_142a8e970

// @f4 0x142a8e990
// `dynamic initializer for 'PipboyDataManager::MapObjectKeySC''   pipboydatamanager.cpp:32
namespace f4m_142a8e9a0 {
class BSFixedString;

extern BSFixedString PipboyDataManager_MapObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMapFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_MapObjectKeySC, "Map");
    atexit_f(destroy_MapObjectKeySC);
}
}   // namespace f4m_142a8e9a0

// @f4 0x142a8e9f0
// `dynamic initializer for 'PipboyDataManager::PerksObjectKeySC''   pipboydatamanager.cpp:39
namespace f4m_142a8ea00 {
struct BSFixedString;
extern BSFixedString PipboyDataManager_PerksObjectKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_PerksObjectKeySC();
int atexit_f(void (*function)());

// Builds the global "Perks" string and schedules its release.  src: STRING "Perks"
int init_PerksObjectKeySC()
{
    BSFixedString_ctor(&PipboyDataManager_PerksObjectKeySC, "Perks");
    return atexit_f(destroy_PerksObjectKeySC);
}
}   // namespace f4m_142a8ea00

// @f4 0x142a8ea20
// `dynamic initializer for 'PipboyDataManager::PlayerInfoObjectKeySC''   pipboydatamanager.cpp:36
namespace f4m_142a8ea30 {
class BSFixedString;

extern BSFixedString PipboyDataManager_PlayerInfoObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PlayerInfoObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializePlayerInfoFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_PlayerInfoObjectKeySC, "PlayerInfo");
    atexit_f(destroy_PlayerInfoObjectKeySC);
}
}   // namespace f4m_142a8ea30

// @f4 0x142a8ea50
// `dynamic initializer for 'PipboyDataManager::PlayerInventoryObjectKeySC''   pipboydatamanager.cpp:37
namespace f4m_142a8ea60 {
class BSFixedString;

extern BSFixedString PipboyDataManager_PlayerInventoryObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PlayerInventoryObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInventoryFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_PlayerInventoryObjectKeySC, "Inventory");
    atexit_f(destroy_PlayerInventoryObjectKeySC);
}
}   // namespace f4m_142a8ea60

// @f4 0x142a8ea80
// `dynamic initializer for 'PipboyDataManager::QuestObjectKeySC''   pipboydatamanager.cpp:34
namespace f4m_142a8ea90 {
struct BSFixedString;
extern BSFixedString PipboyDataManager_QuestObjectKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_QuestObjectKeySC();
int atexit_f(void (*function)());

// Builds the global "Quests" string and schedules its release.  src: STRING "Quests"
int init_QuestObjectKeySC()
{
    BSFixedString_ctor(&PipboyDataManager_QuestObjectKeySC, "Quests");
    return atexit_f(destroy_QuestObjectKeySC);
}
}   // namespace f4m_142a8ea90

// @f4 0x142a8eab0
// `dynamic initializer for 'PipboyDataManager::RadioObjectKeySC''   pipboydatamanager.cpp:33
namespace f4m_142a8eac0 {
class BSFixedString;

extern BSFixedString PipboyDataManager_RadioObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RadioObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadioFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_RadioObjectKeySC, "Radio");
    atexit_f(destroy_RadioObjectKeySC);
}
}   // namespace f4m_142a8eac0

// @f4 0x142a8eae0
// `dynamic initializer for 'PipboyDataManager::SpecialObjectKeySC''   pipboydatamanager.cpp:40
namespace f4m_142a8eaf0 {
class BSFixedString;

extern BSFixedString PipboyDataManager_SpecialObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SpecialObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSpecialFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_SpecialObjectKeySC, "Special");
    atexit_f(destroy_SpecialObjectKeySC);
}
}   // namespace f4m_142a8eaf0

// @f4 0x142a8eb10
// `dynamic initializer for 'PipboyDataManager::StatsObjectKeySC''   pipboydatamanager.cpp:35
namespace f4m_142a8eb20 {
class BSFixedString;

extern BSFixedString PipboyDataManager_StatsObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StatsObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStatsFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_StatsObjectKeySC, "Stats");
    atexit_f(destroy_StatsObjectKeySC);
}
}   // namespace f4m_142a8eb20

// @f4 0x142a8eb40
// `dynamic initializer for 'PipboyDataManager::StatusObjectKeySC''   pipboydatamanager.cpp:41
namespace f4m_142a8eb50 {
class BSFixedString;

extern BSFixedString PipboyDataManager_StatusObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StatusObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStatusFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_StatusObjectKeySC, "Status");
    atexit_f(destroy_StatusObjectKeySC);
}
}   // namespace f4m_142a8eb50

// @f4 0x142a8eb70
// `dynamic initializer for 'PipboyDataManager::WorkshopObjectKeySC''   pipboydatamanager.cpp:38
namespace f4m_142a8eb80 {
class BSFixedString;

extern BSFixedString PipboyDataManager_WorkshopObjectKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorkshopObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopFixedString()
{
    BSFixedString_ctor(&PipboyDataManager_WorkshopObjectKeySC, "Workshop");
    atexit_f(destroy_WorkshopObjectKeySC);
}
}   // namespace f4m_142a8eb80

// @f4 0x142a8eba0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8ebb0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8ebb0

// @f4 0x142a8ebc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8ebd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8ebd0

// @f4 0x142a8ebe0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8ebf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8ebf0

// @f4 0x142a8ebf0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8ec00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8ec00

// @f4 0x142a8ec10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8ec20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8ec20

// @f4 0x142a8ec30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8ec40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8ec40

// @f4 0x142a8ec50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8ec60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8ec60

// @f4 0x142a8ec70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8ec80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69304;
extern float DAT_145a69308;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a69304 = fBS2HkScaleSC_f;
    DAT_145a69308 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8ec80

// @f4 0x142a8eca0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8ecb0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a692f4;
extern float DAT_145a692f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a692f4 = fHk2BSScaleSC;
    DAT_145a692f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8ecb0

// @f4 0x142bd2410
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd2420 {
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
void DestroyNiPtrArray_142bd2420() {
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
}   // namespace f4m_142bd2420

// @f4 0x142bd2470
// `dynamic atexit destructor for 'PipboyDataManager::LogObjectKeySC''
namespace f4m_142bd2480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_LogObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_LogObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_LogObjectKeySC); }
}   // namespace f4m_142bd2480

// @f4 0x142bd2480
// `dynamic atexit destructor for 'PipboyDataManager::MapObjectKeySC''
namespace f4m_142bd2490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_MapObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_MapObjectKeySC); }
}   // namespace f4m_142bd2490

// @f4 0x142bd24c0
// `dynamic atexit destructor for 'PipboyDataManager::PerksObjectKeySC''
namespace f4m_142bd24d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_PerksObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerksObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_PerksObjectKeySC); }
}   // namespace f4m_142bd24d0

// @f4 0x142bd24d0
// `dynamic atexit destructor for 'PipboyDataManager::PlayerInfoObjectKeySC''
namespace f4m_142bd24e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_PlayerInfoObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_PlayerInfoObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_PlayerInfoObjectKeySC); }
}   // namespace f4m_142bd24e0

// @f4 0x142bd24e0
// `dynamic atexit destructor for 'PipboyDataManager::PlayerInventoryObjectKeySC''
namespace f4m_142bd24f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_PlayerInventoryObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_PlayerInventoryObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_PlayerInventoryObjectKeySC); }
}   // namespace f4m_142bd24f0

// @f4 0x142bd24f0
// `dynamic atexit destructor for 'PipboyDataManager::QuestObjectKeySC''
namespace f4m_142bd2500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_QuestObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_QuestObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_QuestObjectKeySC); }
}   // namespace f4m_142bd2500

// @f4 0x142bd2500
// `dynamic atexit destructor for 'PipboyDataManager::RadioObjectKeySC''
namespace f4m_142bd2510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_RadioObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_RadioObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_RadioObjectKeySC); }
}   // namespace f4m_142bd2510

// @f4 0x142bd2510
// `dynamic atexit destructor for 'PipboyDataManager::SpecialObjectKeySC''
namespace f4m_142bd2520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_SpecialObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_SpecialObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_SpecialObjectKeySC); }
}   // namespace f4m_142bd2520

// @f4 0x142bd2520
// `dynamic atexit destructor for 'PipboyDataManager::StatsObjectKeySC''
namespace f4m_142bd2530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_StatsObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatsObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_StatsObjectKeySC); }
}   // namespace f4m_142bd2530

// @f4 0x142bd2530
// `dynamic atexit destructor for 'PipboyDataManager::StatusObjectKeySC''
namespace f4m_142bd2540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_StatusObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatusObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_StatusObjectKeySC); }
}   // namespace f4m_142bd2540

// @f4 0x142bd2540
// `dynamic atexit destructor for 'PipboyDataManager::WorkshopObjectKeySC''
namespace f4m_142bd2550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_WorkshopObjectKeySC;
void BSFixedString_dtor(void *object);

void destroy_WorkshopObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_WorkshopObjectKeySC); }
}   // namespace f4m_142bd2550
