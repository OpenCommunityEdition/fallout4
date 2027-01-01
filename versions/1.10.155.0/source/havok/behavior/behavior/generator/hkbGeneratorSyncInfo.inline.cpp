// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorSyncInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbReferencedGeneratorSyncInfo;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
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

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbGeneratorSyncInfo::ActiveInterval(a0); }
void EmitCall2(void *p) { ::new (p) hkbGeneratorSyncInfo::SyncPoint(); }
#pragma inline_depth()
