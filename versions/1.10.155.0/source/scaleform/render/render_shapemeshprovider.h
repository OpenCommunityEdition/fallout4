#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_shapedatafloat.h"
#include "scaleform/render/render_tessdefs.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, int U, int V> class ArrayStaticBuffPOD; }
namespace Scaleform { namespace Render { class FillData; class MeshBase; class ShapeDataInterface; class TessBase; class TransformerBase; class VertexOutput; struct ComplexFill; struct FillStyleType; struct MeshGenerator; struct MorphShapeData; struct Scale9GridData; struct Scale9GridInfo; struct StrokeGenerator; struct StrokeStyleType; struct ToleranceParams; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

template <class T>
class TransformerWrapper : public Scaleform::Render::TransformerBase {
public:
    TransformerWrapper(const T *);
    TransformerWrapper();
    virtual void Transform(float *, float *) const;
    virtual float GetScale() const;
    virtual float GetXScale() const;
    virtual float GetYScale() const;
    const T * Tr;
};

struct MorphShapeData : public Scaleform::RefCountBase<Scaleform::Render::MorphShapeData, 71> {
    typedef Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> ContainerType;
    MorphShapeData(Scaleform::Render::ShapeDataInterface *);
    Scaleform::Ptr<Scaleform::Render::ShapeDataInterface> pMorphTo;  // 0x10
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Container1;  // 0x18
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Container2;  // 0x30
    Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > ShapeData1;  // 0x48
    Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > ShapeData2;  // 0xb0
};

class ShapeMeshProvider : public Scaleform::Render::MeshProvider_KeySupport {
public:
    enum I9gType {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice,
    };
    struct DrawLayerType {
        unsigned int StartPos;  // 0x0
        unsigned int StartFill;  // 0x4
        unsigned int FillCount;  // 0x8
        unsigned int StrokeStyle;  // 0xc
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;  // 0x10
    };
    struct TmpPathInfoType {
        unsigned int ShapeLayer;  // 0x0
        unsigned int Pos;  // 0x4
        unsigned int Styles[3];  // 0x8
        unsigned int EdgeCount;  // 0x14
    };
    typedef Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2> TmpPathsArray;
    ShapeMeshProvider(Scaleform::Render::ShapeDataInterface *, Scaleform::Render::ShapeDataInterface *);
    ShapeMeshProvider();
    virtual ~ShapeMeshProvider();
    void AttachShape(Scaleform::Render::ShapeDataInterface *, Scaleform::Render::ShapeDataInterface *);
    virtual bool GetData(Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    virtual void OnEvict(Scaleform::Render::MeshBase *) {}
    virtual Scaleform::Render::Rect<float> GetIdentityBounds() const { return IdentityBounds; }
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetCorrectBounds(const Scaleform::Render::Matrix2x4<float> &, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;
    bool HitTestShape(const Scaleform::Render::Matrix2x4<float> &, float, float, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *, Scaleform::Render::Scale9GridInfo *) const;
    virtual bool HitTestShape(const Scaleform::Render::Matrix2x4<float> &arMatrix2x4, float afValue, float afValue2, float afValue3, Scaleform::Render::StrokeGenerator *apStrokeGenerator, const Scaleform::Render::ToleranceParams *apToleranceParams) const {
        return HitTestShape(arMatrix2x4, afValue, afValue2, afValue3, apStrokeGenerator, apToleranceParams, 0);
    }
    virtual unsigned int GetLayerCount() const;
    virtual unsigned int GetFillCount(unsigned int, unsigned int) const;
    virtual void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int);
    virtual void GetFillMatrix(Scaleform::Render::MeshBase *, Scaleform::Render::Matrix2x4<float> *, unsigned int, unsigned int, unsigned int);
    unsigned int GetFillStyleCount() const { return pShapeData->GetFillStyleCount(); }
    unsigned int GetStrokeStyleCount() const { return pShapeData->GetStrokeStyleCount(); }
    void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *, float) const;
    void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *, float) const;
    unsigned int GetLayerStroke(unsigned int auiValue) const { return DrawLayers[auiValue].StrokeStyle; }
    unsigned int GetLayerStartPos(unsigned int auiValue) const { return DrawLayers[auiValue].StartPos; }
    unsigned int GetStyleByFillIdx(unsigned int auiValue, unsigned int auiValue2) const {
        return FillToStyleTable[DrawLayers[auiValue].StartFill + auiValue2];
    }
    bool HasGradientMorph() const;
    bool HasStrokes() const;
    const Scaleform::Render::ShapeDataInterface * GetShapeData() const { return pShapeData; }
private:
    void createMorphData();
    void acquireShapeData();
    void countComplexFills(const Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2> &, unsigned __int64, unsigned __int64, Scaleform::Render::ShapeMeshProvider::DrawLayerType *);
    void createDrawLayers(const Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2> &, unsigned __int64, unsigned __int64);
    bool checkI9gMergedSlice() const;
    bool checkI9gLayer(const Scaleform::Render::ShapeMeshProvider::DrawLayerType &) const;
    void perceiveImage9GridLayers();
    Scaleform::Render::Rect<float> getLayerBounds(unsigned int) const;
    Scaleform::Render::ComplexFill * getComplexFill(unsigned int, unsigned int, unsigned int *) const;
    Scaleform::Render::Matrix2x4<float> getMorphMatrix(unsigned int, unsigned int) const;
    bool generateImage9Grid(Scaleform::Render::Scale9GridInfo *, Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    bool tessellateFill(const Scaleform::Render::Scale9GridInfo *, unsigned int, Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    bool tessellateStroke(const Scaleform::Render::Scale9GridInfo *, unsigned int, unsigned int, Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    void computeImgAdjustMatrix(const Scaleform::Render::Scale9GridData *, unsigned int, unsigned int, Scaleform::Render::Matrix2x4<float> *);
    bool createNullMesh(Scaleform::Render::VertexOutput *, unsigned int, unsigned int);
    bool acquireTessMeshes(Scaleform::Render::TessBase *, const Scaleform::Render::Matrix2x4<float> &, Scaleform::Render::VertexOutput *, unsigned int, unsigned int, unsigned int, float);
    void addFill(Scaleform::Render::MeshGenerator *, const Scaleform::Render::ToleranceParams &, const Scaleform::Render::TransformerBase *, unsigned int, float);
    void addToStrokeSorter(Scaleform::Render::MeshGenerator *, const Scaleform::Render::ToleranceParams &, const Scaleform::Render::TransformerBase *, unsigned int, unsigned int, float, float);
    void addStroke(Scaleform::Render::MeshGenerator *, Scaleform::Render::TessBase *, const Scaleform::Render::ToleranceParams &, const Scaleform::Render::TransformerBase *, unsigned int, unsigned int, float, float);
    void addStroke(Scaleform::Render::MeshGenerator *, const Scaleform::Render::ToleranceParams &, const Scaleform::Render::TransformerBase *, unsigned int, unsigned int, float, float);
    Scaleform::ArrayLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2, Scaleform::ArrayDefaultPolicy> DrawLayers;  // 0x28
    Scaleform::ArrayLH_POD<unsigned int, 2, Scaleform::ArrayDefaultPolicy> FillToStyleTable;  // 0x40
    Scaleform::Ptr<Scaleform::Render::ShapeDataInterface> pShapeData;  // 0x58
    Scaleform::Ptr<Scaleform::Render::MorphShapeData> pMorphData;  // 0x60
    Scaleform::Render::Rect<float> IdentityBounds;  // 0x70
    bool GradientMorph;  // 0x80
    bool Strokes;  // 0x81
};

}  // namespace Render

}  // namespace Scaleform
