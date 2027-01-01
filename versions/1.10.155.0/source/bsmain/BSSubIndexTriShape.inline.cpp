// The inline functions and templates of headers that the original's compiler wrote out for BSSubIndexTriShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) BSSubIndexTriShape;
class __declspec(dllexport) BSSegmentDataStorage;

#include "bsmain/bssegmentdatastorage.h"
#include "bsmain/bssubindextrishape.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> & (BSGeometrySegmentData::*)(), &BSGeometrySegmentData::QSharedData>;
