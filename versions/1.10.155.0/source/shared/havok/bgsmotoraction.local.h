#pragma once
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Action(hknpBodyId aID, const hkVector4f & arVelForce);
    virtual hknpAction::Result applyAction(hknpWorld * apWorld, float aDeltaTime);
    void GetVelForce(hkVector4f &) const;
    void SetVelForce(const hkVector4f & arVelForce);
    void SetOn(bool abOn);
    bool QOn() const;
    void SetAttached(bool abAttached);
    bool QAttached() const;
    bool Attach(hknpBSWorld * apWorld);
    bool Detach(hknpBSWorld * apWorld);
private:
    hkVector4f VelForce;  // 0x20
    bool bOn;  // 0x30
    bool bAttached;  // 0x31
};

class FanMotor : public InitActionI {
public:
    FanMotor(const BSFixedString & arTarget, const hkVector4f & arVelForce, bool abOn);
    FanMotor();
    virtual unsigned int OnInit(TESObjectREFR & arReference);
    virtual unsigned int OnDetach(TESObjectREFR & arReference);
    BGSMotorAction::Errors Remove(TESObjectREFR & arReference);
    void SetTarget(const BSFixedString & arTarget);
    const BSFixedString & QTarget() const;
    void SetVelForce(const hkVector4f & arVelForce);
    const hkVector4f & QVelForce() const;
    void SetOn(bool abOn);
    bool QOn() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *, ExtraInitActions &);
    virtual unsigned int GetType() const;
    static const unsigned int TypeC;
protected:
    hkRefPtr<BGSMotorAction::Action> spAction;  // 0x10
    BSFixedString Target;  // 0x18
    hkVector4f VelForce;  // 0x20
    bool bOn;  // 0x30
};

}  // namespace BGSMotorAction
