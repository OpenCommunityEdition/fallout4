// The inline functions and templates of headers that the original's compiler wrote out for hkbGenerateUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/utils/hkbgenerateutils.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>();
template hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>();
template hkbSceneCharacters::SceneCharacterInfo *& hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::operator[](int);
template int hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::getSize() const;
