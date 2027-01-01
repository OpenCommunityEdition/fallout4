// The inline functions and templates of headers that the original's compiler wrote out for ScreenSplatter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSplatterExtraData;
class __declspec(dllexport) NiPoint2;

#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/screensplatter.h"
#include "shared/misc/screensplatter.local.h"

template BSTArray<unsigned short, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTSingletonImplicit<ScreenSplatterTextureManager>::BSTSingletonImplicit();
template NiPointer<NiRefObject>::NiPointer(NiRefObject *);
template NiGeometryData::TPtrAccessor<NiPoint2>::TPtrAccessor(NiGeometryData::TPtrAllocation<NiPoint2> const &);
template NiGeometryData::TPtrAccessor<NiPoint3>::TPtrAccessor(NiGeometryData::TPtrAllocation<NiPoint3> const &);
template BSTArray<unsigned short, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonImplicit<ScreenSplatterTextureManager>::~BSTSingletonImplicit();
template NiPointer<NiRefObject>::~NiPointer();
template unsigned short & BSTArray<unsigned short, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiCamera * NiPointer<NiCamera>::operator->() const;
template NiRefObject * NiPointer<NiRefObject>::Acquire(NiRefObject *);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template ScreenSplatterTextureManager & BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance();
template void NiPointer<NiRefObject>::Release(NiRefObject *);
