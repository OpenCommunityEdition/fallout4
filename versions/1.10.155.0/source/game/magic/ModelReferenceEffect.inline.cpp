// The inline functions and templates of headers that the original's compiler wrote out for ModelReferenceEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ModelReferenceEffect;
class __declspec(dllexport) ReferenceEffect;
class __declspec(dllexport) BGSArtObjectCloneTask;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/objects/bgsartobject.h"

template ConcreteTempEffectFactory<ModelReferenceEffect, 9>::ConcreteTempEffectFactory();
template ConcreteTempEffectFactory<ModelReferenceEffect, 9>::~ConcreteTempEffectFactory();
template bool NiPointer<BGSArtObjectCloneTask>::operator==(BGSArtObjectCloneTask *) const;
template BSTempEffect * ConcreteTempEffectFactory<ModelReferenceEffect, 9>::Create();
