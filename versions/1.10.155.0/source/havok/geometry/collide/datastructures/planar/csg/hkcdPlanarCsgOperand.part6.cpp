#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <emmintrin.h>
#include <cstdint>
#include <type_traits>
#include <xmmintrin.h>
#include "havok_base.h"
#include <Windows.h>
#include <algorithm>

// @f4 0x141f01980
// hkcdConvexCellsCollection::~hkcdConvexCellsCollection
namespace f4m_141f01990 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkcdConvexCellsCollection_dtor(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141f01990

// @f4 0x141f01a10
// hkcdConvexCellsCollection::operator new   hkcdconvexcellscollection.h:22
namespace f4m_141f01a20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdConvexCellsCollection_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01a20

// @f4 0x141f01a70
// hkcdPlanarCsgOperand::operator new   hkcdplanarcsgoperand.h:21
namespace f4m_141f01a80 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdPlanarCsgOperand_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01a80

// @f4 0x141f01ad0
// hkcdPlanarGeometryPlanesCollection::operator new   hkcdplanargeometryplanescollection.h:25
namespace f4m_141f01ae0 {
// src: PC_PDB_2019 0x141f01ae0

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }

    // The router's allocator table follows its allocator stack; the engine header for it is not
    // part of the shared include set, so the heap slot it exposes is read at its stored offset.
    hkMemoryAllocator& heap() { return **(hkMemoryAllocator**)((char*)this + 0x58); }
};

class hkcdPlanarGeometryPlanesCollection
{
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkcdPlanarGeometryPlanesCollection::operator new(unsigned __int64 nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
}
}   // namespace f4m_141f01ae0

// @f4 0x141f01b00
// hkcdPlanarGeometryPolygonCollection::operator new   hkcdplanargeometrypolygoncollection.h:21
namespace f4m_141f01b10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdPlanarGeometryPolygonCollection_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01b10

// @f4 0x141f01b30
// hkcdPlanarSolid::operator new   hkcdplanarsolid.h:25
namespace f4m_141f01b40 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdPlanarSolid_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01b40

// @f4 0x141f01c00
// hkcdConvexCellsCollection::operator delete   hkcdconvexcellscollection.h:22
namespace f4m_141f01c10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The thread's memory router slot.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& GetThreadInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* unk00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
};

class hkcdConvexCellsCollection : public hkReferencedObject
{
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141f01c10
void hkcdConvexCellsCollection::operator delete(void* p, size_t nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    int size = object->m_memSizeAndFlags != 0xffff ? object->m_memSizeAndFlags : static_cast<int>(nbytes);
    hkMemoryRouter::GetThreadInstance().heap().blockFree(p, size);
}
}   // namespace f4m_141f01c10

// @f4 0x141f01c50
// hkcdPlanarCsgOperand::operator delete   hkcdplanarcsgoperand.h:21
namespace f4m_141f01c60 {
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

void hkcdPlanarCsgOperand_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f01c60
