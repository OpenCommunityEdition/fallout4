// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"

template hkSignal1<unsigned char>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpShapeManager::MutableShapeInfo *, char const *);
template hkSignal0::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpShapeManager::MutableShapeInfo *, char const *);
template void hkArrayUtil::constructWithCopy<hknpShapeManager::MutableShapeInfo *>(hknpShapeManager::MutableShapeInfo **, int, hknpShapeManager::MutableShapeInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeManager::MutableShapeInfo *>(hknpShapeManager::MutableShapeInfo **, int, hkTrait::TraitBool<1>);
template hkSignal1<unsigned char>::Slot * hkSignal1<unsigned char>::subscribe<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>(hknpShapeManager::MutableShapeInfo *, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char), char const *);
template hkSignal0::Slot * hkSignal0::subscribe<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>(hknpShapeManager::MutableShapeInfo *, void (hknpShapeManager::MutableShapeInfo::*)(), char const *);
template hkBool hkSignal1<unsigned char>::unsubscribe<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>(hknpShapeManager::MutableShapeInfo *, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char));
template hkBool hkSignal0::unsubscribe<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>(hknpShapeManager::MutableShapeInfo *, void (hknpShapeManager::MutableShapeInfo::*)());
template hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpShapeManager::MutableShapeInfo *, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char), char const *);
template hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpShapeManager::MutableShapeInfo *, void (hknpShapeManager::MutableShapeInfo::*)(), char const *);
template hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpShapeManager::MutableShapeInfo *>::hkArrayBase();
template hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::hkFlags();
template hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::~MemberSlot();
template hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>::~MemberSlot();
template hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpShapeManager::MutableShapeInfo *>::~hkArrayBase();
template hkSignal1<unsigned char>::Slot::~Slot();
template void * hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::operator new(unsigned __int64);
template void * hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>::operator new(unsigned __int64);
template void hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::operator delete(void *, unsigned __int64);
template void hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>::operator delete(void *, unsigned __int64);
template void hkSignal1<unsigned char>::Slot::operator delete(void *, unsigned __int64);
template hknpShapeManager::MutableShapeInfo *& hkArrayBase<hknpShapeManager::MutableShapeInfo *>::operator[](int);
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::_pushBack(hkMemoryAllocator &, hknpShapeManager::MutableShapeInfo *const &);
template unsigned int hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::anyIsSet(unsigned char) const;
template hknpShapeManager::MutableShapeInfo *& hkArrayBase<hknpShapeManager::MutableShapeInfo *>::back();
template void hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::call(unsigned char);
template void hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>::call();
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::clear();
template void hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::clear();
template void hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpShapeManager::MutableShapeInfo *>::getCapacity() const;
template int hkArrayBase<hknpShapeManager::MutableShapeInfo *>::getSize() const;
template hkBool hkArrayBase<hknpShapeManager::MutableShapeInfo *>::isEmpty() const;
template unsigned int hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::matchMethod(void const *, int) const;
template unsigned int hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo, void (hknpShapeManager::MutableShapeInfo::*)()>::matchMethod(void const *, int) const;
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::popBack(int);
template void hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::pushBack(hknpShapeManager::MutableShapeInfo *const &);
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::removeAt(int);
template void hkArrayBase<hknpBodyId>::removeAt(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(hkSignal0::Slot *p) { p->hkSignal0::Slot::~Slot(); }
#pragma inline_depth()
