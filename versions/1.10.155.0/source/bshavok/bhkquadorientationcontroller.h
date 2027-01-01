#pragma once
#include "bshavok/bhkicharorientationcontroller.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class NiAVObject;
class bhkCharacterController;
class hkContactPoint;

class bhkQuadOrientationController : public bhkICharOrientationController {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    bhkQuadOrientationController(const bhkCharacterController & arCC, const NiAVObject * ap3D);
    virtual ~bhkQuadOrientationController();
private:
    virtual void SetSizeImpl(bhkCharacterController &, float);
    virtual void UpdateSupportQueryLocationsImpl(bhkCharacterController & arCharCon);
    virtual void AddToClosestSupportImpl(const hkVector4f & arPosC);
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController & arCharCon, const hkVector4f & arContactPosC, hkVector4f & arCastFrom);
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController &, const hkVector4f &, float, hkVector4f &);
    virtual void ApplyRotationForBumpedCharacterImpl(bhkCharacterController & arCharCon, const hkContactPoint & arContactC, bhkCharacterController & arCharConHit);
    virtual bool IsContactPointTooHighImpl(bhkCharacterController & arCharCon, float afStepHeightAdjust, float afHitz, int aiClosestIdx, bool & arbStairMaterialOnly);
    virtual void CalculatePitchAndRollImpl(bhkCharacterController & arCharCon);
    virtual void ResetSupportImpl();
    virtual bool IsReleasableImpl();
    void ClearSupportHeight();
    void AddSupportHeight(unsigned int aiIndex, const hkVector4f & arvContactPoint);
    bool GetCachedSupportPointAvg(unsigned int auiIndex, hkVector4f & arCachedPoint) const;
    float ComputeTiltUsingSupport(bhkCharacterController & arCharCon, int aiSupportIdx0, int aiSupportIdx1, float afPrevAngle, float afTiltMult, float afClamp);
    bool FindSupportPoint(bhkCharacterController & arCharCon, unsigned int aiSupportIdx, const hkVector4f & arContact, hkVector4f & arPos);
    static const unsigned int uiNumSupportPointsC;
    hkVector4f SupportQueryPosA_WS[4];  // 0x10
    hkVector4f SupportQueryPosA_BS[4];  // 0x50
    hkVector4f SupportHeight[4];  // 0x90
    unsigned int SupportHeightCount[4];  // 0xd0
};
