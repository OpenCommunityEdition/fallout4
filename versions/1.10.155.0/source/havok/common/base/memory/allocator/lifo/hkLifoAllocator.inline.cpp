// The inline functions and templates of headers that the original's compiler wrote out for hkLifoAllocator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkLifoAllocator;
#ifdef BETAVERSION
class __declspec(dllexport) hkMemoryAllocator;
#endif

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkLifoAllocator::Implementation * hkMemoryAllocator::_blockAlloc<hkLifoAllocator::Implementation>(int);
template void hkArrayUtil::construct<hkLifoAllocator::Implementation::NonLifoFree>(hkLifoAllocator::Implementation::NonLifoFree *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<void *>(void **, int, void *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<void *>(void **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkLifoAllocator::Implementation::NonLifoFree>(hkLifoAllocator::Implementation::NonLifoFree *, int, hkTrait::TraitBool<0>);
template hkArrayBase<void *>::hkArrayBase<void *>();
template hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>();
template hkArrayBase<void *>::~hkArrayBase<void *>();
template hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::~hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>();
template void *& hkArrayBase<void *>::operator[](int);
template hkLifoAllocator::Implementation::NonLifoFree & hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::operator[](int);
template void hkArrayBase<void *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_clearAndDeallocate(hkMemoryAllocator &);
template hkLifoAllocator::Implementation::NonLifoFree * hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandAt(hkMemoryAllocator &, int, int);
template hkLifoAllocator::Implementation::NonLifoFree & hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<void *>::_pushBack(hkMemoryAllocator &, void *const &);
template hkResult hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_reserve(hkMemoryAllocator &, int);
template void *& hkArrayBase<void *>::back();
template hkLifoAllocator::Implementation::NonLifoFree & hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::back();
template void hkArrayBase<void *>::clear();
template void hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::clear();
template int hkArrayBase<void *>::getCapacity() const;
template int hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::getCapacity() const;
template int hkArrayBase<void *>::getSize() const;
template int hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::getSize() const;
template hkBool hkArrayBase<void *>::isEmpty() const;
template void hkArrayBase<void *>::popBack(int);
template void hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack(int);
