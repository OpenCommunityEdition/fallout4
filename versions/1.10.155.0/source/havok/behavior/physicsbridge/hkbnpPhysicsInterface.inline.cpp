// The inline functions and templates of headers that the original's compiler wrote out for hkbnpPhysicsInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

template hkFlags<hkSerializeUtil::SaveOptionBits, int>::hkFlags(int);
template hkRefPtr<hkTaskQueue>::hkRefPtr<hkTaskQueue>();
template hkRefPtr<hkThreadPool>::hkRefPtr<hkThreadPool>();
template hkRefPtr<hkTaskQueue>::~hkRefPtr<hkTaskQueue>();
template hkRefPtr<hkThreadPool>::~hkRefPtr<hkThreadPool>();
template void hkRefPtr<hkTaskQueue>::operator=(hkTaskQueue *);
template void hkRefPtr<hkThreadPool>::operator=(hkThreadPool *);
template hkBool hkEnum<hkbShapeSetup::Type, signed char>::operator==(hkbShapeSetup::Type) const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator==(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
template hkTaskQueue * hkRefPtr<hkTaskQueue>::operator->() const;
template hkThreadPool * hkRefPtr<hkThreadPool>::operator->() const;
template void hkRefPtr<hkBlockStreamAllocator>::setAndDontIncrementRefCount(hkBlockStreamAllocator *);
template hkTaskQueue * hkRefPtr<hkTaskQueue>::val() const;
template hkThreadPool * hkRefPtr<hkThreadPool>::val() const;
