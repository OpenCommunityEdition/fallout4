#include "scaleform/gfx/gfx_shapeswf.local.h"
#include "scaleform/gfx/gfx_streamcontext.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_shapedatadefs.h"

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

const Render::FillStyleType *ShapeSwfReader::GetFillStyle(unsigned __int64 aiValue) const {
    return &FillStyles[aiValue];
}

const Render::StrokeStyleType *ShapeSwfReader::GetStrokeStyle(unsigned __int64 aiValue) const {
    return &StrokeStyles[aiValue];
}

}}  // namespace Scaleform::GFx
