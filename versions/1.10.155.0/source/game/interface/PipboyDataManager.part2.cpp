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
