#pragma once
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSNavmeshClosedDoorInfo;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshTriangleEdgePortal;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct BSNavmeshTriangleEdgePortal {
    BSNavmeshTriangleEdgePortal(const BSNavmeshTriangleEdgePortal & arPortal) :
        OtherMeshID(arPortal.OtherMeshID),
        sTriangle(arPortal.sTriangle),
        EdgeIndex(arPortal.EdgeIndex) {
    }
    BSNavmeshTriangleEdgePortal() : OtherMeshID(0), sTriangle(0xFFFF), EdgeIndex(3) {}
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void FixupNumericID(BSPathingNumericIDVisitor & arVisitor);
    void SetInvalid();
    bool IsValid() const;
    BSNavmeshTriangleEdgePortal & operator=(const BSNavmeshTriangleEdgePortal & arPortal) {
        OtherMeshID = arPortal.OtherMeshID;
        sTriangle = arPortal.sTriangle;
        EdgeIndex = arPortal.EdgeIndex;
        return *this;
    }
    bool operator==(const BSNavmeshTriangleEdgePortal &) const;
    bool operator!=(const BSNavmeshTriangleEdgePortal &) const;
    unsigned int OtherMeshID;  // 0x0
    unsigned short sTriangle;  // 0x4
    unsigned char EdgeIndex;  // 0x6
};

struct BSNavmeshTriangleDoorPortal {
    BSNavmeshTriangleDoorPortal(const BSNavmeshTriangleDoorPortal & arPortal) :
        spDoor(arPortal.spDoor), iOwningTriangleIndex(arPortal.iOwningTriangleIndex) {}
    BSNavmeshTriangleDoorPortal() : iOwningTriangleIndex(0xFFFF) {}
    ~BSNavmeshTriangleDoorPortal() {}
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void FixupNumericID(BSPathingNumericIDVisitor & arVisitor);
    void SetInvalid();
    bool IsValid() const;
    BSNavmeshTriangleDoorPortal & operator=(const BSNavmeshTriangleDoorPortal & arPortal);
    bool operator==(const BSNavmeshTriangleDoorPortal &) const;
    bool operator!=(const BSNavmeshTriangleDoorPortal &) const;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;  // 0x0
    unsigned short iOwningTriangleIndex;  // 0x8
};

struct BSNavmeshClosedDoorInfo {
    BSNavmeshClosedDoorInfo(const BSNavmeshClosedDoorInfo & arPortal) : spDoor(arPortal.spDoor), iTriangleIndex(arPortal.iTriangleIndex) {}
    BSNavmeshClosedDoorInfo() : iTriangleIndex(0xFFFF) {}
    ~BSNavmeshClosedDoorInfo() {}
    BSNavmeshClosedDoorInfo & operator=(const BSNavmeshClosedDoorInfo & arPortal);
    bool operator==(const BSNavmeshClosedDoorInfo & arPortal) const;
    bool operator!=(const BSNavmeshClosedDoorInfo &) const;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;  // 0x0
    unsigned short iTriangleIndex;  // 0x8
};
