#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8880
// finishLoadedObjecthkbTransformVectorModifierInternalState   hkbtransformvectormodifierinternalstatereflection.cpp:66
namespace f4m_141de8890 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5f490;

void finishLoadedObjecthkbTransformVectorModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5f490;
    }
}
}   // namespace f4m_141de8890

// @f4 0x141de88a0
// cleanupLoadedObjecthkbTransformVectorModifierInternalState   hkbtransformvectormodifierinternalstatereflection.cpp:72
namespace f4m_141de88b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTransformVectorModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de88b0

// @f4 0x141de88b0
// getVtablehkbTransformVectorModifierInternalState   hkbtransformvectormodifierinternalstatereflection.cpp:76
namespace f4m_141de88c0 {
extern unsigned char DAT_142e5f490[];

void* getVtablehkbTransformVectorModifierInternalState_f()
{
    return DAT_142e5f490;
}
}   // namespace f4m_141de88c0

// @f4 0x141de88c0
// hkbTransformVectorModifierInternalState::hkbTransformVectorModifierInternalState   hkbtransformvectormodifierinternalstate.h:29
namespace f4m_141de88d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e5f490[];

Object* hkbTransformVectorModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e5f490;
    return apArg1;
}
}   // namespace f4m_141de88d0

// @f4 0x141de88d0
// hkbTransformVectorModifierInternalState::~hkbTransformVectorModifierInternalState
namespace f4m_141de88e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbTransformVectorModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de88e0

// @f4 0x141de88e0
// hkbTransformVectorModifierInternalState::operator new   hkbtransformvectormodifierinternalstate.h:24
namespace f4m_141de88f0 {
class hkbTransformVectorModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbTransformVectorModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de88f0

// @f4 0x141de88f0
// hkbTransformVectorModifierInternalState::operator delete   hkbtransformvectormodifierinternalstate.h:24
namespace f4m_141de8900 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbTransformVectorModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de8900

// @f4 0x141de8940
// hkbTransformVectorModifierInternalState::`scalar deleting destructor'
namespace f4m_141de8950 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    void* m_stack[11];          // +0x00
    hkMemoryAllocator* m_heap;  // +0x58
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern const void* DAT_142c4a7c0[];

class hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        int size = object->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(p, size);
    }

    const void* const* vtable;   // +0x00
    uint16_t m_referenceCount;   // +0x08
    uint16_t m_memSizeAndFlags;  // +0x0A
};

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

class hkbTransformVectorModifierInternalState : public hkReferencedObject {
public:
    void* hkbTransformVectorModifierInternalState_scalar_deleting_destructor(unsigned int flags);

    hkVector4f m_vectorOut;  // +0x10
};

// Scalar deleting destructor: resets the vtable to the base object's and frees the block when asked.
void* hkbTransformVectorModifierInternalState::hkbTransformVectorModifierInternalState_scalar_deleting_destructor(unsigned int flags)
{
    vtable = DAT_142c4a7c0;
    if (flags & 1) {
        operator delete(this, sizeof(hkbTransformVectorModifierInternalState));
    }
    return this;
}
}   // namespace f4m_141de8950

// @f4 0x142b004b0
// `dynamic initializer for 'hkbTransformVectorModifierInternalStateClass''   hkbtransformvectormodifierinternalstatereflection.cpp:56
namespace f4m_142b004c0 {
extern unsigned char hkbTransformVectorModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbTransformVectorModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbTransformVectorModifierInternalStateClass()
{
    hkClass_ctor(hkbTransformVectorModifierInternalStateClass_f, "hkbTransformVectorModifierInternalState", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbTransformVectorModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b004c0

// @f4 0x142b00520
// `dynamic initializer for 'hkbTransformVectorModifierInternalStateTypeInfo''   hkbtransformvectormodifierinternalstatereflection.cpp:98
namespace f4m_142b00530 {
// Havok type registration record.  src: modding community (Havok hkTypeInfo)
struct hkTypeInfo {
    const char* typeName;      // 00
    const char* scopedName;    // 08
    void (*finishLoadedObjectFunction)(void* object, int finishing);  // 10
    void (*cleanupLoadedObjectFunction)(void* object);                // 18
    const void* vtable;        // 20
    uint64_t size;             // 28
};

extern hkTypeInfo hkbTransformVectorModifierInternalStateTypeInfo_f;  // hkbTransformVectorModifierInternalState's type info

const void* getVtablehkbTransformVectorModifierInternalState_f();
void finishLoadedObjecthkbTransformVectorModifierInternalState_2(void* object, int finishing);
void cleanupLoadedObjecthkbTransformVectorModifierInternalState_2(void* object);

// src: STRING "hkbTransformVectorModifierInternalState" (dynamic initializer of the type's registration record)
void InitHkbTransformVectorModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbTransformVectorModifierInternalState_f();
    hkbTransformVectorModifierInternalStateTypeInfo_f.typeName = "hkbTransformVectorModifierInternalState";
    hkbTransformVectorModifierInternalStateTypeInfo_f.scopedName = "!hkbTransformVectorModifierInternalState";
    hkbTransformVectorModifierInternalStateTypeInfo_f.finishLoadedObjectFunction = finishLoadedObjecthkbTransformVectorModifierInternalState_2;
    hkbTransformVectorModifierInternalStateTypeInfo_f.cleanupLoadedObjectFunction = cleanupLoadedObjecthkbTransformVectorModifierInternalState_2;
    hkbTransformVectorModifierInternalStateTypeInfo_f.vtable = vtable;
    hkbTransformVectorModifierInternalStateTypeInfo_f.size = 0x20;
}
}   // namespace f4m_142b00530
