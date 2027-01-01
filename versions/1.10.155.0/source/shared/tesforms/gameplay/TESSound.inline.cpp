// The inline functions and templates of headers that the original's compiler wrote out for TESSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace TESSoundDefs { struct __declspec(dllexport) RepeaterData; }
class __declspec(dllexport) NiMatrix3;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoreutils.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/tessound.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<float>(float &, float &);
template float && std::move<float &>(float &);
template ConcreteFormFactory<TESSound, 18>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESSound, 18, 23, 8>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESSound, 18>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESSound, 18, 23, 8>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<TESSound, 18>::GetFormID() const;
template char const * ConcreteFormFactory<TESSound, 18>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESSound, 18, 23, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESSound, 18, 23, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESSound, 18, 23, 8>::GetObjectType() const;
template struct Emit<__m128 (*)(const NiMatrix3 &, const __m128 &), &NiMatrix3ApplyTransposeToV4>;
