// The inline functions and templates of headers that the original's compiler wrote out for BGSIngredientItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/magic/ingredientitem.h"

template bool BSScript::SelfTraits<IngredientItem>::IsValid(IngredientItem *&);
template IngredientItem * BSScript::SelfTraits<IngredientItem>::TypeToPointer(IngredientItem *&);
