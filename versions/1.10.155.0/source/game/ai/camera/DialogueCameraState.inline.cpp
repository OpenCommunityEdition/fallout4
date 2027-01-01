// The inline functions and templates of headers that the original's compiler wrote out for DialogueCameraState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) IDEvent;
class __declspec(dllexport) BSFaceGenAnimationData;
class __declspec(dllexport) PlayerControls;
class __declspec(dllexport) MouseMoveEvent;
class __declspec(dllexport) ThumbstickEvent;
class __declspec(dllexport) PlayerCamera;

#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/movement/playercontrols.h"
#include "game/interface/bsidleinputwatcher.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"

template BSIdleInputWatcher & BSTSingletonSDM<BSIdleInputWatcher, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSIdleInputWatcher & BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::QInstance();
template BSIdleInputWatcher *& BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::QInstancePtr();
