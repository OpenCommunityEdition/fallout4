// The inline functions and templates of headers that the original's compiler wrote out for hkbPoseStoringGeneratorOutputListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorOutputListener;

#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template int hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template void hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::clear();
template int hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::getWithDefault(hkbNode const *, int) const;
template void hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::reserve(int);
