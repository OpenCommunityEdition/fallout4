// The inline functions and templates of headers that the original's compiler wrote out for VDBOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstscattertable.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/visualize/hkprocessfactory.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template hkProcessFactory::ProcessIdPair const & hkArrayBase<hkProcessFactory::ProcessIdPair>::operator[](int) const;
template hkProcessFactory & hkSingleton<hkProcessFactory>::getInstance();
template struct Emit<const hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator> & (hkProcessFactory::*)() const, &hkProcessFactory::getName2CreationFunction>;
template int hkArrayBase<hkProcessFactory::ProcessIdPair>::getSize() const;
#endif
