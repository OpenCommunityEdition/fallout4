#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include <type_traits>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <math.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include <new>
#include <cstdint>
#include <windows.h>

// @f4 0x1404dbeb0
// Find<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,TESCameraState *>,BSTSmallArrayHeapAllocator<10   bstarrayalg.h:197
namespace f4m_1404dbec0 {
struct SearchValue
{
    void* value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint8_t unknown010[0x60];
    uint32_t count;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        void** entries;
        if (object->unknown000 & 0x80000000)
            entries = (void**)&object->data;
        else
            entries = (void**)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_1404dbec0

// @f4 0x1404dcc60
// IsInArray<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,TESCameraState *>,BSTSmallArrayHeapAllocat   bstarrayalg.h:305
namespace f4m_1404dcc70 {
bool IsInArray_f(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1404dcc70

// @f4 0x1404dccd0
// IsInArray<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<104>,TESCameraState *>   bstarrayalg.h:310
namespace f4m_1404dcce0 {
bool IsInArray_2(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1404dcce0

// @f4 0x1404dd360
// std::_Func_class<enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<enum BSContainer::ForEachResult,BSScript::Object *,std::_   functional:515
namespace f4m_1404dd370 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1404dd370

// @f4 0x1404dd3a0
// std::function<enum BSContainer::ForEachResult __cdecl(BSScript::Object *)>::~function<enum BSContainer::ForEachResult __cdecl(BSScript::Object *)>   functional:637
namespace f4m_1404dd3b0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1404dd3b0

// @f4 0x1404de8e0
// BSTSingletonSDM<CombatManager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1404de8f0 {
extern void* DAT_1459d9dc8;

void* BSTSingletonSDM_QInstance()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de8f0

// @f4 0x1404de900
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::QInstance   bstsingleton.h:138
namespace f4m_1404de910 {
extern void* DAT_1459d9dc8;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de910

// @f4 0x1404de920
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1404de930 {
// src: reasoned name

extern unsigned char DAT_1459d9dc8[];

void* BSTSingletonSDMBase_QInstancePtr()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de930

// @f4 0x1404deda0
// std::_Func_class<enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1404dedb0 {
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool std_Func_class_Local(ObjectWithPointer18 *object) {
  return object->pointer18 == static_cast<void *>(object);
}
}   // namespace f4m_1404dedb0

// @f4 0x1404dee70
// std::_Func_class<enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_1404dee80 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1404dee80
