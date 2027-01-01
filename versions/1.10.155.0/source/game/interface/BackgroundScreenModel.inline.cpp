// The inline functions and templates of headers that the original's compiler wrote out for BackgroundScreenModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Interface3D { class __declspec(dllexport) Renderer; }

#include "bscore/bstsingleton.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/interface3drenderer.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template BSTSingletonSDM<BackgroundScreenModel, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BackgroundScreenModel, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>::~BSTSingletonSDMOpStaticBuffer();
template BackgroundScreenModel *& BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::QInstancePtr();

#ifdef BETAVERSION
template Interface3D::Renderer & mustDerefHelper::mustDerefT<Interface3D::Renderer>(Interface3D::Renderer *, char const *);
template bool BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::QInitialized();
#endif
