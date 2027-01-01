// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSoundCategoryBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

template bool BSScript::SelfTraits<BGSSoundCategory>::IsValid(BGSSoundCategory *&);
template BGSSoundCategory * BSScript::SelfTraits<BGSSoundCategory>::TypeToPointer(BGSSoundCategory *&);
