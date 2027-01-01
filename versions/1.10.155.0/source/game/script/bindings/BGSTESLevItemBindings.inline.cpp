// The inline functions and templates of headers that the original's compiler wrote out for BGSTESLevItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/teslevitem.h"

template bool BSScript::SelfTraits<TESLevItem>::IsValid(TESLevItem *&);
template TESLevItem * BSScript::SelfTraits<TESLevItem>::TypeToPointer(TESLevItem *&);
