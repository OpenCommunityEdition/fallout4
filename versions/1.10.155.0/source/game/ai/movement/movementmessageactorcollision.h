#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/movementmessage.h"

class Actor;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
template <int T, int U> class BSUntypedPointerHandle;

class MovementMessageActorCollision : public MovementMessage {
public:
    MovementMessageActorCollision(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOtherActor);
    MovementMessageActorCollision();
    virtual ~MovementMessageActorCollision();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QOtherActor() const { return hOtherActor; }
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOtherActor;  // 0x10
};
