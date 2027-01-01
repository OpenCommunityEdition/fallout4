#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <Windows.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140d24110
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d24120 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d24120

// @f4 0x140d24160
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d24170 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140d24170

// @f4 0x140d241b0
// DeferredDeleter::Add   deferreddeleter.cpp:713
namespace f4m_140d241c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0xe8];
    void* m100; // +0x100
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void* vf65(int, unsigned char);
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
    uint8_t pad19[0x1];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0xd5];
    void* mf0; // +0xf0
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object4* DAT_145a73d18;
extern void* DAT_145a73d30;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ExtraDataList_CleanUpLinkedRefs(void*, void*, unsigned char);
void* BSPointerHandleManagerInterface_Destroy(void*);
void* TESForm_RemoveFromDataStructures(void*);
Object3* TESObjectREFR_GetHandle(void*, void*);
void* TESObjectREFR_Events_SendFormDeleteEvent(int);
void* TESObjectREFR_CleanUpNewSpecialRef(void*);
void* TESNPC_ClearUniqueActor(void*);
void* IDDQueueCollection_AddToQueue(void*, Object3*, void*);
unsigned char Actor_IsUnique(void*);
void* BSPreCulledObjects_UpdateIDto3DMap(int, int);

void DeferredDeleter_Add(void* apArg1)
{
    Object* tmp;
    int tmp2;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg1, &tmp);
    void* value22 = 0;
    void* value23 = tmp;
    if (tmp != 0)
    {
        void* value17 = 0;
        Object5* value18 = (Object5*)tmp;
        if (tmp->m14 != 0)
        {
            Object2* value2 = (Object2*)tmp;
            ExtraDataList_CleanUpLinkedRefs(tmp->m100, tmp, 1);
            TESObjectREFR_CleanUpNewSpecialRef(value2);
            if (value2->mf0 != 0)
            {
                if ((((uint8_t)(value2->m10 >> 14) & 1)) == 0)
                {
                    BSPreCulledObjects_UpdateIDto3DMap(value2->m14, 0);
                }
            }
            void* value9 = (value2->m1a == 0x41 ? value2 : 0);
            if ((value2->m1a == 0x41 ? value2 : 0) != 0)
            {
                void* value6 = (value2->m1a == 0x41 ? value2 : 0);
                unsigned char result5 = Actor_IsUnique((value2->m1a == 0x41 ? value2 : 0));
                if (result5 != 0)
                {
                    TESNPC_ClearUniqueActor(value6);
                }
                value9 = value6;
            }
            if ((((uint8_t)(value2->m10 >> 14) & 1)) == 0 && (value2->m18 & 1) != 0)
            {
                TESObjectREFR_Events_SendFormDeleteEvent(value2->m14);
            }
            BSPointerHandleManagerInterface_Destroy(apArg1);
            TESForm_RemoveFromDataStructures(value2);
            value2->vf65(0, 1);
            Object4* value14 = DAT_145a73d18;
            Object3* result11 = (Object3*)(TESObjectREFR_GetHandle(value2, &tmp2));
            if (result11->m0 != 0)
            {
                IDDQueueCollection_AddToQueue(&value14->m8, result11, DAT_145a73d30);
            }
            value17 = value14;
            value18 = (Object5*)value2;
        }
        Object6* sub = (Object6*)&value18->m20;
        long result13 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result13 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value22 = value17;
        value23 = value18;
    }
}
}   // namespace f4m_140d241c0

// @f4 0x140d242e0
// DeferredDeleter::Add   deferreddeleter.cpp:771
namespace f4m_140d242f0 {
extern void* DAT_145a73d18;
void DDQueueCollection_Add(void*, void*);

void DeferredDeleter_Add_2(void* apArg1)
{
    DDQueueCollection_Add(DAT_145a73d18, apArg1);
}
}   // namespace f4m_140d242f0

// @f4 0x140d24300
// DeferredDeleter::Add   deferreddeleter.cpp:779
namespace f4m_140d24310 {
struct Object
{
    uint64_t unknown000;
};

struct GlobalObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern GlobalObject* DAT_145a73d18;
extern uint64_t DAT_145a73d20;

void IDDQueueCollection_AddToQueue_2(uint8_t* field, Object* object, uint64_t value);

void DeferredDeleter_Add_3(Object* object)
{
    if (object->unknown000 == 0)
        return;
    IDDQueueCollection_AddToQueue_2(&DAT_145a73d18->unknown008, object, DAT_145a73d20);
}
}   // namespace f4m_140d24310

// @f4 0x140d24330
// DeferredDeleter::Add   deferreddeleter.cpp:787
namespace f4m_140d24340 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d38;
    extern void IDDQueueCollection_AddToQueue_3(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_4(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d38;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_3(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d24340

// @f4 0x140d24360
// DeferredDeleter::Add   deferreddeleter.cpp:795
namespace f4m_140d24370 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d48;
    extern void IDDQueueCollection_AddToQueue_4(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_5(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d48;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_4(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d24370

// @f4 0x140d24390
// DeferredDeleter::Add   deferreddeleter.cpp:803
namespace f4m_140d243a0 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d40;
    extern void IDDQueueCollection_AddToQueue_5(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_6(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d40;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_5(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d243a0

// @f4 0x140d243c0
// DeferredDeleter::Add   deferreddeleter.cpp:811
namespace f4m_140d243d0 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d50;
    extern void IDDQueueCollection_AddToQueue_6(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_7(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d50;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_6(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d243d0

// @f4 0x140d243f0
// DeferredDeleter::Add   deferreddeleter.cpp:819
namespace f4m_140d24400 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d58;
    extern void IDDQueueCollection_AddToQueue_7(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_8(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d58;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_7(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d24400

// @f4 0x140d24420
// DeferredDeleter::Add   deferreddeleter.cpp:827
namespace f4m_140d24430 {
struct FUN_140d24430_Target;
struct FUN_140d24430_Manager;

void DDQueueCollection_Add_2(FUN_140d24430_Manager* manager, FUN_140d24430_Target* target);

extern FUN_140d24430_Manager* DAT_145a73d18;

// Forwards the target to the global manager.
void DeferredDeleter_Add_9(FUN_140d24430_Target* target)
{
    DDQueueCollection_Add_2(DAT_145a73d18, target);
}
}   // namespace f4m_140d24430

// @f4 0x140d24440
// DeferredDeleter::Add   deferreddeleter.cpp:835
namespace f4m_140d24450 {
struct HandleList;

// Owner of a handle list stored after its first pointer-sized member.
struct HandleOwner
{
    void* header;
    HandleList* list;
};

extern HandleOwner* DAT_145a73d18;
extern void* DAT_145a73d68;

void IDDQueueCollection_AddToQueue_8(HandleList** list, void** entry, void* context);

// Hands a non-empty entry over to the global owner's list.
void DeferredDeleter_Add_10(void** entry)
{
    if (*entry)
        IDDQueueCollection_AddToQueue_8(&DAT_145a73d18->list, entry, DAT_145a73d68);
}
}   // namespace f4m_140d24450

// @f4 0x140d24470
// DeferredDeleter::Update   deferreddeleter.cpp:841
namespace f4m_140d24480 {
// src: PC_PDB_2019 0x140d24480
extern float DAT_14378abb0;       // per-frame deferred delete budget (ms)
extern const float DAT_142c49180; // 2.0f
extern float BSPrecisionTimer_fFrequencyMS;       // timer ticks per ms

class MemoryLevelManager
{
public:
    char pad00[0x11];
    bool bLowMemory; // +0x11
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BSPrecisionTimer { public: static __int64 GetTimer(); };

class IDDQueue
{
public:
    virtual ~IDDQueue();
    virtual bool Process_140d24480();   // slot 1
    virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void Flush_140d24480();     // slot 6
};

template <class T> class BSTArray_140d24480
{
public:
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

struct DDQueueCollection_140d24480
{
    void DDQueueCollection_SendQueueUpdates(); // `anonymous namespace'::DDQueueCollection::SendQueueUpdates
    char pad00[0x10];
    BSTArray_140d24480<IDDQueue*> QueuesA; // +0x10
};
extern DDQueueCollection_140d24480* DAT_145a73d18; // DDQueueCollection::pinstanceS

namespace DeferredDeleter {

void Update()
{
    float fBudget = DAT_14378abb0;
    if (BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory)
        fBudget *= DAT_142c49180;
    DDQueueCollection_140d24480* pCollection = DAT_145a73d18;
    pCollection->DDQueueCollection_SendQueueUpdates();
    __int64 iStart = BSPrecisionTimer::GetTimer();
    __int64 iBudget = (__int64)(BSPrecisionTimer_fFrequencyMS * fBudget);
    do
    {
        bool bMore = false;
        for (IDDQueue* pQueue : pCollection->QueuesA)
            bMore = pQueue->Process_140d24480() || bMore;
        if (!bMore)
            break;
    } while (BSPrecisionTimer::GetTimer() - iStart <= iBudget);
    for (IDDQueue* pQueue : pCollection->QueuesA)
        pQueue->Flush_140d24480();
}

}
}   // namespace f4m_140d24480

// @f4 0x140d24590
// DeferredDeleter::DeleteTempEffects   deferreddeleter.cpp:870
namespace f4m_140d245a0 {
extern char* DAT_145a73d48;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_DeleteTempEffects()
{
    char* value1 = DAT_145a73d48;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace f4m_140d245a0

// @f4 0x140d245c0
// DeferredDeleter::DeleteAll   deferreddeleter.cpp:876
namespace f4m_140d245d0 {
extern void* DAT_145a73d18;
void DDQueueCollection_DeleteAll(void*);

void DeferredDeleter_DeleteAll()
{
    DDQueueCollection_DeleteAll(DAT_145a73d18);
}
}   // namespace f4m_140d245d0

// @f4 0x140d245e0
// DeferredDeleter::EnableDeferredDeleter   deferreddeleter.cpp:883
namespace f4m_140d245f0 {
extern char* DAT_145a73d18;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_EnableDeferredDeleter(uint8_t arg0)
{
    char* value1 = DAT_145a73d18;
    *reinterpret_cast<uint8_t*>((value1 + 0x88)) = arg0;
}
}   // namespace f4m_140d245f0

// @f4 0x140d24600
// DeferredDeleter::HasItemsToDelete   deferreddeleter.cpp:892
namespace f4m_140d24610 {
// True when any object registered with the global manager (DAT_145a73d18, array at +0x10) answers true from its
// virtual slot 3. Real name unknown.

class Registered140d24610
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool IsActive();
};

struct Manager140d24610
{
    Registered140d24610** begin() { Registered140d24610** p = 0; if (size) p = items; return p; }
    Registered140d24610** end() { Registered140d24610** p = 0; if (size) p = items + size; return p; }

    char unk00[0x10];
    Registered140d24610** items;   // 10
    uint32_t capacity;             // 18
    uint32_t pad1c;                // 1c
    uint32_t size;                 // 20
};

extern Manager140d24610* DAT_145a73d18;

bool DeferredDeleter_HasItemsToDelete()
{
    Manager140d24610* manager = DAT_145a73d18;
    bool active = false;
    for (Registered140d24610** it = manager->begin(), **last = manager->end(); it != last; ++it) {
        active = (*it)->IsActive();
        if (active)
            break;
    }
    return active;
}
}   // namespace f4m_140d24610

// @f4 0x140d246b0
// DeferredDeleter::Initialize   deferreddeleter.cpp:912
namespace f4m_140d246c0 {
char* DDQueueCollection_ctor(char*);
char* CleanupQueue_ctor(char*);
char* CleanupQueue_ctor_2(char*);
char* CleanupQueue_ctor_3(char*);
char* CleanupQueue_ctor_4(char*);
char* CleanupQueue_ctor_5(char*);
char* CleanupQueue_ctor_6(char*);
char* CleanupQueue_ctor_7(char*);
char* CleanupQueue_ctor_8(char*);
char* CleanupQueue_ctor_9(char*);
char* CleanupQueue_ctor_10(char*);
extern char DAT_145a73d70[];
extern char DAT_145a73e00[];
extern char DAT_145a74d80[];
extern char DAT_145a75d00[];
extern char DAT_145a89e00[];
extern char DAT_145a8ad80[];
extern char DAT_145a8bd00[];
extern char DAT_145aa0a80[];
extern char DAT_145aa1a00[];
extern char DAT_145aa2980[];
extern char DAT_145aa3400[];
extern char* DAT_145a73d18;
extern char* DAT_145a73d20;
extern char* DAT_145a73d28;
extern char* DAT_145a73d30;
extern char* DAT_145a73d38;
extern char* DAT_145a73d40;
extern char* DAT_145a73d48;
extern char* DAT_145a73d50;
extern char* DAT_145a73d58;
extern char* DAT_145a73d60;
extern char* DAT_145a73d68;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_Initialize()
{
    char* value1 = DAT_145a73d18;
    if (value1 == 0) {
        char* result2 = DDQueueCollection_ctor(DAT_145a73d70);
        DAT_145a73d18 = result2;
    }
    char* value3 = DAT_145a73d20;
    if (value3 == 0) {
        char* result4 = CleanupQueue_ctor(DAT_145a73e00);
        DAT_145a73d20 = result4;
    }
    char* value5 = DAT_145a73d28;
    if (value5 == 0) {
        char* result6 = CleanupQueue_ctor_2(DAT_145a74d80);
        DAT_145a73d28 = result6;
    }
    char* value7 = DAT_145a73d30;
    if (value7 == 0) {
        char* result8 = CleanupQueue_ctor_3(DAT_145a75d00);
        DAT_145a73d30 = result8;
    }
    char* value9 = DAT_145a73d38;
    if (value9 == 0) {
        char* result10 = CleanupQueue_ctor_4(DAT_145a89e00);
        DAT_145a73d38 = result10;
    }
    char* value11 = DAT_145a73d40;
    if (value11 == 0) {
        char* result12 = CleanupQueue_ctor_5(DAT_145a8ad80);
        DAT_145a73d40 = result12;
    }
    char* value13 = DAT_145a73d48;
    if (value13 == 0) {
        char* result14 = CleanupQueue_ctor_6(DAT_145a8bd00);
        DAT_145a73d48 = result14;
    }
    char* value15 = DAT_145a73d50;
    if (value15 == 0) {
        char* result16 = CleanupQueue_ctor_7(DAT_145aa0a80);
        DAT_145a73d50 = result16;
    }
    char* value17 = DAT_145a73d58;
    if (value17 == 0) {
        char* result18 = CleanupQueue_ctor_8(DAT_145aa1a00);
        DAT_145a73d58 = result18;
    }
    char* value19 = DAT_145a73d60;
    if (value19 == 0) {
        char* result20 = CleanupQueue_ctor_9(DAT_145aa2980);
        DAT_145a73d60 = result20;
    }
    char* value21 = DAT_145a73d68;
    if (value21 == 0) {
        char* result22 = CleanupQueue_ctor_10(DAT_145aa3400);
        DAT_145a73d68 = result22;
    }
}
}   // namespace f4m_140d246c0

// @f4 0x140d24800
// DeferredDeleter::Shutdown   deferreddeleter.cpp:928
namespace f4m_140d24810 {
extern char* DAT_145a73d18;
extern char* DAT_145a73d20;
extern char* DAT_145a73d28;
extern char* DAT_145a73d30;
extern char* DAT_145a73d38;
extern char* DAT_145a73d40;
extern char* DAT_145a73d48;
extern char* DAT_145a73d50;
extern char* DAT_145a73d58;
extern char* DAT_145a73d60;
extern char* DAT_145a73d68;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_Shutdown()
{
    char* value1 = DAT_145a73d20;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 0);
        DAT_145a73d20 = 0;
    }
    char* value4 = DAT_145a73d28;
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 0);
        DAT_145a73d28 = 0;
    }
    char* value7 = DAT_145a73d30;
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value7))[0](value7, 0);
        DAT_145a73d30 = 0;
    }
    char* value10 = DAT_145a73d38;
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>(value10);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value10))[0](value10, 0);
        DAT_145a73d38 = 0;
    }
    char* value13 = DAT_145a73d40;
    if (value13 != 0) {
        char* value14 = *reinterpret_cast<char**>(value13);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value13))[0](value13, 0);
        DAT_145a73d40 = 0;
    }
    char* value16 = DAT_145a73d48;
    if (value16 != 0) {
        char* value17 = *reinterpret_cast<char**>(value16);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value16))[0](value16, 0);
        DAT_145a73d48 = 0;
    }
    char* value19 = DAT_145a73d50;
    if (value19 != 0) {
        char* value20 = *reinterpret_cast<char**>(value19);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value19))[0](value19, 0);
        DAT_145a73d50 = 0;
    }
    char* value22 = DAT_145a73d58;
    if (value22 != 0) {
        char* value23 = *reinterpret_cast<char**>(value22);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value22))[0](value22, 0);
        DAT_145a73d58 = 0;
    }
    char* value25 = DAT_145a73d60;
    if (value25 != 0) {
        char* value26 = *reinterpret_cast<char**>(value25);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value25))[0](value25, 0);
        DAT_145a73d60 = 0;
    }
    char* value28 = DAT_145a73d68;
    if (value28 != 0) {
        char* value29 = *reinterpret_cast<char**>(value28);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value28))[0](value28, 0);
        DAT_145a73d68 = 0;
    }
    char* value31 = DAT_145a73d18;
    if (value31 != 0) {
        char* value32 = *reinterpret_cast<char**>(value31);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value31))[0](value31, 0);
        DAT_145a73d18 = 0;
    }
}
}   // namespace f4m_140d24810

// @f4 0x140d24940
// DeferredDeleter::RegisterForPositionPlayer   deferreddeleter.cpp:945
namespace f4m_140d24950 {
extern void* DAT_145a73d18;
void BSTEventSource_RegisterSink(void*, void*);

void DeferredDeleter_RegisterForPositionPlayer(void* apArg1)
{
    BSTEventSource_RegisterSink(apArg1, DAT_145a73d18);
}
}   // namespace f4m_140d24950

// @f4 0x140d24960
// `anonymous namespace'::ReferenceIsPersistent   deferreddeleter.cpp:291
namespace f4m_140d24970 {
struct Type_1458cf080;

struct Type_1458cf080
{
	char pad00[0x100d];
	unsigned char u100d;
};

extern Type_1458cf080* DAT_1458cf080;
unsigned char TESObjectREFR_GetRefPersists();

unsigned char ReferenceIsPersistent_f()
{
	unsigned char r0 = TESObjectREFR_GetRefPersists();
	if ((unsigned char)r0)
	{
	Type_1458cf080* v0 = DAT_1458cf080;
	if (v0)
	{
	if (!v0->u100d)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140d24970

// @f4 0x140d249c0
// `anonymous namespace'::DDQueueCollection::Add   deferreddeleter.cpp:558
namespace f4m_140d249d0 {
extern __declspec(thread) int32_t etMemContextS;

class TESBoundObject : public TESForm
{
};

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* apForm);
};

extern TESDataHandler* DAT_1458cf080;

struct MemoryContextGuard
{
    int32_t iPrevious;

    void Enter(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave()
    {
        etMemContextS = iPrevious;
    }
};

namespace BSTLocklessQueue
{
    template <class T, uint32_t SIZE, uint32_t UNKNOWN>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Pop();
        uint64_t aStorage[SIZE * 2];
    };
}

template <class T>
class OverflowList
{
public:
    T* PushFront();
};

template <class T, int SIZE>
class QueueWithOverflow
{
public:
    void Push(const T& arItem)
    {
        T* pSlot = FreeQueue.Pop();
        if (pSlot)
        {
            *pSlot = arItem;
            ActiveQueue.Add(pSlot);
            return;
        }
        BSAutoLock<BSSpinLock> lock(OverflowLock);
        T* pOverflow = Overflow.PushFront();
        if (pOverflow)
        {
            *pOverflow = arItem;
        }
    }

    T aItems[SIZE];
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> ActiveQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> FreeQueue;
    BSSpinLock OverflowLock;
    OverflowList<T> Overflow;
};

class CleanupQueueBaseObject
{
public:
    void* pVftable;
    void* pSingletonBase;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    QueueWithOverflow<TESBoundObject*, 64> ItemQueue;
};

extern CleanupQueueBaseObject* DAT_145a73d28;

class IDDQueueCollection
{
public:
    virtual bool QueueingEnabled() const = 0;
};

class PositionPlayerEventSink
{
public:
    virtual ~PositionPlayerEventSink();
};

namespace
{
    class DDQueueCollection : public PositionPlayerEventSink, public IDDQueueCollection
    {
    public:
        void Add(TESBoundObject* apObject);
    };
}

// src: PC_PDB_2019 0x140d249d0
void DDQueueCollection::Add(TESBoundObject* apObject)
{
    if (apObject)
    {
        CleanupQueueBaseObject* pQueue = DAT_145a73d28;
        if (QueueingEnabled())
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            pQueue->ItemQueue.Push(apObject);
            guard.Leave();
        }
        else
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            DAT_1458cf080->ReleaseForm(apObject);
            delete apObject;
            guard.Leave();
        }
    }
}
}   // namespace f4m_140d249d0

// @f4 0x140d24c40
// `anonymous namespace'::DDQueueCollection::PumpAllQueues   deferreddeleter.cpp:630
namespace f4m_140d24c50 {
class Element
{
public:
    virtual bool unknown000();
    virtual bool unknown008();
};

class Container
{
public:
    bool DDQueueCollection_PumpAllQueues();

    uint8_t unknown000[0x10];
    Element** items;
    uint8_t unknown018[0x8];
    uint32_t count;
    uint8_t unknown024[0x4];
};

bool Container::DDQueueCollection_PumpAllQueues()
{
    bool result = false;
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item->unknown008() || result)
            result = true;
    }
    return result;
}
}   // namespace f4m_140d24c50

// @f4 0x140d24cb0
// `anonymous namespace'::DDQueueCollection::DeleteAll   deferreddeleter.cpp:658
namespace f4m_140d24cc0 {
class DeferredQueue
{
public:
    virtual void Slot0();
    virtual bool Process();     // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Delete();      // 0x30
};

namespace {

class DDQueueCollection
{
public:
    void DeleteAll();

    char pad00[0x10];
    DeferredQueue** data;       // 0x10
    uint32_t capacity;          // 0x18
    uint32_t pad1c;
    uint32_t size;              // 0x20
};

// src: PC_PDB_2019 0x140d24cc0
void DDQueueCollection::DeleteAll()
{
    bool pending;
    do
    {
        pending = false;
        DeferredQueue** it = size == 0 ? 0 : data;
        DeferredQueue** last = size == 0 ? 0 : data + size;
        for (; it != last; ++it)
        {
            pending = (*it)->Process() || pending;
        }
    } while (pending);

    DeferredQueue** it = size == 0 ? 0 : data;
    DeferredQueue** last = size == 0 ? 0 : data + size;
    for (; it != last; ++it)
        (*it)->Delete();
}

}
}   // namespace f4m_140d24cc0

// @f4 0x140d24d70
// `anonymous namespace'::DDQueueCollection::DeleteAllTempEffects   deferreddeleter.cpp:669
namespace f4m_140d24d80 {
extern char* DAT_145a73d48;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DDQueueCollection_DeleteAllTempEffects()
{
    char* value1 = DAT_145a73d48;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace f4m_140d24d80

// @f4 0x140d24da0
// `anonymous namespace'::DDQueueCollection::HasItemsToDelete   deferreddeleter.cpp:677
namespace f4m_140d24db0 {
// src: PDB 1.10.155
class IGCQueue
{
public:
	virtual ~IGCQueue();
	virtual bool PumpQueue();
	virtual const char* GetName();
	virtual bool HasItems();
};

// src: PDB 1.10.155
template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase
{
	T* data() const { return static_cast<T*>(Allocator::data); }
	uint32_t size() const { return BSTArrayBase::size; }
	bool empty() const { return size() == 0; }
	T* begin() const { return empty() ? nullptr : data(); }
	T* end() const { return empty() ? nullptr : data() + size(); }
};

// src: PDB 1.10.155
struct IDDQueueCollection
{
	void* vftable;
	BSTArray<IGCQueue*> QueuesToPumpA;
};

// src: PDB 1.10.155
struct DDQueueCollection
{
	void* pStatusEventSource;           // 0x00  BSTEventSource<DeferredDeleter::QueueStatusEvent>
	IDDQueueCollection queueCollection; // 0x08
	bool bDefferedDeleteEnabled;        // 0x28

	bool HasItemsToDelete() const;      // src: PC_PDB_2019 0x140d24db0
};

// True when any queue the collection pumps still holds work.
bool DDQueueCollection::HasItemsToDelete() const
{
	const BSTArray<IGCQueue*>& queues = queueCollection.QueuesToPumpA;
	IGCQueue** pBuffer = queues.begin();
	IGCQueue** pEnd = queues.end();

	bool bHasItems = false;
	while (pBuffer != pEnd)
	{
		bHasItems = (*pBuffer)->HasItems();
		if (bHasItems)
			break;
		++pBuffer;
	}

	return bHasItems;
}
}   // namespace f4m_140d24db0

// @f4 0x140d24e10
// `anonymous namespace'::DDQueueCollection::PostCleanupAllQueues   deferreddeleter.cpp:638
namespace f4m_140d24e20 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
};

class Object
{
public:
    uint8_t unknown000[0x10];
    Element** elements;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void DDQueueCollection_PostCleanupAllQueues(Object* object)
{
    Element** current = object->count == 0 ? 0 : object->elements;
    Element** end = object->count == 0 ? 0 : object->elements + object->count;
    for (; current != end; ++current)
        (*current)->unknown030();
}
}   // namespace f4m_140d24e20

// @f4 0x140d24f70
// `anonymous namespace'::DDQueueCollection::ProcessEvent   deferreddeleter.cpp:696
namespace f4m_140d24f80 {
void DDQueueCollection_DeleteAll();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DDQueueCollection_ProcessEvent(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 == 3) {
        DDQueueCollection_DeleteAll();
    }
    return 0;
}
}   // namespace f4m_140d24f80

// @f4 0x140d24fa0
// <lambda_aa039f3fba7edb112c3a54390c6129ab>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d24fb0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aa039f3f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d24fb0

// @f4 0x140d25020
// <lambda_e8cc98c1993ed710c6ef0b3b2d8a563e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d25030 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e8cc98c1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d25030

// @f4 0x140d250b0
// <lambda_97444ade7cba9442b473cbde7391cb17>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d250c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_97444ade_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d250c0

// @f4 0x140d25100
// <lambda_97444ade7cba9442b473cbde7391cb17>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d25110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_97444ade(ManagedObject* const& object)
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
}   // namespace f4m_140d25110

// @f4 0x140d25180
// <lambda_a92efc63d74a460bc578abf73f48cb85>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d25190 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a92efc63_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d25190

// @f4 0x140d251a0
// <lambda_a92efc63d74a460bc578abf73f48cb85>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d251b0 {
struct Registry;
struct EntryHandle;

extern Registry* DAT_1438ccfd8;

bool BSResource_EntryDB_Force(Registry* registry, EntryHandle* entry);

// Passes the entry to the global registry and always reports success.
bool lambda_a92efc63(EntryHandle* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140d251b0

// @f4 0x140d25230
// IDDQueueCollection::AddToQueue<TESBoundObject *,CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy> >   ideferreddeleter.h:479
namespace f4m_140d25240 {
void CleanupQueue_CleanupNow(char*, char*);
void QueueWithOverflow_Push(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_9(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_Push((arg2 + 0x80), arg1);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow(arg2, arg1);
}
}   // namespace f4m_140d25240

// @f4 0x140d252c0
// IDDQueueCollection::AddToQueue<MuzzleFlash const *,CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy> >   ideferreddeleter.h:479
namespace f4m_140d252d0 {
void CleanupQueue_CleanupNow_2(char*, char*);
void QueueWithOverflow_Push_2(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_10(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_Push_2((arg2 + 0x80), arg1);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_2(arg2, arg1);
}
}   // namespace f4m_140d252d0

// @f4 0x140d25350
// IDDQueueCollection::AddToQueue<MovieResource,CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPo   ideferreddeleter.h:479
namespace f4m_140d25360 {
void CleanupQueue_CleanupNow_3(char*, char*);
void QueueWithOverflow_Push_3(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_8(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x46;
        QueueWithOverflow_Push_3((arg2 + 0x80), arg1);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_3(arg2, arg1);
}
}   // namespace f4m_140d25360

// @f4 0x140d253e0
// IDDQueueCollection::AddToQueue<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb   ideferreddeleter.h:479
namespace f4m_140d253f0 {
void CleanupQueue_CleanupNow_4(char*, char*);
void QueueWithOverflow_Push_4(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_Push_4((arg2 + 0xF00), arg1);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_4(arg2, arg1);
}
}   // namespace f4m_140d253f0

// @f4 0x140d25510
// IDDQueueCollection::AddToQueue<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNoth   ideferreddeleter.h:479
namespace f4m_140d25520 {
void CleanupQueue_CleanupNow_5(char*, char*);
void QueueWithOverflow_Push_5(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_5(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_Push_5((arg2 + 0x80), arg1);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_5(arg2, arg1);
}
}   // namespace f4m_140d25520

// @f4 0x140d25640
// IDDQueueCollection::AddToQueue<NiPointer<BSTempEffect>,CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>   ideferreddeleter.h:479
namespace f4m_140d25650 {
// The per-thread flag this routine briefly raises (TLS offset 0x9C0).  src: reasoned name
extern "C" __declspec(thread) uint32_t g_146a8c9c0;

extern "C" void QueueWithOverflow_Push_6(void* pSlot, void* pValue);
extern "C" void CleanupQueue_CleanupNow_6(void* pTarget, void* pValue);

// The object whose virtual check gates the dispatch.  src: reasoned name
class CheckedObject
{
public:
    virtual bool Check();  // 0x00
};

// The dispatch target: the payload slot sits at +0x880.  src: reasoned name
struct DispatchTarget
{
    uint8_t m_uiUnk000[0x880];
    uint8_t m_uiSlot880[0x10];
};

// Checks the object; when it passes, hands the value to the target's slot with the
// per-thread flag raised, otherwise hands it over through the fallback routine.
// src: reasoned name
void DispatchValue(CheckedObject* pChecked, void* pValue, DispatchTarget* pTarget)
{
    if (pChecked->Check())
    {
        uint32_t uiSaved = g_146a8c9c0;
        g_146a8c9c0 = 0x56;
        QueueWithOverflow_Push_6(&pTarget->m_uiSlot880, pValue);
        g_146a8c9c0 = uiSaved;
        return;
    }

    CleanupQueue_CleanupNow_6(pTarget, pValue);
}
}   // namespace f4m_140d25650

// @f4 0x140d25840
// IDDQueueCollection::DeleteAllFromQueue<CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy> >   ideferreddeleter.h:492
namespace f4m_140d25850 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_DeleteAllFromQueue(char* arg0, char* arg1)
{
    for (;;) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[1](arg1);
        if (result2 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace f4m_140d25850

// @f4 0x140d25870
// Find<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,ArrayEqualFunctor<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTEventSink<DeferredDeleter::QueueStatusEvent> *>,BSTArrayHeapAllocator,BSTE   bstarrayalg.h:197
namespace f4m_140d25880 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Find_f(void* const& item, uint32_t start) const;
};

// Returns the index of the first slot at or after start that holds item, or -1.
uint32_t PointerArray::Find_f(void* const& item, uint32_t start) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = start; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void* const*>(data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140d25880

// @f4 0x140d258c0
// Find<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator,BSTEventSink<DeferredDeleter::QueueStatusEvent> *>   bstarrayalg.h:220
namespace f4m_140d258d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d258d0

// @f4 0x140d25910
// IsInArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,ArrayEqualFunctor<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTEventSink<DeferredDeleter::QueueStatusEvent> *>,BSTArrayHeapAllocator   bstarrayalg.h:305
namespace f4m_140d25920 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTEventSink<DeferredDeleter::QueueStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkDeferredDeleter_QueueStatusEvent* a, const BSTEventSinkDeferredDeleter_QueueStatusEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& array, BSTEventSinkDeferredDeleter_QueueStatusEvent*& key, BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d25920

// @f4 0x140d25970
// IsInArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator,BSTEventSink<DeferredDeleter::QueueStatusEvent> *>   bstarrayalg.h:310
namespace f4m_140d25980 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& array, BSTEventSinkDeferredDeleter_QueueStatusEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d25980

// @f4 0x140d259d0
// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d259e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d259e0

// @f4 0x140d259f0
// BSTArray<IGCQueue *,BSTArrayHeapAllocator>::BSTArray<IGCQueue *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d25a00 {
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
}   // namespace f4m_140d25a00

// @f4 0x140d25a50
// BSTEventSource<DeferredDeleter::QueueStatusEvent>::BSTEventSource<DeferredDeleter::QueueStatusEvent>   bstevent.h:126
namespace f4m_140d25a60 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D25A60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D25A60();
};

// Starts unlocked with empty lists.
LockedLists140D25A60::LockedLists140D25A60() : flag(false)
{
}
}   // namespace f4m_140d25a60

// @f4 0x140d26100
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanu   ideferreddeleter.h:513
namespace f4m_140d26110 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b6c8;   // CleanupQueue vftable
extern void* DAT_145a73d38;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_4();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_4()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d38 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b6c8;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26110

// @f4 0x140d261b0
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCl   ideferreddeleter.h:513
namespace f4m_140d261c0 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b5e8;   // CleanupQueue vftable
extern void* DAT_145a73d20;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_2(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_2(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d20 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b5e8;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d261c0

// @f4 0x140d26260
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::BaseObjectQueueP   ideferreddeleter.h:513
namespace f4m_140d26270 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b628;   // CleanupQueue vftable
extern void* DAT_145a73d28;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_3(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_3(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_2();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_2()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d28 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b628;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26270

// @f4 0x140d26310
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCl   ideferreddeleter.h:513
namespace f4m_140d26320 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b708;   // CleanupQueue vftable
extern void* DAT_145a73d40;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_4(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_4(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_5();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_5()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d40 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b708;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26320

// @f4 0x140d263c0
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoN   ideferreddeleter.h:513
namespace f4m_140d263d0 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b7e8;   // CleanupQueue vftable
extern void* DAT_145a73d58;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_5(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_5(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_8();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_8()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d58 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b7e8;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d263d0

// @f4 0x140d26470
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::CleanupQueue<`anonymous namespace'::Mo   ideferreddeleter.h:513
namespace f4m_140d26480 {
// CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
// QueuePostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

struct MovieResource;
class IDDQueueCollection;

extern void* DAT_145a73d68;                       // BSTSingletonSDM<CleanupQueue<MovieResource...>>::pinstanceS
extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

void IDDQueueCollection_RegisterQueue(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x580];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d68 = static_cast<T*>(this); }
};

namespace
{
    struct MovieResourceQueuePolicy
    {
        typedef MovieResource ItemType;
    };

    template <class POLICY>
    class MovieResourceCleanupPolicy
    {
    };

    // Items whose cleanup must wait are parked in a second queue.
    template <class POLICY>
    class QueuePostCleanupPolicy
    {
    public:
        QueueWithOverflow<typename POLICY::ItemType, 4> PendingQueue;
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 4> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26480
template <>
CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
             QueuePostCleanupPolicy>::CleanupQueue()
{
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
}
}   // namespace f4m_140d26480

// @f4 0x140d26560
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePol   ideferreddeleter.h:513
namespace f4m_140d26570 {

// CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class MuzzleFlash;
class IDDQueueCollection;

extern void* DAT_145a73d60;                       // BSTSingletonSDM<CleanupQueue<MuzzleFlash...>>::pinstanceS
extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

void IDDQueueCollection_RegisterQueue(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x900];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d60 = static_cast<T*>(this); }
};

namespace
{
    struct MuzzleFlashQueuePolicy
    {
        typedef const MuzzleFlash* ItemType;
    };

    template <class POLICY>
    class PointerCleanupPolicy
    {
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY>
class DoNothingPostCleanupPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 32> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26570
template <>
CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::CleanupQueue()
{
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
}
}   // namespace f4m_140d26570

// @f4 0x140d26610
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothing   ideferreddeleter.h:513
namespace f4m_140d26620 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b7a8;   // CleanupQueue vftable
extern void* DAT_145a73d50;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_6(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_6(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_7();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_7()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d50 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b7a8;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26620

// @f4 0x140d266c0
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::CleanupQueue<`anonymo   ideferreddeleter.h:513
namespace f4m_140d266d0 {
// src: PC_PDB_2019 0x140d266d0
extern char DAT_142d3b428;
extern char DAT_142d3b688;
extern char DAT_142d3b678;
extern void* DAT_145a73d30;
extern void* DAT_145a73d10;

extern "C" void* BSTLocklessQueue_ObjQueueBase_ctor_7(void* self);
extern "C" void ProcessQueuePolicyBase_ctor(void* self);
extern "C" void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

// The two-word header of a queue policy. The count is published to other
// threads, so the pair is also read as a single word.
typedef volatile uint64_t QueueHeaderBits;

struct QueueHeader {
    uint32_t owner;
    volatile uint32_t count;
};

// The head node kept by each policy: the item link points at itself while the
// queue is empty, and the slots behind it start cleared.
struct QueueNode {
    void* item;
    void* next;
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    uint32_t count;
};

// Fields of the cleanup queue that this constructor initialises. src: PC_PDB_2019
struct CleanupQueue {
    void* vptr;
    void* singletonBase;
    char pad[0x70];
    char itemQueue[0xd00];
    QueueHeader cleanupHeader;
    QueueNode cleanupNode;
    char gap[0xe80 - 0xd88 - sizeof(QueueNode)];
    void* processVptr;
    char gap2[0x13380 - 0xe88];
    char postQueue[0xd00];
    QueueHeader postHeader;
    QueueNode postNode;
};

void* CleanupQueue_ctor_3(void* self)
{
    int zero = 0;
    *(void**)self = &DAT_142d3b428;

    void* p = (char*)self + 8;
    if (p) {
        DAT_145a73d30 = (char*)p - 8;
    } else {
        DAT_145a73d30 = (void*)zero;
    }

    void* rcx = (char*)self - (-0x80);
    *(void**)((char*)rcx - 0x80) = &DAT_142d3b688;

    BSTLocklessQueue_ObjQueueBase_ctor_7(rcx);

    QueueHeader* header = (QueueHeader*)((char*)self + 0xd80);
    header->owner = zero;
    header->count = zero;
    uint64_t bits = *(QueueHeaderBits*)header;
    (void)bits;

    void* node = (char*)self + 0xd88;
    *(void**)node = (void*)zero;
    *(void**)((char*)node + 8) = node;
    *(void**)((char*)node + 0x10) = (void*)zero;
    *(void**)((char*)node + 0x18) = (void*)zero;
    *(void**)((char*)node + 0x20) = (void*)zero;
    *(void**)((char*)node + 0x28) = (void*)zero;
    *(int*)((char*)node + 0x30) = zero;

    ProcessQueuePolicyBase_ctor((char*)self + 0xe80);
    *(void**)((char*)self + 0xe80) = &DAT_142d3b678;

    BSTLocklessQueue_ObjQueueBase_ctor_7((char*)self + 0x13380);

    QueueHeader* postHeader = (QueueHeader*)((char*)self + 0x14080);
    postHeader->owner = zero;
    postHeader->count = zero;
    bits = *(QueueHeaderBits*)postHeader;
    (void)bits;

    void* node2 = (char*)self + 0x14088;
    *(void**)node2 = (void*)zero;
    *(void**)((char*)node2 + 8) = node2;
    *(void**)((char*)node2 + 0x10) = (void*)zero;
    *(void**)((char*)node2 + 0x18) = (void*)zero;
    *(void**)((char*)node2 + 0x20) = (void*)zero;
    *(void**)((char*)node2 + 0x28) = (void*)zero;
    *(int*)((char*)node2 + 0x30) = zero;

    void* collection = DAT_145a73d10;
    if (collection) {
        IDDQueueCollection_RegisterQueue(collection, self);
    }
    return self;
}
}   // namespace f4m_140d266d0

// @f4 0x140d268f0
// BSTLocklessQueue::ObjMultiProdCons<TESBoundObject *,64,0>::ObjMultiProdCons<TESBoundObject *,64,0>
namespace f4m_140d26900 {
void BSTLocklessQueue_ObjQueueBase_ctor_3(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_140d26900

// @f4 0x140d26910
// BSTLocklessQueue::ObjMultiProdCons<MuzzleFlash const *,32,0>::ObjMultiProdCons<MuzzleFlash const *,32,0>
namespace f4m_140d26920 {
void BSTLocklessQueue_ObjQueueBase_ctor_8(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_8(apThis);
	return apThis;
}
}   // namespace f4m_140d26920

// @f4 0x140d26930
// BSTLocklessQueue::ObjMultiProdCons<MovieResource,4,0>::ObjMultiProdCons<MovieResource,4,0>
namespace f4m_140d26940 {
void BSTLocklessQueue_ObjQueueBase_ctor_9(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_3(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_9(apThis);
	return apThis;
}
}   // namespace f4m_140d26940

// @f4 0x140d26950
// BSTLocklessQueue::ObjMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64,0>::ObjMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64,0>
namespace f4m_140d26960 {
void BSTLocklessQueue_ObjQueueBase_ctor_7(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_4(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_7(apThis);
	return apThis;
}
}   // namespace f4m_140d26960

// @f4 0x140d26970
// BSTLocklessQueue::ObjMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048,0>::ObjMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048,0>
namespace f4m_140d26980 {
void BSTLocklessQueue_ObjQueueBase_ctor_10(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_5(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_10(apThis);
	return apThis;
}
}   // namespace f4m_140d26980

// @f4 0x140d26990
// BSTLocklessQueue::ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64,0>::ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRef
namespace f4m_140d269a0 {
void BSTLocklessQueue_ObjQueueBase_ctor_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_6(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140d269a0

// @f4 0x140d269b0
// BSTLocklessQueue::ObjMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>::ObjMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>
namespace f4m_140d269c0 {
void BSTLocklessQueue_ObjQueueBase_ctor_4(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_7(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_140d269c0

// @f4 0x140d269d0
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<BSCloneReserver>,64,0>::ObjMultiProdCons<NiPointer<BSCloneReserver>,64,0>
namespace f4m_140d269e0 {
void BSTLocklessQueue_ObjQueueBase_ctor_5(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_8(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_5(apThis);
	return apThis;
}
}   // namespace f4m_140d269e0

// @f4 0x140d269f0
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<BSTempEffect>,16,0>::ObjMultiProdCons<NiPointer<BSTempEffect>,16,0>
namespace f4m_140d26a00 {
void BSTLocklessQueue_ObjQueueBase_ctor_11(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_9(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_11(apThis);
	return apThis;
}
}   // namespace f4m_140d26a00

// @f4 0x140d26a10
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<BSTempEffect>,2048,0>::ObjMultiProdCons<NiPointer<BSTempEffect>,2048,0>
namespace f4m_140d26a20 {
void BSTLocklessQueue_ObjQueueBase_ctor_12(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_10(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_12(apThis);
	return apThis;
}
}   // namespace f4m_140d26a20

// @f4 0x140d26a30
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<NiAVObject>,64,0>::ObjMultiProdCons<NiPointer<NiAVObject>,64,0>
namespace f4m_140d26a40 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_11(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140d26a40

// @f4 0x140d26a50
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<QueuedFile>,64,0>::ObjMultiProdCons<NiPointer<QueuedFile>,64,0>
namespace f4m_140d26a60 {
void BSTLocklessQueue_ObjQueueBase_ctor_6();

void *BSTLocklessQueue_ObjMultiProdCons_ctor_12(void *object) {
  BSTLocklessQueue_ObjQueueBase_ctor_6();
  return object;
}
}   // namespace f4m_140d26a60

// @f4 0x140d26a70
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>,TESBoundObject *,64,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>,TESBoundObject   bstlocklessqueue.h:386
namespace f4m_140d26a80 {
class TESBoundObject;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26a80
template <>
ObjQueueBase<
    PtrMultiProdCons<TESBoundObject*, 128, 0>,
    TESBoundObject*,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d26a80

// @f4 0x140d26c50
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>,MuzzleFlash const *,32,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>,MuzzleF   bstlocklessqueue.h:386
namespace f4m_140d26c60 {
class MuzzleFlash;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26c60
template <>
ObjQueueBase<
    PtrMultiProdCons<const MuzzleFlash*, 64, 0>,
    const MuzzleFlash*,
    32,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 32; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d26c60

// @f4 0x140d26e30
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>,MovieResource,4,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>,MovieResource,4,0>   bstlocklessqueue.h:386
namespace f4m_140d26e40 {
struct CleanupEntry {
    void* resource;
    unsigned state;
    CleanupEntry() : resource(0), state(0) {}
};
// The four queue positions occupy separate 128-byte regions.
struct CleanupPointerRing {
    __declspec(align(128)) CleanupEntry* items[8];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    CleanupPointerRing() {
        memset(items, 0, sizeof(items));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};
struct CleanupEntryQueue {
    CleanupEntry entries[4];
    CleanupPointerRing queued, free;
    CleanupEntryQueue();
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add(CleanupPointerRing*, CleanupEntry*);
CleanupEntryQueue::CleanupEntryQueue() {
    for (unsigned i = 0; i < 4; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &entries[i]);
}
}   // namespace f4m_140d26e40

// @f4 0x140d27040
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048   bstlocklessqueue.h:386
namespace f4m_140d27050 {
class TESObjectREFR;
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiBits(0) {}
    uint32_t m_uiBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27050
template <>
ObjQueueBase<
    PtrMultiProdCons<BSPointerHandle<TESObjectREFR>, 4096, 0>,
    BSPointerHandle<TESObjectREFR>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27050

// @f4 0x140d27210
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64,0>   bstlocklessqueue.h:386
namespace f4m_140d27220 {
struct ReferenceQueueItem {
    unsigned int handle;

    ReferenceQueueItem() : handle(0) {}
};

struct ReferencePointerQueue {
    ReferenceQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    ReferencePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_2(ReferencePointerQueue* queue, ReferenceQueueItem* item);

// src: Reasoned from the ReferenceQueuePolicy caller and the BSTLocklessQueue object layout.
struct ReferenceObjectQueue {
    ReferenceQueueItem data[64];
    ReferencePointerQueue queued;
    ReferencePointerQueue free;

    ReferenceObjectQueue();
};

ReferenceObjectQueue::ReferenceObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_2(&free, &data[i]);
}
}   // namespace f4m_140d27220

// @f4 0x140d27420
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPoint   bstlocklessqueue.h:386
namespace f4m_140d27430 {
class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    T* _p;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27430
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager>, 128, 0>,
    BSTSmartPointer<BSAnimationGraphManager>,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27430

// @f4 0x140d27630
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>::   bstlocklessqueue.h:386
namespace f4m_140d27640 {
struct BipedAnimQueueItem {
    void* object;

    BipedAnimQueueItem() : object(0) {}
};

struct BipedAnimPointerQueue {
    BipedAnimQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BipedAnimPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_3(BipedAnimPointerQueue* queue, BipedAnimQueueItem* item);

// src: Reasoned from the BipedAnimQueuePolicy caller and the BSTLocklessQueue object layout.
struct BipedAnimObjectQueue {
    BipedAnimQueueItem data[64];
    BipedAnimPointerQueue queued;
    BipedAnimPointerQueue free;

    BipedAnimObjectQueue();
};

BipedAnimObjectQueue::BipedAnimObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_3(&free, &data[i]);
}
}   // namespace f4m_140d27640

// @f4 0x140d27840
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>,NiPointer<BSCloneReserver>,64,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneR   bstlocklessqueue.h:386
namespace f4m_140d27850 {
struct CloneReserverQueueItem {
    void* object;

    CloneReserverQueueItem() : object(0) {}
};

struct CloneReserverPointerQueue {
    CloneReserverQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    CloneReserverPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_4(CloneReserverPointerQueue* queue, CloneReserverQueueItem* item);

// src: Reasoned from the CloneReserverQueuePolicy caller and the BSTLocklessQueue object layout.
struct CloneReserverObjectQueue {
    CloneReserverQueueItem data[64];
    CloneReserverPointerQueue queued;
    CloneReserverPointerQueue free;

    CloneReserverObjectQueue();
};

CloneReserverObjectQueue::CloneReserverObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_4(&free, &data[i]);
}
}   // namespace f4m_140d27850

// @f4 0x140d27a50
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffec   bstlocklessqueue.h:386
namespace f4m_140d27a60 {
class BSTempEffect;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27a60
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 4096, 0>,
    NiPointer<BSTempEffect>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27a60

// @f4 0x140d27c20
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>,NiPointer<BSTempEffect>,16,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,3   bstlocklessqueue.h:386
namespace f4m_140d27c30 {
class BSTempEffect;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27c30
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 32, 0>,
    NiPointer<BSTempEffect>,
    16,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 16; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27c30

// @f4 0x140d27e10
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>,NiPointer<NiAVObject>,64,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>   bstlocklessqueue.h:386
namespace f4m_140d27e20 {
struct Actor3DQueueItem {
    void* object;

    Actor3DQueueItem() : object(0) {}
};

struct Actor3DPointerQueue {
    Actor3DQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    Actor3DPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_5(Actor3DPointerQueue* queue, Actor3DQueueItem* item);

// src: Reasoned from the Actor3DQueuePolicy caller and the BSTLocklessQueue object layout.
struct Actor3DObjectQueue {
    Actor3DQueueItem data[64];
    Actor3DPointerQueue queued;
    Actor3DPointerQueue free;

    Actor3DObjectQueue();
};

Actor3DObjectQueue::Actor3DObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_5(&free, &data[i]);
}
}   // namespace f4m_140d27e20

// @f4 0x140d28020
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>,NiPointer<QueuedFile>,64,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>   bstlocklessqueue.h:386
namespace f4m_140d28030 {
struct QueuedFileQueueItem {
    void* object;

    QueuedFileQueueItem() : object(0) {}
};

struct QueuedFilePointerQueue {
    QueuedFileQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    QueuedFilePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_6(QueuedFilePointerQueue* queue, QueuedFileQueueItem* item);

// src: Reasoned from the QueuedFileQueuePolicy caller and the BSTLocklessQueue object layout.
struct QueuedFileObjectQueue {
    QueuedFileQueueItem data[64];
    QueuedFilePointerQueue queued;
    QueuedFilePointerQueue free;

    QueuedFileObjectQueue();
};

QueuedFileObjectQueue::QueuedFileObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_6(&free, &data[i]);
}
}   // namespace f4m_140d28030

// @f4 0x140d28230
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>   deferreddeleter.cpp:100
namespace f4m_140d28240 {
// src: PC_PDB_2019 0x140d28240

extern "C" const void* const DAT_142d3b668;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_10(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2((void*)this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x12400];
    ObjQueueBase() throw() {
        BSTLocklessQueue_ObjQueueBase_ctor_10(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct ReferenceQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&DAT_142d3b668) {}

template ProcessQueuePolicyBase<ReferenceQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace f4m_140d28240

// @f4 0x140d282a0
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>   deferreddeleter.cpp:100
namespace f4m_140d282b0 {
// src: PC_PDB_2019 0x140d282b0

extern "C" const void* const DAT_142d3b748;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_12(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2((void*)this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x14400];
    ObjQueueBase() throw() {
        BSTLocklessQueue_ObjQueueBase_ctor_12(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct TempEffectQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&DAT_142d3b748) {}

template ProcessQueuePolicyBase<TempEffectQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace f4m_140d282b0

// @f4 0x140d28310
// BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>::PtrMultiProdCons<TESBoundObject *,128,0>   bstlocklessqueue.h:193
namespace f4m_140d28320 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d28320

// @f4 0x140d28350
// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>::PtrMultiProdCons<MuzzleFlash const *,64,0>   bstlocklessqueue.h:193
namespace f4m_140d28360 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_2();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_2()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace f4m_140d28360

// @f4 0x140d283d0
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>   bstlocklessqueue.h:193
namespace f4m_140d283e0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_3();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_3()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_140d283e0

// @f4 0x140d28410
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>   bstlocklessqueue.h:193
namespace f4m_140d28420 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_4(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d28420

// @f4 0x140d28450
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRe   bstlocklessqueue.h:193
namespace f4m_140d28460 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_5(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d28460

// @f4 0x140d28490
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>   bstlocklessqueue.h:193
namespace f4m_140d284a0 {
struct CounterBlock
{
    uint32_t count;
    uint32_t slots[31];
};

struct CounterTable
{
    uint32_t values[256];
    CounterBlock pending;
    CounterBlock available;
    CounterBlock completed;
    CounterBlock recycled;

    CounterTable* BSTLocklessQueue_PtrMultiProdCons_ctor_6();
};

CounterTable* CounterTable::BSTLocklessQueue_PtrMultiProdCons_ctor_6()
{
    memset(values, 0, sizeof(values));
    pending.count = 0;
    completed.count = 0;
    available.count = 0;
    recycled.count = 0;
    return this;
}
}   // namespace f4m_140d284a0

// @f4 0x140d284d0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>   bstlocklessqueue.h:193
namespace f4m_140d284e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_7(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d284e0

// @f4 0x140d28510
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>   bstlocklessqueue.h:193
namespace f4m_140d28520 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_8();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_8()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_140d28520

// @f4 0x140d28550
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>   bstlocklessqueue.h:193
namespace f4m_140d28560 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_9();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_9()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace f4m_140d28560

// @f4 0x140d28590
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>   bstlocklessqueue.h:193
namespace f4m_140d285a0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_10(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d285a0

// @f4 0x140d285d0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>   bstlocklessqueue.h:193
namespace f4m_140d285e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_11(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d285e0

// @f4 0x140d28610
// `anonymous namespace'::QueuePostCleanupPolicy<`anonymous namespace'::MovieResourceQueuePolicy>::QueuePostCleanupPolicy<`anonymous namespace'::MovieResourceQueuePolicy>   deferreddeleter.cpp:469
namespace f4m_140d28620 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_9(void* self);

struct _140d28620_Base {
    _140d28620_Base() { BSTLocklessQueue_ObjQueueBase_ctor_9(this); }
    uint8_t pad[0x580];
};

struct _140d28620_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28620_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28620_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28620_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28620_Cls : public _140d28620_Base {
public:
    // src: reasoned name
    _140d28620_Cls();
private:
    _140d28620_Lock lock_;
    _140d28620_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28620_Cls::_140d28620_Cls() : _140d28620_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28620

// @f4 0x140d28660
// `anonymous namespace'::QueuePostCleanupPolicy<`anonymous namespace'::ReferenceQueuePolicy>::QueuePostCleanupPolicy<`anonymous namespace'::ReferenceQueuePolicy>   deferreddeleter.cpp:469
namespace f4m_140d28670 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_7(void* self);

struct _140d28670_Base {
    _140d28670_Base() { BSTLocklessQueue_ObjQueueBase_ctor_7(this); }
    uint8_t pad[0xd00];
};

struct _140d28670_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28670_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28670_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28670_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28670_Cls : public _140d28670_Base {
public:
    // src: reasoned name
    _140d28670_Cls();
private:
    _140d28670_Lock lock_;
    _140d28670_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28670_Cls::_140d28670_Cls() : _140d28670_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28670

// @f4 0x140d286b0
// QueueWithOverflow<TESBoundObject *,64>::QueueWithOverflow<TESBoundObject *,64>   ideferreddeleter.h:261
namespace f4m_140d286c0 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_3(void* self);

struct _140d286c0_Base {
    _140d286c0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_3(this); }
    uint8_t pad[0xe00];
};

struct _140d286c0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d286c0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d286c0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d286c0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d286c0_Cls : public _140d286c0_Base {
public:
    // src: reasoned name
    _140d286c0_Cls();
private:
    _140d286c0_Lock lock_;
    _140d286c0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d286c0_Cls::_140d286c0_Cls() : _140d286c0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d286c0

// @f4 0x140d28700
// QueueWithOverflow<MuzzleFlash const *,32>::QueueWithOverflow<MuzzleFlash const *,32>   ideferreddeleter.h:261
namespace f4m_140d28710 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_8(void* self);

struct _140d28710_Base {
    _140d28710_Base() { BSTLocklessQueue_ObjQueueBase_ctor_8(this); }
    uint8_t pad[0x900];
};

struct _140d28710_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28710_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28710_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28710_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28710_Cls : public _140d28710_Base {
public:
    // src: reasoned name
    _140d28710_Cls();
private:
    _140d28710_Lock lock_;
    _140d28710_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28710_Cls::_140d28710_Cls() : _140d28710_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28710

// @f4 0x140d28750
// QueueWithOverflow<MovieResource,4>::QueueWithOverflow<MovieResource,4>   ideferreddeleter.h:261
namespace f4m_140d28760 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_9(void* self);

struct _140d28760_Base {
    _140d28760_Base() { BSTLocklessQueue_ObjQueueBase_ctor_9(this); }
    uint8_t pad[0x580];
};

struct _140d28760_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28760_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28760_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28760_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28760_Cls : public _140d28760_Base {
public:
    // src: reasoned name
    _140d28760_Cls();
private:
    _140d28760_Lock lock_;
    _140d28760_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28760_Cls::_140d28760_Cls() : _140d28760_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28760

// @f4 0x140d287a0
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64>::QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64>   ideferreddeleter.h:261
namespace f4m_140d287b0 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_7(void* self);

struct _140d287b0_Base {
    _140d287b0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_7(this); }
    uint8_t pad[0xd00];
};

struct _140d287b0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d287b0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d287b0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d287b0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d287b0_Cls : public _140d287b0_Base {
public:
    // src: reasoned name
    _140d287b0_Cls();
private:
    _140d287b0_Lock lock_;
    _140d287b0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d287b0_Cls::_140d287b0_Cls() : _140d287b0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d287b0

// @f4 0x140d287f0
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048>::QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048>   ideferreddeleter.h:261
namespace f4m_140d28800 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_10(void* self);

struct _140d28800_Base {
    _140d28800_Base() { BSTLocklessQueue_ObjQueueBase_ctor_10(this); }
    uint8_t pad[0x12400];
};

struct _140d28800_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28800_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28800_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28800_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28800_Cls : public _140d28800_Base {
public:
    // src: reasoned name
    _140d28800_Cls();
private:
    _140d28800_Lock lock_;
    _140d28800_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28800_Cls::_140d28800_Cls() : _140d28800_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28800

// @f4 0x140d28840
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>   ideferreddeleter.h:261
namespace f4m_140d28850 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_2(void* self);

struct _140d28850_Base {
    _140d28850_Base() { BSTLocklessQueue_ObjQueueBase_ctor_2(this); }
    uint8_t pad[0xe00];
};

struct _140d28850_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28850_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28850_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28850_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28850_Cls : public _140d28850_Base {
public:
    // src: reasoned name
    _140d28850_Cls();
private:
    _140d28850_Lock lock_;
    _140d28850_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28850_Cls::_140d28850_Cls() : _140d28850_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28850

// @f4 0x140d28890
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>   ideferreddeleter.h:261
namespace f4m_140d288a0 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_4(void* self);

struct _140d288a0_Base {
    _140d288a0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_4(this); }
    uint8_t pad[0xe00];
};

struct _140d288a0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d288a0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d288a0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d288a0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d288a0_Cls : public _140d288a0_Base {
public:
    // src: reasoned name
    _140d288a0_Cls();
private:
    _140d288a0_Lock lock_;
    _140d288a0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d288a0_Cls::_140d288a0_Cls() : _140d288a0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d288a0

// @f4 0x140d288e0
// QueueWithOverflow<NiPointer<BSCloneReserver>,64>::QueueWithOverflow<NiPointer<BSCloneReserver>,64>   ideferreddeleter.h:261
namespace f4m_140d288f0 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_5(void* self);

struct _140d288f0_Base {
    _140d288f0_Base() { BSTLocklessQueue_ObjQueueBase_ctor_5(this); }
    uint8_t pad[0xe00];
};

struct _140d288f0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d288f0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d288f0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d288f0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d288f0_Cls : public _140d288f0_Base {
public:
    // src: reasoned name
    _140d288f0_Cls();
private:
    _140d288f0_Lock lock_;
    _140d288f0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d288f0_Cls::_140d288f0_Cls() : _140d288f0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d288f0

// @f4 0x140d28930
// QueueWithOverflow<NiPointer<BSTempEffect>,16>::QueueWithOverflow<NiPointer<BSTempEffect>,16>   ideferreddeleter.h:261
namespace f4m_140d28940 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_11(void* self);

struct _140d28940_Base {
    _140d28940_Base() { BSTLocklessQueue_ObjQueueBase_ctor_11(this); }
    uint8_t pad[0x680];
};

struct _140d28940_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28940_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28940_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28940_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28940_Cls : public _140d28940_Base {
public:
    // src: reasoned name
    _140d28940_Cls();
private:
    _140d28940_Lock lock_;
    _140d28940_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28940_Cls::_140d28940_Cls() : _140d28940_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28940

// @f4 0x140d28980
// QueueWithOverflow<NiPointer<BSTempEffect>,2048>::QueueWithOverflow<NiPointer<BSTempEffect>,2048>   ideferreddeleter.h:261
namespace f4m_140d28990 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_12(void* self);

struct _140d28990_Base {
    _140d28990_Base() { BSTLocklessQueue_ObjQueueBase_ctor_12(this); }
    uint8_t pad[0x14400];
};

struct _140d28990_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28990_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28990_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28990_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28990_Cls : public _140d28990_Base {
public:
    // src: reasoned name
    _140d28990_Cls();
private:
    _140d28990_Lock lock_;
    _140d28990_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28990_Cls::_140d28990_Cls() : _140d28990_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28990

// @f4 0x140d289d0
// QueueWithOverflow<NiPointer<NiAVObject>,64>::QueueWithOverflow<NiPointer<NiAVObject>,64>   ideferreddeleter.h:261
namespace f4m_140d289e0 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor(void* self);

struct _140d289e0_Base {
    _140d289e0_Base() { BSTLocklessQueue_ObjQueueBase_ctor(this); }
    uint8_t pad[0xe00];
};

struct _140d289e0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d289e0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d289e0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d289e0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d289e0_Cls : public _140d289e0_Base {
public:
    // src: reasoned name
    _140d289e0_Cls();
private:
    _140d289e0_Lock lock_;
    _140d289e0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d289e0_Cls::_140d289e0_Cls() : _140d289e0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d289e0

// @f4 0x140d28a20
// QueueWithOverflow<NiPointer<QueuedFile>,64>::QueueWithOverflow<NiPointer<QueuedFile>,64>   ideferreddeleter.h:261
namespace f4m_140d28a30 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_6(void* self);

struct _140d28a30_Base {
    _140d28a30_Base() { BSTLocklessQueue_ObjQueueBase_ctor_6(this); }
    uint8_t pad[0xe00];
};

struct _140d28a30_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28a30_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28a30_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28a30_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28a30_Cls : public _140d28a30_Base {
public:
    // src: reasoned name
    _140d28a30_Cls();
private:
    _140d28a30_Lock lock_;
    _140d28a30_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28a30_Cls::_140d28a30_Cls() : _140d28a30_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28a30

// @f4 0x140d28a70
// `anonymous namespace'::ReferenceHandleProcessPolicy<`anonymous namespace'::ReferenceQueuePolicy>::ReferenceHandleProcessPolicy<`anonymous namespace'::ReferenceQueuePolicy>   deferreddeleter.cpp:356
namespace f4m_140d28a80 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ProcessQueuePolicyBase_ctor(ConstructedObject* object);

extern const char DAT_142d3b678;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* ReferenceHandleProcessPolicy_ctor(ConstructedObject* object)
{
    ProcessQueuePolicyBase_ctor(object);
    object->vtable = &DAT_142d3b678;
    return object;
}
}   // namespace f4m_140d28a80

// @f4 0x140d28aa0
// `anonymous namespace'::TempEffectProcessPolicy<`anonymous namespace'::TempEffectQueuePolicy>::TempEffectProcessPolicy<`anonymous namespace'::TempEffectQueuePolicy>   deferreddeleter.cpp:442
namespace f4m_140d28ab0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d3b758[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* TempEffectProcessPolicy_ctor();
};
// Base class constructor.
void ProcessQueuePolicyBase_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::TempEffectProcessPolicy_ctor()
{
    ProcessQueuePolicyBase_ctor_2(this);
    vftable = DAT_142d3b758;
    return this;
}
}   // namespace f4m_140d28ab0

// @f4 0x140d28ad0
// `anonymous namespace'::DDQueueCollection::DDQueueCollection   deferreddeleter.cpp:504
namespace f4m_140d28ae0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* array) throw();

extern const void* const DAT_142c55790[];
extern const void* const DAT_142d3b468[];
extern const void* const DAT_142d3b5b8[];
extern const void* const DAT_142d3b5d0[];

template <class Item, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: RTTI
    Allocator allocator;
    BSTArrayBase elements;

    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct PositionPlayerEvent;  // src: RTTI

template <class Event>
struct BSTEventSink {  // src: RTTI
    const void* const* eventSinkVtable;
};

template <class Event>
struct BSTEventSource {  // src: RTTI
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;

    void InitializeLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        static_cast<void>(lock);
    }
};

class IDDQueueCollection;  // src: RTTI
class IGCQueue;  // src: PC_PDB_2019
extern IDDQueueCollection* DAT_145a73d10;

template <class T>
struct BSTSingletonExplicit {  // src: RTTI
    void Publish() { DAT_145a73d10 = static_cast<T*>(this); }
};

struct DDQueueInterface {  // src: reasoned name for the interface dispatch pointer
    const void* const* queueCollectionVtable;
};

class IDDQueueCollection : public DDQueueInterface, public BSTSingletonExplicit<IDDQueueCollection> {
public:
    BSTArray<IGCQueue*> queues;

    void Initialize() {
        Publish();
        queueCollectionVtable = DAT_142d3b468;
        queues.Initialize();
    }
};

namespace {
class DDQueueCollection;
}
extern DDQueueCollection* DAT_145a73d18;

template <class T>
struct BSTSingletonSDM {  // src: RTTI
    void Publish() { DAT_145a73d18 = static_cast<T*>(this); }

    bool ownsStorage;  // src: reasoned name for singleton storage state
};

namespace DeferredDeleter {
class QueueStatusEvent;  // src: RTTI
}

namespace {
class DDQueueCollection : public BSTEventSink<PositionPlayerEvent>,
                          public IDDQueueCollection,
                          public BSTSingletonSDM<DDQueueCollection> {
public:
    DDQueueCollection();

private:
    BSTEventSource<DeferredDeleter::QueueStatusEvent> statusEvents;
    bool enabled;  // src: reasoned name for the initial enabled state
};

// src: PC_PDB_2019 0x140d28ae0
DDQueueCollection::DDQueueCollection()
{
    BSTSingletonSDM<DDQueueCollection>::Publish();
    eventSinkVtable = DAT_142c55790;

    statusEvents.InitializeLock();
    statusEvents.sinks.Initialize();
    statusEvents.pendingRegisters.Initialize();
    statusEvents.pendingUnregisters.Initialize();
    statusEvents.notifying = false;

    IDDQueueCollection::Initialize();

    eventSinkVtable = DAT_142d3b5b8;
    queueCollectionVtable = DAT_142d3b5d0;
    enabled = true;
}
}  // namespace
}   // namespace f4m_140d28ae0

// @f4 0x140d28bc0
// IDDQueueCollection::IDDQueueCollection   ideferreddeleter.h:463
namespace f4m_140d28bd0 {
extern "C" void* DAT_142d3b468;
extern "C" void* DAT_145a73d10;
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

struct IDDQueueCollection_140d28bd0 {
    void* vtable;
    uint8_t unk08[0x10];
};

extern "C" IDDQueueCollection_140d28bd0* IDDQueueCollection_ctor(IDDQueueCollection_140d28bd0* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    if (rbx != nullptr) {
        DAT_145a73d10 = rbx - 8;
    } else {
        DAT_145a73d10 = nullptr;
    }
    self->vtable = &DAT_142d3b468;
    BSTArrayHeapAllocator_ctor(rbx);
    BSTArrayBase_ctor(rbx + 0x10);
    return self;
}
}   // namespace f4m_140d28bd0

// @f4 0x140d28d80
// DeferredDeleter::QueueStatusEvent::QueueStatusEvent   deferreddeleter.h:67
namespace f4m_140d28d90 {
void BSFixedString_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* DeferredDeleter_QueueStatusEvent_ctor(char* arg0, void* arg1, uint32_t arg2, uint32_t arg3)
{
    BSFixedString_ctor(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = arg3;
    return arg0;
}
}   // namespace f4m_140d28d90

// @f4 0x140d28dc0
// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d28dd0 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d28dd0

// @f4 0x140d28e00
// BSTArray<IGCQueue *,BSTArrayHeapAllocator>::~BSTArray<IGCQueue *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d28e10 {
struct IGCQueue;  // IGCQueue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IGCQueuePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d28e10

// @f4 0x140d28e80
// BSTEventSource<DeferredDeleter::QueueStatusEvent>::~BSTEventSource<DeferredDeleter::QueueStatusEvent>
namespace f4m_140d28e90 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d28e90

// @f4 0x140d28f20
// BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_140d28f30 {
struct Slot_140d28f30 {
    uint64_t f0;
};

struct Block_140d28f30 {
    Slot_140d28f30 slots[256];
    Block_140d28f30* next;
};

struct BlockQueue_140d28f30 {
    Block_140d28f30* head;
    Block_140d28f30** tailPtr;
    Block_140d28f30* tail;
    Block_140d28f30* freeList;
    Slot_140d28f30* writeCur;
    Slot_140d28f30* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_140d28f30* blk);
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d28f30::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot_140d28f30* end = reinterpret_cast<Slot_140d28f30*>(&head->next);
        if (readCur >= end) {
            Block_140d28f30* next = *reinterpret_cast<Block_140d28f30**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140d28f30* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140d28f30* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140d28f30

// @f4 0x140d29020
// BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_140d29030 {
struct Slot_140d29030 {
    uint64_t f0;
};

struct Block_140d29030 {
    Slot_140d29030 slots[256];
    Block_140d29030* next;
};

struct BlockQueue_140d29030 {
    Block_140d29030* head;
    Block_140d29030** tailPtr;
    Block_140d29030* tail;
    Block_140d29030* freeList;
    Slot_140d29030* writeCur;
    Slot_140d29030* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_140d29030* blk);
    void BSTObjectArena_dtor_2();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d29030::BSTObjectArena_dtor_2() {
    while (count != 0) {
        ++readCur;
        Slot_140d29030* end = reinterpret_cast<Slot_140d29030*>(&head->next);
        if (readCur >= end) {
            Block_140d29030* next = *reinterpret_cast<Block_140d29030**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140d29030* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140d29030* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140d29030

// @f4 0x140d29120
// BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_140d29130 {
struct Slot_140d29130 {
    uint64_t f0, f1;
};

struct Block_140d29130 {
    Slot_140d29130 slots[256];
    Block_140d29130* next;
};

struct BlockQueue_140d29130 {
    Block_140d29130* head;
    Block_140d29130** tailPtr;
    Block_140d29130* tail;
    Block_140d29130* freeList;
    Slot_140d29130* writeCur;
    Slot_140d29130* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_140d29130* blk);
    void BSTObjectArena_dtor_3();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d29130::BSTObjectArena_dtor_3() {
    while (count != 0) {
        ++readCur;
        Slot_140d29130* end = reinterpret_cast<Slot_140d29130*>(&head->next);
        if (readCur >= end) {
            Block_140d29130* next = *reinterpret_cast<Block_140d29130**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140d29130* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140d29130* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140d29130

// @f4 0x140d29220
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHea   bstobjectarena.h:149
namespace f4m_140d29230 {
struct QueuePage_140d29230 {
    uint32_t items[256];
    QueuePage_140d29230* next;
};

struct PagedQueue_140d29230 {
    QueuePage_140d29230* headPage;
    QueuePage_140d29230** tailNextPtr;
    QueuePage_140d29230* tailPage;
    QueuePage_140d29230* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d29230* queue, QueuePage_140d29230* page);

inline void PagedQueue_140d29230::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d29230* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy POD paged queue entries and release all pages)
void DestroyPagedQueue_140d29230(PagedQueue_140d29230* q) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d29230* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d29230

// @f4 0x140d29320
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveR   bstobjectarena.h:149
namespace f4m_140d29330 {
struct RefObj_140d29330 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_140d29330 {
    RefObj_140d29330* ptr;
    ~QueueElem_140d29330() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d29330 {
    QueueElem_140d29330 items[256];
    QueuePage_140d29330* next;
};

struct PagedQueue_140d29330 {
    QueuePage_140d29330* headPage;
    QueuePage_140d29330** tailNextPtr;
    QueuePage_140d29330* tailPage;
    QueuePage_140d29330* freePages;
    QueueElem_140d29330* writePtr;
    QueueElem_140d29330* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d29330* queue, QueuePage_140d29330* page);

inline void PagedQueue_140d29330::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d29330* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d29330(PagedQueue_140d29330* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d29330();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d29330* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d29330

// @f4 0x140d29440
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapA   bstobjectarena.h:149
namespace f4m_140d29450 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140d29450
template <>
BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_140d29450

// @f4 0x140d29590
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_140d295a0 {
struct RefObj_140d295a0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d295a0 {
    RefObj_140d295a0* ptr;
    ~QueueElem_140d295a0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d295a0 {
    QueueElem_140d295a0 items[256];
    QueuePage_140d295a0* next;
};

struct PagedQueue_140d295a0 {
    QueuePage_140d295a0* headPage;
    QueuePage_140d295a0** tailNextPtr;
    QueuePage_140d295a0* tailPage;
    QueuePage_140d295a0* freePages;
    QueueElem_140d295a0* writePtr;
    QueueElem_140d295a0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d295a0* queue, QueuePage_140d295a0* page);

inline void PagedQueue_140d295a0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d295a0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d295a0(PagedQueue_140d295a0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d295a0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d295a0* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d295a0

// @f4 0x140d296a0
// BSTObjectArena<NiPointer<BSTempEffect>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<NiPointer<BSTempEffect>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_140d296b0 {
struct RefObj_140d296b0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d296b0 {
    RefObj_140d296b0* ptr;
    ~QueueElem_140d296b0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d296b0 {
    QueueElem_140d296b0 items[256];
    QueuePage_140d296b0* next;
};

struct PagedQueue_140d296b0 {
    QueuePage_140d296b0* headPage;
    QueuePage_140d296b0** tailNextPtr;
    QueuePage_140d296b0* tailPage;
    QueuePage_140d296b0* freePages;
    QueueElem_140d296b0* writePtr;
    QueueElem_140d296b0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d296b0* queue, QueuePage_140d296b0* page);

inline void PagedQueue_140d296b0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d296b0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d296b0(PagedQueue_140d296b0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d296b0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d296b0* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d296b0

// @f4 0x140d297b0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_140d297c0 {
struct RefObj_140d297c0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d297c0 {
    RefObj_140d297c0* ptr;
    ~QueueElem_140d297c0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d297c0 {
    QueueElem_140d297c0 items[256];
    QueuePage_140d297c0* next;
};

struct PagedQueue_140d297c0 {
    QueuePage_140d297c0* headPage;
    QueuePage_140d297c0** tailNextPtr;
    QueuePage_140d297c0* tailPage;
    QueuePage_140d297c0* freePages;
    QueueElem_140d297c0* writePtr;
    QueueElem_140d297c0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d297c0* queue, QueuePage_140d297c0* page);

inline void PagedQueue_140d297c0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d297c0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d297c0(PagedQueue_140d297c0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d297c0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d297c0* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d297c0

// @f4 0x140d298c0
// BSTObjectArena<NiPointer<QueuedFile>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<NiPointer<QueuedFile>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_140d298d0 {
struct RefObj_140d298d0 {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem_140d298d0 {
    RefObj_140d298d0* ptr;
    ~QueueElem_140d298d0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d298d0 {
    QueueElem_140d298d0 items[256];
    QueuePage_140d298d0* next;
};

struct PagedQueue_140d298d0 {
    QueuePage_140d298d0* headPage;
    QueuePage_140d298d0** tailNextPtr;
    QueuePage_140d298d0* tailPage;
    QueuePage_140d298d0* freePages;
    QueueElem_140d298d0* writePtr;
    QueueElem_140d298d0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d298d0* queue, QueuePage_140d298d0* page);

inline void PagedQueue_140d298d0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d298d0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d298d0(PagedQueue_140d298d0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d298d0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d298d0* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d298d0

// @f4 0x140d29c00
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingClean   ideferreddeleter.h:524
namespace f4m_140d29c10 {
struct Ref {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142d3b6c8[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145a73d38[];

__int64 BSTObjectArena_dtor_4(__int64);
unsigned char QueueWithOverflow_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor(__int64 a0)
{
    __int64 zero;
    union {
        Ref* item;
        unsigned char pad_1[4];
    };
    long refs;
    Ref** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)a0 = (__int64)DAT_142d3b6c8;

    do {
        item = (Ref*)zero;
        popped = QueueWithOverflow_Pop(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, a0);

    BSTObjectArena_dtor_4(a0 + 0xe88);

    p = (Ref**)((char*)a0 + 0x280);
    i = 63;
    do {
        Ref* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145a73d38 = zero;
    *(__int64*)a0 = vt;
    return vt;
}
}   // namespace f4m_140d29c10

// @f4 0x140d29e60
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingC   ideferreddeleter.h:524
namespace f4m_140d29e70 {
extern const unsigned char DAT_142d3b428[];
extern const unsigned char DAT_142d3b708[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_145a73d10;
extern unsigned __int64 DAT_145a73d40;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(void* cbuffer, void* block, int flags);
void BSTObjectArena_dtor_5(void* arena);
void BSTLocklessQueue_ObjQueueBase_dtor(void* queue);
bool QueueWithOverflow_Pop_2(void* queue, void* out);
void IDDQueueCollection_UnregisterQueue(void* collection, void* queue);
void BipedAnim_dtor(void* biped);

// BipedAnim instance drained from the queue; first field is the intrusive ref count.
struct RefCountedBiped
{
    volatile long m_refCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>: the item the queue hands out.
struct BipedAnimPtr
{
    RefCountedBiped* m_pPointer;
};

// Item queue of the cleanup queue: lockless item queue plus its overflow arena.
struct QueueWithOverflow
{
    char m_ItemQueue[0xE08];   // 0x080 BSTLocklessQueue::ObjQueueBase
    char m_OverflowA[0xF8];    // 0xE88 BSTObjectArena

    ~QueueWithOverflow()
    {
        BSTObjectArena_dtor_5(m_OverflowA);
        BSTLocklessQueue_ObjQueueBase_dtor(m_ItemQueue);
    }
};

struct BipedAnimQueueBlock
{
    const void* m_vfptr;       // 0x000 IGCQueue vtable slot
    char m_pad08[0x78];        // 0x008
    QueueWithOverflow m_ItemQueue; // 0x080 (3968 bytes total)
};

// src: PC_PDB_2019 0x140d29e70 CleanupQueue<BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue
void CleanupQueue_dtor_2(BipedAnimQueueBlock* a_queue)
{
    a_queue->m_vfptr = DAT_142d3b708;

    BipedAnimPtr item;
    bool popped;
    do
    {
        item.m_pPointer = nullptr;
        popped = QueueWithOverflow_Pop_2(&a_queue->m_ItemQueue, &item);
        if (item.m_pPointer != nullptr && _InterlockedDecrement(&item.m_pPointer->m_refCount) == 0)
        {
            RefCountedBiped* biped = item.m_pPointer;
            BipedAnim_dtor(biped);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, biped, 0);
        }
    } while (popped);

    void* collection = (void*)DAT_145a73d10;
    if (collection != nullptr)
        IDDQueueCollection_UnregisterQueue(collection, a_queue);

    a_queue->m_ItemQueue.~QueueWithOverflow();

    DAT_145a73d40 = 0;
    a_queue->m_vfptr = DAT_142d3b428;
}
}   // namespace f4m_140d29e70

// @f4 0x140d29f40
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,Do   ideferreddeleter.h:524
namespace f4m_140d29f50 {
struct Ref {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142d3b7e8[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145a73d58[];

__int64 BSTObjectArena_dtor_6(__int64);
unsigned char QueueWithOverflow_Pop_3(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_3(__int64 a0)
{
    __int64 zero;
    union {
        Ref* item;
        unsigned char pad_1[4];
    };
    long refs;
    Ref** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)a0 = (__int64)DAT_142d3b7e8;

    do {
        item = (Ref*)zero;
        popped = QueueWithOverflow_Pop_3(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, a0);

    BSTObjectArena_dtor_6(a0 + 0xe88);

    p = (Ref**)((char*)a0 + 0x280);
    i = 63;
    do {
        Ref* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145a73d58 = zero;
    *(__int64*)a0 = vt;
    return vt;
}
}   // namespace f4m_140d29f50

// @f4 0x140d2a220
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothin   ideferreddeleter.h:524
namespace f4m_140d2a230 {
struct RefCounted {
    virtual void DeleteThis(int);
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142d3b7a8[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145a73d50[];

__int64 BSTObjectArena_dtor_7(__int64) throw();
unsigned char QueueWithOverflow_Pop_4(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_4(__int64 a0)
{
    __int64 zero;
    union {
    RefCounted* item;
    unsigned char pad_1[4]; };
    long refs;
    
    RefCounted** p;
    int i;
    

    zero = 0;
    *(__int64*)(((char*)a0)) = (__int64)DAT_142d3b7a8;

    unsigned char popped;

    do {
        item = (RefCounted*)zero;
        popped = QueueWithOverflow_Pop_4(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 0x30));
            if (refs == 0)
                item->DeleteThis(1);
        }
    } while (popped != 0);
    __int64 coll;

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, a0);

    BSTObjectArena_dtor_7(a0 + 0xe88);

    p = (RefCounted**)((char*)a0 + 0x280);
    i = 63;
    do {
        RefCounted* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 0x30));
            if (refs == 0)
                obj->DeleteThis(1);
        }
    } while (--i >= 0);
    __int64 vt;

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145a73d50 = zero;
    *(__int64*)((char*)a0) = vt;
    return vt;
}
}   // namespace f4m_140d2a230

// @f4 0x140d2a610
// BSTLocklessQueue::ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64,0>::~ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRe
namespace f4m_140d2a620 {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void BSTLocklessQueue_ObjMultiProdCons_dtor(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace f4m_140d2a620

// @f4 0x140d2a670
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<BSCloneReserver>,64,0>::~ObjMultiProdCons<NiPointer<BSCloneReserver>,64,0>
namespace f4m_140d2a680 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_dtor_2 releases them last to first.
struct PointerArray64
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_dtor_2();
};

void PointerArray64::BSTLocklessQueue_ObjMultiProdCons_dtor_2()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a680

// @f4 0x140d2a6c0
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<BSTempEffect>,16,0>::~ObjMultiProdCons<NiPointer<BSTempEffect>,16,0>
namespace f4m_140d2a6d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixteen reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_dtor_3 releases them last to first.
struct PointerArray16
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_dtor_3();
};

void PointerArray16::BSTLocklessQueue_ObjMultiProdCons_dtor_3()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a6d0

// @f4 0x140d2a710
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<BSTempEffect>,2048,0>::~ObjMultiProdCons<NiPointer<BSTempEffect>,2048,0>
namespace f4m_140d2a720 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two thousand and forty-eight reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_dtor_4 releases them last to first.
struct PointerArray2048
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_dtor_4();
};

void PointerArray2048::BSTLocklessQueue_ObjMultiProdCons_dtor_4()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a720

// @f4 0x140d2a760
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<NiAVObject>,64,0>::~ObjMultiProdCons<NiPointer<NiAVObject>,64,0>
namespace f4m_140d2a770 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_dtor_5 releases them last to first.
struct PointerArray64B
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_dtor_5();
};

void PointerArray64B::BSTLocklessQueue_ObjMultiProdCons_dtor_5()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a770

// @f4 0x140d2a7b0
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<QueuedFile>,64,0>::~ObjMultiProdCons<NiPointer<QueuedFile>,64,0>
namespace f4m_140d2a7c0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjMultiProdCons_dtor_6 releases them last to first.
struct CountAt30PointerArray64
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_dtor_6();
};

void CountAt30PointerArray64::BSTLocklessQueue_ObjMultiProdCons_dtor_6()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a7c0

// @f4 0x140d2a800
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPoint
namespace f4m_140d2a810 {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void BSTLocklessQueue_ObjQueueBase_dtor_2(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace f4m_140d2a810

// @f4 0x140d2a850
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>::
namespace f4m_140d2a860 {
extern "C" {
void BipedAnim_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTLocklessQueue_ObjQueueBase_dtor(void** arr)
{
    void** cur = arr + 0x40;
    for (int32_t i = 0x3f; i >= 0; --i) {
        --cur;
        long* p = static_cast<long*>(*cur);
        if (p && _InterlockedDecrement(p) == 0) {
            BipedAnim_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
        }
    }
}
}   // namespace f4m_140d2a860

// @f4 0x140d2a8d0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>,NiPointer<BSCloneReserver>,64,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSClone
namespace f4m_140d2a8e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_3 releases them last to first.
struct PointerArray64C
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_3();
};

void PointerArray64C::BSTLocklessQueue_ObjQueueBase_dtor_3()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a8e0

// @f4 0x140d2a920
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffe
namespace f4m_140d2a930 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two thousand and forty-eight reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_4 releases them last to first.
struct PointerArray2048B
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_4();
};

void PointerArray2048B::BSTLocklessQueue_ObjQueueBase_dtor_4()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a930

// @f4 0x140d2a970
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>,NiPointer<BSTempEffect>,16,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,
namespace f4m_140d2a980 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixteen reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_5 releases them last to first.
struct PointerArray16B
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_5();
};

void PointerArray16B::BSTLocklessQueue_ObjQueueBase_dtor_5()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a980

// @f4 0x140d2a9c0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>,NiPointer<NiAVObject>,64,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0
namespace f4m_140d2a9d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_6 releases them last to first.
struct PointerArray64D
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_6();
};

void PointerArray64D::BSTLocklessQueue_ObjQueueBase_dtor_6()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a9d0

// @f4 0x140d2aa10
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>,NiPointer<QueuedFile>,64,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0
namespace f4m_140d2aa20 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjQueueBase_dtor_7 releases them last to first.
struct CountAt30PointerArray64B
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_7();
};

void CountAt30PointerArray64B::BSTLocklessQueue_ObjQueueBase_dtor_7()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2aa20

// @f4 0x140d2aa80
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::~ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>   deferreddeleter.cpp:111
namespace f4m_140d2aa90 {
struct RefCounted_140d2aa90
{
    virtual void unk00();
    virtual void unk08();
    long refCount;                          
};

struct SubObject_140d2aa90
{
    uint64_t unk00;                         
};

struct EffectQueue_140d2aa90
{
    void* vtable;                           
    uint8_t unk08Data[0x78];                
    RefCounted_140d2aa90* entries[2048];    
    uint8_t unk4080[0x10408];               
    SubObject_140d2aa90 subObject;          
};

extern uint8_t DAT_142d3b748;

extern "C" void BSTObjectArena_dtor_8(void* object);

void ProcessQueuePolicyBase_dtor(EffectQueue_140d2aa90* queue)
{
    queue->vtable = &DAT_142d3b748;
    BSTObjectArena_dtor_8(&queue->subObject);

    RefCounted_140d2aa90** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        RefCounted_140d2aa90* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->unk08();
        }
    }
}
}   // namespace f4m_140d2aa90

// @f4 0x140d2ab50
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::~QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>
namespace f4m_140d2ab60 {
// src: PDB 1.10.155
void BSTObjectArena_dtor_9(void* object);

// src: PDB 1.10.155
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::~QueueWithOverflow
void QueueWithOverflow_dtor(void* self) {
    char* base = (char*)self;
    BSTObjectArena_dtor_9(base + 0xe08);

    void** item = (void**)(base + 0x200);
    for (int i = 63; i >= 0; --i) {
        --item;
        void* ptr = *item;
        if (ptr != 0) {
            long* refCount = (long*)ptr + 2;
            if (_InterlockedDecrement(refCount) == 0) {
                (*(void (__fastcall***)(void*, __int64))ptr)[0](ptr, 1);
            }
        }
    }
}
}   // namespace f4m_140d2ab60

// @f4 0x140d2abb0
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::~QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>
namespace f4m_140d2abc0 {
// QueueWithOverflow_dtor_2: runs BSTObjectArena_dtor_5 on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140d2abc0 {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_5();
};

struct Object_140d2abc0 {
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
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner_140d2abc0 part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor();
    void QueueWithOverflow_dtor_2();
};

void Object_140d2abc0::QueueWithOverflow_dtor_2()
{
    part.BSTObjectArena_dtor_5();
    BSTLocklessQueue_ObjQueueBase_dtor();
}
}   // namespace f4m_140d2abc0

// @f4 0x140d2ac40
// QueueWithOverflow<NiPointer<BSTempEffect>,16>::~QueueWithOverflow<NiPointer<BSTempEffect>,16>
namespace f4m_140d2ac50 {
// A reference-counted object: virtual table at +0x00, atomic count at +0x08,
// second virtual slot releases the object.  src: reasoned name (layout shared
// with the engine's other counted objects and the virtual-call ABI).
struct RefCounted {
    virtual void Retain();
    virtual void Release();
    volatile long refCount;
};

void BSTObjectArena_dtor_8(void* subObject);

// Owner of sixteen reference-counted slots at +0x00; its nested container at
// +0x688 is cleared before the slots are released.  src: reasoned name.
struct Owner {
    RefCounted* slots[16];

    void releaseAll();
};

void Owner::releaseAll()
{
    BSTObjectArena_dtor_8(reinterpret_cast<uint8_t*>(this) + 0x688);
    RefCounted** end = slots + 16;
    for (int i = 15; i >= 0; --i)
    {
        RefCounted* obj = *--end;
        if (obj)
        {
            long remaining = _InterlockedDecrement(&obj->refCount);
            if (remaining == 0)
                obj->Release();
        }
    }
}
}   // namespace f4m_140d2ac50

// @f4 0x140d2ad50
// QueueWithOverflow<NiPointer<QueuedFile>,64>::~QueueWithOverflow<NiPointer<QueuedFile>,64>
namespace f4m_140d2ad60 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_140d2ad60 {
public:
    virtual ~RefObject_140d2ad60();
    char pad[0x30 - 8];
    long refCount;      // 0x30
};

struct Holder_140d2ad60 {
    RefObject_140d2ad60* items[64];     // 0x000
    char pad[0xe08 - 0x200];
    char tail[8];                       // 0xe08
};

void BSTObjectArena_dtor_7(void* tail) throw();

void QueueWithOverflow_dtor_3(Holder_140d2ad60* self)
{
    BSTObjectArena_dtor_7(self->tail);
    RefObject_140d2ad60** p = self->items + 64;
    for (int i = 63; i >= 0; --i) {
        --p;
        RefObject_140d2ad60* obj = *p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            delete obj;
    }
}
}   // namespace f4m_140d2ad60

// @f4 0x140d2add0
// `anonymous namespace'::TempEffectProcessPolicy<`anonymous namespace'::TempEffectQueuePolicy>::~TempEffectProcessPolicy<`anonymous namespace'::TempEffectQueuePolicy>
namespace f4m_140d2ade0 {
struct RefCounted_140d2ade0
{
    virtual void unk00();
    virtual void unk08();
    long refCount;                          
};

struct SubObject_140d2ade0
{
    uint64_t unk00;                         
};

struct EffectQueue_140d2ade0
{
    void* vtable;                           
    uint8_t unk08Data[0x78];                
    RefCounted_140d2ade0* entries[2048];    
    uint8_t unk4080[0x10408];               
    SubObject_140d2ade0 subObject;          
};

extern uint8_t DAT_142d3b748;

extern "C" void BSTObjectArena_dtor_8(void* object);

void TempEffectProcessPolicy_dtor(EffectQueue_140d2ade0* queue)
{
    queue->vtable = &DAT_142d3b748;
    BSTObjectArena_dtor_8(&queue->subObject);

    RefCounted_140d2ade0** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        RefCounted_140d2ade0* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->unk08();
        }
    }
}
}   // namespace f4m_140d2ade0

// @f4 0x140d2aec0
// IDDQueueCollection::~IDDQueueCollection   ideferreddeleter.h:466
namespace f4m_140d2aed0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class IGCQueue;

class QueueArray_140d2aed0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void Clear() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    ~QueueArray_140d2aed0() throw() { Clear(); }
};

class IDDQueueCollection;
extern IDDQueueCollection* DAT_145a73d10;   // IDDQueueCollection::pInstance

template <class T>
class BSTSingletonExplicit
{
public:
    ~BSTSingletonExplicit() throw() { DAT_145a73d10 = 0; }
};

// src: RTTI
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    virtual ~IDDQueueCollection() throw();

    QueueArray_140d2aed0 QueuesToPumpA;
};

// src: PC_PDB_2019 0x140d2aed0
IDDQueueCollection::~IDDQueueCollection() throw()
{
    QueuesToPumpA.Clear();
}
}   // namespace f4m_140d2aed0

// @f4 0x140d2af80
// NiPointer<BSCloneReserver>::operator=   nismartpointer.h:143
namespace f4m_140d2af90 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140d2af90

// @f4 0x140d2afc0
// NiPointer<QueuedFile>::operator=   nismartpointer.h:143
namespace f4m_140d2afd0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_2(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140d2afd0

// @f4 0x140d2b0c0
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b0d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CleanupQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d2b0d0

// @f4 0x140d2b120
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_5(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_5(apArg1, apArg2);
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
}   // namespace f4m_140d2b130

// @f4 0x140d2b180
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_6(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_6(apArg1, apArg2);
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
}   // namespace f4m_140d2b190

// @f4 0x140d2b1e0
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b1f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_140d2b1f0

// @f4 0x140d2b240
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_140d2b250

// @f4 0x140d2b2a0
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b2b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_7(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_7(apArg1, apArg2);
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
}   // namespace f4m_140d2b2b0

// @f4 0x140d2b300
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_8(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_8(apArg1, apArg2);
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
}   // namespace f4m_140d2b310

// @f4 0x140d2b360
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_4(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_8(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_4(apArg1, apArg2);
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
}   // namespace f4m_140d2b370

// @f4 0x140d2b3c0
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::`scalar deleting dest
namespace f4m_140d2b3d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_9(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_9(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_9(apArg1, apArg2);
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
}   // namespace f4m_140d2b3d0

// @f4 0x140d2b420
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_140d2b430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor_10(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor_10(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_10(apArg1, apArg2);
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
}   // namespace f4m_140d2b430

// @f4 0x140d2b480
// NiPointer<BSCloneReserver>::`scalar deleting destructor'
namespace f4m_140d2b490 {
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

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d2b490

// @f4 0x140d2b4f0
// NiPointer<QueuedFile>::`scalar deleting destructor'
namespace f4m_140d2b500 {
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

void* NiPointer_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d2b500

// @f4 0x140d2b560
// `anonymous namespace'::DDQueueCollection::`scalar deleting destructor'
namespace f4m_140d2b570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void DDQueueCollection_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DDQueueCollection_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DDQueueCollection_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d2b570

// @f4 0x140d2b5c0
// IGCQueue::`scalar deleting destructor'
namespace f4m_140d2b5d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IGCQueue, vtable slot 0 is its scalar deleting destructor)
class IGCQueue
{
public:
	virtual ~IGCQueue() {}

	void* IGCQueue_scalar_deleting_destructor(unsigned int flags);
};

void* IGCQueue::IGCQueue_scalar_deleting_destructor(unsigned int flags)
{
	this->IGCQueue::~IGCQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d2b5d0

// @f4 0x140d2b610
// MuzzleFlash::`scalar deleting destructor'
namespace f4m_140d2b620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MuzzleFlash_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MuzzleFlash_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MuzzleFlash_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d2b620

// @f4 0x140d2b680
// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d2b690 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d2b690

// @f4 0x140d2b6e0
// BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b6f0 {
char* BSTObjectArena_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace f4m_140d2b6f0

// @f4 0x140d2b710
// BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b720 {
char* BSTObjectArena_Reserve_2();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_2(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_2();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace f4m_140d2b720

// @f4 0x140d2b740
// BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b750 {
extern "C" void* BSTObjectArena_Reserve_3(void* self);

struct FUN_140d2b750_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" uint32_t BSTObjectArena_Add_3(FUN_140d2b750_Struct* self, uint64_t* src)
{
    void* result = BSTObjectArena_Reserve_3(self);
    if (result != nullptr) {
        *reinterpret_cast<uint64_t*>(result) = src[0];
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(result) + 8) = src[1];
    }
    return self->unk30 - 1;
}
}   // namespace f4m_140d2b750

// @f4 0x140d2b780
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b790 {
char* BSTObjectArena_Reserve_4();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_4(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_4();
    if (result1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg1);
        *reinterpret_cast<uint32_t*>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace f4m_140d2b790

// @f4 0x140d2b7b0
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b7c0 {
char* BSTObjectArena_Reserve_5();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_5(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_5();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_140d2b7c0

// @f4 0x140d2b7f0
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b800 {
char* BSTObjectArena_Reserve_6();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_6(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_6();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_140d2b800

// @f4 0x140d2b830
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b840 {
char* BSTObjectArena_Reserve_7();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_7(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_7();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace f4m_140d2b840

// @f4 0x140d2b870
// BSTObjectArena<NiPointer<BSTempEffect>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b880 {
char* BSTObjectArena_Reserve_8();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_8(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_8();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace f4m_140d2b880

// @f4 0x140d2b8b0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b8c0 {
char* BSTObjectArena_Reserve_9();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_9(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_9();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace f4m_140d2b8c0

// @f4 0x140d2b8f0
// BSTObjectArena<NiPointer<QueuedFile>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b900 {
char* BSTObjectArena_Reserve_10();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_10(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_10();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x30)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace f4m_140d2b900

// @f4 0x140d2b930
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2b940 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add(void* arg);
};

void QueueWithOverflow_Push_7(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add(void* arg)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_Push_7(&member, arg);
    etMemContextS = saved;
}
}   // namespace f4m_140d2b940

// @f4 0x140d2b980
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2b990 {
// CleanupQueue_Add_2: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_Push_8(void* object, void* argument);
extern __declspec(thread) int etMemContextS;

void CleanupQueue_Add_2(char* object, void* argument)
{
    int previous = etMemContextS;
    etMemContextS = 0x73;
    QueueWithOverflow_Push_8(object + 0x80, argument);
    etMemContextS = previous;
}
}   // namespace f4m_140d2b990

// @f4 0x140d2b9d0
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2b9e0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_3(void* arg);
};

void QueueWithOverflow_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_3(void* arg)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_Push(&member, arg);
    etMemContextS = saved;
}
}   // namespace f4m_140d2b9e0

// @f4 0x140d2ba20
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2ba30 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_4(void* arg);
};

void QueueWithOverflow_Push_5(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_4(void* arg)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_Push_5(&member, arg);
    etMemContextS = saved;
}
}   // namespace f4m_140d2ba30

// @f4 0x140d2ba70
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2ba80 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_5(void* arg);
};

void QueueWithOverflow_Push_9(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_5(void* arg)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_Push_9(&member, arg);
    etMemContextS = saved;
}
}   // namespace f4m_140d2ba80

// @f4 0x140d2bac0
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2bad0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Obj_140d2bad0
{
    char pad[0x80];
    char sub[1];            // 0x80

    void CleanupQueue_Add_6(void* a);
};

void QueueWithOverflow_Push_3(void* sub, void* a);

void Obj_140d2bad0::CleanupQueue_Add_6(void* a)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x46;
    QueueWithOverflow_Push_3(sub, a);
    etMemContextS = saved;
}
}   // namespace f4m_140d2bad0

// @f4 0x140d2bb10
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2bb20 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_7(void* arg);
};

void QueueWithOverflow_Push_2(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_7(void* arg)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_Push_2(&member, arg);
    etMemContextS = saved;
}
}   // namespace f4m_140d2bb20

// @f4 0x140d2bb60
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2bb70 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d2bb70
{
    explicit ScopedMemoryContext_140d2bb70(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d2bb70() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Member_140d2bb70
{
    void QueueWithOverflow_Push_10(void* arg) throw();
};

struct Owner_140d2bb70
{
    void CleanupQueue_Add_8(void* arg) throw();

    char pad00[0x80];
    Member_140d2bb70 member;        // 0x80
};

void Owner_140d2bb70::CleanupQueue_Add_8(void* arg) throw()
{
    ScopedMemoryContext_140d2bb70 scope(0x56);
    member.QueueWithOverflow_Push_10(arg);
}
}   // namespace f4m_140d2bb70

// @f4 0x140d2bbb0
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2bbc0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d2bbc0
{
    explicit ScopedMemoryContext_140d2bbc0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d2bbc0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Part_140d2bbc0 { char data[0x100]; };
void QueueWithOverflow_Push_4(Part_140d2bbc0* part, void* a) throw();

struct Owner_140d2bbc0 {
    char pad[0xf00];
    Part_140d2bbc0 part;
};

void CleanupQueue_Add_9(Owner_140d2bbc0* self, void* a)
{
    ScopedMemoryContext_140d2bbc0 scope(0x56);
    QueueWithOverflow_Push_4(&self->part, a);
}
}   // namespace f4m_140d2bbc0

// @f4 0x140d2bc00
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_140d2bc10 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void QueueWithOverflow_Push_6(void* self, void* arg) throw();

struct Owner_140d2bc10
{
    void CleanupQueue_Add_10(void* arg);
};

void Owner_140d2bc10::CleanupQueue_Add_10(void* arg)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_Push_6((char*)this + 0x880, arg);
    etMemContextS = saved;
}
}   // namespace f4m_140d2bc10

// @f4 0x140d2bc50
// BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2bc60 {
struct LockFreeQueue_140d2bc60 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_7(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2bc60::BSTLocklessQueue_PtrMultiProdCons_Add_7(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2bc60

// @f4 0x140d2bd10
// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2bd20 {
struct LockFreeQueue_140d2bd20 {
    void* items[0x40];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_8(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2bd20::BSTLocklessQueue_PtrMultiProdCons_Add_8(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3f] = item;
    long tail = writeTail;
    if (items[tail & 0x3f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3f]);
    }
}
}   // namespace f4m_140d2bd20

// @f4 0x140d2bdd0
// BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2bde0 {
struct LockFreeQueue_140d2bde0 {
    void* items[0x8];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2bde0::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7] = item;
    long tail = writeTail;
    if (items[tail & 0x7]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7]);
    }
}
}   // namespace f4m_140d2bde0

// @f4 0x140d2be90
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2bea0 {
struct LockFreeQueue_140d2bea0 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_9(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2bea0::BSTLocklessQueue_PtrMultiProdCons_Add_9(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace f4m_140d2bea0

// @f4 0x140d2bf60
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2bf70 {
struct LockFreeQueue_140d2bf70 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2bf70::BSTLocklessQueue_PtrMultiProdCons_Add_2(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2bf70

// @f4 0x140d2c020
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c030 {
struct LockFreeQueue_140d2c030 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_10(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c030::BSTLocklessQueue_PtrMultiProdCons_Add_10(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c030

// @f4 0x140d2c0e0
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c0f0 {
struct LockFreeQueue_140d2c0f0 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c0f0::BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c0f0

// @f4 0x140d2c1a0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c1b0 {
struct LockFreeQueue_140d2c1b0 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_4(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c1b0::BSTLocklessQueue_PtrMultiProdCons_Add_4(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c1b0

// @f4 0x140d2c260
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c270 {
struct LockFreeQueue_140d2c270 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_11(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c270::BSTLocklessQueue_PtrMultiProdCons_Add_11(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace f4m_140d2c270

// @f4 0x140d2c330
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c340 {
struct LockFreeQueue_140d2c340 {
    void* items[0x20];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_12(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c340::BSTLocklessQueue_PtrMultiProdCons_Add_12(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1f] = item;
    long tail = writeTail;
    if (items[tail & 0x1f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1f]);
    }
}
}   // namespace f4m_140d2c340

// @f4 0x140d2c3f0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c400 {
struct LockFreeQueue_140d2c400 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_5(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c400::BSTLocklessQueue_PtrMultiProdCons_Add_5(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c400

// @f4 0x140d2c4b0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c4c0 {
struct LockFreeQueue_140d2c4c0 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_6(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c4c0::BSTLocklessQueue_PtrMultiProdCons_Add_6(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c4c0

// @f4 0x140d2c570
// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d2c580 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140d2c580

// @f4 0x140d2c5b0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>,TESBoundObject *,64,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2c5c0 {
struct SlotPool;
struct SlotList;

void** BSTLocklessQueue_PtrMultiProdCons_Next(SlotPool* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add_7(SlotList* list, void** slot);

class PooledQueue
{
public:
    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce(void* const* value);
};

// Takes a slot from the pool at +0x800, stores the value in it and links it into the list at +0x200; false when the
// pool is exhausted.
bool PooledQueue::BSTLocklessQueue_ObjQueueBase_AllocAndProduce(void* const* value)
{
    void** slot = BSTLocklessQueue_PtrMultiProdCons_Next((SlotPool*)((char*)this + 0x800));
    if (!slot)
        return false;
    *slot = *value;
    BSTLocklessQueue_PtrMultiProdCons_Add_7((SlotList*)((char*)this + 0x200), slot);
    return true;
}
}   // namespace f4m_140d2c5c0

// @f4 0x140d2c600
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>,MuzzleFlash const *,32,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2c610 {
struct Object;

struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100[0x400];
    uint8_t unknown500[0x8];
};

void BSTLocklessQueue_PtrMultiProdCons_Add_8(uint8_t*, void**);
void** BSTLocklessQueue_PtrMultiProdCons_Next_2(uint8_t*);  // RingQueuePop_140d30890 (src: f4decomp symbol map)

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_2(Object* object, void** entry)
{
    void** node;

    node = BSTLocklessQueue_PtrMultiProdCons_Next_2(object->unknown500);
    if (node == NULL)
    {
        return false;
    }
    *node = *entry;
    BSTLocklessQueue_PtrMultiProdCons_Add_8(object->unknown100, node);
    return true;
}
}   // namespace f4m_140d2c610

// @f4 0x140d2c650
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>,MovieResource,4,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2c660 {
// src: PC_PDB_2019 0x140d2c660
struct MovieResource {
    void* pTextureSet;
    unsigned int uiQueueFrame;
};

MovieResource* BSTLocklessQueue_PtrMultiProdCons_Next_3(void* apQueue);
void BSTLocklessQueue_PtrMultiProdCons_Add(void* apQueue, MovieResource* apNode);

struct MovieObjQueue {
    unsigned char pad_0000[0x80];
    unsigned char queued[0x280];
    unsigned char freeList[0x280];

    bool AllocAndProduce(MovieResource const& apObj);
};

bool MovieObjQueue::AllocAndProduce(MovieResource const& apObj) {
    MovieResource* node = BSTLocklessQueue_PtrMultiProdCons_Next_3(freeList);
    if (node == 0) {
        return false;
    }
    *node = apObj;
    BSTLocklessQueue_PtrMultiProdCons_Add(queued, node);
    return true;
}
}   // namespace f4m_140d2c660

// @f4 0x140d2c6b0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048   bstlocklessqueue.h:358
namespace f4m_140d2c6c0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_4(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_9(void* self, void* param);

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_3(void* self, uint32_t* param)
{
    void* result = BSTLocklessQueue_PtrMultiProdCons_Next_4((uint8_t*)self + 0xa200);
    if (result == nullptr) {
        return false;
    }
    *(uint32_t*)result = *param;
    BSTLocklessQueue_PtrMultiProdCons_Add_9((uint8_t*)self + 0x2000, result);
    return true;
}
}   // namespace f4m_140d2c6c0

// @f4 0x140d2c700
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64,0>   bstlocklessqueue.h:358
namespace f4m_140d2c710 {
struct ValueQueueOwner {
    uint8_t unknown000[0x100];
    uint8_t queue[0x600];  // 0x100
    uint8_t pool[0x100];   // 0x700
};

uint32_t* BSTLocklessQueue_PtrMultiProdCons_Next_5(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* queue, uint32_t* node);

// src: reasoned name (takes a node from the pool, stores the value in it and queues it; false when the pool is empty)
bool QueueValue(ValueQueueOwner* owner, const uint32_t* value)
{
    uint32_t* node = BSTLocklessQueue_PtrMultiProdCons_Next_5(owner->pool);
    if (!node)
        return false;
    *node = *value;
    BSTLocklessQueue_PtrMultiProdCons_Add_2(owner->queue, node);
    return true;
}
}   // namespace f4m_140d2c710

// @f4 0x140d2c750
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPoint   bstlocklessqueue.h:358
namespace f4m_140d2c760 {
struct DshRing_140d30b60;

void* RingQueuePop_140d30b60(DshRing_140d30b60* ring);

struct RefObj_140d2c760 {
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct Slot_140d2c760 {
    RefObj_140d2c760* obj;
};

struct Container_140d2c760 {
    char unk000[0x200];
    char unk200[0x600];
    char ring[8];
};

void BSTLocklessQueue_PtrMultiProdCons_Add_10(void* queue, Slot_140d2c760* slot);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4(Container_140d2c760* self, RefObj_140d2c760** source)
{
    Slot_140d2c760* slot = (Slot_140d2c760*)RingQueuePop_140d30b60((DshRing_140d30b60*)self->ring);
    if (slot == 0)
        return false;

    RefObj_140d2c760* incoming = *source;
    RefObj_140d2c760* previous = slot->obj;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        slot->obj = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    BSTLocklessQueue_PtrMultiProdCons_Add_10(&self->unk200, slot);
    return true;
}
}   // namespace f4m_140d2c760

// @f4 0x140d2c7e0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>::   bstlocklessqueue.h:358
namespace f4m_140d2c7f0 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_6(uint64_t);
void BSTSmartPointer_op_assign(uint64_t, uint64_t);
void BSTLocklessQueue_PtrMultiProdCons_Add_3(uint64_t, uint64_t);

uint8_t BSTLocklessQueue_ObjQueueBase_AllocAndProduce_5(int64_t argument1,uint64_t argument2)

{
  int64_t value1;
  
  value1 = BSTLocklessQueue_PtrMultiProdCons_Next_6((uint64_t)(argument1 + 0x800));
  if (value1 == 0) {
    return 0;
  }
  BSTSmartPointer_op_assign((uint64_t)(value1),(uint64_t)(argument2));
  BSTLocklessQueue_PtrMultiProdCons_Add_3((uint64_t)(argument1 + 0x200),(uint64_t)(value1));
  return 1;
}
}   // namespace f4m_140d2c7f0

// @f4 0x140d2c850
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>,NiPointer<BSCloneReserver>,64,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2c860 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RingQueue_140d2c860;

class Shared_140d2c860
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Slot_140d2c860
{
    Shared_140d2c860* object;
};

struct Owner_140d2c860
{
    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_6(Shared_140d2c860** source);

    char pad000[0x200];
    char queue200[0x600];           // 0x200
    char queue800[8];               // 0x800
};

Slot_140d2c860* BSTLocklessQueue_PtrMultiProdCons_Next_7(void* queue) throw();
void BSTLocklessQueue_PtrMultiProdCons_Add_4(void* queue, Slot_140d2c860* slot) throw();

bool Owner_140d2c860::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_6(Shared_140d2c860** source)
{
    Slot_140d2c860* slot = BSTLocklessQueue_PtrMultiProdCons_Next_7(queue800);
    if (!slot)
        return false;
    Shared_140d2c860* old = slot->object;
    Shared_140d2c860* incoming = *source;
    if (old != incoming) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot->object = incoming;
        if (old) {
            if (AtomicDecrement(&old->refCount) == 0)
                old->Destroy();
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_Add_4(queue200, slot);
    return true;
}
}   // namespace f4m_140d2c860

// @f4 0x140d2c8e0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2c8f0 {
// addr: 0x140d2c8f0
// src: public symbol PC_PDB_2019 0x140d2c8f0
// BSTLocklessQueue::ObjQueueBase<PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::AllocAndProduce

class BSTempEffect_140d2c8f0
{
public:
    virtual ~BSTempEffect_140d2c8f0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long uiRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140d2c8f0
{
public:
    NiPointer_140d2c8f0& operator=(const NiPointer_140d2c8f0& rhs)
    {
        T* old = m_pObject;
        T* p = rhs.m_pObject;
        if (old != p)
        {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

typedef NiPointer_140d2c8f0<BSTempEffect_140d2c8f0> TempEffectPtr_140d2c8f0;

class PtrMultiProdCons_140d2c8f0
{
public:
    TempEffectPtr_140d2c8f0* BSTLocklessQueue_PtrMultiProdCons_Next_8(); // Next
    void BSTLocklessQueue_PtrMultiProdCons_Add_11(TempEffectPtr_140d2c8f0* apObj); // Add

    char pad[0x8200];
};

class ObjQueueBase_140d2c8f0
{
public:
    TempEffectPtr_140d2c8f0 Objects[2048];
    PtrMultiProdCons_140d2c8f0 Queued;
    PtrMultiProdCons_140d2c8f0 Free;

    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_7(const TempEffectPtr_140d2c8f0& apObj);
};

bool ObjQueueBase_140d2c8f0::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_7(const TempEffectPtr_140d2c8f0& apObj)
{
    TempEffectPtr_140d2c8f0* pSlot = Free.BSTLocklessQueue_PtrMultiProdCons_Next_8();
    if (!pSlot)
        return false;
    *pSlot = apObj;
    Queued.BSTLocklessQueue_PtrMultiProdCons_Add_11(pSlot);
    return true;
}
}   // namespace f4m_140d2c8f0

// @f4 0x140d2c970
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>,NiPointer<BSTempEffect>,16,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2c980 {
struct RefObj_140d2c980 {
    virtual void Dtor();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RingQueue_140d30e30 { char data[0x100]; };
struct List_140d2c340 { char data[0x300]; };
void* RingQueuePop_140d30e30(RingQueue_140d30e30* q);
void BSTLocklessQueue_PtrMultiProdCons_Add_12(List_140d2c340* list, void* item);

struct Slot_140d2c980 {
    RefObj_140d2c980* ref;
};

struct Owner_140d2c980 {
    char pad0[0x80];
    List_140d2c340 list;
    RingQueue_140d30e30 queue;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_8(Owner_140d2c980* self, RefObj_140d2c980** src)
{
    Slot_140d2c980* slot = (Slot_140d2c980*)RingQueuePop_140d30e30(&self->queue);
    if (!slot)
        return false;
    RefObj_140d2c980* old = slot->ref;
    RefObj_140d2c980* nw = *src;
    if (old != nw) {
        if (nw)
            _InterlockedIncrement(&nw->refCount);
        slot->ref = nw;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    BSTLocklessQueue_PtrMultiProdCons_Add_12(&self->list, slot);
    return true;
}
}   // namespace f4m_140d2c980

// @f4 0x140d2ca00
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>,NiPointer<NiAVObject>,64,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2ca10 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_9(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_5(void* self, void* item);

struct RefCounted_140d2ca10 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_140d2ca10 {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_9(Cls_140d2ca10* self, void** value)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next_9(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *value;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140d2ca10*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted_140d2ca10*>(old)->refCount, -1) - 1;
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_Add_5(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace f4m_140d2ca10

// @f4 0x140d2ca90
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>,NiPointer<QueuedFile>,64,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_140d2caa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


void* BSTLocklessQueue_PtrMultiProdCons_Add_6(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_Next_10(void*);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_10(Object* apArg1, Object3* apArg2)
{
    Object2* result = (Object2*)(BSTLocklessQueue_PtrMultiProdCons_Next_10(&apArg1->m800));
    if (result == 0)
    {
        return 0;
    }
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value4 = apArg2->m0;
        Object5* value5 = result->m0;
        if (apArg2->m0 != 0)
        {
            void* value2 = apArg2->m0;
            void* value3 = result->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m30);
            value4 = value2;
            value5 = (Object5*)value3;
        }
        result->m0 = (Object5*)value4;
        if (value5 != 0)
        {
            long result2 = _InterlockedDecrement((long*)&value5->m30);
            if ((result2) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_Add_6(&apArg1->m200, result);
    return true;
}
}   // namespace f4m_140d2caa0

// @f4 0x140d2cc30
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2cc40 {
extern "C" long _InterlockedDecrement(volatile long*);

struct GraphManager
{
    volatile long refCount;        // 0x08 (compiler vptr at 0x00)
    virtual void Destroy(int) = 0; // slot 0
};
struct Ptr { GraphManager* p; };
struct Queue { bool QueueWithOverflow_Pop_5(Ptr& out); };
struct CleanupQueue
{
    uint8_t pad[0x80];
    Queue queue;                   // 0x80
    bool CleanNextItem();
};

// src: PC_PDB_2019 0x140d2cc40
bool CleanupQueue::CleanNextItem()
{
    Ptr out = {0};
    bool result = this->queue.QueueWithOverflow_Pop_5(out);
    if (out.p)
    {
        if (_InterlockedDecrement(&out.p->refCount) == 0)
            out.p->Destroy(1);
    }
    return result;
}
}   // namespace f4m_140d2cc40

// @f4 0x140d2cc80
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2cc90 {
extern "C" bool QueueWithOverflow_Pop_6(void* self, void** out);
extern "C" void TESDataHandler_ReleaseForm(void* self, void* ptr);
extern "C" void* DAT_1458cf080;

extern "C" bool CleanupQueue_CleanNextItem(void* self)
{
    void* local;
    bool result = QueueWithOverflow_Pop_6(reinterpret_cast<uint8_t*>(self) + 0x80, &local);
    if (result) {
        void* p = local;
        TESDataHandler_ReleaseForm(DAT_1458cf080, p);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, int);
            Fn fn = reinterpret_cast<Fn>(vtbl[0]);
            fn(p, 1);
        }
    }
    return result;
}
}   // namespace f4m_140d2cc90

// @f4 0x140d2cdb0
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2cdc0 {
extern "C" bool QueueWithOverflow_Pop_7(void* self, void* out);
extern "C" void Movie_HandleDelete(void* ptr);
extern "C" void QueueWithOverflow_Push_3(void* self, void* out);
extern "C" uint32_t Main_iFrameCounter;

struct Cls_140d2cdc0 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x680];
    uint8_t unk700[0x10];
};

struct Buf_140d2cdc0 {
    void* data;
    uint32_t count;
};

extern "C" bool CleanupQueue_CleanNextItem_2(Cls_140d2cdc0* self)
{
    Buf_140d2cdc0 buf;
    buf.data = nullptr;
    buf.count = 0;
    bool ok = QueueWithOverflow_Pop_7(self->unk80, &buf);
    if (ok) {
        uint32_t diff = Main_iFrameCounter - buf.count;
        if (diff >= 2) {
            Movie_HandleDelete(buf.data);
            return ok;
        }
        QueueWithOverflow_Push_3(self->unk700, &buf);
    }
    return ok;
}
}   // namespace f4m_140d2cdc0

// @f4 0x140d2ce30
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2ce40 {
// src: PDB 1.10.155 0x140d2ce40 (function name; the shared map does not name this address)
// src: PDB 1.10.155 (class, struct, member, method, parameter and local names, layouts and template arguments of the stand-in types)

// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the destructor)
class MuzzleFlash
{
public:
    ~MuzzleFlash();
};

namespace BSTLocklessQueue
{
// src: PDB 1.10.155 (member, Add, Next); a private stand-in until include/ has it
template <class T, unsigned int Capacity, unsigned int Flags>
class PtrMultiProdCons
{
public:
    void Add(T* apItem);
    T* Next();

    T* QueueA[Capacity];
    uint8_t unknown400[0x200];
};

// src: PDB 1.10.155 (members, Consume, FreeObject); a private stand-in until include/ has it
template <class Queue, class T, unsigned int Capacity, unsigned int Flags>
class ObjQueueBase
{
public:
    T* Consume() { return Queued.Next(); }
    void FreeObject(T* apObject) { Free.Add(apObject); }

    T ObjectA[Capacity];
    Queue Queued;
    Queue Free;
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int Capacity, unsigned int Flags>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Capacity * 2, Flags>, T, Capacity, Flags>
{
};
}

// src: PDB 1.10.155 (Deallocate); a private stand-in until include/ has it
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMemory) const;
};

// src: PDB 1.10.155 (base, members, Page with its members, PageEnd, RemoveHeadPage, QEmpty, QFront, ClearFront and
// their parameters, the destructor); a private stand-in until include/ has it
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (members, Pop and its parameter); a private stand-in until include/ has it
template <class T, int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& arItem);

    BSTLocklessQueue::ObjMultiProdCons<T, Capacity, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

// src: PDB 1.10.155 (the queue interface's virtual functions)
class IGCQueue
{
public:
    virtual ~IGCQueue() {}
    virtual bool PumpQueue() = 0;
    virtual const char* GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

// src: PDB 1.10.155 (the traits, the static-buffer policy, the singleton base with its policy as its private base and
// QInstancePtr, the singleton and its destructor, which clears the instance pointer)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T*& QInstancePtr();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    ~BSTSingletonSDM() { this->QInstancePtr() = 0; }
};


// The queue's Pop, a class template member defined beside the class as the original's header defines it. The game
// keeps it out of line (a call) but compiled its callers with this body in view.
template <class T, int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& arItem)
{
    bool bresult = false;
    T* pItem = ItemQueue.Consume();
    if (pItem)
    {
        arItem = *pItem;
        *pItem = T();
        ItemQueue.FreeObject(pItem);
        bresult = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(OverflowLock);
        if (!OverflowA.QEmpty())
        {
            arItem = OverflowA.QFront();
            OverflowA.ClearFront(true);
            bresult = true;
        }
    }

    return bresult;
}

// src: PDB 1.10.155 (the do-nothing policies and CleanupItem with its parameter)
template <class QueuePolicy>
class DoNothingCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem) { return true; }
};

template <class QueuePolicy>
class DoNothingProcessPolicy
{
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy
{
};

namespace
{
// src: PDB 1.10.155 (the policy)
struct MuzzleFlashQueuePolicy
{
    typedef const MuzzleFlash* ItemType;
    enum { QueueSizeC = 32 };
};

// src: PDB 1.10.155 (the policy, CleanupItem with its parameter): the queue owns the items
template <class QueuePolicy>
class PointerCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem)
    {
        delete arItem;
        return true;
    }
};
}

// src: PDB 1.10.155 (bases, members, the virtual functions, CleanNextItem); a private stand-in until include/ has it.
// The item type and the queue's size are reached through the policy (the names ItemType and QueueSizeC are ours: the
// PDB lists only the policy's QName)
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue,
      public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>,
                             BSTSingletonSDMOpStaticBuffer>
{
public:
    typedef typename QueuePolicy::ItemType ItemType;

    virtual ~CleanupQueue();
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();

private:
    bool CleanNextItem();

public:
    uint8_t unknown009[0x77];
    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::QueueSizeC> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

typedef CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>
    MuzzleFlashCleanupQueue;

template <>
bool MuzzleFlashCleanupQueue::CleanNextItem()
{
    ItemType topItem;
    bool bresult = ItemQueue.Pop(topItem);
    if (bresult)
        ItemCleanupPolicy.CleanupItem(topItem);
    return bresult;
}
}   // namespace f4m_140d2ce40

// @f4 0x140d2cea0
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2ceb0 {
struct Object_140d2ceb0;
struct Object2_140d2ceb0;

struct Object_140d2ceb0
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2_140d2ceb0
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Holder_140d2ceb0
{
    Object2_140d2ceb0* ptr;

    void Release()
    {
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
                ptr->unk0(1);
        }
    }
};


unsigned char QueueWithOverflow_Pop_4(void*, void*);

int CleanupQueue_CleanNextItem_3(Object_140d2ceb0* apArg1)
{
    Holder_140d2ceb0 tmp;
    tmp.ptr = 0;
    unsigned char result = QueueWithOverflow_Pop_4(&apArg1->m80, &tmp);
    tmp.Release();
    return result;
}
}   // namespace f4m_140d2ceb0

// @f4 0x140d2cef0
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2cf00 {
struct DshRing_140d30ab0;
void* RingQueuePop_140d30ab0(DshRing_140d30ab0* ring) throw();

struct Table_140d2cf00;
struct Pool_140d2cf00;
struct Source_140d2cf00;
struct Sink_140d2cf00;

bool QueueWithOverflow_Pop_8(Source_140d2cf00* source, uint32_t* value) throw();
bool ReferenceHandleCleanupPolicy_CleanupItem(Table_140d2cf00* table, uint32_t* value) throw();
void BSTLocklessQueue_PtrMultiProdCons_Add_2(Sink_140d2cf00* sink, void* entry) throw();
uint32_t* BSTObjectArena_Reserve_4(Pool_140d2cf00* pool) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_140d2cf00
{
    explicit BSAutoLock_140d2cf00(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock_140d2cf00() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Manager_140d2cf00
{
public:
    bool CleanupQueue_CleanNextItem_4();

    char pad00[0x80];
    char source[0xe00 - 0x80];              // 0x80
    char table[0x13480 - 0xe00];            // 0xe00
    char sink[0x13a80 - 0x13480];           // 0x13480
    char ring[0x14080 - 0x13a80];           // 0x13a80
    BSSpinLock lock;                        // 0x14080
    char pool[8];                           // 0x14088
};

bool Manager_140d2cf00::CleanupQueue_CleanNextItem_4()
{
    uint32_t value = 0;
    bool result = QueueWithOverflow_Pop_8((Source_140d2cf00*)source, &value);
    if (result && !ReferenceHandleCleanupPolicy_CleanupItem((Table_140d2cf00*)table, &value))
    {
        uint32_t* entry = (uint32_t*)RingQueuePop_140d30ab0((DshRing_140d30ab0*)ring);
        if (entry)
        {
            *entry = value;
            BSTLocklessQueue_PtrMultiProdCons_Add_2((Sink_140d2cf00*)sink, entry);
        }
        else
        {
            BSAutoLock_140d2cf00 guard(&lock);
            uint32_t* node = BSTObjectArena_Reserve_4((Pool_140d2cf00*)pool);
            if (node)
                *node = value;
        }
    }
    return result;
}
}   // namespace f4m_140d2cf00

// @f4 0x140d2d090
// `anonymous namespace'::FormPointerCleanupPolicy<`anonymous namespace'::BaseObjectQueuePolicy>::CleanupItem   deferreddeleter.cpp:280
namespace f4m_140d2d0a0 {
void TESDataHandler_ReleaseForm(char*, char*);
extern char* DAT_1458cf080;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FormPointerCleanupPolicy_CleanupItem(char* arg0, char* arg1)
{
    char* value1 = DAT_1458cf080;
    char* value2 = *reinterpret_cast<char**>(arg1);
    TESDataHandler_ReleaseForm(value1, value2);
    char* value4 = *reinterpret_cast<char**>(arg1);
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    return true;
}
}   // namespace f4m_140d2d0a0

// @f4 0x140d2d0d0
// `anonymous namespace'::MovieResourceCleanupPolicy<`anonymous namespace'::MovieResourceQueuePolicy>::CleanupItem   deferreddeleter.cpp:336
namespace f4m_140d2d0e0 {
// src: reasoned name (a rate-limited update check)

extern "C" unsigned int Main_iFrameCounter;

extern "C" void Movie_HandleDelete(void* object);

// What the check looks at: the object to update and the tick it was last touched.
struct TimedUpdate {
    void* object;
    unsigned int lastTick;
};

// Runs the update when at least two ticks have passed since the object was last touched.
bool MovieResourceCleanupPolicy_CleanupItem(void* self, TimedUpdate* update)
{
    if (Main_iFrameCounter - update->lastTick >= 2) {
        Movie_HandleDelete(update->object);
        return true;
    }
    return false;
}
}   // namespace f4m_140d2d0e0

// @f4 0x140d2d100
// `anonymous namespace'::PointerCleanupPolicy<`anonymous namespace'::MuzzleFlashQueuePolicy>::CleanupItem   deferreddeleter.cpp:266
namespace f4m_140d2d110 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void MuzzleFlash_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PointerCleanupPolicy_CleanupItem(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        MuzzleFlash_dtor(value1);
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
    return true;
}
}   // namespace f4m_140d2d110

// @f4 0x140d2d330
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d340 {
extern __declspec(thread) uint32_t etMemContextS;

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class Shared_FUN_1401bdc10
{
public:
	~Shared_FUN_1401bdc10() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	volatile long refCount;
	char data[28];
};

struct Scope_140d2d340 {
	uint32_t saved;
	Scope_140d2d340() throw() : saved(etMemContextS) { etMemContextS = 0x56; }
	~Scope_140d2d340() throw() { etMemContextS = saved; }
};

struct Handle_140d2d340
{
	Handle_140d2d340(const Handle_140d2d340& o) throw() : p(o.p)
	{
		if (p)
			_InterlockedIncrement(&p->refCount);
	}
	~Handle_140d2d340() throw()
	{
		Shared_FUN_1401bdc10* s = p;
		if (s && _InterlockedDecrement(&s->refCount) == 0)
			delete s;
	}
	Shared_FUN_1401bdc10* p;
};

void CleanupQueue_CleanupNow_5(void* unused, Handle_140d2d340* src)
{
	Scope_140d2d340 scope;
	Shared_FUN_1401bdc10* p = src->p;
	if (p)
	{
		_InterlockedIncrement(&p->refCount);
		if (_InterlockedDecrement(&p->refCount) == 0)
			delete p;
	}
}
}   // namespace f4m_140d2d340

// @f4 0x140d2d420
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d430 {
extern __declspec(thread) int32_t etMemContextS;
extern uint32_t Main_iFrameCounter;

struct BINKTEXTURESET;

struct MovieResource
{
    BINKTEXTURESET* pTextureSet;
    uint32_t uiQueueFrame;
    uint32_t pad0c;
};

class Movie
{
public:
    static void HandleDelete(BINKTEXTURESET* apTextureSet);
};

template <typename T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& arItem);
};

struct AllocContext
{
    int32_t previous;

    void Enter(int32_t aContext)
    {
        previous = etMemContextS;
        etMemContextS = aContext;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct CleanupQueue_140d2d430
{
    uint64_t unk00[16];
    QueueWithOverflow<MovieResource, 4> ItemQueue;

    void CleanupQueue_CleanupNow_3(const MovieResource& aItem);
};

void CleanupQueue_140d2d430::CleanupQueue_CleanupNow_3(const MovieResource& aItem)
{
    AllocContext allocContext;
    allocContext.Enter(0x46);

    MovieResource aprocessedItem = aItem;
    if (Main_iFrameCounter - aprocessedItem.uiQueueFrame >= 2)
    {
        Movie::HandleDelete(aprocessedItem.pTextureSet);
    }
    else
    {
        ItemQueue.Push(aprocessedItem);
    }

    allocContext.Leave();
}
}   // namespace f4m_140d2d430

// @f4 0x140d2d4a0
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d4b0 {
extern __declspec(thread) uint32_t etMemContextS;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class MuzzleFlash
{
public:
    ~MuzzleFlash();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    bool bEnabled;            // 0x00
    bool bMPSEnabled;         // 0x01
    bool bUpdateLight;        // 0x02
    float fEnableTimer;       // 0x04
    float fDurationTimer;     // 0x08
    void* spAVObject;         // 0x10
    void* spFireNode;         // 0x18
    void* spLight;            // 0x20
    void* pProjectile;        // 0x28
    void* pWeaponSource;      // 0x30
    uint32_t hParentReference;   // 0x38
};

// The memory context id of the calling thread, saved and restored around the cleanup.
struct SavedContext
{
    uint32_t value;
};

class MuzzleFlashCleanupQueue
{
public:
    void CleanupQueue_CleanupNow_2(const MuzzleFlash* const& aItem);
};

// Deletes a queued muzzle flash right away, under the muzzle-flash memory context.
// src: PC_PDB_2019 0x140d2d4b0 (CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, ...>::CleanupNow)
void MuzzleFlashCleanupQueue::CleanupQueue_CleanupNow_2(const MuzzleFlash* const& aItem)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x56;
    delete aItem;
    etMemContextS = saved.value;
}
}   // namespace f4m_140d2d4b0

// @f4 0x140d2d690
// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d2d6a0 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d2d6a0

// @f4 0x140d2d6c0
// BSTArray<IGCQueue *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d2d6d0 {
struct IGCQueue;  // IGCQueue

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IGCQueuePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d2d6d0

// @f4 0x140d2d6f0
// BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2d700 {
struct QueuePage_140d2d700 {
    uint64_t items[256];
    QueuePage_140d2d700* next;
};

struct PagedQueue_140d2d700 {
    QueuePage_140d2d700* headPage;
    QueuePage_140d2d700** tailNextPtr;
    QueuePage_140d2d700* tailPage;
    QueuePage_140d2d700* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2d700* queue, QueuePage_140d2d700* page);

inline void PagedQueue_140d2d700::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2d700* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2d700(PagedQueue_140d2d700* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2d700* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2d700

// @f4 0x140d2d820
// BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2d830 {
struct QueuePage_140d2d830 {
    uint64_t items[256];
    QueuePage_140d2d830* next;
};

struct PagedQueue_140d2d830 {
    QueuePage_140d2d830* headPage;
    QueuePage_140d2d830** tailNextPtr;
    QueuePage_140d2d830* tailPage;
    QueuePage_140d2d830* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2d830* queue, QueuePage_140d2d830* page);

inline void PagedQueue_140d2d830::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2d830* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2d830(PagedQueue_140d2d830* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2d830* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2d830

// @f4 0x140d2d950
// BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2d960 {
// src: reasoned - releases a raw block of memory to the shared memory pool.
void BSTObjectArenaHeapAlloc_Deallocate(void* apOwner, void* apBlock);

// A block holds 0x1000 bytes of fixed-size entries; the entry just past the
// payload links to the first entry of the next block.  // src: reasoned
struct EntryBlock16
{
    unsigned char data[0x1000];
    EntryBlock16* pNextEntry;   // +0x1000
};

// A chain of entry blocks handed out front to back.  // src: reasoned
struct EntryStore16
{
    EntryBlock16* pBlock;       // 0x00 block that holds the front entry
    void* pSelf;                // 0x08
    EntryBlock16* pLastBlock;   // 0x10 last block of the chain
    EntryBlock16* pFreeBlock;   // 0x18 blocks kept for reuse
    void* pReserved;            // 0x20
    unsigned char* pCursor;     // 0x28 next entry to release
    int numEntries;             // 0x30 entries still held in the front block

    void Release(bool a_releaseBlocks);
};

// Drops the front entries of the chain and then releases every block of the
// chain, recycling the blocks when a_releaseBlocks is false.
void EntryStore16::Release(bool a_releaseBlocks)
{
    while (this->numEntries != 0)
    {
        EntryBlock16* block = this->pBlock;
        this->pCursor += 0x10;
        unsigned char* end = block->data + 0x1000;
        if (this->pCursor >= end)
        {
            EntryBlock16* next = block->pNextEntry;
            if (block == this->pLastBlock)
            {
                this->pReserved = 0;
                this->pCursor = 0;
                this->pSelf = this;
                this->pLastBlock = 0;
            }
            else
            {
                this->pCursor = (unsigned char*)next;
            }
            if (a_releaseBlocks)
                BSTObjectArenaHeapAlloc_Deallocate(this, block);
            else
            {
                *(EntryBlock16**)end = this->pFreeBlock;
                this->pFreeBlock = this->pBlock;
            }
            this->pBlock = next;
        }
        --this->numEntries;
    }

    while (this->pBlock != 0)
    {
        EntryBlock16* next = this->pBlock->pNextEntry;
        if (this->pBlock == this->pLastBlock)
        {
            this->pReserved = 0;
            this->pCursor = 0;
            this->pSelf = this;
            this->pLastBlock = 0;
        }
        else
        {
            this->pCursor = (unsigned char*)next;
        }
        if (a_releaseBlocks)
            BSTObjectArenaHeapAlloc_Deallocate(this, this->pBlock);
        else
        {
            this->pBlock->pNextEntry = this->pFreeBlock;
            this->pFreeBlock = this->pBlock;
        }
        this->pBlock = next;
    }

    this->pLastBlock = 0;
    this->pReserved = 0;
    this->pCursor = 0;
    this->pSelf = this;

    if (a_releaseBlocks && this->pFreeBlock != 0)
    {
        do
        {
            EntryBlock16* next = this->pFreeBlock->pNextEntry;
            BSTObjectArenaHeapAlloc_Deallocate(this, this->pFreeBlock);
            this->pFreeBlock = next;
        } while (this->pFreeBlock != 0);
    }
}
}   // namespace f4m_140d2d960

// @f4 0x140d2da80
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2da90 {
struct QueuePage_140d2da90 {
    uint32_t items[256];
    QueuePage_140d2da90* next;
};

struct PagedQueue_140d2da90 {
    QueuePage_140d2da90* headPage;
    QueuePage_140d2da90** tailNextPtr;
    QueuePage_140d2da90* tailPage;
    QueuePage_140d2da90* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2da90* queue, QueuePage_140d2da90* page);

inline void PagedQueue_140d2da90::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2da90* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2da90(PagedQueue_140d2da90* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2da90* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2da90

// @f4 0x140d2dbb0
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2dbc0 {
struct RefObj_140d2dbc0 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_140d2dbc0 {
    RefObj_140d2dbc0* ptr;
    ~QueueElem_140d2dbc0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2dbc0 {
    QueueElem_140d2dbc0 items[256];
    QueuePage_140d2dbc0* next;
};

struct PagedQueue_140d2dbc0 {
    QueuePage_140d2dbc0* headPage;
    QueuePage_140d2dbc0** tailNextPtr;
    QueuePage_140d2dbc0* tailPage;
    QueuePage_140d2dbc0* freePages;
    QueueElem_140d2dbc0* writePtr;
    QueueElem_140d2dbc0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2dbc0* queue, QueuePage_140d2dbc0* page);

inline void PagedQueue_140d2dbc0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2dbc0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2dbc0(PagedQueue_140d2dbc0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2dbc0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2dbc0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dbc0

// @f4 0x140d2dd00
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2dd10 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140d2dd10
template <>
void BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::Clear(bool freePages)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dd10

// @f4 0x140d2de90
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2dea0 {
struct RefObj_140d2dea0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d2dea0 {
    RefObj_140d2dea0* ptr;
    ~QueueElem_140d2dea0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2dea0 {
    QueueElem_140d2dea0 items[256];
    QueuePage_140d2dea0* next;
};

struct PagedQueue_140d2dea0 {
    QueuePage_140d2dea0* headPage;
    QueuePage_140d2dea0** tailNextPtr;
    QueuePage_140d2dea0* tailPage;
    QueuePage_140d2dea0* freePages;
    QueueElem_140d2dea0* writePtr;
    QueueElem_140d2dea0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2dea0* queue, QueuePage_140d2dea0* page);

inline void PagedQueue_140d2dea0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2dea0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2dea0(PagedQueue_140d2dea0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2dea0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2dea0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dea0

// @f4 0x140d2dfe0
// BSTObjectArena<NiPointer<BSTempEffect>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2dff0 {
struct RefObj_140d2dff0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d2dff0 {
    RefObj_140d2dff0* ptr;
    ~QueueElem_140d2dff0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2dff0 {
    QueueElem_140d2dff0 items[256];
    QueuePage_140d2dff0* next;
};

struct PagedQueue_140d2dff0 {
    QueuePage_140d2dff0* headPage;
    QueuePage_140d2dff0** tailNextPtr;
    QueuePage_140d2dff0* tailPage;
    QueuePage_140d2dff0* freePages;
    QueueElem_140d2dff0* writePtr;
    QueueElem_140d2dff0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2dff0* queue, QueuePage_140d2dff0* page);

inline void PagedQueue_140d2dff0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2dff0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2dff0(PagedQueue_140d2dff0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2dff0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2dff0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dff0

// @f4 0x140d2e130
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2e140 {
struct RefObj_140d2e140 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d2e140 {
    RefObj_140d2e140* ptr;
    ~QueueElem_140d2e140() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2e140 {
    QueueElem_140d2e140 items[256];
    QueuePage_140d2e140* next;
};

struct PagedQueue_140d2e140 {
    QueuePage_140d2e140* headPage;
    QueuePage_140d2e140** tailNextPtr;
    QueuePage_140d2e140* tailPage;
    QueuePage_140d2e140* freePages;
    QueueElem_140d2e140* writePtr;
    QueueElem_140d2e140* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2e140* queue, QueuePage_140d2e140* page);

inline void PagedQueue_140d2e140::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2e140* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2e140(PagedQueue_140d2e140* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2e140();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2e140* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2e140

// @f4 0x140d2e280
// BSTObjectArena<NiPointer<QueuedFile>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2e290 {
struct RefObj_140d2e290 {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem_140d2e290 {
    RefObj_140d2e290* ptr;
    ~QueueElem_140d2e290() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2e290 {
    QueueElem_140d2e290 items[256];
    QueuePage_140d2e290* next;
};

struct PagedQueue_140d2e290 {
    QueuePage_140d2e290* headPage;
    QueuePage_140d2e290** tailNextPtr;
    QueuePage_140d2e290* tailPage;
    QueuePage_140d2e290* freePages;
    QueueElem_140d2e290* writePtr;
    QueueElem_140d2e290* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2e290* queue, QueuePage_140d2e290* page);

inline void PagedQueue_140d2e290::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2e290* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2e290(PagedQueue_140d2e290* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2e290();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2e290* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2e290

// @f4 0x140d2e3d0
// BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e3e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e3e0

// @f4 0x140d2e410
// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e420 {
// Storage of a lock-free producer/consumer queue: 64 slots followed by the
// cursors, each cursor on its own 128-byte line. // src: PDB 1.10.155
struct PtrMultiProdConsMuzzleFlash
{
    const void* slots[64];          // 0x000
    unsigned int uiQueueStart;      // 0x200
    unsigned int padStart[31];
    unsigned int uiQueueFetched;    // 0x280
    unsigned int padFetched[31];
    unsigned int uiQueueEnd;        // 0x300
    unsigned int padEnd[31];
    unsigned int uiQueueAlloced;    // 0x380
};

void memset_f(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *, 64, 0>::Clear
// src: PDB 1.10.155
void BSTLocklessQueue_PtrMultiProdCons_Clear_2(PtrMultiProdConsMuzzleFlash* apQueue)
{
    memset_f(reinterpret_cast<__int64>(apQueue), 0, sizeof(apQueue->slots));
    apQueue->uiQueueStart = 0;
    apQueue->uiQueueEnd = 0;
    apQueue->uiQueueFetched = 0;
    apQueue->uiQueueAlloced = 0;
}
}   // namespace f4m_140d2e420

// @f4 0x140d2e490
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e4a0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_3: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140d2e4a0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140d2e4a0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_3();

    uint64_t       table[0x1000];  // 0
    Bucket_140d2e4a0 buckets[4];    // 8000
};

void Object_140d2e4a0::BSTLocklessQueue_PtrMultiProdCons_Clear_3()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140d2e4a0

// @f4 0x140d2e4d0
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e4e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_4(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e4e0

// @f4 0x140d2e510
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e520 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_5(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e520

// @f4 0x140d2e550
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e560 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_6(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e560

// @f4 0x140d2e590
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e5a0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_7(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e5a0

// @f4 0x140d2e5d0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e5e0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_8: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140d2e5e0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140d2e5e0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_8();

    uint64_t       table[0x1000];  // 0
    Bucket_140d2e5e0 buckets[4];    // 8000
};

void Object_140d2e5e0::BSTLocklessQueue_PtrMultiProdCons_Clear_8()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140d2e5e0

// @f4 0x140d2e610
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e620 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_9: clears the object's 0x100-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140d2e620 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140d2e620 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_9();

    uint64_t       table[0x20];  // 0
    Bucket_140d2e620 buckets[4];    // 100
};

void Object_140d2e620::BSTLocklessQueue_PtrMultiProdCons_Clear_9()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140d2e620

// @f4 0x140d2e650
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e660 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_10(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e660

// @f4 0x140d2e690
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e6a0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_11(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e6a0

// @f4 0x140d2e6d0
// BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e6e0 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_140d2e6e0 {
    uint64_t items[256];
    Page_140d2e6e0* next;
};

struct ChunkQueue_140d2e6e0 {
    Page_140d2e6e0* head;
    Page_140d2e6e0** tailNext;
    Page_140d2e6e0* tail;
    Page_140d2e6e0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e6e0(ChunkQueue_140d2e6e0* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e6e0* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e6e0* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e6e0* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e6e0

// @f4 0x140d2e760
// BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e770 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_140d2e770 {
    uint64_t items[256];
    Page_140d2e770* next;
};

struct ChunkQueue_140d2e770 {
    Page_140d2e770* head;
    Page_140d2e770** tailNext;
    Page_140d2e770* tail;
    Page_140d2e770* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e770(ChunkQueue_140d2e770* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e770* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e770* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e770* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e770

// @f4 0x140d2e7f0
// BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e800 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item_140d2e800 {
    char data[16];
};

struct Page_140d2e800 {
    Item_140d2e800 items[256];
    Page_140d2e800* next;
};

struct ChunkQueue_140d2e800 {
    Page_140d2e800* head;
    Page_140d2e800** tailNext;
    Page_140d2e800* tail;
    Page_140d2e800* freeList;
    Item_140d2e800* headPtr;
    Item_140d2e800* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e800(ChunkQueue_140d2e800* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e800* cur = q->head;
    Item_140d2e800* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e800* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e800* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e800

// @f4 0x140d2e880
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e890 {
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::ClearFront  // src: PDB 1.10.155

extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* apArena, void* apPage);  // BSTObjectArenaHeapAlloc::Deallocate

// Arena of 256 BSPointerHandle objects (4 bytes each) per page; the page links its next page after the buffer.
struct BSTObjectArena
{
    struct Page
    {
        char cBuffer[0x400];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

void BSTObjectArena_ClearFront(BSTObjectArena* apArena, bool abFreeMemory)
{
    apArena->pCurrHeadPos += 4;
    BSTObjectArena::Page* pHead = apArena->pHead;
    if (apArena->pCurrHeadPos < (char*)&pHead->pNext)
    {
        --apArena->Size;
        return;
    }
    BSTObjectArena::Page* pNext = pHead->pNext;
    if (pHead == apArena->pCurr)
    {
        apArena->ppTail = (BSTObjectArena::Page**)apArena;
        apArena->pCurrAddPos = nullptr;
        apArena->pCurrHeadPos = nullptr;
        apArena->pCurr = nullptr;
    }
    else
    {
        apArena->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(apArena, pHead);
        --apArena->Size;
        apArena->pHead = pNext;
        return;
    }
    pHead->pNext = apArena->pAvail;
    BSTObjectArena::Page* oldHead = apArena->pHead;
    apArena->pHead = pNext;
    apArena->pAvail = oldHead;
    --apArena->Size;
}
}   // namespace f4m_140d2e890

// @f4 0x140d2e910
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e920 {
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct RefCounted_140d2e920 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[4];
};

struct Cls_140d2e920 {
    void* vtable;
    uint8_t unk08[0x20];
    RefCounted_140d2e920** cur;
    uint32_t count;
};

extern "C" void BSTObjectArena_ClearFront_2(Cls_140d2e920* self, uint8_t flag)
{
    RefCounted_140d2e920* p = *self->cur;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    self->cur = self->cur + 1;
    if (self->cur >= reinterpret_cast<RefCounted_140d2e920**>(self->vtable) + 0x100) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->count;
}
}   // namespace f4m_140d2e920

// @f4 0x140d2e970
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e980 {
extern "C" void BipedAnim_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void BSTObjectArena_RemoveHeadPage_2(void* self, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140d2e980 {
    volatile long refCount;
};

struct Cls_140d2e980 {
    uint8_t unk00[0x28];
    void** unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront_3(Cls_140d2e980* self, bool flag)
{
    RefCounted_140d2e980* rdi = static_cast<RefCounted_140d2e980*>(*self->unk28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            BipedAnim_dtor(rdi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
        }
    }
    void* base = *reinterpret_cast<void**>(self);
    self->unk28 = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 8);
    if (reinterpret_cast<uint8_t*>(self->unk28) >= reinterpret_cast<uint8_t*>(base) + 0x800) {
        BSTObjectArena_RemoveHeadPage_2(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_140d2e980

// @f4 0x140d2ea00
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2ea10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10;

void BSTObjectArena_RemoveHeadPage_3(PointerQueueEA10* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_4 drops the front entry.
struct PointerQueueEA10
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_4(bool a_arg);
};

void PointerQueueEA10::BSTObjectArena_ClearFront_4(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_3(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2ea10

// @f4 0x140d2ea60
// BSTObjectArena<NiPointer<BSTempEffect>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2ea70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA70
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA70*  m_next;        // 800
};

struct PointerQueueEA70;

void BSTObjectArena_RemoveHeadPage_4(PointerQueueEA70* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_5 drops the front entry.
struct PointerQueueEA70
{
	PointerQueuePageEA70*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_5(bool a_arg);
};

void PointerQueueEA70::BSTObjectArena_ClearFront_5(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_4(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2ea70

// @f4 0x140d2eac0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2ead0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEAD0
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEAD0*  m_next;        // 800
};

struct PointerQueueEAD0;

void BSTObjectArena_RemoveHeadPage_5(PointerQueueEAD0* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_6 drops the front entry.
struct PointerQueueEAD0
{
	PointerQueuePageEAD0*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_6(bool a_arg);
};

void PointerQueueEAD0::BSTObjectArena_ClearFront_6(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_5(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2ead0

// @f4 0x140d2eb20
// BSTObjectArena<NiPointer<QueuedFile>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2eb30 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<RefObjectCountAt30> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30;

void BSTObjectArena_RemoveHeadPage_6(PointerQueueEB30* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_7 drops the front entry.
struct PointerQueueEB30
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<RefObjectCountAt30>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_7(bool a_arg);
};

void PointerQueueEB30::BSTObjectArena_ClearFront_7(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_6(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2eb30

// @f4 0x140d2ee90
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2eea0 {
// src: reasoned name

extern unsigned char DAT_142d3b4e0[];

void* CleanupQueue_GetName()
{
    return DAT_142d3b4e0;
}
}   // namespace f4m_140d2eea0

// @f4 0x140d2eea0
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2eeb0 {
// src: reasoned name

extern unsigned char DAT_142d3b490[];

void* CleanupQueue_GetName_2()
{
    return DAT_142d3b490;
}
}   // namespace f4m_140d2eeb0

// @f4 0x140d2eeb0
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2eec0 {
// src: reasoned name

extern unsigned char DAT_142d3b4a8[];

void* CleanupQueue_GetName_3()
{
    return DAT_142d3b4a8;
}
}   // namespace f4m_140d2eec0

// @f4 0x140d2eec0
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2eed0 {
// src: reasoned name

extern unsigned char DAT_142d3b4f8[];

void* CleanupQueue_GetName_4()
{
    return DAT_142d3b4f8;
}
}   // namespace f4m_140d2eed0

// @f4 0x140d2eed0
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2eee0 {
// src: reasoned name

extern unsigned char DAT_142d3b550[];

void* CleanupQueue_GetName_5()
{
    return DAT_142d3b550;
}
}   // namespace f4m_140d2eee0

// @f4 0x140d2eee0
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2eef0 {
// src: reasoned name

extern unsigned char DAT_142d3b590[];

void* CleanupQueue_GetName_6()
{
    return DAT_142d3b590;
}
}   // namespace f4m_140d2eef0

// @f4 0x140d2eef0
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2ef00 {
// src: reasoned name

extern unsigned char DAT_142d3b570[];

void* CleanupQueue_GetName_7()
{
    return DAT_142d3b570;
}
}   // namespace f4m_140d2ef00

// @f4 0x140d2ef00
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2ef10 {
// src: reasoned name

extern unsigned char DAT_142d3b530[];

void* CleanupQueue_GetName_8()
{
    return DAT_142d3b530;
}
}   // namespace f4m_140d2ef10

// @f4 0x140d2ef10
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2ef20 {
// src: reasoned name

extern unsigned char DAT_142d3b4c8[];

void* CleanupQueue_GetName_9()
{
    return DAT_142d3b4c8;
}
}   // namespace f4m_140d2ef20

// @f4 0x140d2ef20
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_140d2ef30 {
// src: reasoned name

extern unsigned char DAT_142d3b510[];

void* CleanupQueue_GetName_10()
{
    return DAT_142d3b510;
}
}   // namespace f4m_140d2ef30

// @f4 0x140d2ef30
// BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2ef40 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2ef40

// @f4 0x140d2ef50
// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2ef60 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At200And300(const int* fields) {
    const int to = fields[192];
    const int from = fields[128];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}
}   // namespace f4m_140d2ef60

// @f4 0x140d2ef70
// BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2ef80 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At80And180(const int* fields) {
    const int to = fields[96];
    const int from = fields[32];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}
}   // namespace f4m_140d2ef80

// @f4 0x140d2ef90
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2efa0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2efa0

// @f4 0x140d2efc0
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2efd0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2efd0(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2efd0

// @f4 0x140d2efe0
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2eff0 {
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,
// BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements  // src: PDB 1.10.155
struct LocklessQueueState
{
    unsigned char pad0[0x400];
    unsigned int uiQueueStart; // 0x400 // src: PDB 1.10.155
    unsigned char pad1[0xFC];
    unsigned int uiQueueEnd;   // 0x500 // src: PDB 1.10.155
};

__int64 __fastcall BSTLocklessQueue_PtrMultiProdCons_GetNumElements(LocklessQueueState* queue)
{
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { queue->uiQueueEnd, queue->uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    if (end >= start)
        return (unsigned int)(end - start);
    return (unsigned int)(end - start + 128);
}
}   // namespace f4m_140d2eff0

// @f4 0x140d2f000
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2f010 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f010(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f010

// @f4 0x140d2f020
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2f030 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f030(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f030

// @f4 0x140d2f040
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2f050 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100_140d2f050(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2f050

// @f4 0x140d2f070
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2f080 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}
}   // namespace f4m_140d2f080

// @f4 0x140d2f090
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2f0a0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f0a0(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f0a0

// @f4 0x140d2f0b0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2f0c0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f0c0(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f0c0

// @f4 0x140d2f0d0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>,TESBoundObject *,64,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f0e0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f0e0

// @f4 0x140d2f0f0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>,MuzzleFlash const *,32,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f100 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At300And400(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}
}   // namespace f4m_140d2f100

// @f4 0x140d2f110
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>,MovieResource,4,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f120 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}
}   // namespace f4m_140d2f120

// @f4 0x140d2f130
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048   bstlocklessqueue.h:373
namespace f4m_140d2f140 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtA000AndA100(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2f140

// @f4 0x140d2f160
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64,0>   bstlocklessqueue.h:373
namespace f4m_140d2f170 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At500And600(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f170

// @f4 0x140d2f180
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPoint   bstlocklessqueue.h:373
namespace f4m_140d2f190 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f190(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f190

// @f4 0x140d2f1a0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>::   bstlocklessqueue.h:373
namespace f4m_140d2f1b0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f1b0(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f1b0

// @f4 0x140d2f1c0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>,NiPointer<BSCloneReserver>,64,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f1d0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f1d0(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f1d0

// @f4 0x140d2f1e0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f1f0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtC000AndC100(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2f1f0

// @f4 0x140d2f210
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>,NiPointer<BSTempEffect>,16,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f220 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At180And280(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}
}   // namespace f4m_140d2f220

// @f4 0x140d2f230
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>,NiPointer<NiAVObject>,64,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f240 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f240(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f240

// @f4 0x140d2f250
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>,NiPointer<QueuedFile>,64,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_140d2f260 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f260(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f260

// @f4 0x140d2f270
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f280 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f280

// @f4 0x140d2f2b0
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f2c0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_2() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_2() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f2c0

// @f4 0x140d2f2f0
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f300 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_3() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_3() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f300

// @f4 0x140d2f330
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f340 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_4() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_4() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f340

// @f4 0x140d2f370
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f380 {
// Object compared here.  src: reasoned name
struct Obj {
    char pad000[0x680];
    int field680;       // +0x680
    char pad684[0xfc];
    int field780;       // +0x780
    char pad784[0x734];
    int fieldeb8;       // +0xeb8
};

// Reports whether the object's heading advanced or its flag is set.  src: reasoned name
bool CleanupQueue_HasItems_5(Obj* self)
{
    int first = self->field780;
    int second = self->field680;

    int delta;
    if ((first & 0x7f) >= (second & 0x7f))
        delta = (first & 0x7f) - (second & 0x7f);
    else
        delta = (first & 0x7f) - (second & 0x7f) + 0x80;

    bool result = delta > 0;
    if (!result)
        result = self->fieldeb8 != 0;
    if (result)
        return true;
    return false;
}
}   // namespace f4m_140d2f380

// @f4 0x140d2f3b0
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f3c0 {
// A 16-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x180];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x3b4];
    int base;

    bool CleanupQueue_HasItems_6() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_6() const
{
    int h = head;
    int t = tail;
    int n = ((h & 7) >= (t & 7) ? (h & 7) - (t & 7)
                                : (h & 7) - (t & 7) + 8);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f3c0

// @f4 0x140d2f3f0
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f400 {
// src: RTTI -- ?$CleanupQueue@UMuzzleFlashQueuePolicy@?A0x488c7b61@@VPointerCleanupPolicy@2@
// VDoNothingProcessPolicy@@VDoNothingPostCleanupPolicy, virtual function slot 3.
struct MuzzleFlashCleanupQueue {
    char prefix[0x380];
    uint32_t readIndex;      // 0x380
    char gapBetweenIndices[0x480 - 0x384];
    uint32_t writeIndex;     // 0x480
    char gapBeforePending[0x9b8 - 0x484];
    uint32_t pendingCount;   // 0x9b8

    bool HasPendingWork() const;
};

bool MuzzleFlashCleanupQueue::HasPendingWork() const
{
    int tail = static_cast<int>(writeIndex);
    int head = static_cast<int>(readIndex);
    int used = ((tail & 0x3f) >= (head & 0x3f))
        ? ((tail & 0x3f) - (head & 0x3f))
        : ((tail & 0x3f) - (head & 0x3f) + 0x40);
    bool any = used > 0;
    if (!any)
        any = pendingCount != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f400

// @f4 0x140d2f430
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f440 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_7() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_7() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f440

// @f4 0x140d2f470
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f480 {
namespace {

struct ReferenceQueuePolicy {};

template <class T, uint32_t Capacity>
class LocklessRingQueue {
public:
    int32_t GetCount() const {
        int32_t tail = static_cast<int32_t>(uiTail) & (Capacity - 1);
        int32_t head = static_cast<int32_t>(uiHead) & (Capacity - 1);
        if (tail >= head) {
            return tail - head;
        }
        return tail - head + static_cast<int32_t>(Capacity);
    }

    bool HasItems() const {
        return GetCount() > 0;
    }

    uint8_t storage[0x500];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
};

template <class T, uint32_t Capacity>
class QueueWithOverflow {
public:
    bool HasItems() const {
        bool result = Queue.HasItems();
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    LocklessRingQueue<T, Capacity * 2> Queue;
    uint8_t overflowStorage[0x734];
    uint32_t uiOverflowCount;
};

template <class Policy>
class ReferenceHandleCleanupPolicy {
public:
    uint8_t policyStorage[0x80];
};

template <class Policy>
class ReferenceHandleProcessPolicy {
public:
    bool HasItems() const {
        int32_t tail = static_cast<int32_t>(uiTail) & 0xFFF;
        int32_t head = static_cast<int32_t>(uiHead) & 0xFFF;
        int32_t count = (tail >= head) ? (tail - head) : (tail - head + 0x1000);
        bool result = (count > 0);
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    uint8_t ringStorage[0xA080];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
    uint8_t overflowStorage[0x8334];
    uint32_t uiOverflowCount;
};

template <class Policy>
class QueuePostCleanupPolicy {};

} // namespace

class IGCQueue {
public:
    virtual ~IGCQueue();
    virtual void ProcessCleanup();
    virtual void PostCleanup();
    virtual bool HasItems() const = 0;
};

template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
class CleanupQueue : public IGCQueue {
public:
    // src: PC_PDB_2019 0x140d2f480
    virtual bool HasItems() const;

    uint8_t singletonBuffer[0x78];
    QueueWithOverflow<uint32_t, 64> ItemQueue;
    uint8_t queueAlignmentGap[0x44];
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2f480
template <>
bool CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy, ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::HasItems() const
{
    return ItemQueue.HasItems() || ItemProcessPolicy.HasItems();
}
}   // namespace f4m_140d2f480

// @f4 0x140d2f4f0
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_140d2f500 {
struct Queue1 {
    uint8_t pad00[0x200];
    volatile int32_t read;
    uint8_t pad204[0xfc];
    volatile int32_t write;
    uint8_t pad304[0x434];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0x1f;
        int32_t wi = w & 0x1f;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x20);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct Queue2 {
    volatile int32_t read;
    uint8_t pad04[0xfc];
    volatile int32_t write;
    uint8_t pad104[0x8334];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0xfff;
        int32_t wi = w & 0xfff;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct RingQueues2 {
    Queue1 q1;
    uint8_t pad73C[0xc144];
    Queue2 q2;
};

extern "C" bool CleanupQueue_HasItems_8(const RingQueues2* self) {
    if (self->q1.HasItems() || self->q2.HasItems()) {
        return true;
    }
    return false;
}
}   // namespace f4m_140d2f500

// @f4 0x140d2f570
// DoNothingProcessPolicy<`anonymous namespace'::Actor3DQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f580 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems()
{
    return false;
}
}   // namespace f4m_140d2f580

// @f4 0x140d2f580
// DoNothingProcessPolicy<`anonymous namespace'::AnimationQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f590 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems_2()
{
    return false;
}
}   // namespace f4m_140d2f590

// @f4 0x140d2f590
// DoNothingProcessPolicy<`anonymous namespace'::BaseObjectQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f5a0 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems_3()
{
    return false;
}
}   // namespace f4m_140d2f5a0

// @f4 0x140d2f5a0
// DoNothingProcessPolicy<`anonymous namespace'::BipedAnimQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f5b0 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems_4()
{
    return false;
}
}   // namespace f4m_140d2f5b0

// @f4 0x140d2f5b0
// DoNothingProcessPolicy<`anonymous namespace'::CloneReserverQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f5c0 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems_5()
{
    return false;
}
}   // namespace f4m_140d2f5c0

// @f4 0x140d2f5c0
// DoNothingProcessPolicy<`anonymous namespace'::MovieResourceQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f5d0 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems_6()
{
    return false;
}
}   // namespace f4m_140d2f5d0

// @f4 0x140d2f5d0
// DoNothingProcessPolicy<`anonymous namespace'::MuzzleFlashQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f5e0 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems_7()
{
    return false;
}
}   // namespace f4m_140d2f5e0

// @f4 0x140d2f5e0
// DoNothingProcessPolicy<`anonymous namespace'::QueuedFileQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_140d2f5f0 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems_8()
{
    return false;
}
}   // namespace f4m_140d2f5f0

// @f4 0x140d2f5f0
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>::HasItems   deferreddeleter.cpp:80
namespace f4m_140d2f600 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt124B8(const int* fields) {
    const int to = fields[10336];
    const int from = fields[10272];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18734] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f600

// @f4 0x140d2f630
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::HasItems   deferreddeleter.cpp:80
namespace f4m_140d2f640 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt144B8(const int* fields) {
    const int to = fields[12384];
    const int from = fields[12320];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20782] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f640

// @f4 0x140d2f670
// QueueWithOverflow<TESBoundObject *,64>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f680 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f680

// @f4 0x140d2f6b0
// QueueWithOverflow<MuzzleFlash const *,32>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f6c0 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries64WithPendingAt938(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    const int count = (to & 63) >= (from & 63) ? ((to & 63) - (from & 63)) : ((to & 63) - (from & 63) + 64);
    bool present = count > 0;
    if (!present) {
        present = fields[590] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f6c0

// @f4 0x140d2f6f0
// QueueWithOverflow<MovieResource,4>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f700 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries8WithPendingAt5B8(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    const int count = (to & 7) >= (from & 7) ? ((to & 7) - (from & 7)) : ((to & 7) - (from & 7) + 8);
    bool present = count > 0;
    if (!present) {
        present = fields[366] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f700

// @f4 0x140d2f730
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f740 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtD38(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[846] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f740

// @f4 0x140d2f770
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f780 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt12438(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18702] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f780

// @f4 0x140d2f7b0
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f7c0 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f7c0(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f7c0

// @f4 0x140d2f7f0
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f800 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f800(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f800

// @f4 0x140d2f830
// QueueWithOverflow<NiPointer<BSCloneReserver>,64>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f840 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f840(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f840

// @f4 0x140d2f870
// QueueWithOverflow<NiPointer<BSTempEffect>,16>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f880 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries32WithPendingAt6B8(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    const int count = (to & 31) >= (from & 31) ? ((to & 31) - (from & 31)) : ((to & 31) - (from & 31) + 32);
    bool present = count > 0;
    if (!present) {
        present = fields[430] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f880

// @f4 0x140d2f8b0
// QueueWithOverflow<NiPointer<BSTempEffect>,2048>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f8c0 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt14438(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20750] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f8c0

// @f4 0x140d2f8f0
// QueueWithOverflow<NiPointer<NiAVObject>,64>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f900 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f900(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f900

// @f4 0x140d2f930
// QueueWithOverflow<NiPointer<QueuedFile>,64>::HasItems   ideferreddeleter.h:326
namespace f4m_140d2f940 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f940(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f940

// @f4 0x140d2f970
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d2f980 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d38;
extern SingletonSource DAT_145a89e00;
Singleton* CleanupQueue_ctor_4(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a73d38)
        DAT_145a73d38 = CleanupQueue_ctor_4(&DAT_145a89e00);
}
}   // namespace f4m_140d2f980

// @f4 0x140d2f9a0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d2f9b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d20;
extern SingletonSource DAT_145a73e00;
Singleton* CleanupQueue_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_2()
{
    if (!DAT_145a73d20)
        DAT_145a73d20 = CleanupQueue_ctor(&DAT_145a73e00);
}
}   // namespace f4m_140d2f9b0

// @f4 0x140d2f9d0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitS   bstsingleton.h:184
namespace f4m_140d2f9e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d28;
extern SingletonSource DAT_145a74d80;
Singleton* CleanupQueue_ctor_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_3()
{
    if (!DAT_145a73d28)
        DAT_145a73d28 = CleanupQueue_ctor_2(&DAT_145a74d80);
}
}   // namespace f4m_140d2f9e0

// @f4 0x140d2fa00
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d2fa10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d40;
extern SingletonSource DAT_145a8ad80;
Singleton* CleanupQueue_ctor_5(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_145a73d40)
        DAT_145a73d40 = CleanupQueue_ctor_5(&DAT_145a8ad80);
}
}   // namespace f4m_140d2fa10

// @f4 0x140d2fa30
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d2fa40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d58;
extern SingletonSource DAT_145aa1a00;
Singleton* CleanupQueue_ctor_8(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_5()
{
    if (!DAT_145a73d58)
        DAT_145a73d58 = CleanupQueue_ctor_8(&DAT_145aa1a00);
}
}   // namespace f4m_140d2fa40

// @f4 0x140d2fa60
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStatic   bstsingleton.h:184
namespace f4m_140d2fa70 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d68;
extern SingletonSource DAT_145aa3400;
Singleton* CleanupQueue_ctor_10(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_6()
{
    if (!DAT_145a73d68)
        DAT_145a73d68 = CleanupQueue_ctor_10(&DAT_145aa3400);
}
}   // namespace f4m_140d2fa70

// @f4 0x140d2fa90
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d2faa0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d60;
extern SingletonSource DAT_145aa2980;
Singleton* CleanupQueue_ctor_9(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_7()
{
    if (!DAT_145a73d60)
        DAT_145a73d60 = CleanupQueue_ctor_9(&DAT_145aa2980);
}
}   // namespace f4m_140d2faa0

// @f4 0x140d2fac0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d2fad0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d50;
extern SingletonSource DAT_145aa0a80;
Singleton* CleanupQueue_ctor_7(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_8()
{
    if (!DAT_145a73d50)
        DAT_145a73d50 = CleanupQueue_ctor_7(&DAT_145aa0a80);
}
}   // namespace f4m_140d2fad0

// @f4 0x140d2faf0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSin   bstsingleton.h:184
namespace f4m_140d2fb00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d30;
extern SingletonSource DAT_145a75d00;
Singleton* CleanupQueue_ctor_3(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_9()
{
    if (!DAT_145a73d30)
        DAT_145a73d30 = CleanupQueue_ctor_3(&DAT_145a75d00);
}
}   // namespace f4m_140d2fb00

// @f4 0x140d2fb20
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSD   bstsingleton.h:184
namespace f4m_140d2fb30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d48;
extern SingletonSource DAT_145a8bd00;
Singleton* CleanupQueue_ctor_6(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_10()
{
    if (!DAT_145a73d48)
        DAT_145a73d48 = CleanupQueue_ctor_6(&DAT_145a8bd00);
}
}   // namespace f4m_140d2fb30

// @f4 0x140d2fb50
// BSTSingletonSDM<`anonymous namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d2fb60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d18;
extern SingletonSource DAT_145a73d70;
Singleton* DDQueueCollection_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_11()
{
    if (!DAT_145a73d18)
        DAT_145a73d18 = DDQueueCollection_ctor(&DAT_145a73d70);
}
}   // namespace f4m_140d2fb60

// @f4 0x140d2fb80
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQ   bstsingleton.h:101
namespace f4m_140d2fb90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d38;
extern SingletonSource DAT_145a89e00;
Singleton* CleanupQueue_ctor_4(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a73d38)
        DAT_145a73d38 = CleanupQueue_ctor_4(&DAT_145a89e00);
}
}   // namespace f4m_140d2fb90

// @f4 0x140d2fbb0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cleanu   bstsingleton.h:101
namespace f4m_140d2fbc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d20;
extern SingletonSource DAT_145a73e00;
Singleton* CleanupQueue_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_2()
{
    if (!DAT_145a73d20)
        DAT_145a73d20 = CleanupQueue_ctor(&DAT_145a73e00);
}
}   // namespace f4m_140d2fbc0

// @f4 0x140d2fbe0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpSta   bstsingleton.h:101
namespace f4m_140d2fbf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d28;
extern SingletonSource DAT_145a74d80;
Singleton* CleanupQueue_ctor_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_145a73d28)
        DAT_145a73d28 = CleanupQueue_ctor_2(&DAT_145a74d80);
}
}   // namespace f4m_140d2fbf0

// @f4 0x140d2fc10
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cleanu   bstsingleton.h:101
namespace f4m_140d2fc20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d40;
extern SingletonSource DAT_145a8ad80;
Singleton* CleanupQueue_ctor_5(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_4()
{
    if (!DAT_145a73d40)
        DAT_145a73d40 = CleanupQueue_ctor_5(&DAT_145a8ad80);
}
}   // namespace f4m_140d2fc20

// @f4 0x140d2fc40
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cl   bstsingleton.h:101
namespace f4m_140d2fc50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d58;
extern SingletonSource DAT_145aa1a00;
Singleton* CleanupQueue_ctor_8(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_5()
{
    if (!DAT_145a73d58)
        DAT_145a73d58 = CleanupQueue_ctor_8(&DAT_145aa1a00);
}
}   // namespace f4m_140d2fc50

// @f4 0x140d2fc70
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSin   bstsingleton.h:101
namespace f4m_140d2fc80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d68;
extern SingletonSource DAT_145aa3400;
Singleton* CleanupQueue_ctor_10(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_6()
{
    if (!DAT_145a73d68)
        DAT_145a73d68 = CleanupQueue_ctor_10(&DAT_145aa3400);
}
}   // namespace f4m_140d2fc80

// @f4 0x140d2fca0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStatic   bstsingleton.h:101
namespace f4m_140d2fcb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d60;
extern SingletonSource DAT_145aa2980;
Singleton* CleanupQueue_ctor_9(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_7()
{
    if (!DAT_145a73d60)
        DAT_145a73d60 = CleanupQueue_ctor_9(&DAT_145aa2980);
}
}   // namespace f4m_140d2fcb0

// @f4 0x140d2fcd0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Clean   bstsingleton.h:101
namespace f4m_140d2fce0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d50;
extern SingletonSource DAT_145aa0a80;
Singleton* CleanupQueue_ctor_7(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_8()
{
    if (!DAT_145a73d50)
        DAT_145a73d50 = CleanupQueue_ctor_7(&DAT_145aa0a80);
}
}   // namespace f4m_140d2fce0

// @f4 0x140d2fd00
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostClea   bstsingleton.h:101
namespace f4m_140d2fd10 {
struct ReferenceCleanupQueue
{
    ReferenceCleanupQueue* CleanupQueue_ctor_3();
};

extern ReferenceCleanupQueue* DAT_145a73d30;
extern ReferenceCleanupQueue DAT_145a75d00;

void BSTSingletonSDMBase_InitSDM_9()
{
    if (!DAT_145a73d30)
        DAT_145a73d30 = DAT_145a75d00.CleanupQueue_ctor_3();
}
}   // namespace f4m_140d2fd10

// @f4 0x140d2fd30
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStat   bstsingleton.h:101
namespace f4m_140d2fd40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d48;
extern SingletonSource DAT_145a8bd00;
Singleton* CleanupQueue_ctor_6(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_10()
{
    if (!DAT_145a73d48)
        DAT_145a73d48 = CleanupQueue_ctor_6(&DAT_145a8bd00);
}
}   // namespace f4m_140d2fd40

// @f4 0x140d2fd60
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::DDQueueCollection> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d2fd70 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d18;
extern SingletonSource DAT_145a73d70;
Singleton* DDQueueCollection_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_11()
{
    if (!DAT_145a73d18)
        DAT_145a73d18 = DDQueueCollection_ctor(&DAT_145a73d70);
}
}   // namespace f4m_140d2fd70

// @f4 0x140d2fd90
// `anonymous namespace'::DDQueueCollection::IsDeletingDefferred   deferreddeleter.cpp:539
namespace f4m_140d2fda0 {
struct Object;
struct Type_145a73360;

struct Object
{
	char pad00[0x80];
	unsigned char u80;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_145a73360* pSaveLoadGame;

unsigned char DDQueueCollection_IsDeletingDefferred(Object* apThis)
{
	if (apThis->u80)
	{
	Type_145a73360* v0 = pSaveLoadGame;
	unsigned int v1 = v0->u360 >> 1;
	if (!v0 || !((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140d2fda0

// @f4 0x140d2fdc0
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2fdd0 {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fdd0

// @f4 0x140d2fdf0
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2fe00 {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount_2() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount_2() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fe00

// @f4 0x140d2fe20
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2fe30 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_3() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_3() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fe30

// @f4 0x140d2fe50
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2fe60 {
struct Queue_140d2fe60
{
    char pad000[0x680];
    volatile uint32_t readIndex;         // 0x680
    char pad684[0xfc];
    volatile uint32_t writeIndex;        // 0x780
    char pad784[0xeb8 - 0x784];
    int32_t extraCount;         // 0xeb8

    int Count() const
    {
        int write = writeIndex & 0x7f;
        int read = readIndex & 0x7f;
        if (write >= read)
            return write - read;
        return write - read + 0x80;
    }

    int CleanupQueue_ItemCount_4();
};

int Queue_140d2fe60::CleanupQueue_ItemCount_4()
{
    return extraCount + Count();
}
}   // namespace f4m_140d2fe60

// @f4 0x140d2fe80
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2fe90 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_5() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_5() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fe90

// @f4 0x140d2feb0
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2fec0 {
// A position in an 8-slot ring.  src: reasoned name
struct RingIndex {
    int value;
    int Slot() const { return value & 7; }
};

// A queue with an 8-slot ring: read slot at +0x180, write slot at +0x280, overflow count at +0x638.  src: reasoned name
struct RingQueue {
    char unknown000[0x180];
    RingIndex readIndex;
    char unknown184[0xfc];
    RingIndex writeIndex;
    char unknown284[0x3b4];
    int overflowCount;

    int CleanupQueue_ItemCount_6() const;
};

// The number of queued items: the ring's fill plus the overflow.
int RingQueue::CleanupQueue_ItemCount_6() const
{
    int wv = writeIndex.value;
    int rv = readIndex.value & 7;
    int fill = (wv & 7) >= rv ? (wv & 7) - rv : (wv & 7) - rv + 8;
    return fill + overflowCount;
}
}   // namespace f4m_140d2fec0

// @f4 0x140d2fee0
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2fef0 {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x380];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t CleanupQueue_ItemCount_7(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace f4m_140d2fef0

// @f4 0x140d2ff10
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2ff20 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_8() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_8() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2ff20

// @f4 0x140d2ff40
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2ff50 {
// src: PC_PDB_2019 0x140d2ff50
// CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy,
//   ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::ItemCount() const
// (Game/Misc/DeferredDeleter.cpp, vtable slot 4). The class template is
// instantiated on anonymous-namespace policies, so the function goes by its
// address. Only the fields ItemCount reads have names; the rest of each member
// is padding of the size the PDB gives.

struct UnknownBlock80
{
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
};

// One ring cursor on its own 0x100-byte line. The cursor runs freely and is
// wrapped with the ring's power-of-two mask when read.
struct RingCursorLine
{
    volatile unsigned int uiIndex;           // +0x00
    unsigned int uiUnknown04;                // +0x04
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

// Read and write cursors of a ring of N entries; the read cursor line sits
// directly in front of the write cursor line.
template <int N>
struct RingCursors
{
    RingCursorLine ReadCursor;               // +0x000
    RingCursorLine WriteCursor;              // +0x100

    int Count() const
    {
        int iWrite = (int)(WriteCursor.uiIndex & (N - 1));
        int iRead = (int)(ReadCursor.uiIndex & (N - 1));
        if (iWrite >= iRead)
            return iWrite - iRead;
        return iWrite - iRead + N;
    }
};

// QueueWithOverflow<ObjectRefHandle,64>, size 0xD80: a 128-entry ring plus
// what is presumably the count of items held in the overflow storage.
struct ReferenceItemQueue
{
    UnknownBlock80 Unknown000[10];           // +0x000
    RingCursors<128> Ring;                   // +0x500
    UnknownBlock80 Unknown700[12];           // +0x700
    void* pUnknownD00;
    void* pUnknownD08;
    void* pUnknownD10;
    void* pUnknownD18;
    void* pUnknownD20;
    void* pUnknownD28;
    void* pUnknownD30;
    unsigned int uiOverflowCount;            // +0xD38
    unsigned int uiUnknownD3C;               // +0xD3C
    void* pUnknownD40;
    void* pUnknownD48;
    void* pUnknownD50;
    void* pUnknownD58;
    void* pUnknownD60;
    void* pUnknownD68;
    void* pUnknownD70;
    void* pUnknownD78;
};

// ReferenceHandleProcessPolicy<ReferenceQueuePolicy>, size 0x12500: a
// 4096-entry ring plus a count of items being processed.
struct ReferenceProcessPolicy
{
    UnknownBlock80 Unknown00000[0x141];      // +0x00000
    RingCursors<4096> Ring;                  // +0x0A080
    UnknownBlock80 Unknown0A280[0x104];      // +0x0A280
    void* pUnknown12480;
    void* pUnknown12488;
    void* pUnknown12490;
    void* pUnknown12498;
    void* pUnknown124A0;
    void* pUnknown124A8;
    void* pUnknown124B0;
    unsigned int uiPendingCount;             // +0x124B8
    unsigned int uiUnknown124BC;             // +0x124BC
    void* pUnknown124C0;
    void* pUnknown124C8;
    void* pUnknown124D0;
    void* pUnknown124D8;
    void* pUnknown124E0;
    void* pUnknown124E8;
    void* pUnknown124F0;
    void* pUnknown124F8;
};

struct ReferenceCleanupQueue
{
    void* vtable;                            // +0x00 IGCQueue
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    ReferenceItemQueue ItemQueue;            // +0x80
    UnknownBlock80 ItemCleanupPolicy;        // +0xE00
    ReferenceProcessPolicy ItemProcessPolicy;// +0xE80
};

unsigned int CleanupQueue_ItemCount_9(const ReferenceCleanupQueue* self)
{
    unsigned int uiQueued = self->ItemQueue.Ring.Count();
    unsigned int uiOverflow = self->ItemQueue.uiOverflowCount;
    return uiQueued + self->ItemProcessPolicy.Ring.Count()
         + self->ItemProcessPolicy.uiPendingCount + uiOverflow;
}
}   // namespace f4m_140d2ff50

// @f4 0x140d2ffb0
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_140d2ffc0 {
// A fixed-size ring of pointers shared between threads; the two cursors run freely and are masked on use.
template <class T, int Size>
struct BSTRingQueue {
    int Count() const
    {
        const int iWrite = iWriteIndex & (Size - 1);
        const int iRead = iReadIndex & (Size - 1);
        if (iWrite >= iRead) {
            return iWrite - iRead;
        }
        return iWrite - iRead + Size;
    }

    T* apItems[Size];
    volatile int iReadIndex;
    char unk004[0xFC];
    volatile int iWriteIndex;
    char unk104[0xFC];
};

// A ring of pointers with a second store for what does not fit in it.
template <class T, int Size>
struct BSTOverflowQueue {
    unsigned int Count() const
    {
        const unsigned int uiRing = Ring.Count();
        const unsigned int uiOverflow = uiOverflowCount;
        return uiRing + uiOverflow;
    }

    BSTRingQueue<T, Size> Ring;
    T* apOverflow[Size];
    char unkOverflow[0x238];
    volatile unsigned int uiOverflowCount;
};

class TempEffect;

// The interface of the deferred cleanup queues.
class ICleanupQueue {
public:
    virtual ~ICleanupQueue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual unsigned int ItemCount() const = 0;
};

// The temporary effects waiting to be cleaned up, in a small queue and a large one.
class TempEffectCleanupQueue : public ICleanupQueue {
public:
    virtual unsigned int ItemCount() const;

    char unk008[0xF8];
    BSTOverflowQueue<TempEffect, 32> SmallQueue;
    char unk740[0x4140];
    BSTOverflowQueue<TempEffect, 4096> LargeQueue;
};

// src: PC_PDB_2019 0x140d2ffc0
unsigned int TempEffectCleanupQueue::ItemCount() const
{
    return SmallQueue.Count() + LargeQueue.Count();
}
}   // namespace f4m_140d2ffc0

// @f4 0x140d30020
// DoNothingProcessPolicy<`anonymous namespace'::Actor3DQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d30030 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount() { return 0; }
}   // namespace f4m_140d30030

// @f4 0x140d30030
// DoNothingProcessPolicy<`anonymous namespace'::AnimationQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d30040 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount_2() { return 0; }
}   // namespace f4m_140d30040

// @f4 0x140d30040
// DoNothingProcessPolicy<`anonymous namespace'::BaseObjectQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d30050 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount_3() { return 0; }
}   // namespace f4m_140d30050

// @f4 0x140d30050
// DoNothingProcessPolicy<`anonymous namespace'::BipedAnimQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d30060 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount_4() { return 0; }
}   // namespace f4m_140d30060

// @f4 0x140d30060
// DoNothingProcessPolicy<`anonymous namespace'::CloneReserverQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d30070 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount_5() { return 0; }
}   // namespace f4m_140d30070

// @f4 0x140d30070
// DoNothingProcessPolicy<`anonymous namespace'::MovieResourceQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d30080 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount_6() { return 0; }
}   // namespace f4m_140d30080

// @f4 0x140d30080
// DoNothingProcessPolicy<`anonymous namespace'::MuzzleFlashQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d30090 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount_7() { return 0; }
}   // namespace f4m_140d30090

// @f4 0x140d30090
// DoNothingProcessPolicy<`anonymous namespace'::QueuedFileQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_140d300a0 {
// Returns zero.
int DoNothingProcessPolicy_ItemCount_8() { return 0; }
}   // namespace f4m_140d300a0

// @f4 0x140d300a0
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>::ItemCount   deferreddeleter.cpp:87
namespace f4m_140d300b0 {
struct BufferState_140d300b0
{
    uint8_t unk00000[0xa080];
    uint32_t readPos;          
    uint8_t unk0a084[0xa180 - 0xa084];
    uint32_t writePos;         
    uint8_t unk0a184[0x124b8 - 0xa184];
    uint32_t totalWritten;     
};

struct Positions_140d300b0
{
    int write;                  
    int read;                   
};

uint32_t ProcessQueuePolicyBase_ItemCount(BufferState_140d300b0* state)
{
    Positions_140d300b0 positions = { state->writePos, state->readPos };
    int read = positions.read & 0xfff;
    int write = positions.write & 0xfff;
    int delta;
    if (write >= read)
        delta = write - read;
    else
        delta = write - read + 0x1000;
    return state->totalWritten + delta;
}
}   // namespace f4m_140d300b0

// @f4 0x140d300e0
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::ItemCount   deferreddeleter.cpp:87
namespace f4m_140d300f0 {
struct Queue {
    uint8_t pad00[0xc080];
    volatile int32_t read;
    uint8_t padC084[0xfc];
    volatile int32_t write;
    uint8_t padC184[0x8334];
    int32_t count;
};

extern "C" int32_t ProcessQueuePolicyBase_ItemCount_2(const Queue* self) {
    int32_t w = self->write;
    int32_t r = self->read;
    int32_t ri = r & 0xfff;
    int32_t wi = w & 0xfff;
    int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
    return self->count + d;
}
}   // namespace f4m_140d300f0

// @f4 0x140d30120
// QueueWithOverflow<TESBoundObject *,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30130 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d30130

// @f4 0x140d30150
// QueueWithOverflow<MuzzleFlash const *,32>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30160 {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x300];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t QueueWithOverflow_ItemCount_2(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace f4m_140d30160

// @f4 0x140d30180
// QueueWithOverflow<MovieResource,4>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30190 {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x100];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x3b4];
    volatile int32_t base; // 0x5b8
};

int32_t QueueWithOverflow_ItemCount_3(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 7;
    int32_t h = hv & 7;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t + 8;
    return q->base + d;
}
}   // namespace f4m_140d30190

// @f4 0x140d301b0
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d301c0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x500];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_4() const;
};

int Owner::QueueWithOverflow_ItemCount_4() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d301c0

// @f4 0x140d301e0
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d301f0 {
// Fixed ring of 4096 pending entries; the three cursors sit on their own cache lines.
struct PendingRing
{
    void* slots[0x1000];
    volatile uint32_t readIndex;
    uint8_t pad8004[0x7c];
    volatile uint32_t reserveIndex;
    uint8_t pad8084[0x7c];
    volatile uint32_t writeIndex;
    uint8_t pad8104[0x7c];
};

// Block-linked overflow queue used once the ring is full.
struct OverflowQueue
{
    void* allocator;
    void* head;
    void* tailLink;
    void* tail;
    void* freeBlocks;
    void* writePos;
    uint32_t count;
};

struct PendingQueue
{
    uint8_t unk0000[0x2000];
    PendingRing ring;
    uint8_t unka180[0x8280];
    BSSpinLock overflowLock;
    OverflowQueue overflow;

    int GetRingCount() const
    {
        int write = static_cast<int>(ring.writeIndex & 0xfff);
        int read = static_cast<int>(ring.readIndex & 0xfff);
        if (write >= read)
            return write - read;
        return write - read + 0x1000;
    }

    int QueueWithOverflow_ItemCount_5() const;
};

// Number of queued entries: those in the ring plus those in the overflow queue.
int PendingQueue::QueueWithOverflow_ItemCount_5() const
{
    return overflow.count + GetRingCount();
}
}   // namespace f4m_140d301f0

// @f4 0x140d30220
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30230 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_6() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount_6() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d30230

// @f4 0x140d30250
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30260 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_ItemCount_7(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30260

// @f4 0x140d30280
// QueueWithOverflow<NiPointer<BSCloneReserver>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30290 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_ItemCount_8(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30290

// @f4 0x140d302b0
// QueueWithOverflow<NiPointer<BSTempEffect>,16>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d302c0 {
// QueueWithOverflow<NiPointer<BSTempEffect>,16> layout from the 1.10.155 PDB.
// src: PDB 1.10.155
struct TempEffectQueue
{
	char pad0[0x180];
	volatile int uiQueueStart;
	char pad1[0xfc];
	volatile int uiQueueEnd;
	char pad2[0x434];
	int overflowSize;
};

// src: PDB 1.10.155  QueueWithOverflow<NiPointer<BSTempEffect>,16>::ItemCount
int QueueWithOverflow_ItemCount_9(TempEffectQueue* pQueue)
{
	int endRaw = pQueue->uiQueueEnd;
	int start = pQueue->uiQueueStart & 0x1f;
	int end = endRaw & 0x1f;
	int count;
	if (end >= start)
	{
		count = end - start;
	}
	else
	{
		count = end - start + 32;
	}
	int overflowSize = pQueue->overflowSize;
	return count + overflowSize;
}
}   // namespace f4m_140d302c0

// @f4 0x140d302e0
// QueueWithOverflow<NiPointer<BSTempEffect>,2048>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d302f0 {
// src: reasoned name — 12-bit ring window start
int QueueWithOverflow_ItemCount_10(void* self)
{
    struct Counters
    {
        int tail;
        int head;
    };
    Counters c = { *(int*)((char*)self + 0xc100), *(int*)((char*)self + 0xc000) };
    c.head &= 0xfff;
    c.tail &= 0xfff;
    int count = (c.tail >= c.head) ? c.tail - c.head : c.tail - c.head + 0x1000;
    return *(int*)((char*)self + 0x14438) + count;
}
}   // namespace f4m_140d302f0

// @f4 0x140d30320
// QueueWithOverflow<NiPointer<NiAVObject>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30330 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_ItemCount_11(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30330

// @f4 0x140d30350
// QueueWithOverflow<NiPointer<QueuedFile>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30360 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name (sibling of 0x140d30330, same code)
int QueueWithOverflow_ItemCount_12(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30360

// @f4 0x140d30380
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d30390 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a73d38;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145a73d38) {
        DAT_145a73d38->Destroy(false);
        DAT_145a73d38 = nullptr;
    }
}
}   // namespace f4m_140d30390

// @f4 0x140d303b0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d303c0 {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d20) {
        g_145a73d20->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d20 = nullptr;
    }
}
}   // namespace f4m_140d303c0

// @f4 0x140d303e0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillS   bstsingleton.h:197
namespace f4m_140d303f0 {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d28;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d28) {
        g_145a73d28->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d28 = nullptr;
    }
}
}   // namespace f4m_140d303f0

// @f4 0x140d30410
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d30420 {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d40) {
        g_145a73d40->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d40 = nullptr;
    }
}
}   // namespace f4m_140d30420

// @f4 0x140d30440
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d30450 {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d58;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d58) {
        g_145a73d58->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d58 = nullptr;
    }
}
}   // namespace f4m_140d30450

// @f4 0x140d30470
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStatic   bstsingleton.h:197
namespace f4m_140d30480 {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d68) {
        g_145a73d68->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d68 = nullptr;
    }
}
}   // namespace f4m_140d30480

// @f4 0x140d304a0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d304b0 {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d60) {
        g_145a73d60->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d60 = nullptr;
    }
}
}   // namespace f4m_140d304b0

// @f4 0x140d304d0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d304e0 {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d50;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d50) {
        g_145a73d50->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d50 = nullptr;
    }
}
}   // namespace f4m_140d304e0

// @f4 0x140d30500
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSin   bstsingleton.h:197
namespace f4m_140d30510 {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d30) {
        g_145a73d30->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d30 = nullptr;
    }
}
}   // namespace f4m_140d30510

// @f4 0x140d30530
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSD   bstsingleton.h:197
namespace f4m_140d30540 {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* g_145a73d48;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d48) {
        g_145a73d48->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d48 = nullptr;
    }
}
}   // namespace f4m_140d30540

// @f4 0x140d30560
// BSTSingletonSDM<`anonymous namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d30570 {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_DDQueueCollection {
public:
    virtual ~Anonymous_namespace_DDQueueCollection();
};

extern Anonymous_namespace_DDQueueCollection* g_145a73d18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_DDQueueCollectionSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDM::KillSDM()
{
    if (g_145a73d18) {
        g_145a73d18->~Anonymous_namespace_DDQueueCollection();
        g_145a73d18 = nullptr;
    }
}
}   // namespace f4m_140d30570

// @f4 0x140d30590
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQ   bstsingleton.h:128
namespace f4m_140d305a0 {
// CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d38) {
        g_145a73d38->~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d38 = nullptr;
    }
}
}   // namespace f4m_140d305a0

// @f4 0x140d305c0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cleanu   bstsingleton.h:128
namespace f4m_140d305d0 {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d20) {
        g_145a73d20->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d20 = nullptr;
    }
}
}   // namespace f4m_140d305d0

// @f4 0x140d305f0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpSta   bstsingleton.h:128
namespace f4m_140d30600 {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d28;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d28) {
        g_145a73d28->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d28 = nullptr;
    }
}
}   // namespace f4m_140d30600

// @f4 0x140d30620
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cleanu   bstsingleton.h:128
namespace f4m_140d30630 {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d40) {
        g_145a73d40->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d40 = nullptr;
    }
}
}   // namespace f4m_140d30630

// @f4 0x140d30650
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cl   bstsingleton.h:128
namespace f4m_140d30660 {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d58) {
        g_145a73d58->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d58 = nullptr;
    }
}
}   // namespace f4m_140d30660

// @f4 0x140d30680
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSin   bstsingleton.h:128
namespace f4m_140d30690 {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d68) {
        g_145a73d68->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d68 = nullptr;
    }
}
}   // namespace f4m_140d30690

// @f4 0x140d306b0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStatic   bstsingleton.h:128
namespace f4m_140d306c0 {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d60) {
        g_145a73d60->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d60 = nullptr;
    }
}
}   // namespace f4m_140d306c0

// @f4 0x140d306e0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Clean   bstsingleton.h:128
namespace f4m_140d306f0 {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d50;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d50) {
        g_145a73d50->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d50 = nullptr;
    }
}
}   // namespace f4m_140d306f0

// @f4 0x140d30710
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostClea   bstsingleton.h:128
namespace f4m_140d30720 {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d30) {
        g_145a73d30->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d30 = nullptr;
    }
}
}   // namespace f4m_140d30720

// @f4 0x140d30740
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStat   bstsingleton.h:128
namespace f4m_140d30750 {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* g_145a73d48;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d48) {
        g_145a73d48->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d48 = nullptr;
    }
}
}   // namespace f4m_140d30750

// @f4 0x140d30770
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::DDQueueCollection> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d30780 {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_DDQueueCollection {
public:
    virtual ~Anonymous_namespace_DDQueueCollection();
};

extern Anonymous_namespace_DDQueueCollection* g_145a73d18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::DDQueueCollection>>>
struct Anonymous_namespace_DDQueueCollectionSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDMBase::KillSDM()
{
    if (g_145a73d18) {
        g_145a73d18->~Anonymous_namespace_DDQueueCollection();
        g_145a73d18 = nullptr;
    }
}
}   // namespace f4m_140d30780

// @f4 0x140d307a0
// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d307b0 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDeferredDeleter_QueueStatusEvent*));
}
}   // namespace f4m_140d307b0

// @f4 0x140d307d0
// BSTLocklessQueue::PtrMultiProdCons<TESBoundObject *,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d307e0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d307e0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d307e0(DshRing_140d307e0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d307e0

// @f4 0x140d30880
// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30890 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d30890 {
    void* slots[64];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30890(DshRing_140d30890* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x3f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x3f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30890

// @f4 0x140d30930
// BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30940 {
// A lock-free ring of 8 pointers; each cursor sits on its own cache line.
struct PointerRing8 {
    void* slots[8];
    uint64_t pad40;
    uint64_t pad48;
    uint64_t pad50;
    uint64_t pad58;
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    volatile long readCursor;
    uint32_t pad84;
    uint64_t pad88;
    uint64_t pad90;
    uint64_t pad98;
    uint64_t padA0;
    uint64_t padA8;
    uint64_t padB0;
    uint64_t padB8;
    uint64_t padC0;
    uint64_t padC8;
    uint64_t padD0;
    uint64_t padD8;
    uint64_t padE0;
    uint64_t padE8;
    uint64_t padF0;
    uint64_t padF8;
    volatile long releaseCursor;
    uint32_t pad104;
    uint64_t pad108;
    uint64_t pad110;
    uint64_t pad118;
    uint64_t pad120;
    uint64_t pad128;
    uint64_t pad130;
    uint64_t pad138;
    uint64_t pad140;
    uint64_t pad148;
    uint64_t pad150;
    uint64_t pad158;
    uint64_t pad160;
    uint64_t pad168;
    uint64_t pad170;
    uint64_t pad178;
    volatile long writeCursor;
};

// Takes the next pointer, or null when the ring is empty; then moves the release cursor past emptied slots.
void* BSTLocklessQueue_PtrMultiProdCons_Next_3(PointerRing8* ring) {
    long read = ring->readCursor;
    while (read != ring->writeCursor) {
        if (_InterlockedCompareExchange(&ring->readCursor, read + 1, read) == read) {
            void* item = ring->slots[read & 7];
            ring->slots[read & 7] = 0;
            long release = ring->releaseCursor;
            while (ring->slots[ring->releaseCursor & 7] == 0) {
                if (ring->releaseCursor == ring->readCursor) {
                    break;
                }
                if (_InterlockedCompareExchange(&ring->releaseCursor, release + 1, release) != release) {
                    break;
                }
                release = ring->releaseCursor;
            }
            return item;
        }
        read = ring->readCursor;
    }
    return 0;
}
}   // namespace f4m_140d30940

// @f4 0x140d309e0
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,4096,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d309f0 {
struct LockFreeQueue_140d309f0 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_4();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_140d309f0::BSTLocklessQueue_PtrMultiProdCons_Next_4() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_140d309f0

// @f4 0x140d30aa0
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30ab0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d30ab0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30ab0(DshRing_140d30ab0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30ab0

// @f4 0x140d30b50
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30b60 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d30b60 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30b60(DshRing_140d30b60* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30b60

// @f4 0x140d30c00
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30c10 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30c10 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30c10(RingQueue_140d30c10* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30c10

// @f4 0x140d30cb0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSCloneReserver>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30cc0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30cc0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30cc0(RingQueue_140d30cc0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30cc0

// @f4 0x140d30d60
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30d70 {
struct LockFreeQueue_140d30d70 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_8();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_140d30d70::BSTLocklessQueue_PtrMultiProdCons_Next_8() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_140d30d70

// @f4 0x140d30e20
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSTempEffect>,32,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30e30 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30e30 {
    void* slots[32];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30e30(RingQueue_140d30e30* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30e30

// @f4 0x140d30ed0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30ee0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30ee0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30ee0(RingQueue_140d30ee0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30ee0

// @f4 0x140d30f80
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<QueuedFile>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30f90 {
struct LFQueue_140d30f90 {
    void* slots[128];       // 0x000
    volatile uint32_t head;          // 0x400
    char pad404[0x7c];
    volatile uint32_t cleanup;       // 0x480
    char pad484[0x7c];
    volatile uint32_t limit;         // 0x500

    void* BSTLocklessQueue_PtrMultiProdCons_Next_10();
};

void* LFQueue_140d30f90::BSTLocklessQueue_PtrMultiProdCons_Next_10() {
    uint32_t index = head;
    while (index != limit) {
        if ((uint32_t)_InterlockedCompareExchange((long*)&head, index + 1, index) == index) {
            void* item = slots[index & 0x7f];
            slots[index & 0x7f] = 0;
            uint32_t c = cleanup;
            while (slots[cleanup & 0x7f] == 0) {
                if (cleanup == head)
                    break;
                if ((uint32_t)_InterlockedCompareExchange((long*)&cleanup, c + 1, c) != c)
                    break;
                c = cleanup;
            }
            return item;
        }
        index = head;
    }
    return 0;
}
}   // namespace f4m_140d30f90

// @f4 0x140d31030
// BSTEventSource<DeferredDeleter::QueueStatusEvent>::Notify   bstevent.h:207
namespace f4m_140d31040 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d31040Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d31040Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d31040;
class Unknown140d31040;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d31040 {
public:
    virtual ~UnknownSink140d31040();
    virtual int ProcessEvent(const UnknownEvent140d31040* event, Unknown140d31040* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d31040 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d31040*> sinks;
    BSTArray<UnknownSink140d31040*> pendingRegisters;
    BSTArray<UnknownSink140d31040*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140d31040* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d31040::BSTEventSource_Notify(const UnknownEvent140d31040* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d31040

// @f4 0x140d32590
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>::PopProcessedItem   deferreddeleter.cpp:69
namespace f4m_140d325a0 {
struct KeyHandler
{
    virtual bool Handle(uint32_t& key, void* argument);

    uint8_t unknown008[0x78];
    uint8_t table;
};

bool QueueWithOverflow_Pop_9(void* table, uint32_t& key);

// 2 when the table yields no key, otherwise 0 when the handler accepts it and 1 when it does not.
int ProcessQueuePolicyBase_PopProcessedItem(KeyHandler* handler, void* argument)
{
    uint32_t key = 0;
    int result = 2;
    if (QueueWithOverflow_Pop_9(&handler->table, key))
        result = handler->Handle(key, argument) ? 0 : 1;
    return result;
}
}   // namespace f4m_140d325a0

// @f4 0x140d32680
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d32690 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d32690

// @f4 0x140d326a0
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d326b0 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_2()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d326b0

// @f4 0x140d326c0
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d326d0 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_3()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d326d0

// @f4 0x140d326e0
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d326f0 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_4()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d326f0

// @f4 0x140d32700
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d32710 {
// Per-thread 32-bit slot of the animation cleanup queue. It is volatile, so
// the read and the write-back below both stay in the generated code.
extern __declspec(thread) volatile int32_t etMemContextS;

void CleanupQueue_PostCleanup_5()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d32710

// @f4 0x140d32930
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d32940 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_6()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d32940

// @f4 0x140d32950
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d32960 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_7()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d32960

// @f4 0x140d32b60
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d32b70 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_8()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_140d32b70

// @f4 0x140d32d50
// `anonymous namespace'::TempEffectProcessPolicy<`anonymous namespace'::TempEffectQueuePolicy>::ProcessItemImpl   deferreddeleter.cpp:450
namespace f4m_140d32d60 {
extern "C" void BSTempEffect_HandleDeferredDelete(void* self);

struct RefCounted_140d32d60 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool TempEffectProcessPolicy_ProcessItemImpl(void* self, RefCounted_140d32d60** src, RefCounted_140d32d60** dst)
{
    BSTempEffect_HandleDeferredDelete(*src);
    RefCounted_140d32d60* oldPtr = *dst;
    RefCounted_140d32d60* newPtr = *src;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        *dst = newPtr;
        if (oldPtr != nullptr) {
            long prev = _InterlockedExchangeAdd(&oldPtr->refCount, -1);
            if (prev - 1 == 0) {
                void** vtbl = *reinterpret_cast<void***>(oldPtr);
                reinterpret_cast<void(*)(RefCounted_140d32d60*)>(vtbl[1])(oldPtr);
            }
        }
    }
    return true;
}
}   // namespace f4m_140d32d60

// @f4 0x140d32e30
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::ProcessNextItem   ideferreddeleter.h:622
namespace f4m_140d32e40 {
struct BSPointerHandle
{
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
};

struct OverflowQueue64
{
    uint8_t pad[0xE00];
};

struct OverflowQueue2048
{
    uint8_t pad[0x100];
};

extern "C" bool QueueWithOverflow_Pop_9(OverflowQueue2048* apQueue, BSPointerHandle& arOut);
extern "C" void QueueWithOverflow_Push_11(OverflowQueue64* apQueue, const BSPointerHandle& arIn);

class ReferenceHandleProcessPolicy
{
public:
    virtual bool Process(const BSPointerHandle& arIn, BSPointerHandle& arOut);
    uint8_t pad08[0x78];
};

class CleanupQueue
{
public:
    enum ProcessResult
    {
        kSuccess = 0,
        kFailure = 1,
        kEmpty = 2
    };

    uint8_t pad00[0x80];
    OverflowQueue64 kPostQueue;
    ReferenceHandleProcessPolicy kProcessPolicy;
    OverflowQueue2048 kInputQueue;

    bool ProcessNextItem();
};

// src: PC_PDB_2019 0x140d32e40
bool CleanupQueue::ProcessNextItem()
{
    BSPointerHandle kOutHandle;
    BSPointerHandle kInHandle;
    ProcessResult eResult = kEmpty;
    ReferenceHandleProcessPolicy& rProcess = kProcessPolicy;
    OverflowQueue64& rPost = kPostQueue;

    if (QueueWithOverflow_Pop_9(&kInputQueue, kInHandle))
    {
        eResult = rProcess.Process(kInHandle, kOutHandle) ? kSuccess : kFailure;
        if (eResult == kSuccess)
        {
            QueueWithOverflow_Push_11(&rPost, kOutHandle);
        }
    }

    return eResult != kEmpty;
}
}   // namespace f4m_140d32e40

// @f4 0x140d32eb0
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::ProcessNextItem   ideferreddeleter.h:622
namespace f4m_140d32ec0 {
struct TempEffect_140d32ec0
{
    virtual void unk00();
    virtual void Release();

    long refCount;                       
};

static inline void IncRef_140d32ec0(TempEffect_140d32ec0* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}

static inline void DecRef_140d32ec0(TempEffect_140d32ec0* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->Release();
    }
}

struct OverflowQueue_140d32ec0
{
    uint8_t unk00[0x80];                 
};

struct Filter_140d32ec0
{
    virtual bool unk00(TempEffect_140d32ec0** popped, TempEffect_140d32ec0** output);

    uint8_t unk08[0x78];                 
    OverflowQueue_140d32ec0 overflow;    
};

struct PrimaryQueue_140d32ec0
{
    uint8_t unk00[0x100];                
};

struct NextQueue_140d32ec0
{
    uint8_t unk00[0x300];                
};

struct Arena_140d32ec0
{
    uint8_t unk00[0x80];                 
};

bool QueueWithOverflow_Pop_10(OverflowQueue_140d32ec0* queue, TempEffect_140d32ec0** result);
TempEffect_140d32ec0** BSTLocklessQueue_PtrMultiProdCons_Next_11(NextQueue_140d32ec0* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_12(PrimaryQueue_140d32ec0* queue, TempEffect_140d32ec0** slot);
TempEffect_140d32ec0** BSTObjectArena_Reserve_8(Arena_140d32ec0* arena);

struct Processor_140d32ec0
{
    uint8_t unk000[0x100];               
    PrimaryQueue_140d32ec0 primaryQueue; 
    uint8_t unk200[0x200];               
    NextQueue_140d32ec0 nextQueue;       
    BSSpinLock lock;                     
    Arena_140d32ec0 arena;               
    uint8_t unk788[0x78];                
    Filter_140d32ec0 filter;             
};

// src: PC_PDB_2019 0x140d32ec0
bool CleanupQueue_ProcessNextItem(Processor_140d32ec0* processor)
{
    Filter_140d32ec0* filter = &processor->filter;
    TempEffect_140d32ec0* output = 0;
    TempEffect_140d32ec0* popped = 0;
    int status = 2;

    if (QueueWithOverflow_Pop_10(&filter->overflow, &popped))
        status = !filter->unk00(&popped, &output);
    DecRef_140d32ec0(popped);

    if (status == 0)
    {
        TempEffect_140d32ec0** slot = BSTLocklessQueue_PtrMultiProdCons_Next_11(&processor->nextQueue);
        if (slot)
        {
            TempEffect_140d32ec0* previous = (&slot[0])[0];
            TempEffect_140d32ec0* outgoing = (&output)[0];
            if (previous != outgoing)
            {
                IncRef_140d32ec0(outgoing);
                (&slot[0])[0] = outgoing;
                DecRef_140d32ec0(previous);
            }
            BSTLocklessQueue_PtrMultiProdCons_Add_12(&processor->primaryQueue, slot);
        }
        else
        {
            BSSpinLock* lock = &processor->lock;
            lock->Lock();
            TempEffect_140d32ec0** freeSlot = BSTObjectArena_Reserve_8(&processor->arena);
            if (freeSlot)
            {
                (&freeSlot[0])[0] = output;
                TempEffect_140d32ec0* held = output;
                IncRef_140d32ec0(held);
                (&freeSlot[0])[0] = held;
            }
            if (lock)
                lock->Unlock();
        }
    }

    bool result = status != 2;
    DecRef_140d32ec0(output);
    return result;
}
}   // namespace f4m_140d32ec0

// @f4 0x140d33010
// DoNothingProcessPolicy<`anonymous namespace'::Actor3DQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_140d33020 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_ProcessNow(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d33020

// @f4 0x140d33050
// DoNothingProcessPolicy<`anonymous namespace'::AnimationQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_140d33060 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_ProcessNow_2(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value1 != value2) {
        if (value1 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value1;
        if (value2 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value2);
                (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d33060

// @f4 0x140d330a0
// DoNothingProcessPolicy<`anonymous namespace'::BipedAnimQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_140d330b0 {
void BSTSmartPointer_op_assign(void*, void*, void*);

int DoNothingProcessPolicy_ProcessNow_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_op_assign(apArg3, apArg2, apArg3);
    return 0;
}
}   // namespace f4m_140d330b0

// @f4 0x140d330c0
// DoNothingProcessPolicy<`anonymous namespace'::CloneReserverQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_140d330d0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_ProcessNow_4(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d330d0

// @f4 0x140d33130
// DoNothingProcessPolicy<`anonymous namespace'::QueuedFileQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_140d33140 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_ProcessNow_5(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x30)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x30)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d33140

// @f4 0x140d33170
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>::ProcessNow   deferreddeleter.cpp:61
namespace f4m_140d33180 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ProcessQueuePolicyBase_ProcessNow(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace f4m_140d33180

// @f4 0x140d33190
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::ProcessNow   deferreddeleter.cpp:61
namespace f4m_140d331a0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ProcessQueuePolicyBase_ProcessNow_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace f4m_140d331a0

// @f4 0x140d33380
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33390 {
extern __declspec(thread) int etMemContextS;

struct TESBoundObject : TESForm
{
};

struct QueueWithOverflowTESBoundObject64
{
    bool Pop(TESBoundObject** item);
};

struct IGCQueue
{
    unsigned char pad[0x80];
    QueueWithOverflowTESBoundObject64 ItemQueue;
};

bool QueueWithOverflow_Pop_6(void* queue, TESBoundObject** item);
void TESDataHandler_ReleaseForm(void* manager, TESForm* form);
extern void* DAT_1458cf080;

struct SavedMarker
{
    int value;
};

struct PoppedItem
{
    TESBoundObject* value;
};

// Real name: CleanupQueue<BaseObjectQueuePolicy,FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue  // src: PC_PDB_2019 0x140d33390
bool CleanupQueue_PumpQueue(IGCQueue* self)
{
    SavedMarker marker;
    marker.value = etMemContextS;
    etMemContextS = 0x56;

    PoppedItem popped;
    if (QueueWithOverflow_Pop_6(&self->ItemQueue, &popped.value))
    {
        TESBoundObject* savedItem = popped.value;
        TESDataHandler_ReleaseForm(DAT_1458cf080, savedItem);
        delete savedItem;
        etMemContextS = marker.value;
        return true;
    }
    etMemContextS = marker.value;
    return false;
}
}   // namespace f4m_140d33390

// @f4 0x140d33410
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33420 {
// Per-thread mode word at .tls offset 0x9c0.  src: reasoned name
extern "C" { extern __declspec(thread) int32_t etMemContextS; }

// Runs the operation in the alternate mode.  src: reasoned name
bool CleanupQueue_CleanNextItem_5(void* self);

// Runs the operation with the mode word switched to 0x56.  src: reasoned name
bool CleanupQueue_PumpQueue_2(void* self)
{
    int32_t saved = etMemContextS;
    etMemContextS = 0x56;
    bool result = CleanupQueue_CleanNextItem_5(self);
    etMemContextS = saved;
    return result != 0;
}
}   // namespace f4m_140d33420

// @f4 0x140d334e0
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d334f0 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct CleanupQueue;
uint8_t CleanupQueue_CleanNextItem_2(CleanupQueue* queue) throw();

// A queue of resources waiting to be cleaned up.
struct CleanupQueue {
    bool CleanupQueue_PumpQueue_3() throw();
};

// Processes the queue with the thread's allocation context set to 0x46; true when anything was done.
bool CleanupQueue::CleanupQueue_PumpQueue_3() throw()
{
    AllocationContextScope scope(0x46);
    return CleanupQueue_CleanNextItem_2(this) != 0;
}
}   // namespace f4m_140d334f0

// @f4 0x140d33610
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33620 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Queue_140d33620;
uint8_t CleanupQueue_ProcessNextItem_2(Queue_140d33620* queue) throw();
uint8_t CleanupQueue_CleanNextItem_4(Queue_140d33620* queue) throw();

struct Scope_140d33620
{
    uint32_t saved;
    Scope_140d33620(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope_140d33620() throw() { etMemContextS = saved; }
};

uint8_t CleanupQueue_PumpQueue_4(Queue_140d33620* queue)
{
    Scope_140d33620 scope(0x56);
    uint8_t first = CleanupQueue_ProcessNextItem_2(queue);
    uint8_t second = CleanupQueue_CleanNextItem_4(queue);
    return second || first;
}
}   // namespace f4m_140d33620

// @f4 0x140d33830
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>::Push   deferreddeleter.cpp:51
namespace f4m_140d33840 {
// ProcessQueuePolicyBase_Push: 20 bytes.
// Forwarder: steps the incoming pointer 0x80 bytes forward to the subobject
// the callee works on. Always returns true.

struct Subobject140d33840;

void QueueWithOverflow_Push_4(Subobject140d33840* object);

bool ProcessQueuePolicyBase_Push(Subobject140d33840* object)
{
    QueueWithOverflow_Push_4(reinterpret_cast<Subobject140d33840*>(reinterpret_cast<char*>(object) + 0x80));
    return true;
}
}   // namespace f4m_140d33840

// @f4 0x140d33850
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::Push   deferreddeleter.cpp:51
namespace f4m_140d33860 {
void QueueWithOverflow_Push_6(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t ProcessQueuePolicyBase_Push_2(char* arg0)
{
    QueueWithOverflow_Push_6((arg0 + 0x80));
    return 1;
}
}   // namespace f4m_140d33860

// @f4 0x140d33870
// `anonymous namespace'::QueuePostCleanupPolicy<`anonymous namespace'::MovieResourceQueuePolicy>::Push   deferreddeleter.cpp:471
namespace f4m_140d33880 {
// src: reasoned name

void QueueWithOverflow_Push_3();

bool QueuePostCleanupPolicy_Push()
{
    QueueWithOverflow_Push_3();
    return 1;
}
}   // namespace f4m_140d33880

// @f4 0x140d33880
// `anonymous namespace'::QueuePostCleanupPolicy<`anonymous namespace'::ReferenceQueuePolicy>::Push   deferreddeleter.cpp:471
namespace f4m_140d33890 {
// src: reasoned name

void QueueWithOverflow_Push_11();

bool QueuePostCleanupPolicy_Push_2()
{
    QueueWithOverflow_Push_11();
    return 1;
}
}   // namespace f4m_140d33890

// @f4 0x140d33890
// QueueWithOverflow<TESBoundObject *,64>::Push   ideferreddeleter.h:275
namespace f4m_140d338a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140d338a0
{
    explicit BSAutoLock_140d338a0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140d338a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Node_140d338a0
{
    void* value;
};

struct Pool_140d338a0
{
    char data[8];
};

Node_140d338a0* BSTLocklessQueue_PtrMultiProdCons_Next(void* pool) throw();
Node_140d338a0* BSTObjectArena_Reserve(void* pool) throw();
void BSTLocklessQueue_PtrMultiProdCons_Add_7(void* list, Node_140d338a0* node) throw();

struct Owner_140d338a0
{
    void QueueWithOverflow_Push(void** value) throw();

    char pad000[0x200];
    char list[0x600];           // 0x200
    char pool[0x600];           // 0x800
    BSSpinLock lock;            // 0xe00
    char overflow[8];           // 0xe08
};

void Owner_140d338a0::QueueWithOverflow_Push(void** value) throw()
{
    Node_140d338a0* node = BSTLocklessQueue_PtrMultiProdCons_Next(pool);
    if (node)
    {
        node->value = *value;
        BSTLocklessQueue_PtrMultiProdCons_Add_7(list, node);
        return;
    }
    BSAutoLock_140d338a0 guard(&lock);
    node = BSTObjectArena_Reserve(overflow);
    if (node)
        node->value = *value;
}
}   // namespace f4m_140d338a0

// @f4 0x140d33ab0
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64>::Push   ideferreddeleter.h:275
namespace f4m_140d33ac0 {
// One pool slot.  src: reasoned name
struct Slot
{
    uint32_t m_uiValue;  // 0x00
};

// A pool of slots.  src: reasoned name
struct SlotPool
{
    uint8_t m_auUnk000[0x10];
};

// The queue the slots are pushed onto.  src: reasoned name
struct SlotQueue
{
    uint8_t m_auUnk000[0x10];
};

// The owner of the pools, the queue and the lock.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x100];
    SlotQueue m_kQueue;      // 0x100
    uint8_t m_auUnk110[0x5f0];
    SlotPool m_kPoolA;       // 0x700
    uint8_t m_auUnk710[0x5f0];
    BSSpinLock m_kLock;      // 0xd00
    SlotPool m_kPoolB;       // 0xd08
};

extern "C" Slot* BSTLocklessQueue_PtrMultiProdCons_Next_5(SlotPool* pPool);
extern "C" Slot* BSTObjectArena_Reserve_4(SlotPool* pPool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(SlotQueue* pQueue, Slot* pSlot);
extern "C" void BSSpinLock_Lock(BSSpinLock* pLock, uint32_t uiFlags);

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

// Pushes a value onto the queue, or stores it into a fresh pool slot.  src: reasoned name
void QueueWithOverflow_Push_11(Owner* pOwner, const uint32_t* puiValue)
{
    Slot* pSlot = BSTLocklessQueue_PtrMultiProdCons_Next_5(&pOwner->m_kPoolA);
    if (pSlot != NULL)
    {
        pSlot->m_uiValue = *puiValue;
        BSTLocklessQueue_PtrMultiProdCons_Add_2(&pOwner->m_kQueue, pSlot);
        return;
    }

    BSSpinLock* pLock = &pOwner->m_kLock;
    BSSpinLock_Lock(pLock, 0);
    Slot* pOther = BSTObjectArena_Reserve_4(&pOwner->m_kPoolB);
    if (pOther != NULL)
        pOther->m_uiValue = *puiValue;
    if (pLock != NULL)
        Unlock(pLock);
}
}   // namespace f4m_140d33ac0

// @f4 0x140d33c10
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::Push   ideferreddeleter.h:275
namespace f4m_140d33c20 {
extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4(void* self, void* a);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t a);
extern "C" void* BSTObjectArena_Reserve_5(void* self);

struct Cls_140d33c20 {
    uint8_t unk00[0xe00];
    BSSpinLock lock;
    uint8_t unk_e08[8];
};

struct RefCounted_140d33c20 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void QueueWithOverflow_Push_8(Cls_140d33c20* self, void** value)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4(self, value)) {
        return;
    }
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);
    void* slot = BSTObjectArena_Reserve_5(&self->unk_e08);
    if (slot != nullptr) {
        *static_cast<void**>(slot) = *value;
        void* obj = *value;
        if (obj != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140d33c20*>(obj)->refCount);
        }
    }
    if (lock != nullptr) {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, static_cast<long>(next), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140d33c20

// @f4 0x140d33ca0
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::Push   ideferreddeleter.h:275
namespace f4m_140d33cb0 {
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::Push  // src: PDB 1.10.155

struct BipedAnimSmartPointer  // src: PDB 1.10.155
{
    long* pPtr;
};

struct LocklessItemQueue  // src: PDB 1.10.155
{
    char pad00[0x200];
    char Queued[0x600];  // +0x200 (absolute 0x200)
    char Free[0x600];    // +0x800 (absolute 0x800)
};

struct QueueWithOverflow  // src: PDB 1.10.155
{
    LocklessItemQueue ItemQueue;  // 0x000
    BSSpinLock OverflowLock;      // 0xe00
    char OverflowA[8];            // 0xe08
};

extern "C" BipedAnimSmartPointer* BSTLocklessQueue_PtrMultiProdCons_Next_6(void* apFree);
extern "C" void BSTSmartPointer_op_assign(BipedAnimSmartPointer* apDest, const BipedAnimSmartPointer* apItem);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_3(void* apQueued, BipedAnimSmartPointer* apItem);
extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);  // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" BipedAnimSmartPointer* BSTObjectArena_Reserve_6(void* apArena);

void QueueWithOverflow_Push_5(QueueWithOverflow* apQueue, const BipedAnimSmartPointer* apItem)
{
    BipedAnimSmartPointer* slot = BSTLocklessQueue_PtrMultiProdCons_Next_6(&apQueue->ItemQueue.Free);
    if (slot != nullptr)
    {
        BSTSmartPointer_op_assign(slot, apItem);
        BSTLocklessQueue_PtrMultiProdCons_Add_3(&apQueue->ItemQueue.Queued, slot);
        return;
    }

    BSSpinLock* lock = &apQueue->OverflowLock;
    BSSpinLock_Lock(lock, nullptr);

    BipedAnimSmartPointer* overflow = BSTObjectArena_Reserve_6(&apQueue->OverflowA);
    if (overflow != nullptr)
    {
        overflow->pPtr = apItem->pPtr;
        if (apItem->pPtr != nullptr)
            _InterlockedIncrement(apItem->pPtr);
    }

    if (lock != nullptr)
    {
        long lockCount = lock->lockCount;
        long decremented = lockCount - 1;
        if (decremented == 0)
        {
            lock->owningThread = decremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, decremented, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140d33cb0

// @f4 0x140d33d70
// QueueWithOverflow<NiPointer<BSCloneReserver>,64>::Push   ideferreddeleter.h:275
namespace f4m_140d33d80 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_6(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_Reserve_7(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_Push_9(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_6(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_Reserve_7(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d33d80

// @f4 0x140d33e10
// QueueWithOverflow<NiPointer<BSTempEffect>,16>::Push   ideferreddeleter.h:275
namespace f4m_140d33e20 {
struct Observer
{
    const void* dispatch;
    volatile long references;
};

struct ObserverPointer
{
    Observer* observer;

    ObserverPointer(const ObserverPointer& source) : observer(source.observer)
    {
        Observer* retained = source.observer;
        if (retained)
            _InterlockedIncrement(&retained->references);
        observer = retained;
    }
};

struct ObserverArray;
struct ObserverRegistry
{
    unsigned char registryState[0x680];
    BSSpinLock lock;
    void* observerArrayStorage;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_8(ObserverRegistry* registry, const ObserverPointer& observer);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
ObserverPointer* BSTObjectArena_Reserve_8(ObserverArray* array);

void QueueWithOverflow_Push_12(ObserverRegistry* registry, const ObserverPointer& observer)
{
    if (!BSTLocklessQueue_ObjQueueBase_AllocAndProduce_8(registry, observer))
    {
        BSSpinLock* lock = &registry->lock;
        BSSpinLock_Lock(lock, 0);
        ObserverArray* array = reinterpret_cast<ObserverArray*>(&registry->observerArrayStorage);
        ObserverPointer* added = BSTObjectArena_Reserve_8(array);
        if (added)
        {
            added->ObserverPointer::ObserverPointer(observer);
        }

        if (lock)
        {
            long* lockCount = (long*)&lock->lockCount;
            const long count = lock->lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement(lockCount);
            }
        }
    }
}
}   // namespace f4m_140d33e20

// @f4 0x140d33eb0
// QueueWithOverflow<NiPointer<BSTempEffect>,2048>::Push   ideferreddeleter.h:275
namespace f4m_140d33ec0 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0x14400];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_7(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_Reserve_8(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_Push_6(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_7(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_Reserve_8(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d33ec0

// @f4 0x140d33f50
// QueueWithOverflow<NiPointer<NiAVObject>,64>::Push   ideferreddeleter.h:275
namespace f4m_140d33f60 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_9(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_Reserve_9(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_Push_7(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_9(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_Reserve_9(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d33f60

// @f4 0x140d33ff0
// QueueWithOverflow<NiPointer<QueuedFile>,64>::Push   ideferreddeleter.h:275
namespace f4m_140d34000 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x30];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_10(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_Reserve_10(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_Push_10(PointerQueue* queue, const CountedPtr* item)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_10(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_Reserve_10(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d34000

// @f4 0x140d34620
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34630 {
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize()
{
    return 0x40;
}
}   // namespace f4m_140d34630

// @f4 0x140d34630
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34640 {
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_2()
{
    return 0x40;
}
}   // namespace f4m_140d34640

// @f4 0x140d34640
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34650 {
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_3()
{
    return 0x40;
}
}   // namespace f4m_140d34650

// @f4 0x140d34650
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34660 {
// src: reasoned — constant 0x40
int CleanupQueue_QueueSize_4()
{
    return 0x40;
}
}   // namespace f4m_140d34660

// @f4 0x140d34660
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34670 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_5()
{
    return 0x40;
}
}   // namespace f4m_140d34670

// @f4 0x140d34670
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34680 {
// Reports the fixed element size of 4 bytes.
int CleanupQueue_QueueSize_6()
{
    return 4;
}
}   // namespace f4m_140d34680

// @f4 0x140d34680
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34690 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_7()
{
    return 0x20;
}
}   // namespace f4m_140d34690

// @f4 0x140d34690
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d346a0 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_8()
{
    return 0x40;
}
}   // namespace f4m_140d346a0

// @f4 0x140d346a0
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d346b0 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_9()
{
    return 0x840;
}
}   // namespace f4m_140d346b0

// @f4 0x140d346b0
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d346c0 {
// Returns the fixed value 0x810; what the value means is not known yet.
int CleanupQueue_QueueSize_10()
{
    return 0x810;
}
}   // namespace f4m_140d346c0

// @f4 0x140d346c0
// DoNothingProcessPolicy<`anonymous namespace'::Actor3DQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d346d0 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize() { return 0; }
}   // namespace f4m_140d346d0

// @f4 0x140d346d0
// DoNothingProcessPolicy<`anonymous namespace'::AnimationQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d346e0 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize_2() { return 0; }
}   // namespace f4m_140d346e0

// @f4 0x140d346e0
// DoNothingProcessPolicy<`anonymous namespace'::BaseObjectQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d346f0 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize_3() { return 0; }
}   // namespace f4m_140d346f0

// @f4 0x140d346f0
// DoNothingProcessPolicy<`anonymous namespace'::BipedAnimQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d34700 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize_4() { return 0; }
}   // namespace f4m_140d34700

// @f4 0x140d34700
// DoNothingProcessPolicy<`anonymous namespace'::CloneReserverQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d34710 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize_5() { return 0; }
}   // namespace f4m_140d34710

// @f4 0x140d34710
// DoNothingProcessPolicy<`anonymous namespace'::MovieResourceQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d34720 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize_6() { return 0; }
}   // namespace f4m_140d34720

// @f4 0x140d34720
// DoNothingProcessPolicy<`anonymous namespace'::MuzzleFlashQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d34730 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize_7() { return 0; }
}   // namespace f4m_140d34730

// @f4 0x140d34730
// DoNothingProcessPolicy<`anonymous namespace'::QueuedFileQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_140d34740 {
// Returns zero.
int DoNothingProcessPolicy_QueueSize_8() { return 0; }
}   // namespace f4m_140d34740

// @f4 0x140d34740
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::ReferenceQueuePolicy>::QueueSize   deferreddeleter.cpp:94
namespace f4m_140d34750 {
// Returns the fixed size 0x800.
int ProcessQueuePolicyBase_QueueSize()
{
    return 0x800;
}
}   // namespace f4m_140d34750

// @f4 0x140d34750
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::QueueSize   deferreddeleter.cpp:94
namespace f4m_140d34760 {
// Returns the fixed size 0x800.
int ProcessQueuePolicyBase_QueueSize_2()
{
    return 0x800;
}
}   // namespace f4m_140d34760

// @f4 0x140d34760
// BSTEventSource<DeferredDeleter::QueueStatusEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d34770 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d34770

// @f4 0x140d34930
// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d34940 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d34940

// @f4 0x140d34990
// BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d349a0 {
struct Node
{
    uint8_t unknown000[0x800];
    Node* unknown800;
};

struct Object
{
    Node* unknown000;
    Object* unknown008;
    Node* unknown010;
    Node* unknown018;
    Node* unknown020;
    Node* unknown028;
};

void BSTObjectArenaHeapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_7(Object* object, bool flag)
{
    Node* node = object->unknown000;
    Node* next = node->unknown800;
    if (node == object->unknown010)
    {
        object->unknown008 = object;
        object->unknown020 = NULL;
        object->unknown028 = NULL;
        object->unknown010 = NULL;
    }
    else
    {
        object->unknown028 = next;
    }
    if (flag)
    {
        BSTObjectArenaHeapAlloc_Deallocate(object, node);
        object->unknown000 = next;
    }
    else
    {
        Node* previous = object->unknown018;
        node->unknown800 = previous;
        Node* current = object->unknown000;
        object->unknown000 = next;
        object->unknown018 = current;
    }
}
}   // namespace f4m_140d349a0

// @f4 0x140d34a10
// BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34a20 {
struct QueuePage2048140d34a20 {
    void* entries[256];
    QueuePage2048140d34a20* next;
};

struct PagedPointerQueue2048140d34a20 {
    QueuePage2048140d34a20* first;
    QueuePage2048140d34a20** tailLink;
    QueuePage2048140d34a20* last;
    QueuePage2048140d34a20* recycled;
    void** writeCursor;
    QueuePage2048140d34a20* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048140d34a20* queue, QueuePage2048140d34a20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34a20(PagedPointerQueue2048140d34a20* queue, bool releaseMemory)
{
    QueuePage2048140d34a20* page = queue->first;
    QueuePage2048140d34a20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34a20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34a20

// @f4 0x140d34a90
// BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34aa0 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x1000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_8(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_140d34aa0

// @f4 0x140d34b10
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34b20 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_9(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_140d34b20

// @f4 0x140d34b90
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34ba0 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34ba0

// @f4 0x140d34c10
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34c20 {
struct QueuePage2048140d34c20 {
    void* entries[256];
    QueuePage2048140d34c20* next;
};

struct PagedPointerQueue2048140d34c20 {
    QueuePage2048140d34c20* first;
    QueuePage2048140d34c20** tailLink;
    QueuePage2048140d34c20* last;
    QueuePage2048140d34c20* recycled;
    void** writeCursor;
    QueuePage2048140d34c20* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048140d34c20* queue, QueuePage2048140d34c20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34c20(PagedPointerQueue2048140d34c20* queue, bool releaseMemory)
{
    QueuePage2048140d34c20* page = queue->first;
    QueuePage2048140d34c20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34c20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34c20

// @f4 0x140d34c90
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34ca0 {
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage  // src: PDB 1.10.155

void BSTObjectArenaHeapAlloc_Deallocate(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate

struct BSTObjectArenaHeapAlloc
{
    void BSTObjectArenaHeapAlloc_Deallocate(void* page);
};

// Arena of 256 NiPointer<BSCloneReserver> objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x800];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void BSTObjectArena_RemoveHeadPage_3(bool abFreeMemory);
};

void BSTObjectArena::BSTObjectArena_RemoveHeadPage_3(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pNext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        this->BSTObjectArenaHeapAlloc_Deallocate(pHead);
        this->pHead = pNext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pNext;
        this->pAvail = oldHead;
    }
}
}   // namespace f4m_140d34ca0

// @f4 0x140d34d10
// BSTObjectArena<NiPointer<BSTempEffect>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34d20 {
struct QueuePage2048140d34d20 {
    void* entries[256];
    QueuePage2048140d34d20* next;
};

struct PagedPointerQueue2048140d34d20 {
    QueuePage2048140d34d20* first;
    QueuePage2048140d34d20** tailLink;
    QueuePage2048140d34d20* last;
    QueuePage2048140d34d20* recycled;
    void** writeCursor;
    QueuePage2048140d34d20* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048140d34d20* queue, QueuePage2048140d34d20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34d20(PagedPointerQueue2048140d34d20* queue, bool releaseMemory)
{
    QueuePage2048140d34d20* page = queue->first;
    QueuePage2048140d34d20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34d20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34d20

// @f4 0x140d34d90
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34da0 {
struct QueuePage2048140d34da0 {
    void* entries[256];
    QueuePage2048140d34da0* next;
};

struct PagedPointerQueue2048140d34da0 {
    QueuePage2048140d34da0* first;
    QueuePage2048140d34da0** tailLink;
    QueuePage2048140d34da0* last;
    QueuePage2048140d34da0* recycled;
    void** writeCursor;
    QueuePage2048140d34da0* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048140d34da0* queue, QueuePage2048140d34da0* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34da0(PagedPointerQueue2048140d34da0* queue, bool releaseMemory)
{
    QueuePage2048140d34da0* page = queue->first;
    QueuePage2048140d34da0* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34da0* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34da0

// @f4 0x140d34e10
// BSTObjectArena<NiPointer<QueuedFile>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34e20 {
struct QueuePage2048140d34e20 {
    void* entries[256];
    QueuePage2048140d34e20* next;
};

struct PagedPointerQueue2048140d34e20 {
    QueuePage2048140d34e20* first;
    QueuePage2048140d34e20** tailLink;
    QueuePage2048140d34e20* last;
    QueuePage2048140d34e20* recycled;
    void** writeCursor;
    QueuePage2048140d34e20* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048140d34e20* queue, QueuePage2048140d34e20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34e20(PagedPointerQueue2048140d34e20* queue, bool releaseMemory)
{
    QueuePage2048140d34e20* page = queue->first;
    QueuePage2048140d34e20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34e20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34e20

// @f4 0x140d34e90
// BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d34ea0 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d34ea0

// @f4 0x140d34f20
// BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d34f30 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_2(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d34f30

// @f4 0x140d34fb0
// BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d34fc0 {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_3(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 4096) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 4096);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 4104);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 4096) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 4096;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 16;
    return res;
}
}   // namespace f4m_140d34fc0

// @f4 0x140d35040
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d35050 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_4(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x4;
    return slot;
}
}   // namespace f4m_140d35050

// @f4 0x140d350d0
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d350e0 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_5(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d350e0

// @f4 0x140d35160
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d35170 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_6(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d35170

// @f4 0x140d351f0
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d35200 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_7(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d35200

// @f4 0x140d35280
// BSTObjectArena<NiPointer<BSTempEffect>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d35290 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_8(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d35290

// @f4 0x140d35310
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d35320 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_9(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d35320

// @f4 0x140d353a0
// BSTObjectArena<NiPointer<QueuedFile>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d353b0 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_10(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d353b0

// @f4 0x140d35450
// QueueInternals::ClearItem<MovieResource,1>::Run   ideferreddeleter.h:248
namespace f4m_140d35460 {
// A loaded Scaleform movie and its id.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct MovieResource {
    MovieResource() : movie(0), id(0) {}

    void* movie;
    uint32_t id;
};

namespace QueueInternals {
// Empties a queue slot.  src: modding community (Buffout 4 PDB)
template <class T, int N>
struct ClearItem {
    static void Run(T& item);
};

template <>
void ClearItem<MovieResource, 1>::Run(MovieResource& item)
{
    item = MovieResource();
}
}
}   // namespace f4m_140d35460

// @f4 0x140d354b0
// QueueInternals::ClearItem<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,1>::Run   ideferreddeleter.h:248
namespace f4m_140d354c0 {
extern "C" void BipedAnim_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14066b650 {
    volatile long refCount;
};

extern "C" void QueueInternals_ClearItem_Run(RefCounted_14066b650** self)
{
    RefCounted_14066b650* obj = *self;
    if (obj == nullptr) {
        return;
    }
    *self = nullptr;
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BipedAnim_dtor(obj);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_140d354c0

// @f4 0x140d35690
// BSTEventSource<DeferredDeleter::QueueStatusEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d356a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d356a0

// @f4 0x142a9efd0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9efe0 {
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
}   // namespace f4m_142a9efe0

// @f4 0x142a9f000
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9f010 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9f010

// @f4 0x142a9f010
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9f020 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9f020

// @f4 0x142a9f020
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9f030 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9f030

// @f4 0x142a9f030
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9f040 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9f040

// @f4 0x142a9f040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9f050 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9f050

// @f4 0x142a9f050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9f060 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9f060

// @f4 0x142a9f060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9f070 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9f070

// @f4 0x142a9f070
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9f080 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9f080

// @f4 0x142a9f090
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9f0a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9f0a0

// @f4 0x142a9f0b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9f0c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9f0c0

// @f4 0x142a9f0c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9f0d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9f0d0

// @f4 0x142a9f150
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9f160 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9f160

// @f4 0x142a9f170
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9f180 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9f180

// @f4 0x142a9f190
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9f1a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9f1a0

// @f4 0x142a9f1b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9f1c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73d04;
extern float DAT_145a73d08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73d04 = fBS2HkScaleSC_f;
	DAT_145a73d08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9f1c0

// @f4 0x142a9f1e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9f1f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73cf4;
extern float DAT_145a73cf8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73cf4 = fHk2BSScaleSC;
	DAT_145a73cf8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9f1f0

// @f4 0x142bd95a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd95b0 {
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
void DestroyNiPtrArray_142bd95b0() {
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
}   // namespace f4m_142bd95b0

// @f4 0x142bd9600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd9610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd9610

// @f4 0x142bd9610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd9620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd9620

// @f4 0x142bd9620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd9630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd9630

// @f4 0x142bd9630
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd9640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd9640

// @f4 0x142bd9640
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd9650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd9650

// @f4 0x142bd9650
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd9660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd9660
