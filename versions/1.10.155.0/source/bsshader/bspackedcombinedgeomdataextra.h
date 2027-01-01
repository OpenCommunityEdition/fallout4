#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bssystem/bssystemfile.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSFadeNode;
class BSFixedString;
class BSMergeInstancedTriShape;
class BSPackedCombinedSharedGeomDataExtra;
class BSPackedSharedGeometryBuilder;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiObject;
class NiRTTI;
class NiStream;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSGraphics { class TriShape; }
namespace BSResource { struct ID; }
namespace BSStaticTriShapeDB { struct CpuBuffer; struct ShapeID; }

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    struct GeomData {
        NiTransform Transform;  // 0x0
        NiBound BoundingObject;  // 0x40
        float LookupScale;  // 0x50
    };
    struct ShapeData {
        BSTArray<BSPackedCombinedGeomDataExtra::GeomData, BSTAlignedHeapArrayAllocator<16>::Allocator> * pGeomDataA;  // 0x0
        unsigned int uiPrims[3];  // 0x8
        unsigned int uiOffsets[3];  // 0x14
        unsigned int uiVerts;  // 0x20
    };
    typedef BSTArray<BSPackedCombinedGeomDataExtra::GeomData, BSTAlignedHeapArrayAllocator<16>::Allocator> GeomDataArrayType;
    typedef BSTHashMap<BSStaticTriShapeDB::CpuBuffer *, unsigned int, BSTDefaultScatterTable> DataMapType;
    typedef BSTHashMap<BSGraphics::TriShape *, unsigned int, BSTDefaultScatterTable> SrcDataMapType;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSPackedCombinedGeomDataExtra() :
        NiExtraData(TagS),
        uiVertexDesc(0),
        uiTotalVerts(0),
        uiTotalPrims(0),
        bOwnShapeData(true) {
        fExtraLeafAnimDatas[0] = 0.0f;
        fExtraLeafAnimDatas[1] = 0.0f;
    }
    virtual ~BSPackedCombinedGeomDataExtra();
    virtual bool KeepForExport() const { return true; }
    void BuildTriShapeData(BSTriShape & arShape, BSFadeNode * apFadeNode) const;
    void BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape & arShape, BSFadeNode * apFadeNode) const;
    void AddShape(BSTriShape * apShape);
    void SetVertexDesc(unsigned __int64 auiDesc) { uiVertexDesc = auiDesc; }
    unsigned __int64 QVertexDesc() const;
    void SetLeafAnimParams(float afRefAmplitude, float afFrequency) {
        fExtraLeafAnimDatas[0] = afRefAmplitude;
        fExtraLeafAnimDatas[1] = afFrequency;
    }
    void QLeafAnimParams(float & arfRefAmplitude, float & arfFrequency) const {
        arfRefAmplitude = fExtraLeafAnimDatas[0];
        arfFrequency = fExtraLeafAnimDatas[1];
    }
    bool ShouldUseMergeInstancing() const;
    static const BSFixedString & Tag() { return TagS; }
    const BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator> & QShapeDataA() const;
    unsigned int QShapeCount() const;
protected:
    unsigned int CountShapes() const;
    unsigned int CalculateBestIndexAlignment() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTHashMap<BSStaticTriShapeDB::CpuBuffer *, unsigned int, BSTDefaultScatterTable> DataMap;  // 0x18
    BSTHashMap<BSGraphics::TriShape *, unsigned int, BSTDefaultScatterTable> SrcDataMap;  // 0x48
    BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator> ShapeDataA;  // 0x78
    unsigned __int64 uiVertexDesc;  // 0x90
    unsigned int uiTotalVerts;  // 0x98
    unsigned int uiTotalPrims;  // 0x9c
    float fExtraLeafAnimDatas[2];  // 0xa0
    bool bOwnShapeData;  // 0xa8
#ifdef BETAVERSION
    bool needPickingData;
#endif
#ifdef BETAVERSION
public:
    bool QNeedPickingData() const;
    void SetNeedPickingData(bool aNeedPickingData) { needPickingData = aNeedPickingData; }
#endif
};

class BSPackedSharedGeometryBuilder : public BSStaticTriShapeDB::Builder {
public:
    typedef BSStaticTriShapeDB::Builder MyBase;
private:
    BSPackedSharedGeometryBuilder(const BSPackedSharedGeometryBuilder &);
public:
    BSPackedSharedGeometryBuilder(const BSResource::ID & amOutFile, BSSystemFile && aOutFileID, bool abLockRenderer);
    BSPackedSharedGeometryBuilder(BSSystemFile && amOutFile, const BSResource::ID & aOutFileID, bool abLockRenderer);
    virtual ~BSPackedSharedGeometryBuilder();
    void Build(BSPackedCombinedSharedGeomDataExtra & aExtra);
    bool QAnyFailure() const { return bAnyFailure; }
private:
    BSPackedSharedGeometryBuilder & operator=(const BSPackedSharedGeometryBuilder &);
    BSSystemFile OutFile;  // 0x90
    bool bAnyFailure;  // 0xa0
};

class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSPackedCombinedSharedGeomDataExtra();
    virtual ~BSPackedCombinedSharedGeomDataExtra();
    const BSStaticTriShapeDB::ShapeID * QGeomDataIDA() const;
    const unsigned int QGeomDataCount() const;
    static const NiRTTI ms_RTTI;
protected:
    BSStaticTriShapeDB::ShapeID * pGeomDataIDA;  // 0xb0
};
