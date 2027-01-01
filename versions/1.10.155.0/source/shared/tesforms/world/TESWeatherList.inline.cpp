// The inline functions and templates of headers that the original's compiler wrote out for TESWeatherList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesweather.h"

template bool TESForm::InitItemT<TESWeather>(TESWeather *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESWeather, TESForm::DefaultFormIDResolver<TESWeather>>(TESWeather *&, unsigned int &, TESForm *);
template TESWeather * TESForm::DefaultFormIDResolver<TESWeather>::operator()(unsigned int &);
