// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectCELLBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/world/tesobjectcell.h"

template bool BSScript::SelfTraits<TESObjectCELL>::IsValid(TESObjectCELL *&);
template TESObjectCELL * BSScript::SelfTraits<TESObjectCELL>::TypeToPointer(TESObjectCELL *&);
