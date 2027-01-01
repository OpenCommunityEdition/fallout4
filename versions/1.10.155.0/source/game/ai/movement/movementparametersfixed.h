#pragma once
#include "bscore/bscrc32.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementparameters.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
template <int T, int U> class BSUntypedPointerHandle;

class MovementParametersFixed : public IMovementParameters {
public:
    MovementParametersFixed(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const float afMaxSpeedC, const float afAccelerationC, const float afDecelerationC, const NiPoint3 & arMaxRotationSpeedMultC, const float afAngleAccelerationC);
    MovementParametersFixed();
    virtual ~MovementParametersFixed();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual void GetRotationSpeedMult(NiPoint3 & arOutMaxRotationSpeed) const;
    virtual float GetAngleAcceleration() const;
    void SetActorHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void SetParameters(const float, const float, const float, const NiPoint3 &, const float);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int icrc = 0;
        if (!icrc)
            BSCRC32::GenerateCRC(icrc, "MovementParametersFixed");
        return icrc;
    }
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    NiPoint3 MaxRotationSpeedMult;  // 0x10
    float fMaxSpeed;  // 0x1c
    float fAcceleration;  // 0x20
    float fDeceleration;  // 0x24
    float fAngleAcceleration;  // 0x28
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x2c
};
