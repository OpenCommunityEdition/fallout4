// The inline functions and templates of headers that the original's compiler wrote out for TESLight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPropertySheet;
class __declspec(dllexport) BGSOpenCloseForm;
class __declspec(dllexport) Setting;
class __declspec(dllexport) NiColor;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) NiPointLight;
class __declspec(dllexport) NiLight;
class __declspec(dllexport) BGSGodRays;
class __declspec(dllexport) NiTexture;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bslight.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgslensflare.h"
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

template bool TESForm::InitItemT<BGSLensFlare>(BGSLensFlare *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSLensFlare, TESForm::DefaultFormIDResolver<BGSLensFlare>>(BGSLensFlare *&, unsigned int &, TESForm *);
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
template BGSLensFlare * TESForm::DefaultFormIDResolver<BGSLensFlare>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<TESObjectLIGH, 34>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectLIGH, 34>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectLIGH, 34>::GetFormName() const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::GetNoLandLighting>;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::GetNoWaterLighting>;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::GetObjectType() const;
template struct Emit<void (*)(float, float &, float &), &NiSinCosQ>;
template struct Emit<float (*)(float), &NiSinQ>;
template NiLight * NiPointer<NiLight>::getPtr() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) ShadowSceneNode::LIGHT_CREATE_PARAMS(); }
#pragma inline_depth()
