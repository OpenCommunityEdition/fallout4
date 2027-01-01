// The inline functions and templates of headers that the original's compiler wrote out for BGSTESLevCharacterBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/teslevcharacter.h"

template bool BSScript::SelfTraits<TESLevCharacter>::IsValid(TESLevCharacter *&);
template TESLevCharacter * BSScript::SelfTraits<TESLevCharacter>::TypeToPointer(TESLevCharacter *&);
