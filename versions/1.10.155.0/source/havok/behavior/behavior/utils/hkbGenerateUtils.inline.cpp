// The inline functions and templates of headers that the original's compiler wrote out for hkbGenerateUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/utils/hkbgenerateutils.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>();
template hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>();
template hkFixedArray<hkbBehaviorGraph::GenerateWorkingData>::hkFixedArray<hkbBehaviorGraph::GenerateWorkingData>();
template hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>::hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>();
template void hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>::operator=(hkbBehaviorGraph::GenerateWorkingData *);
template hkbSceneCharacters::SceneCharacterInfo *& hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::operator[](int);
template hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>::operator hkbBehaviorGraph::GenerateWorkingData *() const;
template int hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::getSize() const;
template hkbBehaviorGraph::GenerateWorkingData * hkPadSpu<hkbBehaviorGraph::GenerateWorkingData *>::val() const;
