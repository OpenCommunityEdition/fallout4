#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/imovementparameters.h"

class BSNavmesh;
class BSPathingLOSGrid;
class BSPathingLOSGridCell;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class NiPoint3;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();
    virtual void Read(BSPathingStreamRead & aStream);
    virtual void Write(BSPathingStreamWrite & aStream) const;
    BSPathingLOSGridMap();
    void Initialize(const BSPathingLocation & arCenter, float afRadius);
    void Clear();
    void ClearSeen();
    void CopyTo(BSPathingLOSGridMap & arCopy) const;
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> & aspLOSMap);
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> & aspLOSMap);
    float GetSeenPercent() const { return fPercentSeen; }
    void SetSightRadius(float afSightRadius) { fSightRadius = afSightRadius; }
    bool IsValid() { return 0.0f < fRadius; }
    const BSPathingLocation & GetCenter() const;
    NiPoint3 GetCenterPoint() const { return Center.GetLocation(); }
    float GetRadius() const { return fRadius; }
    float GetSightRadius() const { return fSightRadius; }
    bool IsLocationSeen(const BSPathingLocation & arLocation) const;
    bool SetLocationSeen(const BSPathingLocation & arLocation, bool abSeen);
    void IncRef() { BSAtomicIncrement(iRefCount); }
    unsigned int DecRef() { return BSAtomicDecrement(iRefCount); }
protected:
    bool Setup(const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & aNavMeshes);
    BSTHashMap<unsigned int, BSPathingLOSGrid *, BSTDefaultScatterTable> NavMeshToLOSGridMap;  // 0x8
    float fPercentSeen;  // 0x38
    BSPathingLocation Center;  // 0x40
    float fRadius;  // 0x70
    float fSightRadius;  // 0x74
    BSReadWriteLock Lock;  // 0x78
    unsigned int iRefCount;  // 0x80
};

class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    virtual void Read(BSPathingStreamRead & aStream);
    virtual void Write(BSPathingStreamWrite & aStream) const;
    BSPathingLOSGrid(BSNavmeshInfo * aspNavMesh);
    BSPathingLOSGrid(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspNavMesh) :
        pNavMeshInfo(0) {
        Setup(aspNavMesh);
    }
    BSPathingLOSGrid() : pNavMeshInfo(0) {}
    void Setup(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & apNavMeshInfo);
    void Setup(BSNavmeshInfo * apNavMeshInfo);
    void CopyTo(BSPathingLOSGrid & arCopy) const;
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> & aspLOSMap);
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> & aspLOSMap);
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & spRetNavMesh) const {
        if (!pNavMeshInfo)
            return false;
        return pNavMeshInfo->GetNavMesh(spRetNavMesh);
    }
    bool IsLocationSeen(const BSPathingLocation & arLocation) const;
    bool SetLocationSeen(const BSPathingLocation & arLocation, bool abSeen);
private:
    BSTArray<BSPathingLOSGridCell *, BSTArrayHeapAllocator> LOSGridCells;  // 0x8
    BSNavmeshInfo * pNavMeshInfo;  // 0x20
};

class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell() {}
    virtual void Read(BSPathingStreamRead & aStream);
    virtual void Write(BSPathingStreamWrite & aStream) const;
    BSPathingLOSGridCell(BSNavmeshInfo * apNavMeshInfo, unsigned int aiGridIndex);
    BSPathingLOSGridCell() {
        bAllSeen = false;
        pNavMeshInfo = 0;
        iNavMeshGridCellIndex = 0xFFFFFFFF;
    }
    void Setup(BSNavmeshInfo * apNavMeshInfo, unsigned int aiGridIndex);
    void CopyTo(BSPathingLOSGridCell & arCopy) const;
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> & aspLOSMap);
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> & aspLOSMap);
    bool GetAllSeen();
    void SetNavMeshInfo(BSNavmeshInfo *);
    bool IsLocationSeen(const BSPathingLocation & arLocation) const;
    bool SetLocationSeen(const BSPathingLocation & arLocation, bool abSeen);
private:
    bool bAllSeen;  // 0x8
    BSTArray<char, BSTArrayHeapAllocator> SeenTriangleList;  // 0x10
    BSNavmeshInfo * pNavMeshInfo;  // 0x28
    unsigned int iNavMeshGridCellIndex;  // 0x30
};

// The grids and cells belong to the map: reading makes new ones.
namespace BSPathingStream {

template <>
struct Trait<BSPathingLOSGridCell *> {
    static bool Write(BSPathingStreamWrite &arStream, const BSPathingLOSGridCell *apVal) {
        apVal->Write(arStream);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, BSPathingLOSGridCell *&arpVal) {
        arpVal = new BSPathingLOSGridCell();
        arpVal->Read(arStream);
        return true;
    }

    static BSPathingLOSGridCell *GetDefault() { return nullptr; }
};

template <>
struct Trait<BSPathingLOSGrid *> {
    static bool Write(BSPathingStreamWrite &arStream, const BSPathingLOSGrid *apVal) {
        apVal->Write(arStream);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, BSPathingLOSGrid *&arpVal) {
        arpVal = new BSPathingLOSGrid();
        arpVal->Read(arStream);
        return true;
    }

    static BSPathingLOSGrid *GetDefault() { return nullptr; }
};

}  // namespace BSPathingStream
