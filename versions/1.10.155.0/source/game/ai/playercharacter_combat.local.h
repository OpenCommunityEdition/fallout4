#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class CombatGroup;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class NonLinearInterpolator {
public:
    NonLinearInterpolator();
    bool Setup(float, float, float);
    bool Interpolate(float);
    float GetCurrent();
    bool GetFinished();
private:
    float fPercentages[100];  // 0x0
    float fCurrent;  // 0x190
    float fEnd;  // 0x194
    float fRemainingTime;  // 0x198
    float fTotalTime;  // 0x19c
};

class PlayerEvaluateCombatFunctor {
public:
    PlayerEvaluateCombatFunctor();
    void operator()(Actor * apCombatant);
    bool operator()(CombatGroup * apCombatant);
    unsigned int uiActiveCombatantCount;  // 0x0
    unsigned int uiTotalCombatantCount;  // 0x4
};

namespace PlayerMagnetismUtil {

class ActorTargetFinder {
public:
    ActorTargetFinder();
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & ahActor);
    void CalculateMagnetism(float & arfFalloffMult, const NiPoint3 & arRotationDelta, Actor * apActor, float afMagnetismFalloffBorder);
    bool QIsValid() const;
    NiPointer<Actor> & QActorTarget();
    const NiPoint3 & QAimingPos() const;
    const NiPoint3 & QAimingDir() const;
private:
    NiPointer<Actor> spActorTarget;  // 0x0
    NiPointer<Actor> spAutoAimActor;  // 0x8
    NiPoint3 AimingPos;  // 0x10
    NiPoint3 AimingDir;  // 0x1c
    NiPoint3 AimingDirPerpXY;  // 0x28
    NiPoint3 AimingDirUp;  // 0x34
    float fBestTargetScore;  // 0x40
    float fAimingPosProjUp;  // 0x44
    bool bIsValid;  // 0x48
};

}  // namespace PlayerMagnetismUtil
