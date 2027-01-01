// The inline functions and templates of headers that the original's compiler wrote out for BGSScrollItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/magic/scrollitem.h"

template bool BSScript::SelfTraits<ScrollItem>::IsValid(ScrollItem *&);
template ScrollItem * BSScript::SelfTraits<ScrollItem>::TypeToPointer(ScrollItem *&);
