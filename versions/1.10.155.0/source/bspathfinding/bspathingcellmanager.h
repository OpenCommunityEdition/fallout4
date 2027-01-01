#pragma once
#include "bscore/bstsingleton.h"

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingCellManager;
class BSPathingLocation;
class BSTArrayHeapAllocator;
class NiPoint3;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingCellManager : public BSTSingletonExplicit<BSPathingCellManager> {
public:
    virtual float GetExteriorCellWidth() const = 0;
    virtual bool GetPathingCell(const NiPoint3 &, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool IsCloseTo(const NiPoint3 &, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &, const NiPoint3 &, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &, float) = 0;
    virtual void FindPotentialNavmeshesForLocation(BSPathingLocation &, float, BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &) const = 0;
    virtual void FindPotentialNavmeshesForLocation(BSPathingLocation &, float, BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> &) const = 0;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation &, float, BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &) const = 0;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation &, float, BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> &) const = 0;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation &, float, BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> &) const = 0;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation &, float, BSScrapArray<const BSNavmeshInfo *> &) const = 0;
    virtual float GetWaterHeight(const BSPathingLocation &) const = 0;
    virtual ~BSPathingCellManager() {}
protected:
    BSPathingCellManager();
};
