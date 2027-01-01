// The inline functions and templates of headers that the original's compiler wrote out for BGSTESTopicInfoBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/testopicinfo.h"

template bool BSScript::SelfTraits<TESTopicInfo>::IsValid(TESTopicInfo *&);
template TESTopicInfo * BSScript::SelfTraits<TESTopicInfo>::TypeToPointer(TESTopicInfo *&);
