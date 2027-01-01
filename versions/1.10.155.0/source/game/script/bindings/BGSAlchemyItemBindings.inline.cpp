// The inline functions and templates of headers that the original's compiler wrote out for BGSAlchemyItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/magic/alchemyitem.h"

template bool BSScript::SelfTraits<AlchemyItem>::IsValid(AlchemyItem *&);
template AlchemyItem * BSScript::SelfTraits<AlchemyItem>::TypeToPointer(AlchemyItem *&);
