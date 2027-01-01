#pragma once
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_tessdefs.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { struct TessMesh; struct TessVertex; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

class Rasterizer : public Scaleform::Render::TessBase {
public:
    enum FillRuleType {
        FillNonZero,
        FillEvenOdd,
    };
    struct Cell {
        int x;  // 0x0
        int y;  // 0x4
        int Cover;  // 0x8
        int Area;  // 0xc
    };
    struct SortedY {
        unsigned int Start;  // 0x0
        unsigned int Count;  // 0x4
    };
    Rasterizer(Scaleform::MemoryHeap *);
    void SetFillRule(Scaleform::Render::Rasterizer::FillRuleType);
    Scaleform::Render::Rasterizer::FillRuleType GetFillRule() const;
    void SetGamma1(float);
    float GetGamma1() const { return Gamma1; }
    void SetGamma2(float);
    float GetGamma2() const { return Gamma2; }
    virtual void Clear();
    void MoveTo(float, float);
    void LineTo(float, float);
    virtual void AddVertex(float afValue, float afValue2) { LineTo(afValue, afValue2); }
    virtual float GetLastX() const { return LastXf; }
    virtual float GetLastY() const { return LastYf; }
    virtual void ClosePath();
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool) {}
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &) {}
    virtual Scaleform::Render::Matrix2x4<float> StretchTo(float, float, float, float);
    virtual unsigned int GetVertexCount() const { return 0; }
    virtual unsigned int GetMeshCount() const { return 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const { return 0; }
    virtual unsigned int GetMeshTriangleCount(unsigned int) const { return 0; }
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const {}
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const { return 0; }
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const {}
    int GetMinX() const { return MinX; }
    int GetMinY() const { return MinY; }
    int GetMaxX() const { return MaxX; }
    int GetMaxY() const { return MaxY; }
    unsigned __int64 GetNumScanlines() const { return SortedYs.GetSize(); }
    bool SortCells();
    void SweepScanline(unsigned int, unsigned char *, unsigned int, int) const;
    void SweepScanlineThreshold(unsigned int, unsigned char *, unsigned int, unsigned int) const;
private:
    void setGamma(int, float);
    void line(int, int, int, int);
    void horLine(int, int, int, int, int);
    void setCurrCell(int aiValue, int aiValue2) {
        if ((CurrCell.x - aiValue | CurrCell.y - aiValue2) != 0) {
            if ((CurrCell.Cover | CurrCell.Area) != 0)
                Cells.PushBack(CurrCell);
            CurrCell.x = aiValue;
            CurrCell.y = aiValue2;
            CurrCell.Cover = 0;
            CurrCell.Area = 0;
        }
    }
    static bool cellXLess(const Scaleform::Render::Rasterizer::Cell *apCell, const Scaleform::Render::Rasterizer::Cell *apCell2) {
        return apCell->x < apCell2->x;
    }
    unsigned int calcAlpha(int, unsigned int) const;
    unsigned int calcAlpha(int, int) const;
    Scaleform::Render::LinearHeap LHeap;  // 0x8
    Scaleform::Render::Rasterizer::FillRuleType FillRule;  // 0x30
    float Gamma1;  // 0x34
    float Gamma2;  // 0x38
    unsigned char GammaLut[2][256];  // 0x3c
    Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16> Cells;  // 0x240
    Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::Cell *> SortedCells;  // 0x268
    Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY> SortedYs;  // 0x280
    Scaleform::Render::Rasterizer::Cell CurrCell;  // 0x298
    int MinX;  // 0x2a8
    int MinY;  // 0x2ac
    int MaxX;  // 0x2b0
    int MaxY;  // 0x2b4
    int StartX;  // 0x2b8
    int StartY;  // 0x2bc
    int LastX;  // 0x2c0
    int LastY;  // 0x2c4
    float LastXf;  // 0x2c8
    float LastYf;  // 0x2cc
};

}  // namespace Render

}  // namespace Scaleform
