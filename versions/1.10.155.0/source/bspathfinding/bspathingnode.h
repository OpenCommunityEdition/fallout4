#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingCell;
class BSPathingDoor;
class BSPathingNode;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IDebugText;
class MovementMessage;
class NiNode;
struct BSPathingSplineKey;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingNode {
public:
    BSPathingNode(const BSPathingLocation & arLocation, const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & aspDoor, const NiPoint3 & arTangent = NiPoint3::ZERO);
    BSPathingNode(const BSPathingLocation & arLocation, const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor, const NiPoint3 & arTangent);
    BSPathingNode(const BSPathingLocation & arLocation, const NiPoint3 & arTangent = NiPoint3::ZERO);
    BSPathingNode(const BSPathingNode & arNode);
    BSPathingNode();
    ~BSPathingNode();
    void Read(BSPathingStreamRead & arStream);
    void Write(BSPathingStreamWrite & arStream) const;
    BSPathingNode * Copy() const;
    const BSPathingLocation & GetLocation() const { return Location; }
    void SetLocation(const BSPathingLocation & arLocation) { Location = arLocation; }
    const NiPoint3 & GetTangent() const { return Tangent; }
    void GetSplineKey(BSPathingSplineKey &) const;
    void CreateDrawNode(NiPointer<NiNode> &);
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & GetCell() const { return Location.GetCell(); }
    void SetTangent(const NiPoint3 & arTangent) { Tangent = arTangent; }
    void SetActionAtNode(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & aspActionAtNode);
    bool IsTeleportDoorNode() const;
    bool HasActionAtNode() const;
    void SetTeleportDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor);
    void SetTransitionFlag(bool abFlag) {
        if (abFlag)
            Location.SetClientByte(Location.QClientByte() | 4);
        else
            Location.SetClientByte(Location.QClientByte() & ~4);
    }
    bool IsTransitionNode() const;
    void SetUnderwaterFlag(bool abFlag) {
        if (abFlag)
            Location.SetClientByte(Location.QClientByte() | 0x10);
        else
            Location.SetClientByte(Location.QClientByte() & ~0x10);
    }
    bool IsUnderwaterNode() const { return ((Location.QClientByte() >> 4) & 1) != 0; }
    void SetWaypointNode(bool abFlag) {
        if (abFlag)
            Location.SetClientByte(Location.QClientByte() | 8);
        else
            Location.SetClientByte(Location.QClientByte() & ~8);
    }
    bool IsWaypointNode() const;
    const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & GetActionAtNode() const { return spActionAtNode; }
    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & aspRetAction) const;
    void PrintDebugText(IDebugText * apDebugText);
private:
    BSPathingLocation Location;  // 0x0
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;  // 0x30
    NiPoint3 Tangent;  // 0x38
};
