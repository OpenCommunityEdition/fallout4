// The inline functions and templates of headers that the original's compiler wrote out for BGSTESGlobalBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/gameplay/tesglobal.h"

template bool BSScript::SelfTraits<TESGlobal>::IsValid(TESGlobal *&);
template TESGlobal * BSScript::SelfTraits<TESGlobal>::TypeToPointer(TESGlobal *&);
