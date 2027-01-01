// The inline functions and templates of headers that the original's compiler wrote out for TESClimate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) WeatherEntry;
class __declspec(dllexport) Sky;
class __declspec(dllexport) TESClimate;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bssimplelist.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesclimate.h"
#include "shared/tesforms/world/tesweatherlist.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSSimpleList<WeatherEntry *>::BSSimpleList(WeatherEntry *const &);
template ConcreteFormFactory<TESClimate, 58>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::~ConcreteObjectFormFactory();
template void BSSimpleList<WeatherEntry *>::AddHead(WeatherEntry *const &, BSSimpleList<WeatherEntry *> * (*)(WeatherEntry *, void *), void *);
template TESForm * ConcreteFormFactory<TESClimate, 58>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESClimate, 58>::GetFormID() const;
template char const * ConcreteFormFactory<TESClimate, 58>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::GetObjectType() const;
template void BSSimpleList<WeatherEntry *>::RemoveAll(void (*)(BSSimpleList<WeatherEntry *> *, void *), void *);

#ifdef BETAVERSION
template struct Emit<TESClimate * (Sky::*)() const, &Sky::GetCurrentClimate>;
template struct Emit<void (Sky::*)(), &Sky::InvalidateCachedValues>;
#endif
