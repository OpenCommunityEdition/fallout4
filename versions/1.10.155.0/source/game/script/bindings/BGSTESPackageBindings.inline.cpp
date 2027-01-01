// The inline functions and templates of headers that the original's compiler wrote out for BGSTESPackageBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/ai/package.h"

template bool BSScript::SelfTraits<TESPackage>::IsValid(TESPackage *&);
template TESPackage * BSScript::SelfTraits<TESPackage>::TypeToPointer(TESPackage *&);
