// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbDockingTarget>::hkRefPtr(hkbDockingTarget *);
template hkRefPtr<hkbRagdollInterface>::hkRefPtr<hkbRagdollInterface>();
template hkRefPtr<hkbDockingTarget>::~hkRefPtr<hkbDockingTarget>();
template hkRefPtr<hkbRagdollInterface>::~hkRefPtr<hkbRagdollInterface>();
template void hkRefPtr<hkbRagdollInterface>::operator=(hkbRagdollInterface *);
template hkbWorldListener *const & hkArrayBase<hkbWorldListener *>::operator[](int) const;
template int hkArrayBase<hkbWorldListener *>::getSize() const;
template void hkArrayBase<hkReferencedObject *>::removeAt(int);
