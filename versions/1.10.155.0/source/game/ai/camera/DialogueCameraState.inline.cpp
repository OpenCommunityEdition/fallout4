// The inline functions and templates of headers that the original's compiler wrote out for DialogueCameraState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerControls;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) IDEvent;
class __declspec(dllexport) BSFaceGenAnimationData;
class __declspec(dllexport) MouseMoveEvent;
class __declspec(dllexport) ButtonEvent;
class __declspec(dllexport) ThumbstickEvent;
class __declspec(dllexport) PlayerCamera;

#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/interface/bsidleinputwatcher.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> & BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>::operator=(NiPointer<TESObjectREFR> const &);
template BSIdleInputWatcher & BSTSingletonSDM<BSIdleInputWatcher, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSIdleInputWatcher & BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::QInstance();
template BSIdleInputWatcher *& BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::QInstancePtr();
