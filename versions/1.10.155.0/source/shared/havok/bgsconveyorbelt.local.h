#pragma once
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/extradata/extrainitactions.h"
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ExtraInitActions;
class TESObjectREFR;
class bhkNPCollisionObject;
class hknpBSWorld;
class hknpLinearSurfaceVelocity;
class hknpSurfaceVelocity;

namespace BGSConveyorBelt {

class ConveyorBelt : public InitActionI {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    ConveyorBelt(const BSFixedString & arTarget, const hkVector4f & arLinVelLS, bool aOn, bool aReverse);
    ConveyorBelt();
    void SetSurfaceVelocity(hknpBSWorld & arWorld, const bhkNPCollisionObject & arColObj, hknpSurfaceVelocity * apSurfaceVel);
    virtual unsigned int OnInit(TESObjectREFR & arReference);
    virtual unsigned int OnDetach(TESObjectREFR & arReference);
    BGSConveyorBelt::Errors Remove(TESObjectREFR & arReference);
    const BSFixedString & QTarget() const;
    const hkVector4f & QLinVelLS() const;
    void SetLinVelLS(const hkVector4f & arLinearVelocity);
    bool QOn() const;
    void SetOn(const TESObjectREFR & arReference, const bool aOn);
    bool QReverse() const;
    void SetReverse(bool aReverse);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, ExtraInitActions & arActions);
    virtual void OnFinishLoadGame(TESObjectREFR & arReference);
    virtual unsigned int GetType() const;
    static const unsigned int TypeC;
protected:
    hkRefPtr<hknpLinearSurfaceVelocity> spSurfVel;  // 0x10
    BSFixedString Target;  // 0x18
    hkVector4f LinVelLS;  // 0x20
    bool On;  // 0x30
    bool Reverse;  // 0x31
};

}  // namespace BGSConveyorBelt
