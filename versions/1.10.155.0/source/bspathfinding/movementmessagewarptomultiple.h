#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/movementmessage.h"

class BSPathingLocation;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class MovementMessageWarpToLocation;
class NiPoint3;

class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple();
    virtual ~MovementMessageWarpToMultiple();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    void Add(const BSPathingLocation & arLocation, const NiPoint3 & arEuler);
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
private:
    BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> LocationsA;  // 0x10
};
