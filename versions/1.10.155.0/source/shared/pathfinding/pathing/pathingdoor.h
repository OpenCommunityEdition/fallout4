#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglocation.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class PathingDoor : public BSPathingDoor {
public:
    PathingDoor(unsigned int aDoorID);
    PathingDoor();
    virtual ~PathingDoor();
    static unsigned int GetClassType();
    virtual unsigned int GetType() const;
    virtual unsigned int GetNumericID() const;
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual void FixupNumericID(BSPathingNumericIDVisitor & arVisitor);
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;
    virtual bool GetThisSideDoorLoc(BSPathingLocation & arRetLocation) const;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation & arRetLocation) const;
    virtual bool GetThisSideHeading(float & arfOutHeading) const;
    virtual bool GetOtherSideHeading(float & arfOutHeading) const;
    virtual float GetApproachDistance() const;
    virtual float GetAdditionalPathingCost() const;
    virtual bool GetOtherSideDoor(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspOutMatchingDoor) const;
    virtual bool IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspOtherDoor) const;
    virtual void PrintDebugText(char * apDebugText, int aiMaxSize) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;
private:
    unsigned int DoorID;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoor;  // 0x14
    BSPathingLocation ThisSideDoorLoc;  // 0x18
    BSPathingLocation OtherSideDoorLoc;  // 0x48
};
