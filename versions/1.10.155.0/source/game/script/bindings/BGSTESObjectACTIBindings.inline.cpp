// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectACTIBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/objects/tesobjectacti.h"

template bool BSScript::SelfTraits<TESObjectACTI>::IsValid(TESObjectACTI *&);
template TESObjectACTI * BSScript::SelfTraits<TESObjectACTI>::TypeToPointer(TESObjectACTI *&);
