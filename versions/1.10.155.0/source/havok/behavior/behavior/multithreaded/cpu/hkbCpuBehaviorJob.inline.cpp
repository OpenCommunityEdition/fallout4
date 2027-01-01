// The inline functions and templates of headers that the original's compiler wrote out for hkbCpuBehaviorJob.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGenerateNodesJob;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/multithreaded/hkbbehaviorjob.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::constructWithCopy<hkbGenerateNodesJob *>(hkbGenerateNodesJob **, int, hkbGenerateNodesJob *const &, hkTrait::TraitBool<1>);
template hkbModifier ** hkAllocateStack<hkbModifier *>(int, char const *);
template void hkDeallocateStack<hkbModifier *>(hkbModifier **, int);
template hkLocalArray<hkbModifier *>::hkLocalArray(int);
template hkLocalArray<hkbModifier *>::~hkLocalArray();
template void hkEnum<hkbNodeType, int>::operator=(hkbNodeType);
template hkBool hkEnum<hkbNodeType, int>::operator==(hkbNodeType) const;
template struct EmitConversion<hkEnum<hkbNodeType, int>, hkbNodeType>;
template void hkArrayBase<hkbGenerateNodesJob *>::_pushBack(hkMemoryAllocator &, hkbGenerateNodesJob *const &);
template hkbFootIkDriver::InternalLegData * hkArrayBase<hkbFootIkDriver::InternalLegData>::begin();
template void hkArray<hkbGenerateNodesJob *, hkContainerHeapAllocator>::pushBack(hkbGenerateNodesJob *const &);
template hkBool hkLocalArray<hkbModifier *>::wasReallocated() const;
