// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSMessageBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

template bool BSScript::SelfTraits<BGSMessage>::IsValid(BGSMessage *&);
template BGSMessage * BSScript::SelfTraits<BGSMessage>::TypeToPointer(BGSMessage *&);
