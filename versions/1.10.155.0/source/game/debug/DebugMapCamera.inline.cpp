// The inline functions and templates of headers that the original's compiler wrote out for DebugMapCamera.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSInputEventReceiver;
class __declspec(dllexport) BSInputEventUser;
class __declspec(dllexport) ButtonEvent;
class __declspec(dllexport) InputEvent;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/movement/playercontrols.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#endif

#ifdef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<PlayerControls, BSTSingletonSDMOpStaticBuffer<PlayerControls>>>::QInitialized();
template BSInputEventQueue & BSTSingletonSDM<BSInputEventQueue, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSInputEventQueue & BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::QInstance();
template BSInputEventQueue *& BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::QInstancePtr();
#endif
