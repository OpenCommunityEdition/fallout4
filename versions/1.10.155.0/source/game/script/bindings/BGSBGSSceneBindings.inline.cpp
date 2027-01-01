// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSceneBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/bgsscene.h"

template bool BSScript::SelfTraits<BGSScene>::IsValid(BGSScene *&);
template BGSScene * BSScript::SelfTraits<BGSScene>::TypeToPointer(BGSScene *&);
