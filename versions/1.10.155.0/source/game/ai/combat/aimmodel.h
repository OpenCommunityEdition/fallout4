#pragma once
#include "bsmain/bsspring.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/tesforms/objects/bgsaimmodel.h"

class Actor;
class AimModel;
template <class T> class BSScrapArray;

class AimModel {
public:
    class Component {
    public:
        virtual ~Component();
        virtual void Update(float);
        virtual void ApplyAimAdjust(NiPoint2 &);
    private:
        Component(const AimModel::Component & arAimModel);
    protected:
        Component(const AimModel &arAimModel) : rAimModel(arAimModel) {}
    private:
        AimModel::Component & operator=(const AimModel::Component &);
    protected:
        const AimModel & rAimModel;  // 0x8
    };
private:
    AimModel(const AimModel &);
public:
    AimModel(Actor & arActor, const BGSAimModel::Data & arData);
    ~AimModel();
    void Update(float afDeltaSec);
    void CalculateFireVecs(float afYawRad, float afPitchRad, float afConeRadiusMult, BSScrapArray<NiPoint2> & arCalculatedVectors) const;
    void ApplyShotRecoil();
    const BGSAimModel::Data & QData() const { return AimModelData; }
    void GetFireConeRadiusExtents(float & arfMax, float & arfMin) const;
    float GetFireConeRadius() const;
    void ApplyAimAdjust(NiPoint2 & arRecoilEulerRad);
    float QLastShotDeltaMs() const { return fLastShotDeltaMs; }
    unsigned int QContinuousShots() const { return uiContinuousShots; }
    const Actor & QActor() const { return rActor; }
private:
    AimModel & operator=(const AimModel &);
protected:
    BGSAimModel::Data AimModelData;  // 0x0
    BSSpring::SpringState<NiPoint2> RecoilSpring;  // 0x40
    BSSpring::SpringState<NiPoint2> RecoilDiminishSpring;  // 0x54
    NiPoint2 TargetRecoilRad;  // 0x68
    NiPoint2 CurrentRecoilRad;  // 0x70
    NiPoint2 PrevRecoilRad;  // 0x78
    NiPoint2 PreShotAimRad;  // 0x80
    Actor & rActor;  // 0x88
    float fFireConeSize;  // 0x90
    float fLastShotDeltaMs;  // 0x94
    unsigned int uiContinuousShots;  // 0x98
};
