#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include <algorithm>
#include <intrin.h>

// @f4 0x1414b9c10
// hknpLinearSurfaceVelocity::hknpLinearSurfaceVelocity   hknplinearsurfacevelocity.cpp:13
namespace f4m_1414b9c20 {
class hknpSurfaceVelocity : public hkReferencedObject {
public:
    enum Space { SPACE_LOCAL, SPACE_WORLD };

    virtual void calcSurfaceVelocity(const hkVector4f& position, const hkVector4f& normal,
                                     const hkTransformf& transform, hkVector4f* linear,
                                     hkVector4f* angular) const = 0;

};

class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity {
public:
    enum ProjectMethod { PROJECT_NONE, PROJECT_ON_PLANE };

    hknpLinearSurfaceVelocity(const hkVector4f& velocity, Space space, ProjectMethod projectMethod);
    virtual void calcSurfaceVelocity(const hkVector4f& position, const hkVector4f& normal,
                                     const hkTransformf& transform, hkVector4f* linear,
                                     hkVector4f* angular) const;

private:
    hkEnum<Space, hkUint8> m_space;
    hkEnum<ProjectMethod, hkUint8> m_projectMethod;
    hkReal m_maxVelocityScale;
    hkVector4f m_velocityMeasurePlane;
    hkVector4f m_velocity;
};

// src: PC_PDB_2019 0x1414b9c20
hknpLinearSurfaceVelocity::hknpLinearSurfaceVelocity(const hkVector4f& velocity, Space space,
                                                     ProjectMethod projectMethod)
{
    static_assert(__alignof(hknpLinearSurfaceVelocity) == 16, "surface velocity vector alignment");
    static_assert(offsetof(hknpLinearSurfaceVelocity, m_velocity) == 0x30, "surface velocity layout");
    hkVector4f linearVelocity;
    linearVelocity.setXYZ_0(velocity);
    m_space = space;
    m_projectMethod = projectMethod;
    m_velocity = linearVelocity;
    m_maxVelocityScale = 4.0f;
    m_velocityMeasurePlane.setZero();
}
}   // namespace f4m_1414b9c20

// @f4 0x1414b9e40
// hknpLinearSurfaceVelocity::operator delete   hknplinearsurfacevelocity.h:29
namespace f4m_1414b9e50 {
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

void hknpLinearSurfaceVelocity_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414b9e50

// @f4 0x1414b9e90
// hknpSurfaceVelocity::operator delete   hknpsurfacevelocity.h:27
namespace f4m_1414b9ea0 {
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

void hknpSurfaceVelocity_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414b9ea0

// @f4 0x1414b9f10
// hknpLinearSurfaceVelocity::`scalar deleting destructor'
namespace f4m_1414b9f20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1414b9f20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414b9f20

// @f4 0x1414b9f70
// hknpSurfaceVelocity::`scalar deleting destructor'
namespace f4m_1414b9f80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1414b9f80(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414b9f80
