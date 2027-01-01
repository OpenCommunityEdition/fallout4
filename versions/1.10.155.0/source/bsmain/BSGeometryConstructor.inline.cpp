// The inline functions and templates of headers that the original's compiler wrote out for BSGeometryConstructor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSArrowConstructor;
class __declspec(dllexport) BSBoxConstructor;
class __declspec(dllexport) BSCapsuleConstructor;
class __declspec(dllexport) BSCircleConstructor;
class __declspec(dllexport) BSCylinderConstructor;
class __declspec(dllexport) BSDiskConstructor;
class __declspec(dllexport) BSFlatQuadConstructor;
class __declspec(dllexport) BSOrientedBoxConstructor;
class __declspec(dllexport) BSRingConstructor;
class __declspec(dllexport) BSRoundedConeSupportFunctor;
class __declspec(dllexport) BSSphereConstructor;
class __declspec(dllexport) BSNiLinesConstructor;
class __declspec(dllexport) BSNiTriShapeConstructor;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsnilinesconstructor.h"
#include "bsmain/bsnitrishapeconstructor.h"
#include "bsmain/bsshapeconstructor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template BSScrapArray<NiColorA>::BSScrapArray();
template BSSupportedShapeConstructor<BSRoundedConeSupportFunctor>::BSSupportedShapeConstructor(BSRoundedConeSupportFunctor const &);
template BSTArray<NiColorA, BSScrapArrayAllocator>::BSTArray();
template BSSupportedShapeConstructor<BSRoundedConeSupportFunctor>::~BSSupportedShapeConstructor();
template BSTArray<NiColorA, BSScrapArrayAllocator>::~BSTArray();
template NiColorA & BSTArray<NiColorA, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSSupportedShapeConstructor<BSRoundedConeSupportFunctor>::CreateTriangleData(BSScrapArray<NiPoint3> &, BSScrapArray<NiColorA> &, BSScrapArray<unsigned short> &);
template bool BSSupportedShapeConstructor<BSRoundedConeSupportFunctor>::CreateWireData(BSScrapArray<NiPoint3> &, BSScrapArray<NiColorA> &, BSScrapArray<unsigned char> &);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiColorA, BSScrapArrayAllocator>::SetSize(unsigned int);
