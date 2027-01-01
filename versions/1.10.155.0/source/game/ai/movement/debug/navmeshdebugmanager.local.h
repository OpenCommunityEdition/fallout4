#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSNavmeshInfo;
class BSPathingDoor;
class NiNode;
class TESWorldSpace;
struct BSTObjectArenaScrapAlloc;

namespace {

class Connection {
public:
    Connection(const Connection &);
    Connection(const BSNavmeshInfo &, const BSNavmeshInfo &, bool);
    const BSNavmeshInfo *QSourceInfo() const;
    const BSNavmeshInfo *QDestInfo() const;
private:
    const Connection &operator=(const Connection &);
public:
    bool bTwoWayConnection;
private:
    const BSNavmeshInfo *pSourceInfo;
    const BSNavmeshInfo *pDestInfo;
};

class DoorConnection : public Connection {
public:
    DoorConnection(const DoorConnection &);
    DoorConnection(const BSNavmeshInfo &, const BSPathingDoor &, const BSPathingDoor &, const BSNavmeshInfo &, bool);
    const BSTSmartPointer<const BSPathingDoor> &QSourceDoor() const;
    const BSTSmartPointer<const BSPathingDoor> &QDestDoor() const;
private:
    const DoorConnection &operator=(const DoorConnection &);
    BSTSmartPointer<const BSPathingDoor> spSourceDoor;
    BSTSmartPointer<const BSPathingDoor> spDestDoor;
};

struct NavmeshInfoCollection {
    BSTObjectArena<const BSNavmeshInfo *, BSTObjectArenaScrapAlloc, 32> NavmeshInfos;
    BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32> PortalConnections;
    BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32> DoorConnections;
};

struct FindConnectedNavmeshInfosVisitor : public BSNavmeshInfoMap::IRecursiveVisitor {
private:
    FindConnectedNavmeshInfosVisitor(const FindConnectedNavmeshInfosVisitor &);
public:
    FindConnectedNavmeshInfosVisitor(BSTScrapHashMap<const BSNavmeshInfo *, unsigned int> &, NavmeshInfoCollection &, unsigned int);
    virtual BSContainer::ForEachResult TraversePortal(const BSNavmeshInfo &, const BSNavmeshInfo &, bool);
    virtual BSContainer::ForEachResult TraverseDoor(const BSNavmeshInfo &, const BSPathingDoor &, const BSPathingDoor &, const BSNavmeshInfo &);
private:
    const FindConnectedNavmeshInfosVisitor &operator=(const FindConnectedNavmeshInfosVisitor &);
    BSTScrapHashMap<const BSNavmeshInfo *, unsigned int> &rAllInfosAndGroupMap;
    NavmeshInfoCollection &rCollection;
    unsigned int uiCurrentGroupID;
};

struct BuildNavmeshInfoCollections : public BSNavmeshInfoMap::IVisitor {
private:
    BuildNavmeshInfoCollections(const BuildNavmeshInfoCollections &);
public:
    BuildNavmeshInfoCollections(BSScrapArray<NavmeshInfoCollection> &);
    virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo &);
private:
    const BuildNavmeshInfoCollections &operator=(const BuildNavmeshInfoCollections &);
    BSTScrapHashMap<const BSNavmeshInfo *, unsigned int> AllInfosAndGroupMap;
    BSScrapArray<NavmeshInfoCollection> &rCollections;
};

struct IsNavmeshInfoDisplayable {
    IsNavmeshInfoDisplayable(const TESWorldSpace *);
    bool operator()(const BSNavmeshInfo &);
private:
    const TESWorldSpace *pWorldSpace;
};

}  // namespace

class NavmeshDebugManagerImpl {
public:
    NavmeshDebugManagerImpl();
    ~NavmeshDebugManagerImpl();
    void CreateOverlay();
    void RemoveOverlay();
    void UpdateOverlay();
    bool QOverlayShown() const;
private:
    NiPointer<NiNode> spDebugGeometry;
};
