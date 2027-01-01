#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSCompressedNavmeshBounds;
class BSNavmesh;
class BSNavmeshBounds;
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
struct BSNavmeshArrayLock;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

enum NAVMESHINFO_FLAGS {
    NAVMESHINFO_FLAG_BLOCKED = 2,
    NAVMESHINFO_FLAG_HASROAD = 4,
    NAVMESHINFO_FLAG_ONLYHASDOORPORTAL = 8,
    NAVMESHINFO_FLAG_DISABLED = 16,
    NAVMESHINFO_FLAG_HASBOUNDS = 32,
    NAVMESHINFO_FLAG_HAS_PRECOMPUTED_PATHS = 64,
    NAVMESHINFO_FLAG_TEMPORARY = 128,
};

class BSNavmeshInfo {
public:
    BSNavmeshInfo();
    ~BSNavmeshInfo();
    void Read(BSPathingStreamRead & arStream);
    void Write(BSPathingStreamWrite & arStream);
    void FixupNumericIDs(BSPathingNumericIDVisitor & arVisitor);
    unsigned int GetNavMeshID() const { return NavMeshID; }
    void SetNavMeshID(unsigned int);
    bool HasNavMesh() const { return pNavMesh != 0; }
    bool GetNavMesh(BSNavmesh *& aReturnNavMeshPtr) const;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aReturnNavMeshPtr) const;
    BSNavmesh * QNavMesh() const { return pNavMesh; }
    void SetNavMesh(BSNavmesh * apNavMesh);
    bool HasBounds() const { return pBounds != 0; }
    bool GetBounds(BSNavmeshBounds & arOutBounds) const;
    void SetBounds(BSNavmeshBounds * apBounds);
    float GetPreferredPercent() const { return fPreferredPercent; }
    void SetPreferredPercent(float afPercent) { fPreferredPercent = afPercent; }
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & QCell() const { return spCell; }
    bool IsLoaded() const;
    bool IsAttached() const;
    bool ContainsAdjacentMesh(unsigned int auiID) const {
        bool bFound = false;
        for (unsigned short i = 0; i < QAdjacentMeshCount() && !bFound; ++i)
            bFound = QAdjacentMesh(i) == auiID;
        return bFound;
    }
    unsigned short QAdjacentMeshCount() const { return usAdjacentMeshCount + AdjacentDynamicMeshesA.QSize(); }
    unsigned int QAdjacentMesh(const unsigned short aIndex) const;
    unsigned short QConnectedDoorCount() const;
    const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & QConnectedDoor(unsigned short auiIndex) const;
    bool IsPreferredByIndex(unsigned int auiIndex) const { return auiIndex >= usPreferredStartIndex; }
    bool HasPrefferedConnections() const;
    bool UnConnected() const { return usConnectedDoorCount == 0 && QAdjacentMeshCount() == 0; }
    void SetHasPrecomputedPaths(bool abSet) {
        if (abSet)
            uiFlags |= NAVMESHINFO_FLAG_HAS_PRECOMPUTED_PATHS;
        else
            uiFlags &= ~NAVMESHINFO_FLAG_HAS_PRECOMPUTED_PATHS;
    }
    bool QHasPrecomputedPaths() const;
    void SetIsTemporary(const bool abIsTemporary) {
        if (abIsTemporary)
            uiFlags |= NAVMESHINFO_FLAG_TEMPORARY;
        else
            uiFlags &= ~NAVMESHINFO_FLAG_TEMPORARY;
    }
    bool QIsTemporary() const { return (uiFlags & NAVMESHINFO_FLAG_TEMPORARY) != 0; }
    void AddAdjacentDynamicMesh(const unsigned int aNavmeshID);
    void RemoveAdjacentDynamicMesh(const unsigned int aNavmeshID);
    void RemoveAdjacentMeshByIndex(unsigned short auiIndex);
    void PrintDebugText(char * apBuffer, unsigned int auiMaxSize) const;
    unsigned int NavMeshID;  // 0x0
    NiPoint3 ApproxLocation;  // 0x4
protected:
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> * pConnectedDoorsA;  // 0x10
    unsigned int * pAdjacentMeshesA;  // 0x18
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;  // 0x20
    unsigned short usConnectedDoorCount;  // 0x38
    unsigned short usAdjacentMeshCount;  // 0x3a
    float fPreferredPercent;  // 0x3c
    BSNavmesh * pNavMesh;  // 0x40
    BSCompressedNavmeshBounds * pBounds;  // 0x48
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;  // 0x50
    unsigned short usPreferredStartIndex;  // 0x58
    unsigned char uiFlags;  // 0x5a
};

struct BSNavmeshArrayLock {
private:
    BSNavmeshArrayLock(const BSNavmeshArrayLock & arNavmeshes);
public:
    BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo *> & arNavmeshes);
private:
    const BSNavmeshArrayLock & operator=(const BSNavmeshArrayLock &);
    static const unsigned int uiDefaultArraySizeSC;
    BSTSmallArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, 32> Navmeshes;  // 0x0
};
