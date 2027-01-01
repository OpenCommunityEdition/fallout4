#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <string.h>

// @f4 0x1421e1070
// Scaleform::Render::TreeCacheShape::GetNode   render_treeshape.cpp:44
namespace f4m_1421e1080 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Render_TreeCacheShape_GetNode();
};

// Render_TreeCacheShape_GetNode: returns the pointer stored at offset 0x20 of the object.
void * Object20::Render_TreeCacheShape_GetNode()
{
    return this->unk20;
}
}   // namespace f4m_1421e1080

// @f4 0x1421e2a10
// Scaleform::Render::TreeCacheShapeLayer::propagate3DFlag   render_treeshape.cpp:928
namespace f4m_1421e2a20 {
void Render_TreeCacheShapeLayer_updateSortKey();

void Render_TreeCacheShapeLayer_propagate3DFlag(void)
{
    Render_TreeCacheShapeLayer_updateSortKey();
    return;
}
}   // namespace f4m_1421e2a20
