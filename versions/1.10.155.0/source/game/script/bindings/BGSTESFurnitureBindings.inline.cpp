// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFurnitureBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/objects/tesfurniture.h"

template bool BSScript::SelfTraits<TESFurniture>::IsValid(TESFurniture *&);
template TESFurniture * BSScript::SelfTraits<TESFurniture>::TypeToPointer(TESFurniture *&);
