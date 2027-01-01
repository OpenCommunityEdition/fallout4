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

// @f4 0x1404dd4c0
// BSScript::Object::operator delete   bsscriptobject.h:60
namespace f4m_1404dd4d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BSScript_Object_op_delete(void* memory)
{
    if (memory == NULL)
        return;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}
}   // namespace f4m_1404dd4d0

// @f4 0x1404dd510
// BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1404dd520 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1404dd520 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1404dd520 {
    RefCounted1404dd520* object;

    SmartPointer1404dd520* BSTSmartPointer_op_assign(const SmartPointer1404dd520& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1404dd520* SmartPointer1404dd520::BSTSmartPointer_op_assign(const SmartPointer1404dd520& other)
{
    RefCounted1404dd520* newObject = other.object;
    RefCounted1404dd520* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1404dd520

// @f4 0x1404ddbd0
// BSScript::Object::`scalar deleting destructor'
namespace f4m_1404ddbe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*, int);

void* BSScript_Object_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_Object_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_1404ddbe0

// @f4 0x1404deb60
// BSTSmartPointerIntrusiveRefCount<BSScript::Object>::Release   bstsmartpointer.h:428
namespace f4m_1404deb70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
uint32_t BSScript_Object_DecRef(void*);

void BSTSmartPointerIntrusiveRefCount_Release(void* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1404deb70
