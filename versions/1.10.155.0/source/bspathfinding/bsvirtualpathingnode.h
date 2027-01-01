#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
class IDebugText;
#endif

class BSNavmeshInfo;
class BSPathingDoor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSVirtualPathingNode;
class MovementMessage;
class NiNode;
class NiPoint3;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSVirtualPathingNode {
public:
    BSVirtualPathingNode(const BSPathingLocation & arLocation, unsigned char aspDoor);
    BSVirtualPathingNode(const NiPoint3 & arLocation, const BSNavmeshInfo * aspDoor);
    BSVirtualPathingNode(const BSNavmeshInfo * apNavMeshInfo, const NiPoint3 & arLocation, const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor);
    BSVirtualPathingNode(const BSPathingLocation & arLocation, const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor);
    BSVirtualPathingNode(const BSNavmeshInfo * arNode);
    BSVirtualPathingNode(const BSPathingLocation & arNode);
    BSVirtualPathingNode(const BSVirtualPathingNode & arNode);
    BSVirtualPathingNode();
    ~BSVirtualPathingNode();
    void Read(BSPathingStreamRead & arStream);
    void Write(BSPathingStreamWrite & arStream) const;
    BSVirtualPathingNode * Copy() const;
    void CreateDrawNode(NiPointer<NiNode> &);
    void SetLocation(BSPathingLocation & arLocation);
    BSPathingLocation & GetLocation() { return Location; }
    const BSPathingLocation & GetLocation() const { return Location; }
    void UpdateNode();
    bool IsVirtualTeleportDoorNode() const;
    bool HasActionAtNode() const { return Location.QClientByteMasked(0x4) != 0; }
    bool HasNavMesh() const { return Location.QClientByteMasked(0x1) != 0; }
    bool HasActualLocation() const { return Location.QClientByteMasked(0x2) != 0; }
    const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & GetActionAtNode() const { return spActionAtNode; }
    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & aspRetAction) const;
private:
    BSPathingLocation Location;  // 0x0
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;  // 0x30
#ifdef BETAVERSION
public:
    void PrintDebugText(IDebugText *apDebugText);
#endif
};
