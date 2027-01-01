#include "bscore/bsscraparray.h"
#include "shared/tempeffects/bsdismemberutils.local.h"

namespace BSDismember {

FindLoopFunctor::FindLoopFunctor(BSScrapArray<ConnectedTRI> &arConnectivityA, MeatCapData *apMeatCapData) : rConnectivityA(arConnectivityA), pMeatCapData(apMeatCapData), LastTri(0xFFFFFFFF), Connected(0), bLoopFound(false) {}

}  // namespace BSDismember
