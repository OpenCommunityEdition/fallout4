// The inline functions and templates of headers that the original's compiler wrote out for BSSegmentDataStorage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bssegmentdatastorage.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const NiPointer<BSGeometrySegmentData> & (BSSegmentDataStorage::*)() const, &BSSegmentDataStorage::QSegmentData>;
