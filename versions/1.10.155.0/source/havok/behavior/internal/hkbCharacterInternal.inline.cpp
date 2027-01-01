// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterInternal.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbWorld;

#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkbProjectData * hkRefPtr<hkbProjectData>::operator->() const;
template hkbProjectStringData * hkRefPtr<hkbProjectStringData>::operator->() const;
template hkbScriptAssetLoader::ScriptEntry * hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::getWithDefault(char const *, hkbScriptAssetLoader::ScriptEntry *) const;
template hkBool hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::hasKey(char const *) const;
