#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e13f00
// hknpCompressedMeshShape::calcAabb   hknpcompressedmeshshape.cpp:70
namespace f4m_141e13f10 {
class hkTransformf;
class hkAabb;

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

class hknpCompressedMeshShape
{
public:
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

protected:
    const hkAabb& getAabb() const;
};

// src: PC_PDB_2019 0x141e13f10
void hknpCompressedMeshShape::calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const
{
    hkAabbUtil::calcAabb(transform, getAabb(), aabbOut);
}
}   // namespace f4m_141e13f10

// @f4 0x141e13f40
// hknpCompressedMeshShape::calcSize   hknpcompressedmeshshape.cpp:65
namespace f4m_141e13f50 {
class hknpCompressedMeshShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x141e13f50
int hknpCompressedMeshShape::calcSize() const { return 160; }
}   // namespace f4m_141e13f50

// @f4 0x141e13f50
// hknpCompressedMeshShape::operator delete   hknpcompressedmeshshape.h:53
namespace f4m_141e13f60 {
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

void hknpCompressedMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e13f60

// @f4 0x141e13fa0
// hknpCompressedMeshShape::`scalar deleting destructor'
namespace f4m_141e13fb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompressedMeshShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e13fb0(hkObj* self, uint32_t flags) {
    hknpCompressedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e13fb0

// @f4 0x141e14000
// hknpCompressedMeshShape::getType   hknpcompressedmeshshape.h:87
namespace f4m_141e14010 {
// src: PC_PDB_2019 0x141e14010
// hknpCompressedMeshShape, virtual function slot 4: the shape reports its
// type to the collision system.

class hknpShapeType
{
public:
    enum Enum
    {
        eCompressedMesh = 5,
    };
};

class hknpCompressedMeshShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpCompressedMeshShape::getType() const
{
    return hknpShapeType::eCompressedMesh;
}
}   // namespace f4m_141e14010
