// The inline functions and templates of headers that the original's compiler wrote out for EffectArchetype.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValue;
namespace MainStatus { struct __declspec(dllexport) StageEvent; }

#include "bscore/bstevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/misc/mainstatus.h"
#include "shared/ai/actorvalue.h"

template BSTEventSink<MainStatus::StageEvent>::~BSTEventSink();
