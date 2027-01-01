// The inline functions and templates of headers that the original's compiler wrote out for hkPlatformObjectWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkObjectCopier;
class __declspec(dllexport) hkObjectWriter;
class __declspec(dllexport) hkPlatformObjectWriter;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/hkobjectwriter.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template hkResult hkPointerMap<void const *, void *, hkContainerHeapAllocator>::get(void const *, void **) const;
