#pragma once

class NiPoint3;
struct BSFastNavmeshEdgeLocation;
struct IPathSmootherRayCast;

struct IPathSmootherRayCast {
    virtual ~IPathSmootherRayCast();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const NiPoint3 &, BSFastNavmeshEdgeLocation &, float &) = 0;
private:
    IPathSmootherRayCast(const IPathSmootherRayCast &);
public:
    IPathSmootherRayCast() {}
private:
    const IPathSmootherRayCast & operator=(const IPathSmootherRayCast &);
};
