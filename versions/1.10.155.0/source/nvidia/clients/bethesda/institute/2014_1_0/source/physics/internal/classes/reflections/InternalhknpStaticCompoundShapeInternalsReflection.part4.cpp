#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e10540
// hknpStaticCompoundShapeInternals::operator delete   hknpstaticcompoundshapeinternals.h:22
namespace f4m_141e10550 {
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

void hknpStaticCompoundShapeInternals_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e10550

// @f4 0x141e105f0
// hknpStaticCompoundShape::getType   hknpstaticcompoundshape.h:69
namespace f4m_141e10600 {
// hknpStaticCompoundShape_getType: 6 bytes, hknpStaticCompoundShape::getType() const (virtual slot 4).
// Real name (PC_PDB_2019): hknpStaticCompoundShape::getType
// Decorated: ?getType@hknpStaticCompoundShape@@UEBA?AW4Enum@hknpShapeType@@XZ
// Original source file: Havok/Physics/Internal/Classes/Reflections/InternalhknpStaticCompoundShapeInternalsReflection.cpp
// src: PC_PDB_2019 0x141e10600

enum hknpShapeTypeEnum {
    HKNP_SHAPE_TYPE_STATIC_COMPOUND = 7
};

hknpShapeTypeEnum hknpStaticCompoundShape_getType()
{
    return HKNP_SHAPE_TYPE_STATIC_COMPOUND;
}
}   // namespace f4m_141e10600
