#pragma once
#include "bscore/bsspinlock.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDynamicTriShape;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSDynamicTriShape : public BSTriShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSDynamicTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    BSDynamicTriShape();
    BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiDynamicBufferSize);
    virtual ~BSDynamicTriShape();
    void *LockDynamicData();
    const void *LockDynamicDataForRead();
    void UnlockDynamicData();
    void SetDynamicDataSize(unsigned int auiDynamicDataSize);
    unsigned int QDynamicDataSize() const { return uiDynamicDataSize; }
    void UpdateDynamicPositions(NiPoint3 *apPositions, bool abComputeBound);
    void UpdateDynamicPositionsEyeData(NiPoint3 *apPositions, float *apEyeData, bool abComputeBound);
    void UpdateDynamicLandPositionsNormalsColors(NiPoint3 *apPositions, NiPoint3 *apNormals, NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors, bool abComputeBound);
    void UpdateDynamicLandTextureWeights(NiColorA *apTexWeights1, NiColorA *apTexWeights2);
    virtual BSDynamicTriShape *IsDynamicTriShape() { return this; }
    virtual BSGeometrySegmentData *GetSegmentData() const { return spSegments; }
    virtual void SetSegmentData(BSGeometrySegmentData *apNewSegments) { spSegments = apNewSegments; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int QFrameCount() const { return uiFrameCount; }
    void SetFrameCount(unsigned int auiFrameCount) { uiFrameCount = auiFrameCount; }
    BSGraphics::DynamicTriShapeData &QDynamicData() { return DynamicData; }
    BSGraphics::DynamicTriShapeDrawData &QDynamicDrawData() { return DynamicDrawData; }
    static const NiRTTI ms_RTTI;
protected:
    unsigned int uiDynamicDataSize;
    unsigned int uiFrameCount;
    BSSpinLock DynamicDataAccessSpinLock;
    void *pDynamicData;
    NiPointer<BSGeometrySegmentData> spSegments;
    BSGraphics::DynamicTriShapeData DynamicData;
    BSGraphics::DynamicTriShapeDrawData DynamicDrawData;
};
