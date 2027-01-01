// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectMISCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

template bool BSScript::SelfTraits<TESObjectMISC>::IsValid(TESObjectMISC *&);
template TESObjectMISC * BSScript::SelfTraits<TESObjectMISC>::TypeToPointer(TESObjectMISC *&);
