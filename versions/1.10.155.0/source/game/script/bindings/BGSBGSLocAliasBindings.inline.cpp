// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSLocAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"

template bool BSScript::SelfTraits<BGSLocAlias>::IsValid(BGSLocAlias *&);
template BGSLocAlias * BSScript::SelfTraits<BGSLocAlias>::TypeToPointer(BGSLocAlias *&);
