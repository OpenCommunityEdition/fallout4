// The inline functions and templates of headers that the original's compiler wrote out for TESRegion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESRegionDataWeather;
class __declspec(dllexport) TESRegion;

#include "bscore/bssimplelist.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondatamanager.h"
#include "shared/regions/tesregiondataweather.h"
#include "shared/regions/tesregionpointlist.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template TESRegionDataWeather * BSBetaDyncast<TESRegionDataWeather *, TESRegionData *>(TESRegionData *);
template BSSimpleList<TESRegionPointList *>::BSSimpleList(TESRegionPointList *const &);
template BSSimpleList<TESRegionPointList *>::BSSimpleList();
template ConcreteFormFactory<TESRegion, 61>::ConcreteFormFactory(char const *);
template BSSimpleList<TESRegionPointList *>::~BSSimpleList();
template ConcreteFormFactory<TESRegion, 61>::~ConcreteFormFactory();
template void BSSimpleList<TESRegionPointList *>::AddTail(TESRegionPointList *const &, BSSimpleList<TESRegionPointList *> * (*)(TESRegionPointList *, void *), void *);
template TESForm * ConcreteFormFactory<TESRegion, 61>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESRegion, 61>::GetFormID() const;
template char const * ConcreteFormFactory<TESRegion, 61>::GetFormName() const;
template TESRegionData *const & BSSimpleList<TESRegionData *>::GetItem() const;
template TESRegionPointList *const & BSSimpleList<TESRegionPointList *>::GetItem() const;
template BSSimpleList<TESRegionData *> * BSSimpleList<TESRegionData *>::GetNext() const;
template BSSimpleList<TESRegionPointList *> * BSSimpleList<TESRegionPointList *>::GetNext() const;
template struct Emit<TESRegionDataManager * (TESDataHandler::*)(), &TESDataHandler::GetRegionDataManager>;
template struct Emit<BSSimpleList<TESRegionPointList *> * (TESRegion::*)() const, &TESRegion::GetRegionPointLists>;
template bool BSSimpleList<TESRegionPointList *>::IsEmpty() const;
template void BSSimpleList<TESRegionPointList *>::RemoveAll(void (*)(BSSimpleList<TESRegionPointList *> *, void *), void *);
template void BSSimpleList<TESRegionPointList *>::RemoveHead(void (*)(BSSimpleList<TESRegionPointList *> *, void *), void *);
