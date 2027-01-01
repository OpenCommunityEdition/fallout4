// The inline functions and templates of headers that the original's compiler wrote out for MultiBoundMarkerData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BSMultiBoundOBB;
class __declspec(dllexport) BSMultiBoundAABB;
class __declspec(dllexport) BSMultiBound;
#ifdef BETAVERSION
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) NiProperty;
class __declspec(dllexport) MultiBoundMarkerData;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundobb.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "shared/extradata/multiboundmarkerdata.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<BSMultiBoundShape> & NiPointer<BSMultiBoundShape>::operator=(BSMultiBoundShape *);
template BSMultiBoundShape * NiPointer<BSMultiBoundShape>::Acquire(BSMultiBoundShape *);
template struct Emit<int (*)(int), &CellToWorldCoordInt>;
template struct Emit<bool (TESObjectREFR::*)(), &TESObjectREFR::IsMultiBoundRef>;
template void NiPointer<BSMultiBoundShape>::Release(BSMultiBoundShape *);

#ifdef BETAVERSION
template NiPointer<NiAlphaProperty>::NiPointer(NiAlphaProperty *);
template NiTFlags<unsigned short, NiProperty>::NiTFlags();
template NiPointer<NiAlphaProperty>::~NiPointer();
template NiTFlags<unsigned short, NiProperty> & NiTFlags<unsigned short, NiProperty>::operator=(unsigned short const &);
template struct EmitConversion<NiPointer<NiAlphaProperty>, NiAlphaProperty *>;
template NiAlphaProperty * NiPointer<NiAlphaProperty>::operator->() const;
template NiAlphaProperty * NiPointer<NiAlphaProperty>::Acquire(NiAlphaProperty *);
template void NiPointer<NiAlphaProperty>::Release(NiAlphaProperty *);
template void NiTFlags<unsigned short, NiProperty>::SetBit(bool, unsigned short);
template void NiTFlags<unsigned short, NiProperty>::SetField(unsigned short, unsigned short, unsigned short);
#endif
