// The inline functions and templates of headers that the original's compiler wrote out for BSShaderUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSOcclusionPlane;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSSceneGraph;
class __declspec(dllexport) NiAccumulator;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) NiAVObject;

#include "bscore/bsscraparray.h"
#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsocclusionplane.h"
#include "bsmain/bsscenegraph.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"

template BSScrapArray<BSGraphics::TriShape *>::BSScrapArray(unsigned int, unsigned int);
template BSStaticArray<unsigned int>::BSStaticArray<unsigned int>();
template BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSStaticArray<unsigned int>::~BSStaticArray<unsigned int>();
template BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::~BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>();
template BSTriShape *& BSTArray<BSTriShape *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSGraphics::TriShape *& BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
