// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSEncounterZoneBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/world/bgsencounterzone.h"

template bool BSScript::SelfTraits<BGSEncounterZone>::IsValid(BGSEncounterZone *&);
template BGSEncounterZone * BSScript::SelfTraits<BGSEncounterZone>::TypeToPointer(BGSEncounterZone *&);
