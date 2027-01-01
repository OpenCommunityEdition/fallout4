// The inline functions and templates of headers that the original's compiler wrote out for BGSSpellItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/magic/spellitem.h"

template bool BSScript::SelfTraits<SpellItem>::IsValid(SpellItem *&);
template SpellItem * BSScript::SelfTraits<SpellItem>::TypeToPointer(SpellItem *&);
