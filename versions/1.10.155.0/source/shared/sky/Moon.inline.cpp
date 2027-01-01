// The inline functions and templates of headers that the original's compiler wrote out for Moon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBillboardNode;
class __declspec(dllexport) NiColor;
class __declspec(dllexport) Sky;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) TESClimate;
class __declspec(dllexport) Stars;
class __declspec(dllexport) Sun;
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) BSSkyShaderProperty;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/sky.h"
#include "shared/sky/stars.h"
#include "shared/sky/sun.h"
#include "shared/tesforms/world/tesclimate.h"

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

template NiPointer<NiBillboardNode>::NiPointer();
template NiTFlags<unsigned short, NiBillboardNode>::NiTFlags(unsigned short const &);
template NiGeometryData::TPtrAccessor<NiColorA>::TPtrAccessor(NiGeometryData::TPtrAllocation<NiColorA> const &);
template NiPointer<NiBillboardNode>::~NiPointer();
template NiPointer<NiAlphaProperty> & NiPointer<NiAlphaProperty>::operator=(NiAlphaProperty *);
template NiPointer<NiBillboardNode> & NiPointer<NiBillboardNode>::operator=(NiBillboardNode *);
template NiColorA & NiGeometryData::TPtrAccessor<NiColorA>::operator[](int);
template NiPoint2 & NiGeometryData::TPtrAccessor<NiPoint2>::operator[](int);
template NiPoint3 & NiGeometryData::TPtrAccessor<NiPoint3>::operator[](int);
template struct EmitConversion<NiPointer<NiBillboardNode>, NiBillboardNode *>;
template struct EmitConversion<NiGeometryData::TPtrAccessor<NiColorA>, NiColorA *>;
template NiBillboardNode * NiPointer<NiBillboardNode>::operator->() const;
template NiBillboardNode * NiPointer<NiBillboardNode>::Acquire(NiBillboardNode *);
template void NiPointer<NiBillboardNode>::Release(NiBillboardNode *);
template void NiTFlags<unsigned short, NiBillboardNode>::SetField(unsigned short, unsigned short, unsigned short);

#ifdef BETAVERSION
template struct Emit<float (Sky::*)() const, &Sky::GetCurrentGameHour>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetMoonglareColor>;
template struct Emit<Stars * (Sky::*)() const, &Sky::GetStars>;
#endif
