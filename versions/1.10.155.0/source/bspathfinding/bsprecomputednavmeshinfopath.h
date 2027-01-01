#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSNavmeshInfo;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPrecomputedNavmeshInfoPathMap;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;

class BSPrecomputedNavmeshInfoPathMap : public BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap> {
public:
    struct INavmeshInfoVisitor {
        virtual ~INavmeshInfoVisitor();
        virtual BSContainer::ForEachResult operator()(const BSNavmeshInfo *) = 0;
    };
    BSPrecomputedNavmeshInfoPathMap();
    ~BSPrecomputedNavmeshInfoPathMap();
    void PrecomputePaths(const BSScrapArray<const BSNavmeshInfo *> & arInfos);
    void ClearPrecomputedPaths();
private:
    const BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPrecomputedPath(unsigned int apStart, unsigned int apGoal) const;
public:
    const BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPrecomputedPath(const BSNavmeshInfo * apStart, const BSNavmeshInfo * apGoal) const;
    void ForEachNavmeshInfo(BSPrecomputedNavmeshInfoPathMap::INavmeshInfoVisitor & arVisitor) const;
    void Write(BSPathingStreamWrite & arStream);
    void Read(BSPathingStreamRead & arStream);
private:
    bool Invariant() const;
    unsigned int GetPrecomputedPathIndex(unsigned int auiStartIndex, unsigned int auiGoalIndex) const;
    BSTArray<BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> *, BSTArrayHeapAllocator> AllPaths;  // 0x0
    BSTHashMap<const BSNavmeshInfo *, unsigned int, BSTDefaultScatterTable> InfoToIndexMap;  // 0x18
};
