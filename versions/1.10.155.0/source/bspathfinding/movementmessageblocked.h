#pragma once
#include "bspathfinding/movementmessage.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementMessageBlocked : public MovementMessage {
public:
    MovementMessageBlocked();
    virtual ~MovementMessageBlocked();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
};
