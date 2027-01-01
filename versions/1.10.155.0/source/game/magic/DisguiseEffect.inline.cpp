// The inline functions and templates of headers that the original's compiler wrote out for DisguiseEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DetectionListener;
class __declspec(dllexport) DetectionCollector;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/magic/disguiseeffect.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "game/ai/processlists.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<DisguiseEffect::DetectionChecker>::NiPointer(DisguiseEffect::DetectionChecker *);
template NiPointer<DisguiseEffect::DetectionChecker>::~NiPointer();
template struct EmitConversion<NiPointer<DisguiseEffect::DetectionChecker>, DisguiseEffect::DetectionChecker *>;
template DisguiseEffect::DetectionChecker * NiPointer<DisguiseEffect::DetectionChecker>::operator->() const;
template DisguiseEffect::DetectionChecker * NiPointer<DisguiseEffect::DetectionChecker>::Acquire(DisguiseEffect::DetectionChecker *);
template void NiPointer<DisguiseEffect::DetectionChecker>::Release(DisguiseEffect::DetectionChecker *);

#ifdef BETAVERSION
template void ProcessLists::ForHighProcessArray<DisguiseEffect::InitiatePlayerDetectionFunctor>(DisguiseEffect::InitiatePlayerDetectionFunctor &) const;
#endif
