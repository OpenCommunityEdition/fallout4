// The inline functions and templates of headers that the original's compiler wrote out for BGSListFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/gameplay/bgslistform.h"

template bool BSScript::SelfTraits<BGSListForm>::IsValid(BGSListForm *&);
template BGSListForm * BSScript::SelfTraits<BGSListForm>::TypeToPointer(BGSListForm *&);
