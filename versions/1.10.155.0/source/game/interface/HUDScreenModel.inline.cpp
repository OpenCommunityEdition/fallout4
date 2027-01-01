// The inline functions and templates of headers that the original's compiler wrote out for HUDScreenModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDScreenModel;
namespace Interface3D { class __declspec(dllexport) Renderer; }

#include "bscore/bstsingleton.h"
#include "game/interface/hudscreenmodel.h"
#include "game/interface/interface3drenderer.h"

template BSTSingletonSDM<HUDScreenModel, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<HUDScreenModel, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>();
template BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::BSTSingletonSDMOpStaticBuffer<HUDScreenModel>();
template BSTSingletonSDM<HUDScreenModel, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<HUDScreenModel, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::~BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>();
template BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::~BSTSingletonSDMOpStaticBuffer<HUDScreenModel>();
template HUDScreenModel *& BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::QInstancePtr();

#ifdef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::QInitialized();
#endif
