// The inline functions and templates of headers that the original's compiler wrote out for hkbGenerateUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBehaviorGraph;

#include "havok/behavior/behavior/utils/hkbgenerateutils.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/multithreaded/hkbbehaviorjob.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::hkArrayBase();
template hkFixedArray<hkbBehaviorGraph::GenerateWorkingData>::hkFixedArray();
template hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>::hkPadSpu();
template void hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>::operator=(hkbBehaviorGraph::GenerateWorkingData *);
template hkbSceneCharacters::SceneCharacterInfo *& hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::operator[](int);
template hkbGenerateNodesJob *const & hkArrayBase<hkbGenerateNodesJob *>::operator[](int) const;
template struct EmitConversion<hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>, hkbBehaviorGraph::GenerateWorkingData *>;
template struct Emit<const hkArray<hkbGenerateNodesJob *, hkContainerHeapAllocator> & (hkbBehaviorGraph::*)() const, &hkbBehaviorGraph::getBehaviorJobs>;
template int hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::getSize() const;
template hkbBehaviorGraph::GenerateWorkingData * hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>::val() const;
