// The inline functions and templates of headers that the original's compiler wrote out for DebugTextDialogueCam.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) DialogueCameraState;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<BSSimpleList<BGSCameraShot *> * (DialogueCameraState::*)() const, &DialogueCameraState::GetCameraList>;
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QEventCamTargetRef>;
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QListener>;
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QPrimary>;
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QSpeaker>;
#endif
