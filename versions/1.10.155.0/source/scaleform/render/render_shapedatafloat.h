#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_pathdatapacker.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; template <class T> class ShapeDataFloatTempl; }}

namespace Scaleform {

namespace Render {

template <class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface {
public:
    enum DataStatus {
        Status_Clean,
        Status_StartLayer,
        Status_StartPath,
        Status_MoveTo,
        Status_EdgeTo,
        Status_EndPath,
        Status_EndShape,
    };
    enum DataTags {
        Tag_NewLayer,
        Tag_NewPath,
        Tag_MoveTo,
        Tag_LineTo,
        Tag_QuadTo,
        Tag_CubicTo,
        Tag_EndPath,
        Tag_EndShape,
    };

    ShapeDataFloatTempl(ContainerType *pdata, unsigned startingPos = 0) :
        Status(Status_Clean), Data(pdata), StartingPos(startingPos), StartX(0), StartY(0), LastX(0), LastY(0) { }

    void Clear() {
        Status = Status_Clean;
        Fills.Clear();
        Strokes.Clear();
        Data->Clear();
        StartX = 0;
        StartY = 0;
        LastX = 0;
        LastY = 0;
    }

    unsigned AddFillStyle(const FillStyleType &style) {
        Fills.PushBack(style);
        return unsigned(Fills.GetSize());
    }
    unsigned AddStrokeStyle(float width, unsigned flags, float miter, UInt32 color);
    unsigned AddStrokeStyle(const StrokeStyleType &style) {
        Strokes.PushBack(style);
        return unsigned(Strokes.GetSize());
    }

    void StartLayer() {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(char(Tag_NewLayer));
        Status = Status_StartLayer;
    }

    void StartPath(unsigned fill0, unsigned fill1, unsigned stroke) {
        PathDataEncoder<ContainerType> encoder(*Data);
        if (Status == Status_Clean)
            StartLayer();
        encoder.WriteChar(char(Tag_NewPath));
        encoder.WriteUInt30(fill0);
        encoder.WriteUInt30(fill1);
        encoder.WriteUInt30(stroke);
        Status = Status_StartPath;
    }

    void MoveTo(float x, float y) {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(char(Tag_MoveTo));
        encoder.WriteFloat(x);
        encoder.WriteFloat(y);
        StartX = x;
        StartY = y;
        LastX = x;
        LastY = y;
        Status = Status_MoveTo;
    }

    void LineTo(float x, float y) {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(char(Tag_LineTo));
        encoder.WriteFloat(x);
        encoder.WriteFloat(y);
        LastX = x;
        LastY = y;
        Status = Status_EdgeTo;
    }

    void QuadTo(float cx, float cy, float ax, float ay) {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(char(Tag_QuadTo));
        encoder.WriteFloat(cx);
        encoder.WriteFloat(cy);
        encoder.WriteFloat(ax);
        encoder.WriteFloat(ay);
        LastX = ax;
        LastY = ay;
        Status = Status_EdgeTo;
    }

    void CubicTo(float cx1, float cy1, float cx2, float cy2, float ax, float ay) {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(char(Tag_CubicTo));
        encoder.WriteFloat(cx1);
        encoder.WriteFloat(cy1);
        encoder.WriteFloat(cx2);
        encoder.WriteFloat(cy2);
        encoder.WriteFloat(ax);
        encoder.WriteFloat(ay);
        LastX = ax;
        LastY = ay;
        Status = Status_EdgeTo;
    }

    void ClosePath() {
        if (LastX != StartX || LastY != StartY)
            LineTo(StartX, StartY);
    }

    void EndPath() {
        PathDataEncoder<ContainerType> encoder(*Data);
        encoder.WriteChar(char(Tag_EndPath));
        Status = Status_EndPath;
    }

    void EndShape() {
        if (Status != Status_EndShape && Status != Status_Clean) {
            if (Status != Status_EndPath)
                EndPath();
            PathDataEncoder<ContainerType> encoder(*Data);
            encoder.WriteChar(char(Tag_EndShape));
            Status = Status_EndShape;
        }
    }

    virtual unsigned GetFillStyleCount() const { return unsigned(Fills.GetSize()); }
    virtual unsigned GetStrokeStyleCount() const { return unsigned(Strokes.GetSize()); }
    virtual void GetFillStyle(unsigned idx, FillStyleType *pstyle) const { *pstyle = Fills[idx - 1]; }
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType *pstyle) const { *pstyle = Strokes[idx - 1]; }
    virtual unsigned GetStartingPos() const { return StartingPos; }
    virtual ShapePathType ReadPathInfo(ShapePosInfo *pos, float *coord, unsigned *styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo *pos, float *coord) const;

    float GetLastX() const { return LastX; }
    float GetLastY() const { return LastY; }

private:
    DataStatus Status;
    ArrayLH<FillStyleType> Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType *Data;
    unsigned StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

template <class ContainerType>
ShapePathType ShapeDataFloatTempl<ContainerType>::ReadPathInfo(ShapePosInfo *pos, float *coord, unsigned *styles) const {
    if (pos->Pos >= Data->GetSize())
        return Shape_EndShape;

    PathDataDecoder<ContainerType> decoder(*Data);
    ShapePathType pathType = Shape_NewPath;
    UByte tag = decoder.ReadChar(pos->Pos);
    pos->Pos++;
    if (tag == Tag_EndShape)
        return Shape_EndShape;
    if (tag == Tag_NewLayer) {
        pos->Pos++;
        pathType = Shape_NewLayer;
    }
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[0]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[1]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[2]) + 1;
    coord[0] = decoder.ReadFloat(pos->Pos);
    pos->Pos += 4;
    coord[1] = decoder.ReadFloat(pos->Pos);
    pos->Pos += 4;
    return pathType;
}

template <class ContainerType>
PathEdgeType ShapeDataFloatTempl<ContainerType>::ReadEdge(ShapePosInfo *pos, float *coord) const {
    PathDataDecoder<ContainerType> decoder(*Data);
    UByte tag = decoder.ReadChar(pos->Pos);
    pos->Pos++;
    if (tag != Tag_EndPath) {
        coord[0] = decoder.ReadFloat(pos->Pos);
        pos->Pos += 4;
        coord[1] = decoder.ReadFloat(pos->Pos);
        pos->Pos += 4;
        if (tag >= Tag_QuadTo && tag <= Tag_CubicTo) {
            coord[2] = decoder.ReadFloat(pos->Pos);
            pos->Pos += 4;
            coord[3] = decoder.ReadFloat(pos->Pos);
            pos->Pos += 4;
            if (tag == Tag_CubicTo) {
                coord[4] = decoder.ReadFloat(pos->Pos);
                pos->Pos += 4;
                coord[5] = decoder.ReadFloat(pos->Pos);
                pos->Pos += 4;
                return Edge_CubicTo;
            }
            return Edge_QuadTo;
        }
        return Edge_LineTo;
    }
    return Edge_EndPath;
}

class ShapeDataFloat : public ShapeDataFloatTempl<Array<UByte> > {
public:
    typedef ShapeDataFloatTempl<Array<UByte> > BaseType;

    ShapeDataFloat() : BaseType(&Container) { }

private:
    Array<UByte> Container;
};

}  // namespace Render

}  // namespace Scaleform
