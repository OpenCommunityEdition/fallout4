#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_pathdatapacker.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; }}

namespace Scaleform {

namespace Render {

// The edges of a shape in the packed form of PathDataEncoder; coordinates are whole numbers of 1 / Multiplier.
template <class ContainerType>
class ShapeDataPackedDecoder {
public:
    ShapeDataPackedDecoder(const ContainerType *pcontainer, float multiplier) :
        Decoder(*pcontainer), OneOverMultiplier(1.0f / multiplier) { }

    ShapePathType ReadPathInfo(ShapePosInfo *pos, float *coord, unsigned *styles) const;
    PathEdgeType ReadEdge(ShapePosInfo *pos, float *coord) const;

private:
    PathDataDecoder<ContainerType> Decoder;
    float OneOverMultiplier;
};

template <class ContainerType>
ShapePathType ShapeDataPackedDecoder<ContainerType>::ReadPathInfo(ShapePosInfo *pos, float *coord, unsigned *styles) const {
    unsigned pathType;
    pos->Pos += Decoder.ReadUInt15(pos->Pos, &pathType);
    if (pathType != Shape_EndShape) {
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[0]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[1]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[2]);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartX);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartY);
        pos->LastX = pos->StartX;
        pos->LastY = pos->StartY;
        coord[0] = (float)pos->StartX * OneOverMultiplier;
        coord[1] = (float)pos->StartY * OneOverMultiplier;
    }
    return ShapePathType(pathType);
}

template <class ContainerType>
PathEdgeType ShapeDataPackedDecoder<ContainerType>::ReadEdge(ShapePosInfo *pos, float *coord) const {
    int data[5];
    pos->Pos += Decoder.ReadEdge(pos->Pos, data);
    switch (data[0]) {
    case PathDataPackerTypes::Edge_HLine:
        pos->LastX += data[1];
        break;
    case PathDataPackerTypes::Edge_VLine:
        pos->LastY += data[1];
        break;
    case PathDataPackerTypes::Edge_Line:
        pos->LastX += data[1];
        pos->LastY += data[2];
        break;
    case PathDataPackerTypes::Edge_Quad:
        data[1] += pos->LastX;
        data[2] += pos->LastY;
        data[3] += pos->LastX;
        data[4] += pos->LastY;
        coord[0] = (float)data[1] * OneOverMultiplier;
        coord[1] = (float)data[2] * OneOverMultiplier;
        coord[2] = (float)data[3] * OneOverMultiplier;
        coord[3] = (float)data[4] * OneOverMultiplier;
        pos->LastX = data[3];
        pos->LastY = data[4];
        return Edge_QuadTo;
    default:
        return Edge_EndPath;
    }
    coord[0] = (float)pos->LastX * OneOverMultiplier;
    coord[1] = (float)pos->LastY * OneOverMultiplier;
    return Edge_LineTo;
}

template <class ContainerType>
class ShapeDataPackedEncoder {
public:
    ShapeDataPackedEncoder(ContainerType *pcontainer, float multiplier) : Encoder(*pcontainer), Multiplier(multiplier) { }

    void StartPath(ShapePosInfo *pos, ShapePathType pathType, unsigned fill0, unsigned fill1, unsigned stroke, float x, float y) {
        Encoder.WriteUInt15(pathType);
        Encoder.WriteUInt30(fill0);
        Encoder.WriteUInt30(fill1);
        Encoder.WriteUInt30(stroke);
        pos->StartX = pos->LastX = int(x * Multiplier);
        Encoder.WriteSInt30(pos->StartX);
        pos->StartY = pos->LastY = int(y * Multiplier);
        Encoder.WriteSInt30(pos->StartY);
    }

    void LineTo(ShapePosInfo *pos, float x, float y) {
        int dx = int(x * Multiplier) - pos->LastX;
        int dy = int(y * Multiplier) - pos->LastY;
        if (dy == 0)
            Encoder.WriteHLine(dx);
        else if (dx == 0)
            Encoder.WriteVLine(dy);
        else
            Encoder.WriteLine(dx, dy);
        pos->LastX += dx;
        pos->LastY += dy;
    }

    void QuadTo(ShapePosInfo *pos, float cx, float cy, float ax, float ay) {
        int dx = int(ax * Multiplier) - pos->LastX;
        int dy = int(ay * Multiplier) - pos->LastY;
        Encoder.WriteQuad(int(cx * Multiplier) - pos->LastX, int(cy * Multiplier) - pos->LastY, dx, dy);
        pos->LastX += dx;
        pos->LastY += dy;
    }

    void ClosePath(ShapePosInfo *pos) {
        if (pos->LastX != pos->StartX || pos->LastY != pos->StartY) {
            int dx = pos->StartX - pos->LastX;
            int dy = pos->StartY - pos->LastY;
            if (dy == 0)
                Encoder.WriteHLine(dx);
            else if (dx == 0)
                Encoder.WriteVLine(dy);
            else
                Encoder.WriteLine(dx, dy);
            pos->LastX += dx;
            pos->LastY += dy;
        }
    }

    void EndPath() { Encoder.WriteEndPath(); }
    void EndShape() { Encoder.WriteChar(char(Shape_EndShape)); }

private:
    PathDataEncoder<ContainerType> Encoder;
    float Multiplier;
};

template <class ContainerType>
class ShapeDataPacked : public ShapeDataInterface {
public:
    ShapeDataPacked(ContainerType *pcontainer, unsigned startingPos, float multiplier) :
        pContainer(pcontainer), Decoder(pcontainer, multiplier), StartingPos(startingPos), Multiplier(multiplier) { }

    unsigned AddFillStyle(const FillStyleType &style) {
        FillStyles.PushBack(style);
        return unsigned(FillStyles.GetSize());
    }
    unsigned AddStrokeStyle(const StrokeStyleType &style) {
        StrokeStyles.PushBack(style);
        return unsigned(StrokeStyles.GetSize());
    }
    void UpdateFillStyle(unsigned idx, const FillStyleType &style) { FillStyles[idx - 1] = style; }
    void UpdateStrokeStyle(unsigned idx, const StrokeStyleType &style) { StrokeStyles[idx - 1] = style; }

    void StartPath(ShapePosInfo *pos, ShapePathType pathType, unsigned fill0, unsigned fill1, unsigned stroke, float x, float y) {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.StartPath(pos, pathType, fill0, fill1, stroke, x, y);
    }
    void LineTo(ShapePosInfo *pos, float x, float y) {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.LineTo(pos, x, y);
    }
    void QuadTo(ShapePosInfo *pos, float cx, float cy, float ax, float ay) {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.QuadTo(pos, cx, cy, ax, ay);
    }
    void ClosePath(ShapePosInfo *pos) {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.ClosePath(pos);
    }
    void EndPath() {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.EndPath();
    }
    void EndShape() {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.EndShape();
    }

    virtual bool IsEmpty() const { return !pContainer || pContainer->GetSize() <= StartingPos; }
    virtual unsigned GetFillStyleCount() const { return unsigned(FillStyles.GetSize()); }
    virtual unsigned GetStrokeStyleCount() const { return unsigned(StrokeStyles.GetSize()); }
    virtual void GetFillStyle(unsigned idx, FillStyleType *pstyle) const { *pstyle = FillStyles[idx - 1]; }
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType *pstyle) const { *pstyle = StrokeStyles[idx - 1]; }
    virtual unsigned GetStartingPos() const { return StartingPos; }
    virtual ShapePathType ReadPathInfo(ShapePosInfo *pos, float *coord, unsigned *styles) const {
        return Decoder.ReadPathInfo(pos, coord, styles);
    }
    virtual PathEdgeType ReadEdge(ShapePosInfo *pos, float *coord) const { return Decoder.ReadEdge(pos, coord); }

private:
    ContainerType *pContainer;
    ShapeDataPackedDecoder<ContainerType> Decoder;
    unsigned StartingPos;
    float Multiplier;
    ArrayLH<FillStyleType> FillStyles;
    ArrayLH<StrokeStyleType> StrokeStyles;
};

}  // namespace Render

}  // namespace Scaleform
