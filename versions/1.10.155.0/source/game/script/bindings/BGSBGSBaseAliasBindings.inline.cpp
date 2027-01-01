// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSBaseAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/bgsbasealias.h"

template bool BSScript::SelfTraits<BGSBaseAlias>::IsValid(BGSBaseAlias *&);
template BGSBaseAlias * BSScript::SelfTraits<BGSBaseAlias>::TypeToPointer(BGSBaseAlias *&);
