#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/gfx/gfx_shapeswf.local.h"
#include "scaleform/gfx/gfx_streamcontext.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { template <class T> bool HitTestFill(const Scaleform::Render::ShapeDataInterface &, const T &, float, float); } }
extern const unsigned char emptyShp[6];

namespace Scaleform { namespace GFx {

FillStyleSwfReader::FillStyleSwfReader(Render::FillStyleType &arFillStyleType) : FillStyle(arFillStyleType) {}

bool FillStyleSwfReader::HasTextureFill() const {
    return FillStyle.pFill && (FillStyle.pFill->pImage || FillStyle.pFill->BindIndex != 0xFFFFFFFF);
}

bool FillStyleSwfReader::NeedsResolving() const {
    return FillStyle.pFill && FillStyle.pFill->BindIndex != 0xFFFFFFFF;
}

StrokeStyleSwfReader::StrokeStyleSwfReader(Render::StrokeStyleType &arStrokeStyleType) : StrokeStyle(arStrokeStyleType) {}

bool StrokeStyleSwfReader::HasTextureFill() const {
    return StrokeStyle.pFill && (StrokeStyle.pFill->pImage || StrokeStyle.pFill->BindIndex != 0xFFFFFFFF);
}

bool StrokeStyleSwfReader::NeedsResolving() const {
    return StrokeStyle.pFill && StrokeStyle.pFill->BindIndex != 0xFFFFFFFF;
}

}}  // namespace Scaleform::GFx

unsigned int Scaleform::GFx::StrokeStyleSwfReader::ConvertSwfLineStyles(unsigned int flags) {
    unsigned int uiValue = 0;
    if (flags & 1)
        uiValue = 1;
    if (flags & 2)
        uiValue |= 2;
    if (flags & 4)
        uiValue |= 4;
    if ((flags & 6) == 6)
        uiValue = 6;
    if (flags & 0x10)
        uiValue |= 0x10;
    if (flags & 0x20)
        uiValue |= 0x20;
    if (flags & 0x40)
        uiValue |= 0x40;
    if (flags & 0x80)
        uiValue |= 0x80;
    if (flags & 0x100)
        uiValue |= 0x100;
    if (flags & 0x200)
        uiValue |= 0x200;
    if (flags & 8)
        uiValue |= 8;
    return uiValue;
}

namespace Scaleform { namespace GFx {

unsigned int ConvertSwfLineStyles(unsigned int auiValue) {
    return StrokeStyleSwfReader::ConvertSwfLineStyles(auiValue);
}

SwfShapeDecoder::~SwfShapeDecoder() {
    Pos->Pos = (((Pos->NumFillBits & 0xF) | static_cast<unsigned int>(Stream.CurByteIndex) << 4) << 4 | (Pos->NumStrokeBits & 0xF)) << 3 | (Stream.CurBitIndex & 7);
}

bool SwfShapeDecoder::IsEdgeNext() const {
    return (Stream.pData[Stream.CurByteIndex] & (1 << 7 - Stream.CurBitIndex)) != 0;
}

ShapeSwfReader::ShapeSwfReader(ShapeDataBase &arShapeDataBase, PathAllocator *apPathAllocator) : Shape(arShapeDataBase),
                               pAllocator(apPathAllocator) {}

}}  // namespace Scaleform::GFx

unsigned int Scaleform::GFx::ShapeSwfReader::GetStrokeStyleCount() const {
    return StrokeStyles.GetSize();
}

namespace Scaleform { namespace GFx {

const Render::FillStyleType *ShapeSwfReader::GetFillStyle(unsigned __int64 aiValue) const {
    return &FillStyles[aiValue];
}

const Render::StrokeStyleType *ShapeSwfReader::GetStrokeStyle(unsigned __int64 aiValue) const {
    return &StrokeStyles[aiValue];
}

ShapeDataBase::ShapeDataBase(ShapeDataBase::EmptyShape aeEmptyShape) : Paths(&emptyShp[0]), Flags(0) {}

unsigned long ShapeDataBase::ComputeGeometryHash() const {
    return 0;
}

bool ShapeDataBase::IsEqualGeometry(const ShapeBaseCharacterDef &arShapeBaseCharacterDef) const {
    return false;
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::ImageShapeCharacterDef::DefPointTestLocal(const Scaleform::Render::Point<float> &pt, bool testShape,
    const Scaleform::GFx::DisplayObjectBase *pinst) const {
    Scaleform::Render::Rect<float> b = (*pShapeMeshProvider).GetIdentityBounds();
    if (pt.x <= b.x2 && pt.x >= b.x1 && pt.y <= b.y2 && pt.y >= b.y1) {
        if (testShape)
            return Scaleform::Render::HitTestFill(*pShape, Scaleform::Render::Matrix2x4<float>::Identity, pt.x, pt.y);
        return true;
    }
    return false;
}
