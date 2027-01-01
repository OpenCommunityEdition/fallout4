#pragma once
#include "bscore/bsscraparray.h"

template <class T> class BSScrapArray;
namespace BSDismember { class FindLoopFunctor; struct ConnectedTRI; struct MeatCapData; }

namespace BSDismember {

struct SortedBoneData {
    unsigned char ucIndex;  // 0x0
    float fAveragedWeight;  // 0x4
};

struct ConnectedTRI {
    ConnectedTRI(unsigned __int64 auiTriID);
    ~ConnectedTRI();
    unsigned __int64 uiMyTriID;  // 0x0
    BSScrapArray<unsigned int> EdgeIndex;  // 0x8
    bool bVisited;  // 0x28
};

class FindLoopFunctor {
public:
    FindLoopFunctor(BSScrapArray<BSDismember::ConnectedTRI> & arConnectivityA, BSDismember::MeatCapData * apMeatCapData);
    bool FindLoop(unsigned __int64 aTriID);
    unsigned int QConnected() const;
private:
    BSDismember::FindLoopFunctor & operator=(const BSDismember::FindLoopFunctor &);
    BSScrapArray<BSDismember::ConnectedTRI> & rConnectivityA;  // 0x0
    BSDismember::MeatCapData * pMeatCapData;  // 0x8
    unsigned __int64 LastTri;  // 0x10
    unsigned int Connected;  // 0x18
    bool bLoopFound;  // 0x1c
};

}  // namespace BSDismember
