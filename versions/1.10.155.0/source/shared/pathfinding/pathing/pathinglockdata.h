#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathinglockdata.h"
#include "shared/tesforms/objects/doorlock.h"

class Actor;
class BSPathingDoor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class PathingLockData : public BSPathingLockData {
public:
    virtual BSPathingLockData * Copy() const;
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abRespectMinUse);
    PathingLockData();
    virtual ~PathingLockData();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor, float & arRetCost, bool & arRetCommandMode) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor, float & arRetCost) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor) const;
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual void PrintActorName(char * apReturnBuffer, unsigned int aiMaxBufferSize) const;
#endif
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x10
    ActorLockData LockData;  // 0x18
    bool bRespectMinUse;  // 0x40
};
