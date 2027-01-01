#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1417696f0
// hkBlockStreamCommandWriter::exec   hkcommandstream.cpp:35
namespace f4m_141769700 {
struct Object;
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;

struct Object
{
    unsigned short m0;
};

struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, Object*);

void hkBlockStreamCommandWriter_exec(hkBlockStreamCommandWriter* apThis, Object* command)
{
    Object3* sub = (Object3*)&apThis->m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m0)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m0;
    }
    else
    {
        int value2 = command->m0;
        void* result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        Object* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m0);
            cur = (Object*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace f4m_141769700

// @f4 0x141769770
// hkBlockStreamCommandWriter::append   hkcommandstream.cpp:22
namespace f4m_141769780 {
struct Object;
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;

struct Object
{
    unsigned short m0;
};

struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, Object*);

void hkBlockStreamCommandWriter_append(hkBlockStreamCommandWriter* apThis, Object* command)
{
    Object3* sub = (Object3*)&apThis->m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m0)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m0;
    }
    else
    {
        int value2 = command->m0;
        void* result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        Object* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m0);
            cur = (Object*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace f4m_141769780

// @f4 0x141769940
// hkPrimaryCommandDispatcher::registerDispatcher   hkcommandstream.cpp:74
namespace f4m_141769950 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141769950 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_141769950& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (stores a reference-counted pointer at an index)
void SetHavokReference_141769950(hkRefPtr_141769950* references, int index, hkReferencedObject* pointer)
{
    references[index] = pointer;
}
}   // namespace f4m_141769950

// @f4 0x141769a10
// ErrorCommandDispatcher::ErrorCommandDispatcher
namespace f4m_141769a20 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142dc4688[];

Object* ErrorCommandDispatcher_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dc4688;
	return apThis;
}
}   // namespace f4m_141769a20

// @f4 0x141769a40
// ErrorCommandDispatcher::~ErrorCommandDispatcher
namespace f4m_141769a50 {
struct C141769a50 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142c4a7c0;

void ErrorCommandDispatcher_dtor(C141769a50* self)
{
    self->vptr = &DAT_142c4a7c0;
}
}   // namespace f4m_141769a50

// @f4 0x141769ae0
// ErrorCommandDispatcher::`scalar deleting destructor'
namespace f4m_141769af0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI ErrorCommandDispatcher; REASONED destroys the object and conditionally releases its storage.
void* DeleteErrorCommandDispatcher(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141769af0

// @f4 0x142ae1a30
// `dynamic initializer for 'g_errorDispatcher''   hkcommandstream.cpp:55
namespace f4m_142ae1a40 {
void destroy_g_errorDispatcher();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object g_errorDispatcher_f is statically initialised with the ErrorCommandDispatcher vtable)
// Registers the exit-time destructor of that ErrorCommandDispatcher object.
int RegisterExitDestructor_ErrorCommandDispatcher()
{
    return atexit_f(destroy_g_errorDispatcher);
}
}   // namespace f4m_142ae1a40

// @f4 0x142bfca70
// `dynamic atexit destructor for 'g_errorDispatcher''
namespace f4m_142bfca80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* g_errorDispatcher_f;

void destroy_g_errorDispatcher_2()
{
    g_errorDispatcher_f = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfca80
