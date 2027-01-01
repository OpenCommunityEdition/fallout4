#pragma once
#include "bspathfinding/bsnavmeshdef.h"

class BSPathingNode;
class NiPoint3;
struct AngleSinCos;
struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherPOV;
template <class T> class BSScrapArray;

namespace `anonymous-namespace' {

template <class T>
struct NodeAndTangentFunctor {
private:
    NodeAndTangentFunctor(const `anonymous-namespace'::NodeAndTangentFunctor<T> &);
    // TODO NodeAndTangentFunctor: void NodeAndTangentFunctor(BSScrapArray<BSPathingNode> &, DEPENDENT &)
public:
    bool operator()(const AngleSinCos &, ANGLE_DIRECTION, const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &) const;
private:
    const `anonymous-namespace'::NodeAndTangentFunctor<T> & operator=(const `anonymous-namespace'::NodeAndTangentFunctor<T> &);
    // TODO rModifyFunctor: its type differs between instantiations, such as ?
    BSScrapArray<BSPathingNode> & rOutNodes;
};

struct GroundNodeAndTangentModifyFunctor {
    bool operator()(BSPathingNode &) const;
};

struct WaterNodeAndTangentModifyFunctor {
private:
    WaterNodeAndTangentModifyFunctor(const `anonymous-namespace'::WaterNodeAndTangentModifyFunctor &);
public:
    WaterNodeAndTangentModifyFunctor(const NiPoint3 &, const NiPoint3 &);
    bool operator()(BSPathingNode &) const;
private:
    const `anonymous-namespace'::WaterNodeAndTangentModifyFunctor & operator=(const `anonymous-namespace'::WaterNodeAndTangentModifyFunctor &);
    const NiPoint3 & rPointOnPlane;  // 0x0
    const NiPoint3 & rPlaneNormal;  // 0x8
};

}  // namespace `anonymous-namespace'
