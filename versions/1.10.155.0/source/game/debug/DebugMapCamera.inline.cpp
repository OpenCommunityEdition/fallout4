// The inline functions and templates of headers that the original's compiler wrote out for DebugMapCamera.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSInputEventReceiver;
class __declspec(dllexport) BSInputEventUser;
class __declspec(dllexport) ButtonEvent;
class __declspec(dllexport) InputEvent;
class __declspec(dllexport) WorldCamera;
#endif

#ifdef BETAVERSION
#include <new>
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

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template BSTSingletonSDM<DebugMapCamera, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<DebugMapCamera, BSTSingletonSDMOpStaticBuffer<DebugMapCamera>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<DebugMapCamera>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<DebugMapCamera, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<DebugMapCamera, BSTSingletonSDMOpStaticBuffer<DebugMapCamera>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<DebugMapCamera>::~BSTSingletonSDMOpStaticBuffer();
#endif
template bool BSTSingletonSDMBase<BSTSDMTraits<PlayerControls, BSTSingletonSDMOpStaticBuffer<PlayerControls>>>::QInitialized();
template BSInputEventQueue & BSTSingletonSDM<BSInputEventQueue, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSInputEventQueue & BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::QInstance();
template BSInputEventQueue *& BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::QInstancePtr();
#ifndef BETAVERSION
template struct Emit<void (DebugMapCamera::InputHandler::*)(WorldCamera *), &DebugMapCamera::InputHandler::SetCamera>;
#endif
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p) { ::new (p) DebugMapCamera::InputHandler(); }
#endif
#pragma inline_depth()
