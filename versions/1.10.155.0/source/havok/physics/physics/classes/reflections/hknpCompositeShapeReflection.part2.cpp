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

// @f4 0x1417c2660
// cleanupLoadedObjecthknpCompositeShape   hknpcompositeshapereflection.cpp:76
namespace f4m_1417c2670 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompositeShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1417c2670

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

// @f4 0x142ae1d30
// `dynamic initializer for 'hknpCompositeShapeClass''   hknpcompositeshapereflection.cpp:60
namespace f4m_142ae1d40 {
extern unsigned char hknpCompositeShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpCompositeShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompositeShapeClass()
{
    hkClass_ctor(hknpCompositeShapeClass_f, "hknpCompositeShape", hknpShapeClass, 96, 0, 0, 0, 0, hknpCompositeShape_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1d40

// @f4 0x142ae1da0
// `dynamic initializer for 'hknpCompositeShapeTypeInfo''   hknpcompositeshapereflection.cpp:102
namespace f4m_142ae1db0 {
typedef void (*Callback)();

extern const char* hknpCompositeShapeTypeInfo_f;
extern const char* DAT_145b07048;
extern Callback DAT_145b07050;
extern char* DAT_145b07058;
extern void* DAT_145b07060;
extern uint64_t DAT_145b07068;

extern char cleanupLoadedObjecthknpCompositeShape_2;
void* getVtablehknpCompositeShape_f();
void finishLoadedObjecthknpCompositeShape_f();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void init_hknpCompositeShapeTypeInfo() {
    void* parent = getVtablehknpCompositeShape_f();
    hknpCompositeShapeTypeInfo_f = "hknpCompositeShape";
    DAT_145b07048 = "!hknpCompositeShape";
    DAT_145b07050 = finishLoadedObjecthknpCompositeShape_f;
    DAT_145b07058 = &cleanupLoadedObjecthknpCompositeShape_2;
    DAT_145b07060 = parent;
    DAT_145b07068 = 0x60;
}
}   // namespace f4m_142ae1db0
