// The inline functions and templates of headers that the original's compiler wrote out for BGSTESWeatherBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/world/tesweather.h"

template bool BSScript::SelfTraits<TESWeather>::IsValid(TESWeather *&);
template TESWeather * BSScript::SelfTraits<TESWeather>::TypeToPointer(TESWeather *&);
