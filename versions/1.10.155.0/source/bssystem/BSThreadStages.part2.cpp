#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>
#include "MemoryManager.h"
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>

// @f4 0x141b62e50
// BSThreadStagesManager::BSThreadStagesManager   bsthreadstages.cpp:44
namespace f4m_141b62e60 {
extern "C" void BSStaticArray_AllocateElements(void* self);
extern "C" void* DAT_145a6bda0;

struct Cls_141b62e60 {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
};

extern "C" Cls_141b62e60* BSThreadStagesManager_ctor(Cls_141b62e60* self, uint32_t count)
{
    DAT_145a6bda0 = self;
    self->count = count;
    self->data = nullptr;
    BSStaticArray_AllocateElements(&self->data);
    for (uint32_t i = 0; i < self->count; ++i) {
        self->data[i] = nullptr;
    }
    return self;
}
}   // namespace f4m_141b62e60

// @f4 0x141b62eb0
// BSThreadStagesManager::~BSThreadStagesManager   bsthreadstages.cpp:52
namespace f4m_141b62ec0 {
struct Local8;
struct Object;

struct Local8
{
	char pad00[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_145a6bda0;
void BSThreadStagesManager_ForEach(Object*, void*);
void MemoryManager_UpdateInitState(void*, void*);

void BSThreadStagesManager_dtor(Object* apThis)
{
	Local8 kLocal8;
	BSThreadStagesManager_ForEach(apThis, &kLocal8);
	unsigned __int64 v0 = apThis->u8;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u8 = 0;
	DAT_145a6bda0 = 0;
	return;
	}
	DAT_145a6bda0 = 0;
}
}   // namespace f4m_141b62ec0

// @f4 0x141b62f30
// BSThreadStagesManager::InitStages   bsthreadstages.cpp:81
namespace f4m_141b62f40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void* MemoryManager_Allocate(void* allocator, uint32_t size, uint32_t flags, uint32_t extra);
void MemoryManager_UpdateInitState(void* a, void* b);
void* BSThreadStages_ctor(void* object, uint32_t arg);
}

struct ObjectArray {
    uint32_t count;
    void** items;
};

void BSThreadStagesManager_InitStages(ObjectArray* array, uint32_t index, uint32_t arg) {
    void** slot = &array->items[index];
    uint32_t savedArg = arg;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* object = MemoryManager_Allocate(&DAT_1438cc980, 16, 0, 0);
    if (object) {
        *slot = BSThreadStages_ctor(object, savedArg);
    } else {
        *slot = nullptr;
    }
}
}   // namespace f4m_141b62f40

// @f4 0x141b62fb0
// BSThreadStagesManager::Reset   bsthreadstages.cpp:95
namespace f4m_141b62fc0 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);

struct EventGroup_141b62fc0
{
    void**   events; // 0x00
    uint32_t count;  // 0x08
};

struct Owner_141b62fc0
{
    void BSThreadStagesManager_Reset();

    uint64_t               unk00;
    EventGroup_141b62fc0** groups;     // 0x08
    uint32_t               groupCount; // 0x10
};

// Resets every event of every group.
void Owner_141b62fc0::BSThreadStagesManager_Reset()
{
    for (uint32_t i = 0; i < groupCount; ++i)
    {
        EventGroup_141b62fc0* group = groups[i];
        if (group)
        {
            for (uint32_t j = 0; j < group->count; ++j)
            {
                ResetEvent(group->events[j]);
            }
        }
    }
}
}   // namespace f4m_141b62fc0

// @f4 0x141b63030
// BSThreadStagesManager::Reset   bsthreadstages.cpp:103
namespace f4m_141b63040 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);
extern "C" void* imp_ResetEvent;

struct Container_141b63040 {
    void* unk00;
    void** items;
};

struct Inner_141b63040 {
    void** handles;
    uint32_t count;
};

extern "C" void BSThreadStagesManager_Reset_2(Container_141b63040* self, uint32_t index)
{
    Inner_141b63040* inner = static_cast<Inner_141b63040*>(self->items[index]);
    if (inner != nullptr) {
        for (uint32_t i = 0; i < inner->count; ++i) {
            ResetEvent(inner->handles[i]);
        }
    }
}
}   // namespace f4m_141b63040

// @f4 0x141b63080
// BSThreadStagesManager::Test   bsthreadstages.cpp:127
namespace f4m_141b63090 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);

struct FUN_141b63090_Inner {
    void** handles;
};

struct FUN_141b63090_Outer {
    uint64_t unk00;
    FUN_141b63090_Inner** items;
};

extern "C" bool BSThreadStagesManager_Test(FUN_141b63090_Outer* self, uint32_t index, uint32_t handleIndex)
{
    FUN_141b63090_Inner* inner = self->items[index];
    if (inner != nullptr) {
        void* handle = inner->handles[handleIndex];
        return WaitForSingleObject(handle, 0) == 0;
    }
    return true;
}
}   // namespace f4m_141b63090

// @f4 0x141b630f0
// BSThreadStagesManager::ResetThreadStages   bsthreadstages.cpp:168
namespace f4m_141b63100 {
struct Object;
struct Object2;

struct Object
{
    int8_t pad0[0x8];
    void* __restrict m8; // +0x8
};

struct Object2
{
    void* __restrict m0; // +0x0
    unsigned int m8; // +0x8
};

extern Object* DAT_145a6bda0;
extern __declspec(thread) unsigned int DAT_146a8c9cc;
extern "C" __declspec(dllimport) void __stdcall ResetEvent(void*);

void BSThreadStagesManager_ResetThreadStages()
{
    Object2* __restrict value7;
    auto t1 = (void**)DAT_145a6bda0->m8;
    value7 = (Object2*)(((t1))[(uint32_t)DAT_146a8c9cc]);
    if (0 != (((void**)DAT_145a6bda0->m8)[(unsigned int)DAT_146a8c9cc]))
    {
        auto t3 = (void**)DAT_145a6bda0->m8;
        Object2* sub;
        sub = (Object2*)(((t3))[(unsigned int)DAT_146a8c9cc]);
        for (uint32_t cur = 0; cur < sub->m8; ++cur)
        {
            auto t2 = (void**)sub->m0;
            ResetEvent((t2)[cur]);
        }
    }
}
}   // namespace f4m_141b63100

// @f4 0x141b63160
// BSThreadStagesManager::SetThreadStage   bsthreadstages.cpp:178
namespace f4m_141b63170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

extern Object* DAT_145a6bda0;
extern __declspec(thread) int DAT_146a8c9cc;
extern "C" __declspec(dllimport) void __stdcall SetEvent(void*);

void BSThreadStagesManager_SetThreadStage(int auiStage)
{
    Object2* sub = (Object2*)(((void**)DAT_145a6bda0->m8)[(unsigned int)DAT_146a8c9cc]);
    SetEvent(((void**)sub->m0)[(unsigned int)auiStage]);
}
}   // namespace f4m_141b63170

// @f4 0x141b631b0
// BSThreadStagesManager::TestThreadStage   bsthreadstages.cpp:188
namespace f4m_141b631c0 {
extern uint64_t DAT_145a6bda0;

bool BSThreadStagesManager_TestThreadStage(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145a6bda0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg1)) * 8));
    if (!(value3 == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        const uint32_t callResult1 = static_cast<uint32_t>(WaitForSingleObject(reinterpret_cast<void*>(value5), static_cast<DWORD>(0)));
        return callResult1 == 0;
    }
    return static_cast<bool>(1);
}
}   // namespace f4m_141b631c0

// @f4 0x141b63200
// BSThreadStagesManager::WaitOnThreadStage   bsthreadstages.cpp:198
namespace f4m_141b63210 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Events_145a6bda0 {
    void** handles;  // 00
};

struct Pools_145a6bda0 {
    void* unk00;                // 00
    Events_145a6bda0** groups;  // 08
};

extern Pools_145a6bda0* DAT_145a6bda0;

// src: Windows import (WaitForSingleObject, INFINITE); waits for event j of group i of the global pool. Name unknown.
void BSThreadStagesManager_WaitOnThreadStage(unsigned int group, unsigned int index)
{
    Events_145a6bda0* events = DAT_145a6bda0->groups[group];
    if (events) {
        WaitForSingleObject(events->handles[index], 0xffffffff);
    }
}
}   // namespace f4m_141b63210

// @f4 0x141b632a0
// BSThreadStagesManager::Kill   bsthreadstages.cpp:60
namespace f4m_141b632b0 {
void BSThreadStagesManager_ForEach(__int64, __int64);

void BSThreadStagesManager_Kill(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    BSThreadStagesManager_ForEach((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace f4m_141b632b0

// @f4 0x141b632b0
// BSThreadStagesManager::Signal   bsthreadstages.cpp:117
namespace f4m_141b632c0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

// src: reasoned; a group of event handles
struct Group_141b632c0 {
    void** events;  // 00
};

struct Pool_141b632c0 {
    void* unk00;               // 00
    Group_141b632c0** groups;  // 08
};

// src: Windows import (SetEvent); signals event j of group i. Name unknown.
int BSThreadStagesManager_Signal(const Pool_141b632c0* pool, unsigned int group, unsigned int index)
{
    return SetEvent(pool->groups[group]->events[index]);
}
}   // namespace f4m_141b632c0

// @f4 0x141b632e0
// BSThreadStagesManager::TestRange   bsthreadstages.cpp:69
namespace f4m_141b632f0 {
// Does nothing (an empty override or callback).
void BSThreadStagesManager_TestRange()
{
}
}   // namespace f4m_141b632f0

// @f4 0x141b63370
// <lambda_89f1a5d9fce844c999d82537aea15f05>::operator()   bsthreadstages.cpp:61
namespace f4m_141b63380 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSThreadStages_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void lambda_89f1a5d9_op_call(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	if (v0)
	{
	BSThreadStages_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apArg1->u0 = 0;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_141b63380

// @f4 0x141b633f0
// <lambda_89f1a5d9fce844c999d82537aea15f05>::<helper_func_cdecl>   bsthreadstages.cpp:61
namespace f4m_141b63400 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Object_141b63400
{
};

void BSThreadStages_dtor(Object_141b63400* object);

void lambda_89f1a5d9(Object_141b63400** slot)
{
    Object_141b63400* object = *slot;
    if (object)
    {
        BSThreadStages_dtor(object);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        *slot = 0;
    }
    else
    {
        *slot = 0;
    }
}
}   // namespace f4m_141b63400

// @f4 0x141b63490
// <lambda_5ca199049fad5d479fc76dd35fc81505>::operator()   bsthreadstages.cpp:84
namespace f4m_141b634a0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSThreadStages_ctor(unsigned __int64, unsigned int);

void lambda_5ca19904_op_call(Object* apThis, Arg1* apArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = BSThreadStages_ctor(r1, apThis->u0);
	apArg1->u0 = r2;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_141b634a0

// @f4 0x141b63510
// <lambda_d32747a9264d38d32cf26688b887e354>::operator()   bsthreadstages.cpp:96
namespace f4m_141b63520 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

struct FUN_141b63520_Array {
    void** data;
    uint32_t size;
    uint32_t pad0c;
};

extern "C" void lambda_d32747a9_op_call(void* self, FUN_141b63520_Array** arrayPtr)
{
    FUN_141b63520_Array* arr = *arrayPtr;
    if (arr == nullptr) {
        return;
    }
    for (uint32_t i = 0; i < arr->size; ++i) {
        ResetEvent(arr->data[i]);
    }
}
}   // namespace f4m_141b63520

// @f4 0x141b63560
// <lambda_d32747a9264d38d32cf26688b887e354>::<helper_func_cdecl>   bsthreadstages.cpp:96
namespace f4m_141b63570 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);

struct Events_141b63570 {
    void** handles;      // 00
    unsigned int count;  // 08
};

struct Owner_141b63570 {
    Events_141b63570* events;  // 00
};

// src: Windows import (ResetEvent); clears every event of the owned set. Name unknown.
void lambda_d32747a9(const Owner_141b63570* owner)
{
    Events_141b63570* events = owner->events;
    if (events) {
        for (unsigned int i = 0; i < events->count; ++i) {
            ResetEvent(events->handles[i]);
        }
    }
}
}   // namespace f4m_141b63570

// @f4 0x141b636d0
// BSThreadStagesManager::ForEach<<lambda_89f1a5d9fce844c999d82537aea15f05> >   bsthreadstages.h:167
namespace f4m_141b636e0 {
extern "C" void* imp_CloseHandle;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct Cls_141b636e0 {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
};

struct Inner_141b636e0 {
    void** handles;
    uint32_t count;
};

extern "C" void BSThreadStagesManager_ForEach(Cls_141b636e0* self)
{
    uint32_t i = 0;
    if (self->count <= 0) {
        return;
    }
    do {
        void** slot = &self->data[i];
        Inner_141b636e0* inner = reinterpret_cast<Inner_141b636e0*>(*slot);
        if (inner != nullptr) {
            for (uint32_t j = 0; j < inner->count; ++j) {
                void* handle = inner->handles[j];
                reinterpret_cast<void(*)(void*)>(imp_CloseHandle)(handle);
            }
            void** block = inner->handles;
            if (block != nullptr) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, block, false);
                inner->handles = nullptr;
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, inner, false);
        }
        *slot = nullptr;
        ++i;
    } while (i < self->count);
}
}   // namespace f4m_141b636e0

// @f4 0x141b63800
// BSThreadStagesManager::ForEach<<lambda_d32747a9264d38d32cf26688b887e354> >   bsthreadstages.h:167
namespace f4m_141b63810 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);

struct EventGroup_141b63810
{
    void**   events; // 0x00
    uint32_t count;  // 0x08
};

struct Owner_141b63810
{
    void BSThreadStagesManager_ForEach_2();

    uint64_t               unk00;
    EventGroup_141b63810** groups;     // 0x08
    uint32_t               groupCount; // 0x10
};

// Resets every event of every group.
void Owner_141b63810::BSThreadStagesManager_ForEach_2()
{
    for (uint32_t i = 0; i < groupCount; ++i)
    {
        EventGroup_141b63810* group = groups[i];
        if (group)
        {
            for (uint32_t j = 0; j < group->count; ++j)
            {
                ResetEvent(group->events[j]);
            }
        }
    }
}
}   // namespace f4m_141b63810

// @f4 0x141b63b20
// BSThreadStages::`scalar deleting destructor'
namespace f4m_141b63b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThreadStages_dtor(void*, int);

void* BSThreadStages_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSThreadStages_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b63b30

// @f4 0x141b63dd0
// BSThreadStages::Test   bsthreadstages_win32.inl:124
namespace f4m_141b63de0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Events_141b63de0 {
    void** handles;  // 00
};

// src: Windows import (WaitForSingleObject with a zero timeout); true when event i is signalled. Name unknown.
bool BSThreadStages_Test(const Events_141b63de0* events, unsigned int i)
{
    void* const& handle = events->handles[i];
    return WaitForSingleObject(handle, 0) == 0;
}
}   // namespace f4m_141b63de0
