#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/movementmessage.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementMessageWarpToLocation : public MovementMessage {
public:
    MovementMessageWarpToLocation(const BSPathingLocation & arLocation, const NiPoint3 & arEulerAngles);
    MovementMessageWarpToLocation();
    virtual ~MovementMessageWarpToLocation();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
    const BSPathingLocation & QLocation() const { return Location; }
    const NiPoint3 & QEulerAngles() const { return EulerAngles; }
private:
    BSPathingLocation Location;  // 0x10
    NiPoint3 EulerAngles;  // 0x40
};
