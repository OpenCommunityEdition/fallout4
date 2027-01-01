#pragma once
#include "bscore/bstsingleton.h"
#include "bshavok/bhkicharorientationcontroller.h"

class bhkBipedOrientationController;
class bhkCharacterController;
class hkContactPoint;
class hkVector4f;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class bhkBipedOrientationController : public bhkICharOrientationController, public BSTSingletonSDM<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer> {
public:
    bhkBipedOrientationController();
    virtual ~bhkBipedOrientationController();
private:
    virtual void SetSizeImpl(bhkCharacterController & arCharCon, float afSize);
    virtual void UpdateSupportQueryLocationsImpl(bhkCharacterController &);
    virtual void AddToClosestSupportImpl(const hkVector4f &);
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController &, const hkVector4f &, hkVector4f &);
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController & arCharCon, const hkVector4f & arPosC, float afImpulseMag, hkVector4f & arImpulse);
    virtual void ApplyRotationForBumpedCharacterImpl(bhkCharacterController &, const hkContactPoint &, bhkCharacterController &);
    virtual bool IsContactPointTooHighImpl(bhkCharacterController &, float, float, int, bool &);
    virtual void CalculatePitchAndRollImpl(bhkCharacterController & arCharCon);
    virtual void ResetSupportImpl();
    virtual bool IsReleasableImpl();
};
