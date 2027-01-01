// The inline functions and templates of headers that the original's compiler wrote out for ModelReferenceEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ModelReferenceEffect;
class __declspec(dllexport) ReferenceEffect;
class __declspec(dllexport) BGSArtObjectCloneTask;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/modelreferenceeffect.local.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/gamebryoenums.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template ConcreteTempEffectFactory<ModelReferenceEffect, 9>::ConcreteTempEffectFactory();
template ConcreteTempEffectFactory<ModelReferenceEffect, 9>::~ConcreteTempEffectFactory();
template bool NiPointer<BGSArtObjectCloneTask>::operator==(BGSArtObjectCloneTask *) const;
template BSTempEffect * ConcreteTempEffectFactory<ModelReferenceEffect, 9>::Create();
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (ReferenceEffect::*)() const, &ReferenceEffect::QTarget>;

#ifdef BETAVERSION
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<SetAlwaysDrawFunctor>(NiAVObject *, SetAlwaysDrawFunctor &);
#endif
