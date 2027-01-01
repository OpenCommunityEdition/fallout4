#pragma once
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_tessdefs.h"

namespace Scaleform { namespace Render { class LinearHeap; struct StrokeVertex; struct TessMesh; struct TessVertex; struct ToleranceParams; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

class StrokerAA : public Scaleform::Render::StrokerTypes, public Scaleform::Render::TessBase {
public:
    enum VertexMarkers {
        MarkerSolidL = -4,
        MarkerSolidR,
        MarkerTotalL,
        MarkerTotalR,
    };
    struct VertexType {
        VertexType(float, float, unsigned int, unsigned int);
        VertexType();
        float x;  // 0x0
        float y;  // 0x4
        unsigned short style;  // 0x8
        unsigned short alpha;  // 0xa
    };
    struct TriangleType {
        unsigned int v1;  // 0x0
        unsigned int v2;  // 0x4
        unsigned int v3;  // 0x8
    };
    struct WidthsType {
        WidthsType();
        float solidWidthL;  // 0x0
        float solidWidthR;  // 0x4
        float solidWidth;  // 0x8
        float totalWidthL;  // 0xc
        float totalWidthR;  // 0x10
        float totalWidth;  // 0x14
        float widthCoeff;  // 0x18
        float solidCoeffL;  // 0x1c
        float solidCoeffR;  // 0x20
        float solidLimitL;  // 0x24
        float solidLimitR;  // 0x28
        float totalLimitL;  // 0x2c
        float totalLimitR;  // 0x30
        bool solidFlagL;  // 0x34
        bool solidFlagR;  // 0x35
        bool aaFlagL;  // 0x36
        bool aaFlagR;  // 0x37
        bool solidFlag;  // 0x38
        bool rightSideCalc;  // 0x39
    };
    struct JoinParamType {
        JoinParamType();
        float dx1SolidL;  // 0x0
        float dy1SolidL;  // 0x4
        float dx1TotalL;  // 0x8
        float dy1TotalL;  // 0xc
        float dx2SolidL;  // 0x10
        float dy2SolidL;  // 0x14
        float dx2TotalL;  // 0x18
        float dy2TotalL;  // 0x1c
        float dx3SolidL;  // 0x20
        float dy3SolidL;  // 0x24
        float dx3TotalL;  // 0x28
        float dy3TotalL;  // 0x2c
        float dx1SolidR;  // 0x30
        float dy1SolidR;  // 0x34
        float dx1TotalR;  // 0x38
        float dy1TotalR;  // 0x3c
        float dx2SolidR;  // 0x40
        float dy2SolidR;  // 0x44
        float dx2TotalR;  // 0x48
        float dy2TotalR;  // 0x4c
        float dx3SolidR;  // 0x50
        float dy3SolidR;  // 0x54
        float dx3TotalR;  // 0x58
        float dy3TotalR;  // 0x5c
        float dbSolidL;  // 0x60
        float dbTotalL;  // 0x64
        float dbSolidR;  // 0x68
        float dbTotalR;  // 0x6c
        float xMiterPrevL;  // 0x70
        float yMiterPrevL;  // 0x74
        float xMiterPrevR;  // 0x78
        float yMiterPrevR;  // 0x7c
        float dMiterPrevL;  // 0x80
        float dMiterPrevR;  // 0x84
        float xMiterThisL;  // 0x88
        float yMiterThisL;  // 0x8c
        float xMiterThisR;  // 0x90
        float yMiterThisR;  // 0x94
        float dMiterThisL;  // 0x98
        float dMiterThisR;  // 0x9c
        float xMiterNextL;  // 0xa0
        float yMiterNextL;  // 0xa4
        float xMiterNextR;  // 0xa8
        float yMiterNextR;  // 0xac
        float dMiterNextL;  // 0xb0
        float dMiterNextR;  // 0xb4
        float xSolidMiterL;  // 0xb8
        float ySolidMiterL;  // 0xbc
        float xSolidMiterR;  // 0xc0
        float ySolidMiterR;  // 0xc4
        float dSolidMiterL;  // 0xc8
        float dSolidMiterR;  // 0xcc
        bool badMiterPrevL;  // 0xd0
        bool badMiterPrevR;  // 0xd1
        bool badMiterThisL;  // 0xd2
        bool badMiterThisR;  // 0xd3
        bool badMiterNextL;  // 0xd4
        bool badMiterNextR;  // 0xd5
        bool rightTurnPrev;  // 0xd6
        bool rightTurnThis;  // 0xd7
        bool rightTurnNext;  // 0xd8
        bool overlapPrev;  // 0xd9
        bool overlapThis;  // 0xda
    };
    StrokerAA(Scaleform::Render::LinearHeap *);
    void SetToleranceParam(const Scaleform::Render::ToleranceParams &);
    void SetStyleLeft(int);
    void SetStyleRight(int);
    void SetSolidWidth(float);
    void SetSolidWidthLeft(float);
    void SetSolidWidthRight(float);
    void SetEdgeAAWidth(float);
    void SetEdgeAAWidthLeft(float);
    void SetEdgeAAWidthRight(float);
    void SetLineJoin(Scaleform::Render::StrokerTypes::LineJoinType);
    void SetLineCap(Scaleform::Render::StrokerTypes::LineCapType);
    void SetStartLineCap(Scaleform::Render::StrokerTypes::LineCapType);
    void SetEndLineCap(Scaleform::Render::StrokerTypes::LineCapType);
    void SetMiterLimit(float);
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float, float);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool);
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &);
    virtual Scaleform::Render::Matrix2x4<float> StretchTo(float, float, float, float);
    virtual unsigned int GetVertexCount() const;
    virtual unsigned int GetMeshCount() const { return Triangles.GetSize() != 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const;
    virtual unsigned int GetMeshTriangleCount(unsigned int) const;
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const;
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const;
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const;
private:
    unsigned int addVertex(float, float, unsigned int, unsigned int);
    void addTriangle(unsigned int, unsigned int, unsigned int);
    void calcWidths(Scaleform::Render::StrokerAA::WidthsType &) const;
    void calcButtCap(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, float, const Scaleform::Render::StrokerAA::WidthsType &, bool);
    void calcRoundCap(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, float, const Scaleform::Render::StrokerAA::WidthsType &, bool);
    void calcCap(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, float, const Scaleform::Render::StrokerAA::WidthsType &, bool);
    void calcRoundJoin(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokerAA::WidthsType &, const Scaleform::Render::StrokerAA::JoinParamType &);
    void calcBevelJoin(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokerAA::WidthsType &, const Scaleform::Render::StrokerAA::JoinParamType &, Scaleform::Render::StrokerTypes::LineJoinType);
    void calcMiterJoin(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokerAA::WidthsType &, const Scaleform::Render::StrokerAA::JoinParamType &, Scaleform::Render::StrokerTypes::LineJoinType);
    static bool MitersIntersect(float, float, float, float, float, float, float, float, float);
    void calcJoinParam(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokerAA::WidthsType &, Scaleform::Render::StrokerAA::JoinParamType &);
    void calcInitialJoinParam(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokerAA::WidthsType &, Scaleform::Render::StrokerAA::JoinParamType &);
    void calcJoin(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokerAA::WidthsType &, Scaleform::Render::StrokerAA::JoinParamType &);
    void calcButtJoin(const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, float, const Scaleform::Render::StrokerAA::WidthsType &);
    Scaleform::Render::StrokerTypes::LineJoinType LineJoin;  // 0x8
    Scaleform::Render::StrokerTypes::LineCapType StartLineCap;  // 0xc
    Scaleform::Render::StrokerTypes::LineCapType EndLineCap;  // 0x10
    float MiterLimit;  // 0x14
    unsigned int StyleLeft;  // 0x18
    unsigned int StyleRight;  // 0x1c
    float WidthLeft;  // 0x20
    float WidthRight;  // 0x24
    float AaWidthLeft;  // 0x28
    float AaWidthRight;  // 0x2c
    float Tolerance;  // 0x30
    float IntersectionEpsilon;  // 0x34
    bool Closed;  // 0x38
    Scaleform::Render::StrokePath Path;  // 0x40
    Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16> Vertices;  // 0x68
    Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16> Triangles;  // 0x90
    unsigned int SolidL;  // 0xb8
    unsigned int SolidR;  // 0xbc
    unsigned int TotalL;  // 0xc0
    unsigned int TotalR;  // 0xc4
    float MinX;  // 0xc8
    float MinY;  // 0xcc
    float MaxX;  // 0xd0
    float MaxY;  // 0xd4
};

}  // namespace Render

}  // namespace Scaleform
