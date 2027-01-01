// The inline functions and templates of headers that the original's compiler wrote out for BGSTESPackageBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/package.h"
#include "shared/tesforms/character/bgsbasealias.h"

template bool BSScript::SelfTraits<TESPackage>::IsValid(TESPackage *&);
template TESPackage * BSScript::SelfTraits<TESPackage>::TypeToPointer(TESPackage *&);
