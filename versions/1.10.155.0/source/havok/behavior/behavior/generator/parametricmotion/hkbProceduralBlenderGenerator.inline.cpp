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

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkbBlenderGenerator>::hkRefPtr(hkRefPtr<hkbBlenderGenerator> const &);
template hkRefPtr<hkbBlenderGenerator>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbBlenderGenerator>::hkRefPtr();
template hkRefPtr<hkbBlenderGenerator>::~hkRefPtr();
template void hkRefPtr<hkbBlenderGenerator>::operator=(hkbBlenderGenerator *);
template struct EmitConversion<hkRefPtr<hkbBlenderGenerator>, hkbBlenderGenerator *>;
template hkbBlenderGenerator * hkRefPtr<hkbBlenderGenerator>::operator->() const;
template hkbNodeChildInfo & hkArrayBase<hkbNodeChildInfo>::_expandOne(hkMemoryAllocator &);
template hkbNodeChildInfo & hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::expandOne();
template void hkRefPtr<hkbBlenderGenerator>::setAndDontIncrementRefCount(hkbBlenderGenerator *);
template hkbBlenderGenerator * hkRefPtr<hkbBlenderGenerator>::val() const;
