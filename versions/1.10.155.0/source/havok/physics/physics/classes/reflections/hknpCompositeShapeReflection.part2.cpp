#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1417c2620
// finishLoadedObjecthknpCompositeShape   hknpcompositeshapereflection.cpp:70
namespace f4m_1417c2630 {
extern void* DAT_142dbc128;

struct CompositeShape_1417c2630
{
    void* vtable;
    uint64_t unk08;
    uint16_t flags;
};

void hknpShape_ctor(CompositeShape_1417c2630* shape);

void finishLoadedObjecthknpCompositeShape_f(CompositeShape_1417c2630* shape, int mode)
{
    if (shape == 0)
        return;
    hknpShape_ctor(shape);
    shape->vtable = &DAT_142dbc128;
    if (mode != 0)
        shape->flags |= 4;
}
}   // namespace f4m_1417c2630
