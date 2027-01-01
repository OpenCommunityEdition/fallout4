// The inline functions and templates of headers that the original's compiler wrote out for VATSEmotions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/vats.h"

template BSTEventSink<VATSEvents::ModeChange>::~BSTEventSink();
template BSTEventSink<VATSCommand>::~BSTEventSink();
