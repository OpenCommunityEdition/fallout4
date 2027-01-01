#pragma once
#include "bspathfinding/bsnavmeshdef.h"

class BSPathingNode;
class NiPoint3;
struct AngleSinCos;
struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherPOV;
template <class T> class BSScrapArray;

namespace {

template <class T>
struct NodeAndTangentFunctor {
private:
    NodeAndTangentFunctor(const NodeAndTangentFunctor<T> &);
public:
    NodeAndTangentFunctor(BSScrapArray<BSPathingNode> &arOutNodes, T &arModifyFunctor) : rModifyFunctor(arModifyFunctor), rOutNodes(arOutNodes) {}
    bool operator()(const AngleSinCos &, ANGLE_DIRECTION, const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &) const;
private:
    const NodeAndTangentFunctor<T> & operator=(const NodeAndTangentFunctor<T> &);
    T &rModifyFunctor;
    BSScrapArray<BSPathingNode> & rOutNodes;
};

struct GroundNodeAndTangentModifyFunctor {
    bool operator()(BSPathingNode &) const;
};

struct WaterNodeAndTangentModifyFunctor {
private:
    WaterNodeAndTangentModifyFunctor(const WaterNodeAndTangentModifyFunctor &);
public:
    WaterNodeAndTangentModifyFunctor(const NiPoint3 &, const NiPoint3 &);
    bool operator()(BSPathingNode &) const;
private:
    const WaterNodeAndTangentModifyFunctor & operator=(const WaterNodeAndTangentModifyFunctor &);
    const NiPoint3 & rPointOnPlane;  // 0x0
    const NiPoint3 & rPlaneNormal;  // 0x8
};

}  // namespace
