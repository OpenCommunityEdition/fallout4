#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"

class BSNavmeshInfo;
class BSNavmeshInfoMap;
class BSPathingDoor;
class BSTArrayHeapAllocator;
class NiPoint3;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;

class BSNavmeshInfoMap : public BSTSingletonExplicit<BSNavmeshInfoMap> {
public:
    struct IVisitor {
        virtual ~IVisitor() {}
        virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo &) = 0;
    };
    struct IRecursiveVisitor {
        virtual ~IRecursiveVisitor() {}
        virtual BSContainer::ForEachResult TraversePortal(const BSNavmeshInfo &, const BSNavmeshInfo &, bool) = 0;
        virtual BSContainer::ForEachResult TraverseDoor(const BSNavmeshInfo &, const BSPathingDoor &, const BSPathingDoor &, const BSNavmeshInfo &) = 0;
    };
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo * GetNavMeshInfoFixID(unsigned int) = 0;
    virtual BSNavmeshInfo * GetNavmeshInfo(unsigned int) = 0;
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *) = 0;
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo *, BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *) = 0;
    virtual void ForEach(BSNavmeshInfoMap::IVisitor &) = 0;
    BSNavmeshInfoMap();
    void TraverseConnectedNavmeshInfos(const BSNavmeshInfo & arStartInfo, BSNavmeshInfoMap::IRecursiveVisitor & arVisitor);
    void FindPreferredConnectedNavmeshInfosFromPoint(const BSNavmeshInfo & arStartInfo, const NiPoint3 & arCenter, float afRadius, BSScrapArray<const BSNavmeshInfo *> & arOutInfos);
};
