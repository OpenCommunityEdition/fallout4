#pragma once

class bhkCharacterController;
class bhkWorld;
class hkContactPoint;
class hkVector4f;

class bhkICharOrientationController {
public:
    virtual ~bhkICharOrientationController();
private:
    virtual void SetSizeImpl(bhkCharacterController &, float) = 0;
    virtual void UpdateSupportQueryLocationsImpl(bhkCharacterController &) = 0;
    virtual void AddToClosestSupportImpl(const hkVector4f &) = 0;
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController &, const hkVector4f &, hkVector4f &) = 0;
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController &, const hkVector4f &, float, hkVector4f &) = 0;
    virtual void ApplyRotationForBumpedCharacterImpl(bhkCharacterController &, const hkContactPoint &, bhkCharacterController &) = 0;
    virtual bool IsContactPointTooHighImpl(bhkCharacterController &, float, float, int, bool &) = 0;
    virtual void CalculatePitchAndRollImpl(bhkCharacterController &) = 0;
    virtual void ResetSupportImpl() = 0;
    virtual bool IsReleasableImpl() = 0;
    virtual void UpdateSupportedImpl(bool &);
    virtual void SetWorldImpl(bhkWorld *);
    virtual void UpdateNoSimImpl();
    virtual void EnableNoSimImpl(bool);
public:
    void SetSize(bhkCharacterController &arCharCon, float afSize) { SetSizeImpl(arCharCon, afSize); }
    void CalculatePitchAndRoll(bhkCharacterController &arCharCon) { CalculatePitchAndRollImpl(arCharCon); }
    void UpdateSupportQueryLocations(bhkCharacterController &arCharCon) { UpdateSupportQueryLocationsImpl(arCharCon); }
    int AdjustCastBasedOnSupport(bhkCharacterController &arCharCon, const hkVector4f &arContactPosC, hkVector4f &arCastFrom) {
        return AdjustCastBasedOnSupportImpl(arCharCon, arContactPosC, arCastFrom);
    }
    void AddToClosestSupport(const hkVector4f &arPosC) { AddToClosestSupportImpl(arPosC); }
    void AdjustMovingBumpedObject(bhkCharacterController &arCharCon, const hkVector4f &arPosC, float afImpulseMag, hkVector4f &arImpulse) {
        AdjustMovingBumpedObjectImpl(arCharCon, arPosC, afImpulseMag, arImpulse);
    }
    void ApplyRotationForBumpedCharacter(bhkCharacterController &arCharCon, const hkContactPoint &arContactC, bhkCharacterController &arCharConHit) {
        ApplyRotationForBumpedCharacterImpl(arCharCon, arContactC, arCharConHit);
    }
    bool IsContactPointTooHigh(bhkCharacterController &arCharCon, float afStepHeightAdjust, float afHitz, int aiClosestIdx, bool &arbStairMaterialOnly) {
        return IsContactPointTooHighImpl(arCharCon, afStepHeightAdjust, afHitz, aiClosestIdx, arbStairMaterialOnly);
    }
    void ResetSupport() { ResetSupportImpl(); }
    bool IsReleasable() { return IsReleasableImpl(); }
    void UpdateSupported(bool &arSupported) { UpdateSupportedImpl(arSupported); }
    void SetWorld(bhkWorld *apWorld) { SetWorldImpl(apWorld); }
    void UpdateNoSim() { UpdateNoSimImpl(); }
    void EnableNoSim(bool abNoSim) { EnableNoSimImpl(abNoSim); }
protected:
    bhkICharOrientationController() {}
};
