// The inline functions and templates of headers that the original's compiler wrote out for BSTempEffectGeometryDecal.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSTempEffectGeometryDecal;
class __declspec(dllexport) NiAVObject;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"

template ConcreteTempEffectFactory<BSTempEffectGeometryDecal, 3>::ConcreteTempEffectFactory();
template ConcreteTempEffectFactory<BSTempEffectGeometryDecal, 3>::~ConcreteTempEffectFactory();
template bool NiPointer<BSTriShape>::operator==(BSTriShape *) const;
template bool NiPointer<NiNode>::operator==(NiNode *) const;
template bool NiPointer<BSTriShape>::operator!=(BSTriShape *) const;
template BSTempEffect * ConcreteTempEffectFactory<BSTempEffectGeometryDecal, 3>::Create();
