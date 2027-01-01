// The inline functions and templates of headers that the original's compiler wrote out for TESImageSpaceModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAnimationKey;
class __declspec(dllexport) NiColorData;
class __declspec(dllexport) NiColorKey;
class __declspec(dllexport) NiFloatData;
class __declspec(dllexport) NiFloatKey;
class __declspec(dllexport) NiLinColorKey;
class __declspec(dllexport) NiLinFloatKey;
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) TESImageSpaceModifier;
class __declspec(dllexport) ImageSpaceManager;

#include "bsshader/imagespacemanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nilincolorkey.h"
#include "gamebryo/corelibs/nianimation/nilinfloatkey.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template TESImageSpaceModifier * BGSDefaultObject::QFormT<TESImageSpaceModifier>() const;
template ConcreteFormFactory<TESImageSpaceModifier, 93>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>::ConcreteObjectFormFactory(char const *);
template NiPointer<NiColorInterpolator>::NiPointer();
template NiPointer<NiFloatInterpolator>::NiPointer();
template ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>::~ConcreteObjectFormFactory();
template NiPointer<NiColorInterpolator>::~NiPointer();
template NiPointer<NiFloatInterpolator>::~NiPointer();
template NiPointer<NiColorInterpolator> & NiPointer<NiColorInterpolator>::operator=(NiColorInterpolator *);
template NiPointer<NiFloatInterpolator> & NiPointer<NiFloatInterpolator>::operator=(NiFloatInterpolator *);
template struct EmitConversion<NiPointer<NiColorInterpolator>, NiColorInterpolator *>;
template struct EmitConversion<NiPointer<NiFloatInterpolator>, NiFloatInterpolator *>;
template NiColorInterpolator * NiPointer<NiColorInterpolator>::operator->() const;
template NiFloatInterpolator * NiPointer<NiFloatInterpolator>::operator->() const;
template NiColorInterpolator * NiPointer<NiColorInterpolator>::Acquire(NiColorInterpolator *);
template NiFloatInterpolator * NiPointer<NiFloatInterpolator>::Acquire(NiFloatInterpolator *);
template TESForm * ConcreteFormFactory<TESImageSpaceModifier, 93>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESImageSpaceModifier, 93>::GetFormID() const;
template char const * ConcreteFormFactory<TESImageSpaceModifier, 93>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>::GetObjectType() const;
template void NiPointer<NiColorInterpolator>::Release(NiColorInterpolator *);
template void NiPointer<NiFloatInterpolator>::Release(NiFloatInterpolator *);
