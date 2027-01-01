// The inline functions and templates of headers that the original's compiler wrote out for DebugTextDialogueCam.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QListener>;
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QPrimary>;
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QSpeaker>;
#endif
