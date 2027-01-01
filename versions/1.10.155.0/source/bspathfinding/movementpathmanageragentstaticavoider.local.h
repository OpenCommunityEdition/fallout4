#pragma once
#include "bscore/bscoretypes.h"

class NiPoint3;
struct MovementErrorFrame;
template <class T> class BSScrapArray;

namespace `anonymous-namespace' {

struct PredictedLocationVisitor {
private:
    PredictedLocationVisitor(const `anonymous-namespace'::PredictedLocationVisitor &);
public:
    PredictedLocationVisitor(BSScrapArray<NiPoint3> &);
    BSContainer::ForEachResult operator()(const MovementErrorFrame &);
private:
    const `anonymous-namespace'::PredictedLocationVisitor & operator=(const `anonymous-namespace'::PredictedLocationVisitor &);
    BSScrapArray<NiPoint3> & rRetLocations;  // 0x0
};

}  // namespace `anonymous-namespace'
