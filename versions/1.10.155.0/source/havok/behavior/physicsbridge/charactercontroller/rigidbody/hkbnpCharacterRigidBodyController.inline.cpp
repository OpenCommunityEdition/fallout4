// The inline functions and templates of headers that the original's compiler wrote out for hkbnpCharacterRigidBodyController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCharacterRigidBody;
class __declspec(dllexport) hkbnpCharacterRigidBodyController;

#include "havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpcharacterrigidbodycontroller.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"

template hkRefPtr<hknpCharacterRigidBody>::hkRefPtr();
template hkRefPtr<hknpCharacterRigidBody>::~hkRefPtr();
template void hkEnum<hknpWorld::AdditionMode, unsigned char>::operator=(hknpWorld::AdditionMode);
template hknpCharacterRigidBody * hkRefPtr<hknpCharacterRigidBody>::operator->() const;
template void hkRefPtr<hknpCharacterRigidBody>::setAndDontIncrementRefCount(hknpCharacterRigidBody *);
