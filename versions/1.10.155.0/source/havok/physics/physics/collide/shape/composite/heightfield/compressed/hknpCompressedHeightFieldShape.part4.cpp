#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>

// @f4 0x1414fed90
// hknpCompressedHeightFieldShape::operator delete   hknpcompressedheightfieldshape.h:21
namespace f4m_1414feda0 {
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

void hknpCompressedHeightFieldShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414feda0

// @f4 0x1414ff2c0
// hknpCompressedHeightFieldShape::getType   hknpcompressedheightfieldshape.h:57
namespace f4m_1414ff2d0 {
struct Obj_1414ff2d0
{
    int hknpCompressedHeightFieldShape_getType();
};

int Obj_1414ff2d0::hknpCompressedHeightFieldShape_getType()
{
    return 0xa;
}
}   // namespace f4m_1414ff2d0
