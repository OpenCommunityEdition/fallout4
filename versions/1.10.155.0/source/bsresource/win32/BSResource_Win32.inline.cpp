// The inline functions and templates of headers that the original's compiler wrote out for BSResource_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) LooseFileLocation; }

#include "bscore/bstsingleton.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/win32/bsresource_win32.local.h"

template BSTSingletonSDM<BSResource::DefaultLocationData, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSResource::DefaultLocationData, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>::~BSTSingletonSDMOpStaticBuffer();
template BSResource::DefaultLocationData * BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>::Destroy(BSResource::DefaultLocationData *);
template void BSTSingletonSDM<BSResource::DefaultLocationData, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::InitSDM();
template void BSTSingletonSDM<BSResource::DefaultLocationData, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>::QBuffer();
template BSResource::DefaultLocationData & BSTSingletonSDM<BSResource::DefaultLocationData, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::DefaultLocationData & BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::QInstance();
template BSResource::DefaultLocationData *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::QInstancePtr();
