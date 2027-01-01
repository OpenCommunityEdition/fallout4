// The inline functions and templates of headers that the original's compiler wrote out for ReferenceEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) OwnedCameraEffectController;
class __declspec(dllexport) ReferenceEffect;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tempeffects/bstempeffect.h"

template ConcreteTempEffectFactory<ReferenceEffect, 8>::ConcreteTempEffectFactory();
template ConcreteTempEffectFactory<ReferenceEffect, 8>::~ConcreteTempEffectFactory();
