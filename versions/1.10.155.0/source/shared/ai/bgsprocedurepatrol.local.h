#pragma once
#include "bscore/bscoretypes.h"

class BSPathingLocation;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

struct BuildPathingLocationArrayFromRefs {
private:
    BuildPathingLocationArrayFromRefs(const BuildPathingLocationArrayFromRefs &);
public:
    BuildPathingLocationArrayFromRefs(BSScrapArray<BSPathingLocation> &);
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
private:
    BuildPathingLocationArrayFromRefs & operator=(const BuildPathingLocationArrayFromRefs &);
    BSScrapArray<BSPathingLocation> & rLocationsA;  // 0x0
};

}  // namespace
