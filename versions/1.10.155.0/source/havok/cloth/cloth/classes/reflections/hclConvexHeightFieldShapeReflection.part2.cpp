#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb0c0
// finishLoadedObjecthclConvexHeightFieldShape   hclconvexheightfieldshapereflection.cpp:76
namespace f4m_141dfb0d0 {
extern void* DAT_142e880c8[]; // ??_7hclConvexHeightFieldShape@@6B@

// src: RTTI (hclConvexHeightFieldShape, finished in place after loading: the type and the vtable)
struct hclConvexHeightFieldShape_141dfb0d0
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void finishLoadedObjecthclConvexHeightFieldShape_f(hclConvexHeightFieldShape_141dfb0d0* shape)
{
    if (shape)
    {
        shape->type = 5;
        shape->vtable = DAT_142e880c8;
    }
}
}   // namespace f4m_141dfb0d0

// @f4 0x141dfb100
// hclConvexHeightFieldShape::hclConvexHeightFieldShape   hclconvexheightfieldshape.h:138
namespace f4m_141dfb110 {
// src: RTTI
class hclShape
{
public:
    hclShape(int32_t t) : type(t) {}
    virtual ~hclShape();

    uint64_t unk08;
    int32_t  type; // 0x10
};

// src: RTTI
class hclConvexHeightFieldShape : public hclShape
{
public:
    hclConvexHeightFieldShape();
    virtual ~hclConvexHeightFieldShape();
};

// Constructor: shape type 5.
hclConvexHeightFieldShape::hclConvexHeightFieldShape() : hclShape(5)
{
}
}   // namespace f4m_141dfb110

// @f4 0x141dfb1f0
// hclConvexHeightFieldShape::getClosestPoint4Virtual   hclconvexheightfieldshape.h:85
namespace f4m_141dfb200 {
void hclConvexHeightFieldShape_getClosestPoint4();

void hclConvexHeightFieldShape_getClosestPoint4Virtual(void)
{
    hclConvexHeightFieldShape_getClosestPoint4();
    return;
}
}   // namespace f4m_141dfb200

// @f4 0x141dfb200
// hclConvexHeightFieldShape::getClosestPointVirtual   hclconvexheightfieldshape.h:85
namespace f4m_141dfb210 {
void hclConvexHeightFieldShape_getClosestPoint();

void hclConvexHeightFieldShape_getClosestPointVirtual(void)
{
    hclConvexHeightFieldShape_getClosestPoint();
    return;
}
}   // namespace f4m_141dfb210
