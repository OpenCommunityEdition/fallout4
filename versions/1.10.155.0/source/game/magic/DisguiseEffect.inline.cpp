// The inline functions and templates of headers that the original's compiler wrote out for DisguiseEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DetectionListener;
class __declspec(dllexport) DetectionCollector;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/magic/disguiseeffect.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "game/ai/processlists.h"
#endif

template NiPointer<DisguiseEffect::DetectionChecker>::NiPointer(DisguiseEffect::DetectionChecker *);
template NiPointer<DisguiseEffect::DetectionChecker>::~NiPointer();
template DisguiseEffect::DetectionChecker * NiPointer<DisguiseEffect::DetectionChecker>::operator->() const;
template DisguiseEffect::DetectionChecker * NiPointer<DisguiseEffect::DetectionChecker>::Acquire(DisguiseEffect::DetectionChecker *);
template void NiPointer<DisguiseEffect::DetectionChecker>::Release(DisguiseEffect::DetectionChecker *);

#ifdef BETAVERSION
template void ProcessLists::ForHighProcessArray<DisguiseEffect::InitiatePlayerDetectionFunctor>(DisguiseEffect::InitiatePlayerDetectionFunctor &) const;
#endif
