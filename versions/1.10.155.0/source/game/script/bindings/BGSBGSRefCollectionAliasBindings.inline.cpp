// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSRefCollectionAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"

template bool BSScript::SelfTraits<BGSRefCollectionAlias>::IsValid(BGSRefCollectionAlias *&);
template BGSRefCollectionAlias * BSScript::SelfTraits<BGSRefCollectionAlias>::TypeToPointer(BGSRefCollectionAlias *&);
