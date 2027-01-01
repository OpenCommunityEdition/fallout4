// The inline functions and templates of headers that the original's compiler wrote out for ScreenSplatter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSplatterExtraData;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) BSBloodSplatterShader;
class __declspec(dllexport) BSBloodSplatterShaderProperty;

#include "bscore/bsrandom.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsutilities.h"
#include "bsshader/shaders/bsbloodsplattershader.h"
#include "bsshader/shaders/bsbloodsplattershaderproperty.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/screensplatter.h"
#include "shared/misc/screensplatter.local.h"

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

template BSTArray<unsigned short, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTSingletonImplicit<ScreenSplatterTextureManager>::BSTSingletonImplicit();
template NiPointer<NiRefObject>::NiPointer(NiRefObject *);
template NiGeometryData::TPtrAccessor<NiPoint2>::TPtrAccessor(NiGeometryData::TPtrAllocation<NiPoint2> const &);
template NiGeometryData::TPtrAccessor<NiPoint3>::TPtrAccessor(NiGeometryData::TPtrAllocation<NiPoint3> const &);
template BSTArray<unsigned short, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonImplicit<ScreenSplatterTextureManager>::~BSTSingletonImplicit();
template NiPointer<NiRefObject>::~NiPointer();
template unsigned short & BSTArray<unsigned short, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiGeometryData::TPtrAccessor<NiPoint2>, NiPoint2 *>;
template struct EmitConversion<NiGeometryData::TPtrAccessor<NiPoint3>, NiPoint3 *>;
template NiCamera * NiPointer<NiCamera>::operator->() const;
template NiRefObject * NiPointer<NiRefObject>::Acquire(NiRefObject *);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<float (*)(float, float, float, float, float), &FLerp>;
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template ScreenSplatterTextureManager & BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance();
template struct Emit<bool (*)(float), &RandomBool>;
template struct Emit<float (*)(), &RandomFloatNeg1To1>;
template void NiPointer<NiRefObject>::Release(NiRefObject *);
