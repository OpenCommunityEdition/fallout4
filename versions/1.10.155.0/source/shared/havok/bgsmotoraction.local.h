#pragma once
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/extensions/actions/hknpaction.h"
#include "shared/extradata/extrainitactions.h"
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ExtraInitActions;
class TESObjectREFR;
class hknpBSWorld;
class hknpWorld;
struct hknpBodyId;
namespace BGSMotorAction { class Action; }

namespace BGSMotorAction {

class Action : public hknpUnaryAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(Action);
    Action(hknpBodyId aID, const hkVector4f &arVelForce);
    virtual hknpAction::Result applyAction(hknpWorld *apWorld, float aDeltaTime);
    void GetVelForce(hkVector4f &) const;
    void SetVelForce(const hkVector4f &arVelForce);
    void SetOn(bool abOn);
    bool QOn() const;
    void SetAttached(bool abAttached);
    bool QAttached() const;
    bool Attach(hknpBSWorld *apWorld);
    bool Detach(hknpBSWorld *apWorld);
private:
    hkVector4f VelForce;
    bool bOn;
    bool bAttached;
};

class FanMotor : public InitActionI {
public:
    FanMotor(const BSFixedString &arTarget, const hkVector4f &arVelForce, bool abOn);
    FanMotor();
    virtual unsigned int OnInit(TESObjectREFR &arReference);
    virtual unsigned int OnDetach(TESObjectREFR &arReference);
    BGSMotorAction::Errors Remove(TESObjectREFR &arReference);
    void SetTarget(const BSFixedString &arTarget);
    const BSFixedString &QTarget() const;
    void SetVelForce(const hkVector4f &arVelForce);
    const hkVector4f &QVelForce() const;
    void SetOn(bool abOn);
    bool QOn() const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *, ExtraInitActions &);
    virtual unsigned int GetType() const;
    static const unsigned int TypeC;
protected:
    hkRefPtr<BGSMotorAction::Action> spAction;
    BSFixedString Target;
    hkVector4f VelForce;
    bool bOn;
};

}  // namespace BGSMotorAction
