#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"

class BSPathingSolution;
class NiPoint3A;

namespace {

struct CheckPathAgainstPolygonFunctor {
private:
    CheckPathAgainstPolygonFunctor(const CheckPathAgainstPolygonFunctor &);
public:
    CheckPathAgainstPolygonFunctor(const BSPathingSolution &, float, float, float);
    BSContainer::ForEachResult operator()(const NiPoint3A &, const NiPoint3A &);
    bool QIntersects() const;
private:
    CheckPathAgainstPolygonFunctor & operator=(const CheckPathAgainstPolygonFunctor &);
    BSScrapArray<NiPoint3A> Locations;  // 0x0
    const BSPathingSolution & rPath;  // 0x20
    bool bResult;  // 0x28
};

}  // namespace
