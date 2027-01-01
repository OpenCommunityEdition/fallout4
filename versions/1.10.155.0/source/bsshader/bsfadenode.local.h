#pragma once
#include "bsshader/bsfadenode.h"

class BSTArrayHeapAllocator;
class NiAVObject;
template <class T, class U> class BSTArray;

class DoBuildGeomArray {
public:
    enum STATES {
        ORDEREDNODE = 1,
        CULLED,
    };
    DoBuildGeomArray(BSFadeNode * apFadeNode, BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator> * apGeomArray);
    void Recurse(NiAVObject * apAVObject, unsigned int aStates);
private:
    BSFadeNode * pTopFadeNode;  // 0x0
    BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator> * pGeomArray;  // 0x8
    unsigned int uiSize;  // 0x10
    bool bOpenGroupedAlpha;  // 0x14
    bool bFirstGroupedAlpha;  // 0x15
    bool bNoSortGrouped;  // 0x16
};
