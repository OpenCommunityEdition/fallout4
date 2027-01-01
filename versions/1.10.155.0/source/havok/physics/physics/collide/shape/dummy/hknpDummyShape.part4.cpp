#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e25290
// hknpDummyShape::operator delete   hknpdummyshape.h:23
namespace f4m_141e252a0 {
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

void hknpDummyShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e252a0

// @f4 0x141e252e0
// hknpDummyShape::`scalar deleting destructor'
namespace f4m_141e252f0 {
// src: PC_PDB_2019 0x141e252f0
// hknpDummyShape's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hknpDummyShape;

// The destructor, bound in the shared symbol map as a free function.
void hknpDummyShape_dtor(hknpDummyShape* apShape);

struct __declspec(novtable) hknpDummyShape : public hkReferencedObject
{
public:
    virtual ~hknpDummyShape();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hknpDummyShape) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hknpDummyShape_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hknpDummyShape::hknpDummyShape_scalar_deleting_destructor(unsigned int auiFlags)
{
    hknpDummyShape_dtor(this);
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141e252f0

// @f4 0x141e25340
// hknpDummyShape::calcSize   hknpdummyshape.h:54
namespace f4m_141e25350 {
// src: PC_PDB_2019 0x141e25350
// hknpDummyShape::getType - virtual slot 5; returns the hknpShapeType enum value 0x60.
int hknpDummyShape_calcSize()
{
    return 0x60;
}
}   // namespace f4m_141e25350

// @f4 0x141e25350
// hknpDummyShape::castRayImpl   hknpdummyshape.h:62
namespace f4m_141e25360 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_castRayImpl() {
}
}   // namespace f4m_141e25360

// @f4 0x141e25360
// hknpDummyShape::getMutationSignals   hknpdummyshape.h:51
namespace f4m_141e25370 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hknpDummyShape_getMutationSignals(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_141e25370

// @f4 0x141e25370
// hknpDummyShape::getType   hknpdummyshape.h:48
namespace f4m_141e25380 {
// hknpDummyShape::getType returns the shape type of a dummy shape.
// The type enumeration value for a dummy shape is 15.
extern "C" int hknpDummyShape_getType(void* self)
{
    return 15;
}
}   // namespace f4m_141e25380

// @f4 0x141e25380
// hknpDummyShape::queryAabbImpl   hknpdummyshape.h:74
namespace f4m_141e25390 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryAabbImpl() {
}
}   // namespace f4m_141e25390

// @f4 0x141e25390
// hknpDummyShape::queryAabbImpl   hknpdummyshape.h:80
namespace f4m_141e253a0 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryAabbImpl_2() {
}
}   // namespace f4m_141e253a0

// @f4 0x141e253a0
// hknpDummyShape::queryPointImpl   hknpdummyshape.h:68
namespace f4m_141e253b0 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryPointImpl() {
}
}   // namespace f4m_141e253b0
