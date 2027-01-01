// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/los/bgslosgridarray.h"
#include "shared/los/bgslosmanager.h"

template BSTSingletonSDM<BGSLOSManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSLOSManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSManager, BSTSingletonSDMOpStaticBuffer<BGSLOSManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSLOSManager, BSTSingletonSDMOpStaticBuffer<BGSLOSManager>>>();
template BSTSingletonSDMOpStaticBuffer<BGSLOSManager>::BSTSingletonSDMOpStaticBuffer<BGSLOSManager>();
template NiPointer<BGSLOSGridArray>::NiPointer<BGSLOSGridArray>();
template BSTSingletonSDM<BGSLOSManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSLOSManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSManager, BSTSingletonSDMOpStaticBuffer<BGSLOSManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSLOSManager, BSTSingletonSDMOpStaticBuffer<BGSLOSManager>>>();
template BSTSingletonSDMOpStaticBuffer<BGSLOSManager>::~BSTSingletonSDMOpStaticBuffer<BGSLOSManager>();
template NiPointer<BGSLOSGridArray>::~NiPointer<BGSLOSGridArray>();
template BGSLOSManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSLOSManager, BSTSingletonSDMOpStaticBuffer<BGSLOSManager>>>::QInstancePtr();
template void NiPointer<BGSLOSGridArray>::Release(BGSLOSGridArray *);
