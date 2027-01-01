// The inline functions and templates of headers that the original's compiler wrote out for ValueModifierEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValue;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/handlemanager.h"

template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> & BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>::operator=(Actor *);
