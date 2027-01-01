// The inline functions and templates of headers that the original's compiler wrote out for BGSTESNPCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/tesnpc.h"

template bool BSScript::SelfTraits<TESNPC>::IsValid(TESNPC *&);
template TESNPC * BSScript::SelfTraits<TESNPC>::TypeToPointer(TESNPC *&);
