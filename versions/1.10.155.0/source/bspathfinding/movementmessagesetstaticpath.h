#pragma once
#include "bspathfinding/movementmessage.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementMessageSetStaticPath : public MovementMessage {
public:
    MovementMessageSetStaticPath(bool abStaticPath);
    MovementMessageSetStaticPath();
    virtual ~MovementMessageSetStaticPath();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    bool QStaticPath() const { return bStaticPath; }
protected:
    bool bStaticPath;  // 0x10
};
