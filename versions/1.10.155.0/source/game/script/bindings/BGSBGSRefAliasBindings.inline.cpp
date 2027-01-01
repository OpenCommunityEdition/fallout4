// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSRefAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/bgsrefalias.h"

template bool BSScript::SelfTraits<BGSRefAlias>::IsValid(BGSRefAlias *&);
template BGSRefAlias * BSScript::SelfTraits<BGSRefAlias>::TypeToPointer(BGSRefAlias *&);
