#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>
#include "BSFixedString.h"
#include <string.h>
#include <stddef.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x1412ccdb0
// BSCRC32::CRC<BSScript::Object *>   bscrc32.h:107
namespace f4m_1412ccdc0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1412ccdc0

// @f4 0x1412ccdd0
// BSCRC32::CRC<BSScript::Object *>   bscrc32.h:96
namespace f4m_1412ccde0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1412ccde0

// @f4 0x1412cf200
// BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>::BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>   bsscraparray.inl:23
namespace f4m_1412cf210 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf210

// @f4 0x1412cf230
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1412cf240 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf240

// @f4 0x1412cf6d0
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:126
namespace f4m_1412cf6e0 {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* BSTSmartPointer_ctor(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace f4m_1412cf6e0

// @f4 0x1412d2b50
// BSTScatterTableDefaultHashPolicy<BSScript::Object *>::Hash   bstscattertable.h:1634
namespace f4m_1412d2b60 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1412d2b60

// @f4 0x1412d43f0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:515
namespace f4m_1412d4400 {
struct Node
{
    virtual void unknown000() = 0;
    virtual Node* unknownVirtual008(Node* object) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(bool flag) = 0;
    uint8_t unknown008[0x10];
    Node* pointer;
};

void std_Func_class_Resetm(Node* object, Node* source)
{
    Node* ptr = source->pointer;
    if (ptr == NULL)
    {
        object->pointer = ptr;
        return;
    }
    if (ptr == source)
    {
        object->pointer = ptr->unknownVirtual008(object);
        ptr = source->pointer;
        if (ptr != NULL)
        {
            ptr->unknown020(ptr != source);
            source->pointer = NULL;
        }
        return;
    }
    object->pointer = ptr;
    source->pointer = NULL;
}
}   // namespace f4m_1412d4400
