// The inline functions and templates of headers that the original's compiler wrote out for TESLight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPropertySheet;
class __declspec(dllexport) BGSOpenCloseForm;
class __declspec(dllexport) Setting;
class __declspec(dllexport) NiColor;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) NiLight;
class __declspec(dllexport) BGSGodRays;
class __declspec(dllexport) NiPointLight;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsgodrays.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template ConcreteFormFactory<TESObjectLIGH, 34>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::~ConcreteObjectFormFactory();
template NiPointer<BSLight> & NiPointer<BSLight>::operator=(BSLight *);
template SettingT<INISettingCollection> const & SettingT<INISettingCollection>::operator=(int);
template SettingT<INISettingCollection> const & SettingT<INISettingCollection>::operator=(float);
template bool SettingT<INISettingCollection>::operator==(bool) const;
template NiLight * NiPointer<NiLight>::operator->() const;
template NiTexture * NiPointer<NiTexture>::operator->() const;
template TESForm * ConcreteFormFactory<TESObjectLIGH, 34>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectLIGH, 34>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectLIGH, 34>::GetFormName() const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::GetNoLandLighting>;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::GetNoWaterLighting>;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::GetObjectType() const;
template NiLight * NiPointer<NiLight>::getPtr() const;
