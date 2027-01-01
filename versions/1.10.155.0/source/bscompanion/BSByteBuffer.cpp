#include "f4_common.h"
#include <winsock2.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <functional>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141b0a540
// BSByteBuffer::BSByteBuffer   bsbytebuffer.cpp:31
namespace f4m_141b0a550 {
extern "C" void* DAT_142e0a570;
extern "C" void BSFixedString_ctor(void* self, const void* other);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct BSByteBuffer_141b0a550 {
    void* vftable;
    uint8_t unk08[8];
    float unk10;
    uint8_t unk14[4];
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" BSByteBuffer_141b0a550* BSByteBuffer_ctor(BSByteBuffer_141b0a550* self, uint64_t size, float f, const void* str)
{
    self->vftable = &DAT_142e0a570;
    BSFixedString_ctor(&self->unk08, str);
    self->unk10 = f;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, size, false, false);
    self->unk20 = size;
    self->unk28 = 0;
    self->unk18 = mem;
    return self;
}
}   // namespace f4m_141b0a550

// @f4 0x141b0a5d0
// BSByteBuffer::~BSByteBuffer   bsbytebuffer.cpp:37
namespace f4m_141b0a5e0 {
// A byte buffer: a vtable word, an inline subobject at +0x08 and the heap block
// that backs the bytes at +0x18.  src: RTTI (class key ??_7BSByteBuffer@@6B@)
struct BSByteBuffer
{
    void* vtable;                     // 0x00
    unsigned char subobject08[0x10];  // 0x08
    void* block;                      // 0x18

    ~BSByteBuffer();
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" unsigned char DAT_142e0a570[];  // src: RTTI - BSByteBuffer's vtable
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, int32_t mode);
extern "C" void BSFixedString_dtor(void* object);

// Restores the buffer's vtable, returns the heap block and destroys the inline
// subobject.
// src: RTTI (class key ??_7BSByteBuffer@@6B@)
BSByteBuffer::~BSByteBuffer()
{
    void* block = this->block;
    this->vtable = DAT_142e0a570;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, block, 0);
    BSFixedString_dtor(this->subobject08);
}
}   // namespace f4m_141b0a5e0

// @f4 0x141b0a720
// BSByteBuffer::Write   bsbytebuffer.cpp:74
namespace f4m_141b0a730 {
uint64_t BSByteBuffer_HandleExpansion(uint64_t, uint64_t);

uint32_t BSByteBuffer_Write(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSByteBuffer_HandleExpansion(arg1, arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint32_t callResult2 = static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>((value3 + value5)), static_cast<size_t>((value2 - value4)), reinterpret_cast<const void*>(arg2), static_cast<size_t>(arg3)));
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + arg3);
    return callResult2;
}
}   // namespace f4m_141b0a730

// @f4 0x141b0a780
// BSByteBuffer::Clear   bsbytebuffer.cpp:85
namespace f4m_141b0a790 {
void BSByteBuffer_Clear(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x28) = 0;
}
}   // namespace f4m_141b0a790

// @f4 0x141b0a790
// BSByteBuffer::CopyDataTo   bsbytebuffer.cpp:93
namespace f4m_141b0a7a0 {
uint32_t BSByteBuffer_CopyDataTo(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    return static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg2), static_cast<size_t>(arg3), reinterpret_cast<const void*>(value2), static_cast<size_t>((arg3 < value1) ? arg3 : value1)));
}
}   // namespace f4m_141b0a7a0

// @f4 0x141b0a870
// BSByteBuffer::ExpandBy   bsbytebuffer.cpp:117
namespace f4m_141b0a880 {
struct Object;

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e0a580[];
void MemoryManager_UpdateInitState(void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);
unsigned __int64 BSFixedString_QString(void*);
void BSCoreMessage_Warning(void*, unsigned __int64);

void BSByteBuffer_ExpandBy(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u20 + auiArg1;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(v0, 0, false);
	memcpy_s((void*)r1, v0, (const void*)apThis->u18, apThis->u20);
	unsigned __int64 v1 = apThis->u18;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	apThis->u18 = r1;
	apThis->u20 = v0;
	unsigned __int64 r5 = BSFixedString_QString(&apThis->k8);
	BSCoreMessage_Warning(DAT_142e0a580, r5);
}
}   // namespace f4m_141b0a880

// @f4 0x141b0a960
// std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std:   functional:516
namespace f4m_141b0a970 {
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
}   // namespace f4m_141b0a970

// @f4 0x141b0a990
// std::function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)>::~function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)>   functional:637
namespace f4m_141b0a9a0 {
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
}   // namespace f4m_141b0a9a0

// @f4 0x141b0a9e0
// std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_141b0a9f0 {
// Invokes the stored callable with the two values.
// src: reasoned name
void std_Func_class_op_call(std::function<void(void* const&, void* const&)>* handler,
                   void* aFirst, void* aSecond)
{
    (*handler)(aFirst, aSecond);
}
}   // namespace f4m_141b0a9f0

// @f4 0x141b0aa20
// BSByteBuffer::`scalar deleting destructor'
namespace f4m_141b0aa30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0a570[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

Object* BSByteBuffer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142e0a570;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace f4m_141b0aa30

// @f4 0x141b0aaf0
// std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_141b0ab00 {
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
}   // namespace f4m_141b0ab00

// @f4 0x142aec7c0
// `dynamic initializer for 'BSByteBuffer::DEFAULT_NAME''   bsbytebuffer.cpp:19
namespace f4m_142aec7d0 {
class BSFixedString;

extern BSFixedString BSByteBuffer_DEFAULT_NAME;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_DEFAULT_NAME();
extern int atexit_f(void (*cleanup)());

void init_DEFAULT_NAME()
{
    BSFixedString_ctor_2(&BSByteBuffer_DEFAULT_NAME, "unnamed");
    atexit_f(destroy_DEFAULT_NAME);
}
}   // namespace f4m_142aec7d0

// @f4 0x142bfd140
// `dynamic atexit destructor for 'BSByteBuffer::DEFAULT_NAME''
namespace f4m_142bfd150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSByteBuffer_DEFAULT_NAME;
void BSFixedString_dtor(void *object);

void destroy_DEFAULT_NAME() { BSFixedString_dtor(&BSByteBuffer_DEFAULT_NAME); }
}   // namespace f4m_142bfd150
