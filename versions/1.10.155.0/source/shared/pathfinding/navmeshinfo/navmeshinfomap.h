#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmeshinfo/precomputednavmeshinfopath.h"

class BSNavmeshInfo;
class BSPathingNumericIDVisitor;
class BSTArrayHeapAllocator;
class NavMeshInfo;
class TESFile;
class TESObjectCELL;
class TESWorldSpace;
template <class T, class U> struct BSTDefaultScatterTable;

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap {
public:
    typedef BSTHashMap<unsigned int, NavMeshInfo *, BSTDefaultScatterTable> InfoMapType;
    typedef BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> NavMeshInfoArray;
    typedef BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> WSMapType;
    NavMeshInfoMap();
    virtual ~NavMeshInfoMap();
    virtual bool Load(TESFile * apFile);
    virtual void SetAltered(bool abVal);
    virtual void InitItemImpl();
    void FixupNumericIDs(BSPathingNumericIDVisitor & arVisitor);
    virtual BSNavmeshInfo * GetNavMeshInfoFixID(unsigned int auiNavMeshID);
    bool GetNavmeshInfo(unsigned int auiNavMeshID, NavMeshInfo *& arOutNavMeshInfo);
    virtual BSNavmeshInfo * GetNavmeshInfo(unsigned int auiNavMeshID);
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * apReturnArray);
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo * apNavMeshInfo, BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * apReturnArray);
    virtual void ForEach(BSNavmeshInfoMap::IVisitor & arVisitor);
    void AddNavMeshInfo(NavMeshInfo * apNavMeshInfo);
    void RemoveNavMeshInfo(unsigned int auiNavMeshID);
    void DeleteNavMeshInfo(unsigned int auiNavMeshID);
    void OnNavmeshDeleted(unsigned int auiNavMeshID);
    void Clear();
    void CheckMap();
    bool CheckAllNavmeshBoundingBoxes();
    void ClearAllPrecomputedPathFlags();
    const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * FindNavMeshInfoForCell(TESObjectCELL * apCell);
    const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * FindNavMeshInfoForCellKey(TESWorldSpace * apWorldSpace, int aiCellKey);
    const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * FindNavMeshInfoForInteriorCell(TESObjectCELL * apCell);
private:
    void AddInfoToCellKeyMap(BSNavmeshInfo * apNavMeshInfo);
    void RemoveInfoFromCellKeyMap(BSNavmeshInfo * apNavMeshInfo);
public:
    bool bUpdateAll;  // 0x78
private:
    BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> StaleNavmeshInfos;  // 0x80
    BSTHashMap<unsigned int, NavMeshInfo *, BSTDefaultScatterTable> InfoMap;  // 0x98
    BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> CKNavMeshInfoMap;  // 0xc8
    BSReadWriteLock MapLock;  // 0xf8
    bool bInit;  // 0x100
};
