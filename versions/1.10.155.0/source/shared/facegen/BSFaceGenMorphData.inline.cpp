// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenMorphData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFaceGenMorphData;
struct __declspec(dllexport) WrinkleWeightData;
class __declspec(dllexport) BSFaceGenBaseMorphExtraData;
class __declspec(dllexport) BSFaceGenMorphDataHair;
class __declspec(dllexport) BSFaceGenMorphDataHead;
struct __declspec(dllexport) FffTriMorphS;
namespace BSResource { struct __declspec(dllexport) ID; }

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "facegen/trifileio.hpp"
#include "facegen/vect3.hpp"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/facegen/bsfacegenmorphdata.local.h"

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<ExtractWrinkleDataFunctor>(NiAVObject *, ExtractWrinkleDataFunctor &);
template unsigned char && std::move<unsigned char &>(unsigned char &);
template BSTArray<unsigned char, BSTSmallArrayHeapAllocator<4>>::BSTArray();
template BSTSmallArray<unsigned char, 4>::BSTSmallArray();
template BSTArray<unsigned char, BSTSmallArrayHeapAllocator<4>>::~BSTArray();
template unsigned char const & BSTArray<unsigned char, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int) const;
template FR2Vect3TC<float> const & BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<unsigned char, BSTSmallArrayHeapAllocator<4>>::Add(unsigned char &&);
template unsigned int BSTArray<unsigned char, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();
template void BSTArray<unsigned char, BSTSmallArrayHeapAllocator<4>>::Clear(bool);
template void BSTArray<unsigned char, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);
