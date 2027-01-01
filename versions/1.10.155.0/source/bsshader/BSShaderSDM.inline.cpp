// The inline functions and templates of headers that the original's compiler wrote out for BSShaderSDM.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsmaterialmanager.h"

template BSMaterialManager * BSTSingletonSDMOpStaticBuffer<BSMaterialManager>::Create();
template void BSTSingletonSDM<BSMaterialManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSMaterialManager, BSTSingletonSDMOpStaticBuffer<BSMaterialManager>>>::InitSDM();
template void * BSTSingletonSDMOpStaticBuffer<BSMaterialManager>::QBuffer();
