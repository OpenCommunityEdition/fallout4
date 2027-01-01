// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldSnapshot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpDefaultExternMeshShapeGeometry;
class __declspec(dllexport) hknpExternMeshShape;
class __declspec(dllexport) hknpWorldSnapshot;
class __declspec(dllexport) hknpBody;
class __declspec(dllexport) hknpMotion;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hknpMotionManager;
class __declspec(dllexport) hknpConstraintManager;
class __declspec(dllexport) hkOstream;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpdefaultexternmeshshapegeometry.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/extensions/worldsnapshot/hknpworldsnapshot.h"
#include "havok/physics/physics/extensions/worldsnapshot/hknpworldsnapshot.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/extensions/worldsnapshot/hknpworldsnapshot.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::constructWithCopy<hknpBody>(hknpBody *, int, hknpBody const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpMotion>(hknpMotion *, int, hknpMotion const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<ObjectConverter::ReplacedGeometry>(ObjectConverter::ReplacedGeometry *, int, hkTrait::TraitBool<1>);
template hkArray<ObjectConverter::ReplacedGeometry, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpBody, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpMotion, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<ObjectConverter::ReplacedGeometry>::hkArrayBase();
template hkArrayBase<hknpBody>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMotion>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<ObjectConverter::ReplacedGeometry, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<ObjectConverter::ReplacedGeometry>::~hkArrayBase();
template ObjectConverter::ReplacedGeometry & hkArrayBase<ObjectConverter::ReplacedGeometry>::operator[](int);
template void hkArrayBase<ObjectConverter::ReplacedGeometry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<ObjectConverter::ReplacedGeometry>::_pushBack(hkMemoryAllocator &, ObjectConverter::ReplacedGeometry const &);
template void hkArrayBase<hknpBody>::_pushBack(hkMemoryAllocator &, hknpBody const &);
template void hkArrayBase<hknpMotion>::_pushBack(hkMemoryAllocator &, hknpMotion const &);
template hknpBody & hkArrayBase<hknpBody>::back();
template void hkArrayBase<ObjectConverter::ReplacedGeometry>::clear();
template void hkArray<ObjectConverter::ReplacedGeometry, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<ObjectConverter::ReplacedGeometry>::getCapacity() const;
template int hkArrayBase<ObjectConverter::ReplacedGeometry>::getSize() const;
template void hkArray<ObjectConverter::ReplacedGeometry, hkContainerHeapAllocator>::pushBack(ObjectConverter::ReplacedGeometry const &);
template void hkArray<hknpBody, hkContainerHeapAllocator>::pushBack(hknpBody const &);
template hkResult hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hknpMotionId, hkContainerHeapAllocator>::setSize(int);

template void hkArrayUtil::constructWithCopy<hkReferencedObject *>(hkReferencedObject **, int, hkReferencedObject *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkReferencedObject *>(hkReferencedObject **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpBody>(hknpBody *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpMotion>(hknpMotion *, int, hkTrait::TraitBool<1>);
template void hkReferencedObject::removeReferences<hkReferencedObject>(hkReferencedObject const *const *, int, int);
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpBody, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMotion, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkReferencedObject *>::hkArrayBase();
template hkArrayBase<hknpBody>::hkArrayBase();
template hkArrayBase<hknpMotion>::hkArrayBase();
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpBody, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMotion, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkReferencedObject *>::~hkArrayBase();
template hkArrayBase<hknpBody>::~hkArrayBase();
template hkArrayBase<hknpMotion>::~hkArrayBase();
template hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> & hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>);
template struct EmitConversion<hkRefPtr<hkStreamWriter>, hkStreamWriter *>;
template void hkArrayBase<hkReferencedObject *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBody>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMotion>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkReferencedObject *>::_pushBack(hkMemoryAllocator &, hkReferencedObject *const &);
template hkResult hkArrayBase<hknpConstraintCinfo>::_reserve(hkMemoryAllocator &, int);
template hkReferencedObject ** hkArrayBase<hkReferencedObject *>::begin();
template hknpMotion const * hkArrayBase<hknpMotion>::begin() const;
template void hkArrayBase<hkReferencedObject *>::clear();
template void hkArrayBase<hknpBody>::clear();
template void hkArrayBase<hknpMotion>::clear();
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionId, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpBody, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotion, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkReferencedObject *>::getCapacity() const;
template int hkArrayBase<hkReferencedObject *>::getSize() const;
template int hkArrayBase<hknpMotionId>::getSize() const;
template int hkArrayBase<hknpMotion>::getSize() const;
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::pushBack(hkReferencedObject *const &);
template hkStreamWriter * hkRefPtr<hkStreamWriter>::val() const;
