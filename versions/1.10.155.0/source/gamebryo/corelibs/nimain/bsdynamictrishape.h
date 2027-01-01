#pragma once
#include "bscore/bsspinlock.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDynamicTriShape;
class BSGeometrySegmentData;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSDynamicTriShape : public BSTriShape {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSDynamicTriShape * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSDynamicTriShape();
    BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiDynamicBufferSize);
    virtual ~BSDynamicTriShape();
    void * LockDynamicData();
    const void * LockDynamicDataForRead();
    void UnlockDynamicData();
    void SetDynamicDataSize(unsigned int auiDynamicDataSize);
    unsigned int QDynamicDataSize() const;
    void UpdateDynamicPositions(NiPoint3 * apPositions, bool abComputeBound);
    void UpdateDynamicPositionsEyeData(NiPoint3 * apPositions, float * apEyeData, bool abComputeBound);
    void UpdateDynamicLandPositionsNormalsColors(NiPoint3 * apPositions, NiPoint3 * apNormals, NiPoint3 * apBinormals, NiPoint3 * apTangents, NiColorA * apColors, bool abComputeBound);
    void UpdateDynamicLandTextureWeights(NiColorA * apTexWeights1, NiColorA * apTexWeights2);
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSGeometrySegmentData * GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData * apNewSegments);
    unsigned int QFrameCount() const;
    void SetFrameCount(unsigned int auiFrameCount);
    BSGraphics::DynamicTriShapeData & QDynamicData();
    BSGraphics::DynamicTriShapeDrawData & QDynamicDrawData();
    static const NiRTTI ms_RTTI;
protected:
    unsigned int uiDynamicDataSize;  // 0x170
    unsigned int uiFrameCount;  // 0x174
    BSSpinLock DynamicDataAccessSpinLock;  // 0x178
    void * pDynamicData;  // 0x180
    NiPointer<BSGeometrySegmentData> spSegments;  // 0x188
    BSGraphics::DynamicTriShapeData DynamicData;  // 0x190
    BSGraphics::DynamicTriShapeDrawData DynamicDrawData;  // 0x1a0
};
