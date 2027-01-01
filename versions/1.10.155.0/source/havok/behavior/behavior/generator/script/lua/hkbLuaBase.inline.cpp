// The inline functions and templates of headers that the original's compiler wrote out for hkbLuaBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<hkBool (hkbVariableValue::*)() const, &hkbVariableValue::get<class hkBool>>;
template hkLocalArray<char const *>::hkLocalArray(int);
template hkLocalArray<char const *>::~hkLocalArray();
template void hkRefPtr<hkbDockingTarget>::operator=(hkbDockingTarget *);
template hkbVariableBounds & hkArrayBase<hkbVariableBounds>::operator[](int);
template hkBool hkLocalArray<char const *>::wasReallocated() const;

#ifdef BETAVERSION
template char * hkArray<char, hkContainerHeapAllocator>::expandBy(int);
#endif
