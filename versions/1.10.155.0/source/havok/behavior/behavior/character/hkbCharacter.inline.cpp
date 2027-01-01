// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEventQueue;

#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbBehaviorGraph>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbDockingTarget>::hkRefPtr(hkbDockingTarget *);
template hkRefPtr<hkbRagdollInterface>::hkRefPtr<hkbRagdollInterface>();
template hkRefPtr<hkbDockingTarget>::~hkRefPtr<hkbDockingTarget>();
template hkRefPtr<hkbRagdollInterface>::~hkRefPtr<hkbRagdollInterface>();
template void hkRefPtr<hkbAnimationBindingSet>::operator=(hkbAnimationBindingSet *);
template void hkRefPtr<hkbRagdollInterface>::operator=(hkbRagdollInterface *);
template hkbWorldListener *const & hkArrayBase<hkbWorldListener *>::operator[](int) const;
template int hkArrayBase<hkbWorldListener *>::getSize() const;
template void hkArrayBase<hkReferencedObject *>::removeAt(int);

#ifdef BETAVERSION
template hkRefPtr<hkbBehaviorGraph>::hkRefPtr(hkRefPtr<hkbBehaviorGraph> const &);
#endif
