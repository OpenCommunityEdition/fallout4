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

// @f4 0x1417c2670
// getVtablehknpCompositeShape   hknpcompositeshapereflection.cpp:80
namespace f4m_1417c2680 {
// The finish-loaded flag is passed by value in the constructor call.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag() : m_finished(false) {}
    bool m_finished;
};

struct hknpShape {
    virtual void getType();
    hknpShape(hkFinishLoadedObjectFlag);

    uint64_t shapeInfo;
    uint64_t boundsInfo;
    uint64_t massInfo;
    uint64_t materialInfo;
    uint64_t collisionInfo;
    uint64_t surfaceInfo;
    uint64_t transformInfo;
    uint64_t indexInfo;
    uint64_t buildInfo;
    uint64_t debugInfo;
};

struct hknpCompositeShape : hknpShape {
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) : hknpShape(flag) {}
    void getType() override;
};

const void* getVtablehknpCompositeShape()  // src: PC_PDB_2019 0x1417c2680
{
    hknpCompositeShape u((hkFinishLoadedObjectFlag()));
    return *(const void* const*)&u;
}
}   // namespace f4m_1417c2680
