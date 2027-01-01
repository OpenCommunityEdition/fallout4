// The inline functions and templates of headers that the original's compiler wrote out for hkbProceduralBlenderGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbProceduralBlenderGenerator;

#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/parametricmotion/hkbproceduralblendergenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbBlenderGenerator>::hkRefPtr(hkRefPtr<hkbBlenderGenerator> const &);
template hkRefPtr<hkbBlenderGenerator>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbBlenderGenerator>::hkRefPtr();
template hkRefPtr<hkbBlenderGenerator>::~hkRefPtr();
template void hkRefPtr<hkbBlenderGenerator>::operator=(hkbBlenderGenerator *);
template hkbBlenderGenerator * hkRefPtr<hkbBlenderGenerator>::operator->() const;
template hkbNodeChildInfo & hkArrayBase<hkbNodeChildInfo>::_expandOne(hkMemoryAllocator &);
template hkbNodeChildInfo & hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::expandOne();
template void hkRefPtr<hkbBlenderGenerator>::setAndDontIncrementRefCount(hkbBlenderGenerator *);
template hkbBlenderGenerator * hkRefPtr<hkbBlenderGenerator>::val() const;
