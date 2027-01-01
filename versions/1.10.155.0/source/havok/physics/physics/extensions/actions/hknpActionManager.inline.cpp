// The inline functions and templates of headers that the original's compiler wrote out for hknpActionManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpActionManager;
class __declspec(dllexport) hknpWorld;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpstepinput.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"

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

template hkSignal1<hknpWorld *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpActionManagerEx *, char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpActionManagerEx *, char const *);
template hkSignal2<hknpWorld *, hkVector4f const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpActionManagerEx *, char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpActionManagerEx *, char const *);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hknpAction>>(hkRefPtr<hknpAction> *, int, hkRefPtr<hknpAction> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hknpAction>>(hkRefPtr<hknpAction> *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hknpAction> const * hkAddByteOffsetConst<hkRefPtr<hknpAction>>(hkRefPtr<hknpAction> const *, __int64);
template void hkMemUtil::memCpy<8>(void *, void const *, int);
template void hkMemUtil::memCpyOneAligned<8, 8>(void *, void const *);
template void hkAlgorithm::quickSort<unsigned int>(unsigned int *, int);
template void hkAlgorithm::quickSort<unsigned int, hkAlgorithm::less<unsigned int>>(unsigned int *, int, hkAlgorithm::less<unsigned int>);
template void hkAlgorithm::quickSortRecursive<unsigned int, hkAlgorithm::less<unsigned int>>(unsigned int *, int, int, hkAlgorithm::less<unsigned int>);
template hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefPtr<hknpAction>>::hkArrayBase();
template hkRefPtr<hknpAction>::hkRefPtr(hkRefPtr<hknpAction> const &);
template hkRefPtr<hknpAction>::hkRefPtr(hknpAction *);
template hkSignal1<hknpAction *>::hkSignal1(char const *);
template hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hknpAction>>::~hkArrayBase();
template hkRefPtr<hknpAction>::~hkRefPtr();
template hkSignal1<hknpWorld *>::Slot::~Slot();
template hkSignal2<hknpWorld *, hknpStepInput const &>::Slot::~Slot();
template hkSignal2<hknpWorld *, hkVector4f const &>::Slot::~Slot();
template void hkRefPtr<hknpAction>::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpWorld *>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpStepInput const &>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hkVector4f const &>::Slot::operator delete(void *, unsigned __int64);
template hkRefPtr<hknpAction> & hkArrayBase<hkRefPtr<hknpAction>>::operator[](int);
template struct EmitConversion<hkRefPtr<hknpAction>, hknpAction *>;
template hknpAction * hkRefPtr<hknpAction>::operator->() const;
template unsigned int hkAlgorithm::less<unsigned int>::operator()(unsigned int const &, unsigned int const &);
template void hkArrayBase<hkRefPtr<hknpAction>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkSignal1<hknpAction *>::_fire(hknpAction *);
template void hkArrayBase<hkRefPtr<hknpAction>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hknpAction> const &);
template void hkArrayBase<hkRefPtr<hknpAction>>::clear();
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::clear(int);
template void hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkSignal1<hknpAction *>::fire(hknpAction *);
template int hkArrayBase<hkRefPtr<hknpAction>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hknpAction>>::getSize() const;
template int hkArrayBase<hkRefPtr<hknpAction>>::indexOf(hkRefPtr<hknpAction> const &, int, int) const;
template void hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hknpAction> const &);
template void hkArrayBase<hkRefPtr<hknpAction>>::removeAt(int);
template void hkArrayBase<hkRefPtr<hknpAction>>::removeAtAndCopy(int);
template hknpAction * hkRefPtr<hknpAction>::val() const;

template struct Emit<unsigned int (hknpWorld::*)() const, &hknpWorld::getBodyCapacity>;
