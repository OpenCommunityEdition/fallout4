#pragma once
#include "bscore/bscoretypes.h"

class TESBoundObject;
class TESObjectREFR;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;

namespace {

struct FindRoadMarkersFunctor {
private:
    FindRoadMarkersFunctor(const FindRoadMarkersFunctor &);
public:
    FindRoadMarkersFunctor(BSTObjectArena<const TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &);
    BSContainer::ForEachResult operator()(TESObjectREFR *) const;
private:
    FindRoadMarkersFunctor & operator=(const FindRoadMarkersFunctor &);
    BSTObjectArena<const TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> & rOutArray;  // 0x0
    TESBoundObject * pRoadMarker;  // 0x8
};

}  // namespace
