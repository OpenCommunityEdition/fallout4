#pragma once
#include "bspathfinding/imovementpathmanageragent.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementPathManagerAgentLoadedAreaMonitor : public MovementPathManagerAgent {
public:
    MovementPathManagerAgentLoadedAreaMonitor();
    virtual ~MovementPathManagerAgentLoadedAreaMonitor();
    virtual void Activate();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    virtual void ClearPath();
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
private:
    unsigned int MyID;  // 0x20
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x28
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x30
};
