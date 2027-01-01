// The inline functions and templates of headers that the original's compiler wrote out for hkpPhysicsMigrationUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRefVariant;
class __declspec(dllexport) hknpBreakableConstraintData;
class __declspec(dllexport) hknpMalleableConstraintData;
class __declspec(dllexport) hknpPhysicsSceneData;
class __declspec(dllexport) hknpStaticCompoundShape;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/serialize/resource/hkobjectresource.h"
#include "havok/common/serialize/resourcedatabase/hkresourcehandle.h"
#include "havok/common/serialize/util/hkrootlevelcontainer.h"
#include "havok/common/serialize/util/hkserializeutil.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/constraint/breakable/hknpbreakableconstraintdata.h"
#include "havok/physics/physics/dynamics/constraint/bridge/hknpbridgeconstraintatom.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicsscenedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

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

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hknpShapeInstance const * hkAddByteOffsetConst<hknpShapeInstance>(hknpShapeInstance const *, __int64);
template hkArray<char, hkContainerHeapAllocator>::hkArray();
template hkArray<hkResourceContainer *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkResourceHandle *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpShapeInstance, hkContainerTempAllocator>::hkArray();
template hkArrayBase<char>::hkArrayBase();
template hkArrayBase<hkResourceContainer *>::hkArrayBase();
template hkArrayBase<hkResourceHandle *>::hkArrayBase();
template hkRefPtr<hknpShape const>::hkRefPtr();
template hkRefPtr<hkReferencedObject>::hkRefPtr(hkRefPtr<hkReferencedObject> const &);
template hkRefPtr<hknpPhysicsSystemData>::hkRefPtr();
template hkArray<char, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkResourceContainer *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkResourceHandle *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpShapeInstance, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkResourceContainer *>::~hkArrayBase();
template hkArrayBase<hkResourceHandle *>::~hkArrayBase();
template hkBool hkEnum<hkcdShapeType::ShapeTypeEnum, unsigned char>::operator!=(hkcdShapeType::ShapeTypeEnum) const;
template hkResourceContainer *& hkArrayBase<hkResourceContainer *>::operator[](int);
template hkResourceHandle *& hkArrayBase<hkResourceHandle *>::operator[](int);
template hknpShapeInstance & hkArrayBase<hknpShapeInstance>::operator[](int);
template hkRootLevelContainer::NamedVariant & hkArrayBase<hkRootLevelContainer::NamedVariant>::operator[](int);
template hkRootLevelContainer::NamedVariant const & hkArrayBase<hkRootLevelContainer::NamedVariant>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkReferencedObject>, hkReferencedObject *>;
template hknpShape * hkPointerMapCast<hknpShape *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hknpShape *, unsigned __int64>::StoreCast(hknpShape *);
template void hkArrayBase<hkResourceContainer *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkResourceHandle *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkRefPtr<hknpPhysicsSystemData> & hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeInstance>::_pushBack(hkMemoryAllocator &, hknpShapeInstance const &);
template char * hkArrayBase<char>::begin();
template void hkArrayBase<hkResourceContainer *>::clear();
template void hkArrayBase<hkResourceHandle *>::clear();
template void hkArray<char, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkResourceContainer *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkResourceHandle *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpShapeInstance, hkContainerTempAllocator>::clearAndDeallocate();
template hkRefPtr<hknpPhysicsSystemData> & hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkResourceContainer *>::getCapacity() const;
template int hkArrayBase<hkResourceHandle *>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::getCapacity() const;
template int hkArrayBase<hkRootLevelContainer::NamedVariant>::getCapacity() const;
template struct Emit<const char * (hkRootLevelContainer::NamedVariant::*)() const, &hkRootLevelContainer::NamedVariant::getName>;
template struct Emit<void * (hkRootLevelContainer::NamedVariant::*)() const, &hkRootLevelContainer::NamedVariant::getObject>;
template int hkArrayBase<char>::getSize() const;
template int hkArrayBase<hkResourceContainer *>::getSize() const;
template int hkArrayBase<hkResourceHandle *>::getSize() const;
template int hkArrayBase<hkRootLevelContainer::NamedVariant>::getSize() const;
template void hkArray<hkResourceHandle *, hkContainerHeapAllocator>::pushBack(hkResourceHandle *const &);
template void hkArray<hknpShapeInstance, hkContainerTempAllocator>::pushBack(hknpShapeInstance const &);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::removeAt(int);
template void hkRefPtr<hkLocalFrame>::setAndDontIncrementRefCount(hkLocalFrame *);
template hkReferencedObject * hkRefPtr<hkReferencedObject>::val() const;
