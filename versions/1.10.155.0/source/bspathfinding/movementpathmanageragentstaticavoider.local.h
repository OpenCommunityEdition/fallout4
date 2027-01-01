#pragma once
#include "bscore/bscoretypes.h"

class NiPoint3;
struct MovementErrorFrame;
template <class T> class BSScrapArray;

namespace {

struct PredictedLocationVisitor {
private:
    PredictedLocationVisitor(const PredictedLocationVisitor &);
public:
    PredictedLocationVisitor(BSScrapArray<NiPoint3> &);
    BSContainer::ForEachResult operator()(const MovementErrorFrame &);
private:
    const PredictedLocationVisitor & operator=(const PredictedLocationVisitor &);
    BSScrapArray<NiPoint3> & rRetLocations;  // 0x0
};

}  // namespace
