#pragma once
#include "bspathfinding/bsnavmesh.h"
#include "shared/formcomponents/teschildcell.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BSTArrayHeapAllocator;
class NavMesh;
class NavMeshInfo;
class NiPoint3;
class NiTransform;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
struct BSFastNavmeshEdgeHandle;
struct BSTObjectArenaScrapAlloc;
struct FORM;
struct FORM_GROUP;
struct NavMeshWarningData;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual void Save();
    virtual bool SavesBefore(TESForm * apForm);
    virtual bool SavesBefore(FORM * apForm);
    virtual bool ProcessBeforeSave();
    NavMesh();
    virtual ~NavMesh();
    TESObjectCELL * GetParentCell() const;
    virtual TESObjectCELL * GetSaveParentCell() const;
    TESForm * GetParentSpace() const;
    virtual unsigned int QNavmeshID() const;
    bool CanChangeNavmesh();
    void OnNavmeshChanged();
    void OnNavmeshErrorDetected();
    void ClearNavMesh(bool abCheckOut, bool abForceCellViewUpdate);
    void DeleteTriangle(unsigned short aiTri);
    void DeleteDoorPortalFromTriangle(unsigned short apDoorRef);
    void DeleteDoorPortalFromTriangle(const TESObjectREFR * apDoorRef);
    void DeleteDoorPortalFromArray(unsigned int aiIndex);
    void SetNavMeshInfo(NavMeshInfo * apNavMeshInfo);
    bool UpdateNavMeshInfo();
    static float HavokPick(TESObjectCELL * apCell, const NiPoint3 & aPosition, const NiPoint3 & aDir);
    static void GetOverlappedNavmeshes(const NiPoint3 & arBoundsMin, const NiPoint3 & arBoundsMax, BSTObjectArena<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & arOUTOverlappingNavmeshesA);
    void CreateDoorConnectionsFromNavmesh();
    void LinkSingleTriangle(unsigned short aiTriIndex);
    void CleanUpPortals();
    void ClearTriangleLinks();
    void LinkAllTriangles();
    bool TryFixPortalEdgeIndices();
    void FloodFillTrianglesRecursive(unsigned short ausStartTriangle, BSTArray<unsigned short, BSTArrayHeapAllocator> * apReturnArray);
    void FloodFillTrianglesRecursive(unsigned short ausStartTriangle, BSScrapArray<unsigned short> * apReturnArray);
    static void FixPortalsFromTriangleRemoval(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & apNavmesh, unsigned short aTriIndex);
    static void FixPortalsFromNavMeshDeletion(NavMeshInfo * apNavmesh);
    static void FixPortalsFromNavMeshDeletion(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & apNavmesh);
    void SetParentCell(TESObjectCELL * apParentCell);
    virtual bool Load(TESFile * apFile);
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM * apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);
    virtual void InitItemImpl();
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void ForceSetFormID(unsigned int aiID);
    bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, NavMesh *& aspReturnNavMesh, unsigned short & arOtherTriangleIndex, int & arOtherEdgeIndex);
    bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & aspReturnNavMesh, unsigned short & arOtherTriangleIndex, int & arOtherEdgeIndex);
    void MakeCopy(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & spDestNavMesh) const;
    void MakeCopyForObstacle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & spDestNavMesh) const;
    void Transform(const NiTransform & aTransform);
    bool CheckNavMesh(bool abFix, BSTArray<NavMeshWarningData, BSTArrayHeapAllocator> * apWarningsA);
    static bool IsValidVertexLocation(const NiPoint3 & aLocation);
    void GetUnconnectedBorderEdges(bool abVerticalEdge, float afEdgeX, float afEdgeY, BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> * apReturnEdges);
    static bool CheckUnconnectedBorderEdges(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & aspMesh1, const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & aspMesh2, bool abVerticalEdge, bool abMinEdge, float afEdgeX, float afEdgeY);
    bool CheckNavMeshAgainstNeighbors();
    unsigned short AddNewTriangle(unsigned short ausVert1, unsigned short ausVert2, unsigned short ausVert3);
    bool CheckCollinear(unsigned short ausVertex1, unsigned short ausVertex2, unsigned short ausVertex3);
    void ClearCoverData(bool abGeneratedOnly);
};

struct NavMeshWarningData {
    NavMesh * GetNavMesh();
    NavMeshWarningData(NAV_WARNING_LEVEL aeLevel, NAV_WARNING_TYPE aeType, unsigned int aNavmeshID, unsigned short aiTriangle0, unsigned short aiTriangle1);
    NavMeshWarningData();
    ~NavMeshWarningData() {}
    static int SortByNavMeshAndTriangle(const NavMeshWarningData & apLeft, const NavMeshWarningData & apRight);
    unsigned int NavmeshID;  // 0x0
    unsigned short iTriangle0;  // 0x4
    unsigned short iTriangle1;  // 0x6
    NAV_WARNING_LEVEL eLevel;  // 0x8
    NAV_WARNING_TYPE eType;  // 0xc
};
