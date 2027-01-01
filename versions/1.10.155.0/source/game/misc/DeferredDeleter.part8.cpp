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

// @f4 0x140d34640
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_140d34650 {
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_3()
{
    return 0x40;
}
}   // namespace f4m_140d34650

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
