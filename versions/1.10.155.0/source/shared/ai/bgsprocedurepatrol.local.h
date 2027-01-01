#pragma once
#include "bscore/bscoretypes.h"

class BSPathingLocation;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct BuildPathingLocationArrayFromRefs {
private:
    BuildPathingLocationArrayFromRefs(const `anonymous-namespace'::BuildPathingLocationArrayFromRefs &);
public:
    BuildPathingLocationArrayFromRefs(BSScrapArray<BSPathingLocation> &);
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
private:
    `anonymous-namespace'::BuildPathingLocationArrayFromRefs & operator=(const `anonymous-namespace'::BuildPathingLocationArrayFromRefs &);
    BSScrapArray<BSPathingLocation> & rLocationsA;  // 0x0
};

}  // namespace `anonymous-namespace'
