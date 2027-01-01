// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorSyncInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbReferencedGeneratorSyncInfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayBase<int>::_setData(int *, int, int, hkTrait::TraitBool<1>);
template struct Emit<void (hkbGeneratorSyncInfo::SyncPoint::*)(), &hkbGeneratorSyncInfo::SyncPoint::init>;
template struct Emit<bool (hkbGeneratorSyncInfo::ActiveInterval::*)() const, &hkbGeneratorSyncInfo::ActiveInterval::isValid>;
template void hkArrayBase<int>::setDataUserFree(int *, int, int);
