// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFactionBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/ai/aiprocess.h"
#include "shared/tesforms/character/tesfaction.h"

template bool BSScript::SelfTraits<TESFaction>::IsValid(TESFaction *&);
template TESFaction * BSScript::SelfTraits<TESFaction>::TypeToPointer(TESFaction *&);
