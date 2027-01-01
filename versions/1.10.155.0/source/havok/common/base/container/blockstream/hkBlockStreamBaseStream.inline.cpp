// The inline functions and templates of headers that the original's compiler wrote out for hkBlockStreamBaseStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) Stream; }
namespace hkBlockStreamBase { struct __declspec(dllexport) Block; }
struct __declspec(dllexport) hkCheckDeterminismUtil;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkBlockStreamBase::Block *>(hkBlockStreamBase::Block **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkBlockStreamBase::Block *>(hkBlockStreamBase::Block **, int, hkBlockStreamBase::Block *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkBlockStreamBase::Block *>(hkBlockStreamBase::Block **, int, hkBlockStreamBase::Block *const &, hkTrait::TraitBool<1>);
template hkBlockStreamBase::Block *& hkArrayBase<hkBlockStreamBase::Block *>::operator[](int);
template hkBlockStreamBase::Block *const & hkArrayBase<hkBlockStreamBase::Block *>::operator[](int) const;
template struct EmitConversion<hkPadSpu<hkBlockStreamAllocator *>, hkBlockStreamAllocator *>;
template void hkArrayBase<hkBlockStreamBase::Block *>::_insertAt(hkMemoryAllocator &, int, hkBlockStreamBase::Block *const *, int);
template void hkArrayBase<hkBlockStreamBase::Block *>::_pushBack(hkMemoryAllocator &, hkBlockStreamBase::Block *const &);
template hkResult hkArrayBase<hkBlockStreamBase::Block *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkBlockStreamBase::Block *>::_spliceInto(hkMemoryAllocator &, int, int, hkBlockStreamBase::Block *const *, int);
template hkBlockStreamBase::Block ** hkArrayBase<hkBlockStreamBase::Block *>::begin();
template int hkArrayBase<hkBlockStreamBase::Block *>::getSize() const;
template void hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::insertAt(int, hkBlockStreamBase::Block *const *, int);
template hkBool hkArrayBase<hkBlockStreamBase::Block *>::isEmpty() const;
template void hkArrayBase<hkBlockStreamBase::Block *>::popBack(int);
template void hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::pushBack(hkBlockStreamBase::Block *const &);
template hkResult hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::reserve(int);
template void hkArrayBase<hkBlockStreamBase::Block *>::setSizeUnchecked(int);
