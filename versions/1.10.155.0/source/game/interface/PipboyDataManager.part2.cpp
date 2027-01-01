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
