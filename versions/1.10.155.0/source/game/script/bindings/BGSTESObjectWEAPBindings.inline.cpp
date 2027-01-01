// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectWEAPBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template bool BSScript::SelfTraits<TESObjectWEAP>::IsValid(TESObjectWEAP *&);
template TESObjectWEAP * BSScript::SelfTraits<TESObjectWEAP>::TypeToPointer(TESObjectWEAP *&);
