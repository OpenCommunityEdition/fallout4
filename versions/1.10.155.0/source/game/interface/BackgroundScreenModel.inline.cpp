// The inline functions and templates of headers that the original's compiler wrote out for BackgroundScreenModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Interface3D { class __declspec(dllexport) Renderer; }

#include "bscore/bstsingleton.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/interface3drenderer.h"

template BSTSingletonSDM<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>();
template BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>::BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>();
template BSTSingletonSDM<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::~BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>();
template BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>::~BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>();
template BackgroundScreenModel *& BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::QInstancePtr();

#ifdef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::QInitialized();
#endif
