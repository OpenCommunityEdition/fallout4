#pragma once
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcollisionquery.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/aimmodel.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"

class Actor;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <int T, int U> class BSUntypedPointerHandle;

class AimModelPlayerComponent : public AimModel::Component {
public:
    class ActorTarget {
    public:
        ActorTarget(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > &aspActor, float afAimDeviation)
            : spActor(aspActor), fAimDeviation(afAimDeviation), bOcclusionChecked(false), bOccluded(true) {}
    private:
        AimModelPlayerComponent::ActorTarget & operator=(const AimModelPlayerComponent::ActorTarget &);
    public:
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;  // 0x0
        bhkCollisionQueryResultHandle hCollisionQuery;  // 0x8
        float fAimDeviation;  // 0x10
        bool bOcclusionChecked;  // 0x14
        bool bOccluded;  // 0x15
    };
    class ActorTargetCollector {
    public:
        ActorTargetCollector();
        bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & ahActor);
        void Initialize();
        BSTSmallArray<AimModelPlayerComponent::ActorTarget, 4> & QActors() { return Actors; }
        const NiPoint3A & QAimingPos() const { return AimingPos; }
        const NiPoint3A & QAimDir() const;
    private:
        BSTSmallArray<AimModelPlayerComponent::ActorTarget, 4> Actors;  // 0x0
        NiPoint3A AimingPos;  // 0x70
        NiPoint3A AimingDir;  // 0x80
        NiPoint3A AimPlaneBasisX;  // 0x90
        NiPoint3A AimPlaneBasisY;  // 0xa0
        NiPoint2 ZProjUnit;  // 0xb0
        NiPoint2 ZProjPerp;  // 0xb8
        float fZScale;  // 0xc0
    };
    AimModelPlayerComponent(const AimModel & arAimModel);
    virtual void Update(float afDeltaSec);
    virtual void ApplyAimAdjust(NiPoint2 & arRecoilEulerRad);
protected:
    static int ActorTargetDistComparator(const AimModelPlayerComponent::ActorTarget & arTarget1, const AimModelPlayerComponent::ActorTarget & arTarget2);
    static const unsigned int uiMaxSnapActors;
    AimModelPlayerComponent::ActorTargetCollector TargetCollector;  // 0x10
    NiPointer<Actor> spSnapTarget;  // 0xe0
    NiPoint2 SnapAimAdjustRad;  // 0xe8
    float fSnapTimer;  // 0xf0
    bool bPrevInIronSights;  // 0xf4
};
