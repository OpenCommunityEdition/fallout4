// The inline functions and templates of headers that the original's compiler wrote out for hknpEventDispatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpEventSignal;
class __declspec(dllexport) hknpEventDispatcher;
struct __declspec(dllexport) hknpEvent;
struct __declspec(dllexport) hknpEmptyEvent;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hknpEventDispatcher::Entry>(hknpEventDispatcher::Entry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpEventDispatcher::Entry>(hknpEventDispatcher::Entry *, int, hkTrait::TraitBool<0>);
template hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpEventDispatcher::Entry>::hkArrayBase();
template hkEnum<hknpEventType::Enum, unsigned short>::hkEnum();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::hkSignal2(char const *);
template hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpEventDispatcher::Entry>::~hkArrayBase();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::~hkSignal2();
template void hkEnum<hknpEventType::Enum, unsigned short>::operator=(hknpEventType::Enum);
template struct EmitConversion<hkEnum<hknpEventType::Enum, unsigned short>, hknpEventType::Enum>;
template void hkArrayBase<hknpEventDispatcher::Entry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::_fire(hknpEventHandlerInput const &, hknpEvent const &);
template hkResult hkArrayBase<hknpEventDispatcher::Entry>::_reserve(hkMemoryAllocator &, int);
template hknpEventDispatcher::Entry * hkArrayBase<hknpEventDispatcher::Entry>::begin();
template void hkArrayBase<hknpEventDispatcher::Entry>::clear();
template void hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::clearAndDeallocate();
template struct Emit<void (hknpEventDispatcher::Entry::*)(const hknpEventHandlerInput &, const hknpEvent &), &hknpEventDispatcher::Entry::execEntry>;
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::fire(hknpEventHandlerInput const &, hknpEvent const &);
template int hkArrayBase<hknpEventDispatcher::Entry>::getCapacity() const;
template int hkArrayBase<hknpEventDispatcher::Entry>::getSize() const;
template hkResult hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::reserve(int);
