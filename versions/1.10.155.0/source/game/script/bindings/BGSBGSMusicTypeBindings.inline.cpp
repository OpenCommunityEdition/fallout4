// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSMusicTypeBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"

template bool BSScript::SelfTraits<BGSMusicType>::IsValid(BGSMusicType *&);
template BGSMusicType * BSScript::SelfTraits<BGSMusicType>::TypeToPointer(BGSMusicType *&);
