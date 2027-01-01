#pragma once
#include "bspathfinding/movementmessage.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementMessageFreezeDirection : public MovementMessage {
public:
    enum FreezeMessageType {
        MMFD_INVALID = -1,
        MMFD_FREEZE,
        MMFD_BLEND,
        MMFD_MOVESTOP,
        MMFD_DEPRECATED_1,
        MMFD_MOVESTART,
    };
    MovementMessageFreezeDirection(MovementMessageFreezeDirection::FreezeMessageType aeFreeze, float afDirection);
    MovementMessageFreezeDirection();
    virtual ~MovementMessageFreezeDirection();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    MovementMessageFreezeDirection::FreezeMessageType eFreeze;  // 0x10
    float fDirection;  // 0x14
};
