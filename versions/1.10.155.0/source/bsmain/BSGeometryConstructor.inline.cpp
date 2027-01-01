// The inline functions and templates of headers that the original's compiler wrote out for BSGeometryConstructor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSBoxConstructor;
class __declspec(dllexport) BSCapsuleConstructor;
class __declspec(dllexport) BSCircleConstructor;
class __declspec(dllexport) BSCylinderConstructor;
class __declspec(dllexport) BSDiskConstructor;
class __declspec(dllexport) BSFlatQuadConstructor;
class __declspec(dllexport) BSRingConstructor;
class __declspec(dllexport) BSRoundedConeSupportFunctor;
class __declspec(dllexport) BSSphereConstructor;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsshapeconstructor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"

template BSScrapArray<NiColorA>::BSScrapArray();
template BSTArray<NiColorA, BSScrapArrayAllocator>::BSTArray();
template BSTArray<NiColorA, BSScrapArrayAllocator>::~BSTArray();
template NiColorA & BSTArray<NiColorA, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiColorA, BSScrapArrayAllocator>::SetSize(unsigned int);
