// The inline functions and templates of headers that the original's compiler wrote out for hkbUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbNodeInfo;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
float (*phkMath_pow)(const float, const float) = &hkMath::pow;
template int hkPointerMap<int, bool, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkbEventPayload * hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::LoadCast<hkbEventPayload *>(unsigned __int64);
template unsigned __int64 hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, bool, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::StoreCast<hkbEventPayload *>(hkbEventPayload *);
template unsigned __int64 hkPointerMap<int, bool, hkContainerHeapAllocator>::StoreCast<bool>(bool);
template void hkArrayUtil::constructWithCopy<hkbUtils::NodeBehaviorPair>(hkbUtils::NodeBehaviorPair *, int, hkbUtils::NodeBehaviorPair const &, hkTrait::TraitBool<0>);
template hkbUtils::NodeBehaviorPair const * hkAddByteOffsetConst<hkbUtils::NodeBehaviorPair>(hkbUtils::NodeBehaviorPair const *, __int64);
template hkbEvent * hkAllocateStack<hkbEvent>(int, char const *);
template void hkDeallocateStack<hkbEvent>(hkbEvent *, int);
template hkFixedArray<hkbEvent>::hkFixedArray();
template hkLocalBuffer<hkbEvent>::hkLocalBuffer(int, char const *);
template hkLocalPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkPadSpu<hkbEvent *>::hkPadSpu();
template hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::InternalInitializer);
template hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkLocalBuffer<hkbEvent>::~hkLocalBuffer();
template hkLocalPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::~hkLocalPointerMap();
template hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::~hkPointerMap();
template void hkPadSpu<hkbEvent *>::operator=(hkbEvent *);
template hkbEvent & hkFixedArray<hkbEvent>::operator[](int);
template struct EmitConversion<hkPadSpu<hkbEvent *>, hkbEvent *>;
template hkbEventPayload * hkPointerMapCast<hkbEventPayload *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkbEventPayload *, unsigned __int64>::StoreCast(hkbEventPayload *);
template unsigned __int64 hkPointerMapCast<bool, unsigned __int64>::StoreCast(bool);
template void hkArrayBase<hkbUtils::NodeBehaviorPair>::_pushBack(hkMemoryAllocator &, hkbUtils::NodeBehaviorPair const &);
template hkResult hkArrayBase<short>::_reserveExactly(hkMemoryAllocator &, int);
template hkbNodeInfo *& hkArrayBase<hkbNodeInfo *>::back();
template void ** hkArrayBase<void *>::begin();
template Dummy * hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::findKey(int) const;
template Dummy * hkPointerMap<int, bool, hkContainerHeapAllocator>::getIterator() const;
template int hkPointerMap<int, bool, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<int, bool, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkPointerMap<int, bool, hkContainerHeapAllocator>::getSize() const;
template hkbEventPayload * hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned int hkLocalPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::insert(int, hkbEventPayload *);
template unsigned int hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::insert(int, hkbEventPayload *);
template unsigned int hkPointerMap<int, bool, hkContainerHeapAllocator>::insert(int, bool);
template unsigned int hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::insert(hkbNode const *, int);
template hkBool hkPointerMap<int, hkbEventPayload *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkPointerMap<int, bool, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkbNode *, hkContainerTempAllocator>::pushBack(hkbNode *const &);
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::pushBack(hkbUtils::NodeBehaviorPair const &);
template hkResult hkArray<short, hkContainerHeapAllocator>::reserveExactly(int);
template hkbEvent * hkPadSpu<hkbEvent *>::val() const;
