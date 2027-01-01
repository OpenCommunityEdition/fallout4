// The inline functions and templates of headers that the original's compiler wrote out for BSCompanionAutodiscover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSocketError;
class __declspec(dllexport) BSCompanionAutodiscover;

#include "bscompanion/bscompanionautodiscover.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bssocketerror.h"

template BSTSingletonSDM<BSCompanionAutodiscover, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSCompanionAutodiscover, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>::~BSTSingletonSDMOpStaticBuffer();
template void BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>::Destroy(BSCompanionAutodiscover *);
template void BSTSingletonSDM<BSCompanionAutodiscover, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>::QBuffer();
template BSCompanionAutodiscover & BSTSingletonSDM<BSCompanionAutodiscover, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSCompanionAutodiscover & BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>::QInstance();

#ifdef BETAVERSION
template BSCompanionAutodiscover * BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>::Create();
template void BSTSingletonSDM<BSCompanionAutodiscover, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>::InitSDM();
#endif
