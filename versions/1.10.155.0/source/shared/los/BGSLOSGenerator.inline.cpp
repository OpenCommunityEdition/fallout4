// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#include "shared/los/bgslosgenerator.h"
#endif

#ifdef BETAVERSION
template BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::~BSTSingletonSDMOpStaticBuffer();
#endif
