// The inline functions and templates of headers that the original's compiler wrote out for CameraShake.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/camera/camerashake.local.h"
#include "shared/misc/lipsynchanimdb.h"

template BSTSingletonSDM<ShakeData, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ShakeData, BSTSingletonSDMOpStaticBuffer<ShakeData>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ShakeData>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<ShakeData, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ShakeData, BSTSingletonSDMOpStaticBuffer<ShakeData>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ShakeData>::~BSTSingletonSDMOpStaticBuffer();
template ShakeData * BSTSingletonSDMOpStaticBuffer<ShakeData>::Create();
template void BSTSingletonSDMOpStaticBuffer<ShakeData>::Destroy(ShakeData *);
template void BSTSingletonSDM<ShakeData, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ShakeData, BSTSingletonSDMOpStaticBuffer<ShakeData>>>::InitSDM();
template void BSTSingletonSDM<ShakeData, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ShakeData, BSTSingletonSDMOpStaticBuffer<ShakeData>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<ShakeData>::QBuffer();
template ShakeData & BSTSingletonSDM<ShakeData, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ShakeData & BSTSingletonSDMBase<BSTSDMTraits<ShakeData, BSTSingletonSDMOpStaticBuffer<ShakeData>>>::QInstance();
template ShakeData *& BSTSingletonSDMBase<BSTSDMTraits<ShakeData, BSTSingletonSDMOpStaticBuffer<ShakeData>>>::QInstancePtr();
