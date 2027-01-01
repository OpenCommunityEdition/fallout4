// The inline functions and templates of headers that the original's compiler wrote out for BGSTESLevSpellBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/teslevspell.h"

template bool BSScript::SelfTraits<TESLevSpell>::IsValid(TESLevSpell *&);
template TESLevSpell * BSScript::SelfTraits<TESLevSpell>::TypeToPointer(TESLevSpell *&);
