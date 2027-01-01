#pragma once
#include <xmmintrin.h>

class BSLeafAnimNode;
class BSTreeManager;
class BSTreeNode;
class DoSortTrees;
class NiAVObject;
class NiCamera;
struct UpdateSkinnedTreeAnimationsFunctor;
struct UpdateTreeAnimationsFunctor;

struct UpdateSkinnedTreeAnimationsFunctor {
    UpdateSkinnedTreeAnimationsFunctor(float afTime, unsigned int & auiNumTreesUpdated);
    ~UpdateSkinnedTreeAnimationsFunctor();
    void operator()(BSTreeNode * apTreeNode);
private:
    const UpdateSkinnedTreeAnimationsFunctor & operator=(const UpdateSkinnedTreeAnimationsFunctor &);
    float fUpdateTime;  // 0x0
    unsigned int & uiNumTreesUpdated;  // 0x8
    BSTreeManager & rManager;  // 0x10
};

struct UpdateTreeAnimationsFunctor {
    UpdateTreeAnimationsFunctor(float afTime, unsigned int & auiNumTreesUpdated, const NiCamera * apCamera);
    ~UpdateTreeAnimationsFunctor();
    void operator()(BSLeafAnimNode * apLeafAnimNode);
private:
    const UpdateTreeAnimationsFunctor & operator=(const UpdateTreeAnimationsFunctor &);
    void InitCamV(const NiCamera * apCamera);
    void SetDistance(BSLeafAnimNode * apLeafAnimNode) const;
    __m128 CamV;  // 0x0
    float fUpdateTime;  // 0x10
    unsigned int & uiNumTreesUpdated;  // 0x18
    BSTreeManager & rManager;  // 0x20
};

class DoSortTrees {
public:
    DoSortTrees();
    int operator()(NiAVObject * apOp1, NiAVObject * apOp2) const;
private:
    DoSortTrees & operator=(const DoSortTrees &);
};
