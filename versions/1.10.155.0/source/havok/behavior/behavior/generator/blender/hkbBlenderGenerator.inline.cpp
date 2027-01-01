// The inline functions and templates of headers that the original's compiler wrote out for hkbBlenderGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBlenderGeneratorChild;
class __declspec(dllexport) hkbBoneWeightArray;
class __declspec(dllexport) hkbBlenderGenerator;
class __declspec(dllexport) hkReferencedObject;

#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkbGeneratorSyncInfo & hkbBehaviorGraph::accessSyncInfo<0>(hkbGenerator const *);
template void hkArrayUtil::construct<hkbBlenderGenerator::ChildInternalState>(hkbBlenderGenerator::ChildInternalState *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbBlenderGeneratorChild *>(hkbBlenderGeneratorChild **, int, hkbBlenderGeneratorChild *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbGenerator *>(hkbGenerator **, int, hkbGenerator *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbGeneratorSyncInfo *>(hkbGeneratorSyncInfo **, int, hkbGeneratorSyncInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBlenderGeneratorChild *>(hkbBlenderGeneratorChild **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbGenerator *>(hkbGenerator **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbGeneratorSyncInfo *>(hkbGeneratorSyncInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBlenderGenerator::ChildInternalState>(hkbBlenderGenerator::ChildInternalState *, int, hkTrait::TraitBool<1>);
template hkbGenerator ** hkAllocateStack<hkbGenerator *>(int, char const *);
template hkbGeneratorSyncInfo ** hkAllocateStack<hkbGeneratorSyncInfo *>(int, char const *);
template void hkDeallocateStack<hkbGenerator *>(hkbGenerator **, int);
template void hkDeallocateStack<hkbGeneratorSyncInfo *>(hkbGeneratorSyncInfo **, int);
template void hkAlgorithm::swap<short>(short &, short &);
template hkArray<short, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbGenerator *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbBlenderGeneratorChild *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbBlenderGeneratorChild *>::hkArrayBase();
template hkArrayBase<hkbGenerator *>::hkArrayBase();
template hkArrayBase<hkbGeneratorSyncInfo *>::hkArrayBase();
template hkArrayBase<hkbBlenderGenerator::ChildInternalState>::hkArrayBase();
template hkLocalArray<hkbGenerator *>::hkLocalArray(int);
template hkLocalArray<hkbGeneratorSyncInfo *>::hkLocalArray(int);
template hkRefPtr<hkbBoneWeightArray>::hkRefPtr();
template hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbGenerator *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBlenderGeneratorChild *>::~hkArrayBase();
template hkArrayBase<hkbGenerator *>::~hkArrayBase();
template hkArrayBase<hkbGeneratorSyncInfo *>::~hkArrayBase();
template hkArrayBase<hkbBlenderGenerator::ChildInternalState>::~hkArrayBase();
template hkLocalArray<hkbGenerator *>::~hkLocalArray();
template hkLocalArray<hkbGeneratorSyncInfo *>::~hkLocalArray();
template hkRefPtr<hkbBoneWeightArray>::~hkRefPtr();
template hkbBlenderGeneratorChild *& hkArrayBase<hkbBlenderGeneratorChild *>::operator[](int);
template hkbGeneratorSyncInfo *& hkArrayBase<hkbGeneratorSyncInfo *>::operator[](int);
template hkbBlenderGenerator::ChildInternalState & hkArrayBase<hkbBlenderGenerator::ChildInternalState>::operator[](int);
template struct EmitConversion<hkRefPtr<hkbBoneWeightArray>, hkbBoneWeightArray *>;
template hkbBoneWeightArray * hkRefPtr<hkbBoneWeightArray>::operator->() const;
template void hkArrayBase<hkbBlenderGeneratorChild *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbGenerator *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbGeneratorSyncInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBlenderGenerator::ChildInternalState>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBlenderGeneratorChild *>::_pushBack(hkMemoryAllocator &, hkbBlenderGeneratorChild *const &);
template void hkArrayBase<hkbGenerator *>::_pushBack(hkMemoryAllocator &, hkbGenerator *const &);
template void hkArrayBase<hkbGeneratorSyncInfo *>::_pushBack(hkMemoryAllocator &, hkbGeneratorSyncInfo *const &);
template hkResult hkArrayBase<hkbBlenderGeneratorChild *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbBlenderGenerator::ChildInternalState>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbBlenderGeneratorChild *>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbBlenderGenerator::ChildInternalState>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkbBlenderGeneratorChild *>::_setSize(hkMemoryAllocator &, int, hkbBlenderGeneratorChild *const &);
template void hkArrayBase<hkbBlenderGenerator::ChildInternalState>::_setSize(hkMemoryAllocator &, int);
template hkbBlenderGeneratorChild ** hkArrayBase<hkbBlenderGeneratorChild *>::begin();
template hkbGenerator ** hkArrayBase<hkbGenerator *>::begin();
template hkbGeneratorSyncInfo ** hkArrayBase<hkbGeneratorSyncInfo *>::begin();
template hkbBlenderGenerator::ChildInternalState * hkArrayBase<hkbBlenderGenerator::ChildInternalState>::begin();
template void hkArrayBase<hkbBlenderGeneratorChild *>::clear();
template void hkArrayBase<hkbGenerator *>::clear();
template void hkArrayBase<hkbGeneratorSyncInfo *>::clear();
template void hkArrayBase<hkbBlenderGenerator::ChildInternalState>::clear();
template void hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbGenerator *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbBlenderGeneratorChild *>::getCapacity() const;
template int hkArrayBase<hkbGenerator *>::getCapacity() const;
template int hkArrayBase<hkbGeneratorSyncInfo *>::getCapacity() const;
template int hkArrayBase<hkbBlenderGenerator::ChildInternalState>::getCapacity() const;
template int hkArrayBase<hkbGeneratorSyncInfo *>::getSize() const;
template int hkArrayBase<hkbBlenderGenerator::ChildInternalState>::getSize() const;
template void hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator>::pushBack(hkbBlenderGeneratorChild *const &);
template void hkArray<hkbGenerator *, hkContainerHeapAllocator>::pushBack(hkbGenerator *const &);
template void hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::pushBack(hkbGeneratorSyncInfo *const &);
template hkResult hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::reserveExactly(int);
template void hkRefPtr<hkbBoneWeightArray>::setAndDontIncrementRefCount(hkbBoneWeightArray *);
template void hkArray<hkbBlenderGeneratorChild *, hkContainerHeapAllocator>::setSize(int, hkbBlenderGeneratorChild *const &);
template void hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::setSize(int);
template hkbBoneWeightArray * hkRefPtr<hkbBoneWeightArray>::val() const;
template hkBool hkLocalArray<hkbGenerator *>::wasReallocated() const;
template hkBool hkLocalArray<hkbGeneratorSyncInfo *>::wasReallocated() const;

template void hkArrayBase<float>::_pushBack(hkMemoryAllocator &, float const &);
template void hkArray<float, hkContainerHeapAllocator>::pushBack(float const &);
