#pragma once
#include "bspathfinding/bspathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"

class BSPathingNumericIDVisitor;
class BSPathingSpace;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
class bhkWorld;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PathingCell : public BSPathingCell {
public:
    PathingCell(const PathingCellInfo & arInfo);
    PathingCell();
    virtual ~PathingCell();
    static unsigned int GetClassType();
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual void FixupNumericID(BSPathingNumericIDVisitor & arVisitor);
    TESForm * GetParentSpace() const;
    TESWorldSpace * GetWorldSpace() const;
    TESObjectCELL * GetInteriorCell() const;
    TESObjectCELL * GetExteriorCell() const;
    TESObjectCELL * GetCell() const;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & arspCell) const;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> & aspRetSpace) const;
    virtual bhkWorld * GetBhkWorld() const;
    virtual bool QValid() const;
    virtual bool QAttached() const;
    virtual bool QLoaded() const;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspOtherCell) const;
#ifdef BETAVERSION
    virtual void PrintCellName(char * apRetBuffer, unsigned int aiMaxSize) const;
#endif
    PathingCellInfo Info;  // 0x10
};
