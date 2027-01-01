// The inline functions and templates of headers that the original's compiler wrote out for TESRegion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESRegionDataWeather;
class __declspec(dllexport) TESRegion;
class __declspec(dllexport) TESDataHandler;

#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondataweather.h"

template TESRegionDataWeather * BSBetaDyncast<TESRegionDataWeather *, TESRegionData *>(TESRegionData *);
template ConcreteFormFactory<TESRegion, 61>::ConcreteFormFactory(char const *);
template ConcreteFormFactory<TESRegion, 61>::~ConcreteFormFactory<TESRegion, 61>();
template TESForm * ConcreteFormFactory<TESRegion, 61>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESRegion, 61>::GetFormID() const;
template char const * ConcreteFormFactory<TESRegion, 61>::GetFormName() const;
