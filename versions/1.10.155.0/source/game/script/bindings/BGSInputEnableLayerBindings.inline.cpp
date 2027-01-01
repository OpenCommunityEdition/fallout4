// The inline functions and templates of headers that the original's compiler wrote out for BGSInputEnableLayerBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"

template bool BSScript::SelfTraits<BSInputEnableLayer>::IsValid(BSInputEnableLayer *&);
template BSInputEnableLayer * BSScript::SelfTraits<BSInputEnableLayer>::TypeToPointer(BSInputEnableLayer *&);
