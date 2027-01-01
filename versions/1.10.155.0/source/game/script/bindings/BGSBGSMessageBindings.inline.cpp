// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSMessageBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

template bool BSScript::SelfTraits<BGSMessage>::IsValid(BGSMessage *&);
template BGSMessage * BSScript::SelfTraits<BGSMessage>::TypeToPointer(BGSMessage *&);
