// The inline functions and templates of headers that the original's compiler wrote out for TESWeatherList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "shared/tesforms/world/tesweatherlist.h"

template BSSimpleList<WeatherEntry *>::BSSimpleList<WeatherEntry *>();
template void BSSimpleList<WeatherEntry *>::AddTail(WeatherEntry *const &, BSSimpleList<WeatherEntry *> * (*)(WeatherEntry *, void *), void *);
template WeatherEntry *const & BSSimpleList<WeatherEntry *>::GetItem() const;
template BSSimpleList<WeatherEntry *> * BSSimpleList<WeatherEntry *>::GetNext() const;
template unsigned int BSSimpleList<WeatherEntry *>::ItemsInList() const;
template void BSSimpleList<WeatherEntry *>::SetItem(WeatherEntry *const &);
template void BSSimpleList<WeatherEntry *>::ShellSort(WeatherEntry **, int (*)(WeatherEntry *, WeatherEntry *), int);
