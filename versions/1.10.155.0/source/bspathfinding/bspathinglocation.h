#pragma once
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class NiPoint2;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriLocation;
struct BSNavmeshTriLocation;
struct FindTriangleForLocationFilter;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3 & arLocation, const BSPathingLocation & apNavMeshInfo, FindTriangleForLocationFilter & ausTriangleIndex);
    BSPathingLocation(const NiPoint3 & arLocation, const BSPathingLocation & aspCell);
    BSPathingLocation(const NiPoint3 & arLocation, const BSNavmeshInfo * apNavMeshInfo, unsigned short ausTriangleIndex);
    BSPathingLocation(const NiPoint3 & arLocation, const BSNavmeshInfo * aspCell);
    BSPathingLocation(const NiPoint3 & arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell);
    BSPathingLocation(const BSFastNavmeshEdgeLocation & arLoc);
    BSPathingLocation(const BSFastNavmeshTriLocation & arLoc);
    BSPathingLocation(const BSNavmeshTriLocation & arLoc);
    BSPathingLocation(const BSPathingLocation & arLoc);
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation & operator=(const BSPathingLocation & arLoc);
    void SetNavMeshInfo(const BSNavmeshInfo * apNavMeshInfo);
    void SetLocation(const NiPoint3 & arLocation);
    void SetLocationSimple(const NiPoint3 & arLocation) {
        Location.x = arLocation.x;
        Location.y = arLocation.y;
        Location.z = arLocation.z;
    }
    void SetTriangleIndex(unsigned short aiTriIndex);
    void SetLocationAndCell(const NiPoint3 & arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell);
    bool GetNavMeshZRange(NiPoint2 & arOutTriangleRange) const;
    const NiPoint3 & GetLocation() const { return Location; }
    const BSNavmeshInfo * GetBestNavMeshInfo() const;
    bool GetNavMeshInfos(BSScrapArray<const BSNavmeshInfo *> & arRetInfos) const;
    BSNavmesh * GetNavMesh() const;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & arRetNavMesh) const;
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & arpRetNavMesh, unsigned short & arRetTriangle) const;
    bool GetNavMeshAndTriangle(BSNavmesh *& arpRetNavMesh, unsigned short & arRetTriangle) const;
    bool GetNavMeshTriLocation(BSNavmeshTriLocation & arRetLocation) const;
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation & arRetLocation) const;
    unsigned short GetTriangle() const { return usTriangle; }
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & GetCell() const;
    bool HasNavMeshData() const;
    bool HasNavMesh();
    const BSNavmeshInfo * QNavmeshInfo() const { return pNavMesh; }
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter & arFilter);
    bool ResolveNavMeshInfo();
    bool ForceResolveNavMeshInfo(FindTriangleForLocationFilter & arFilter);
    bool ForceResolveNavMeshInfo();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter & arFilter);
    bool ResolveToClosestNavmeshAndTriangle();
    bool ResolveNavMeshInfoOnly();
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter & arFilter);
    bool ResolveNavMeshLocation();
    bool QUnused() const { return (uiFlags & 0x2) > 0; }
    void SetUnused() { uiFlags |= 2; }
    void ClearUnused();
    bool QValid() const;
    bool GetIsValid() const;
    bool IsLoaded() const;
    bool IsAttached() const;
    void ClearTriangleData();
    void PrintDebugText(char * apBuffer, int aiMaxSize) const;
    bool IsValidLocation(float afRadius);
    float GetNavMeshHeightOffset();
    bool IsCloseTo(const BSPathingLocation & aOtherLoc, float afTolerance) const;
    bool IsWaterLocation(bool aResolveIfNoTriangleInfo);
    bool IsTraversable(const unsigned char aActorTraversalFlagsC);
    unsigned char QClientByte() const { return uiClientData; }
    unsigned char QClientByteMasked(unsigned char aucMask) const { return uiClientData & aucMask; }
    void SetClientByte(unsigned char aiB) { uiClientData = aiB; }
    void SetClientByteMasked(unsigned char aiB, unsigned char aucMask) { uiClientData = (~aucMask & uiClientData) | aiB; }
    void Read(BSPathingStreamRead & aStream);
    void Write(BSPathingStreamWrite & aStream) const;
private:
    void SetupData(const BSPathingLocation & arLocation, FindTriangleForLocationFilter & aspCell);
    void SetupData(const NiPoint3 & arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell);
    bool QAllMeshesReachable() const { return uiFlags & 1; }
    void SetAllMeshesReachable(int aiVal) {
        uiFlags &= ~0x1;
        uiFlags |= aiVal;
    }
    bool AreAllMeshesReachable() const;
    NiPoint3 Location;  // 0x0
    const BSNavmeshInfo * pNavMesh;  // 0x10
    const BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> * pNavMeshes;  // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;  // 0x20
    unsigned short usTriangle;  // 0x28
    unsigned char uiFlags;  // 0x2a
    unsigned char uiClientData;  // 0x2b
};
