// The inline functions and templates of headers that the original's compiler wrote out for BSResource_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) LooseFileLocation; }

#include "bscore/bstsingleton.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/win32/bsresource_win32.local.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSingletonSDM<BSResource::DefaultLocationData, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSResource::DefaultLocationData, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::DefaultLocationData, BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::DefaultLocationData>::~BSTSingletonSDMOpStaticBuffer();
template struct Emit<unsigned int (*)(unsigned int, char *), &BSGetCurrentDirectory>;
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
