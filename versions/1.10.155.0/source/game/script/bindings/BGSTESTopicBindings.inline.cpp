// The inline functions and templates of headers that the original's compiler wrote out for BGSTESTopicBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/testopic.h"

template bool BSScript::SelfTraits<TESTopic>::IsValid(TESTopic *&);
template TESTopic * BSScript::SelfTraits<TESTopic>::TypeToPointer(TESTopic *&);
