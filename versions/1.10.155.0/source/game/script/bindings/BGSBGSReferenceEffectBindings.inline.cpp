// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSReferenceEffectBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"

template bool BSScript::SelfTraits<BGSReferenceEffect>::IsValid(BGSReferenceEffect *&);
template BGSReferenceEffect * BSScript::SelfTraits<BGSReferenceEffect>::TypeToPointer(BGSReferenceEffect *&);
