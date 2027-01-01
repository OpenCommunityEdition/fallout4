#include "f4_common.h"
#include <cstdint>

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
