// The inline functions and templates of headers that the original's compiler wrote out for hkStackTracer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkStackTracer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"

template void hkArrayUtil::construct<hkStackTracer::CallTree::Node>(hkStackTracer::CallTree::Node *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkStackTracer::CallTree::Node>(hkStackTracer::CallTree::Node *, int, hkStackTracer::CallTree::Node const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkStackTracer::CallTree::Node>(hkStackTracer::CallTree::Node *, int, hkTrait::TraitBool<1>);
template void hkMath::swap<hkMemoryAllocator *>(hkMemoryAllocator *&, hkMemoryAllocator *&);
template hkStackTracer::CallTree::Node & hkArrayBase<hkStackTracer::CallTree::Node>::operator[](int);
template hkStackTracer::CallTree::Node const & hkArrayBase<hkStackTracer::CallTree::Node>::operator[](int) const;
template void hkArrayBase<hkStackTracer::CallTree::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template hkStackTracer::CallTree::Node & hkArrayBase<hkStackTracer::CallTree::Node>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkStackTracer::CallTree::Node>::_insertAt(hkMemoryAllocator &, int, hkStackTracer::CallTree::Node const *, int);
template hkResult hkArrayBase<hkStackTracer::CallTree::Node>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkStackTracer::CallTree::Node>::_setDataUnchecked(hkStackTracer::CallTree::Node *, int, int);
template void hkArrayBase<hkStackTracer::CallTree::Node>::_spliceInto(hkMemoryAllocator &, int, int, hkStackTracer::CallTree::Node const *, int);
template hkStackTracer::CallTree::Node * hkArrayBase<hkStackTracer::CallTree::Node>::begin();
template hkStackTracer::CallTree::Node const * hkArrayBase<hkStackTracer::CallTree::Node>::begin() const;
template void hkArrayBase<hkStackTracer::CallTree::Node>::clear();
template int hkArrayBase<hkStackTracer::CallTree::Node>::getCapacity() const;
template int hkArrayBase<hkStackTracer::CallTree::Node>::getSize() const;
