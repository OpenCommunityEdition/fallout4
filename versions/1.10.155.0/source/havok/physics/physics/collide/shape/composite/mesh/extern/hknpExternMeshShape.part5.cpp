#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e25a10
// hknpExternMeshShape::operator delete   hknpexternmeshshape.h:85
namespace f4m_141e25a20 {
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

void hknpExternMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e25a20

// @f4 0x141e25ac0
// hknpExternMeshShape::getType   hknpexternmeshshape.inl:25
namespace f4m_141e25ad0 {
// hknpExternMeshShape::getType: reports the shape type enum value used by extern meshes.
// Source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Extern/hknpExternMeshShape.cpp
int hknpExternMeshShape_getType()
{
    return 6;
}
}   // namespace f4m_141e25ad0
