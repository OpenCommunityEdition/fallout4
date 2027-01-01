#pragma once
#include "bspathfinding/bspathingspace.h"

class NiPoint3;
class TESObjectCELL;
class TESWorldSpace;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PathingSpace : public BSPathingSpace {
public:
    enum PATHING_SPACE_TYPE {
        PATHING_SPACE_TYPE_INVALID = -1,
        PATHING_SPACE_TYPE_CELL,
        PATHING_SPACE_TYPE_WORLDSPACE,
    };
    PathingSpace(TESWorldSpace * apWorldSpace, TESObjectCELL * apCell);
    PathingSpace();
    virtual ~PathingSpace();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> & aspSpace) const;
    virtual bool GetFlightMaximumHeightAtPosition(const NiPoint3 & arPos, float afRadius, float & arfHeight) const;
    TESWorldSpace *QWorldSpace() const { return eType == PATHING_SPACE_TYPE_WORLDSPACE ? pWorldSpace : 0; }
    TESObjectCELL * QInteriorCell() const;
private:
    union {
        TESWorldSpace * pWorldSpace;  // 0x10
        TESObjectCELL * pInteriorCell;  // 0x10
    };
    PathingSpace::PATHING_SPACE_TYPE eType;  // 0x18
};
