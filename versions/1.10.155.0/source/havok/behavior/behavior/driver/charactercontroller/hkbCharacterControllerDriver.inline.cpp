// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterControllerDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbCharacterControllerInstanceSetup;
class __declspec(dllexport) hkbCharacterControllerDriver;

#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbCharacterController>::hkRefPtr();
template hkRefPtr<hkbCharacterController>::~hkRefPtr();
template void hkRefPtr<hkbCharacterController>::operator=(hkbCharacterController *);
template hkbCharacterController * hkRefPtr<hkbCharacterController>::operator->() const;
template void hkRefPtr<hkbCharacterController>::setAndDontIncrementRefCount(hkbCharacterController *);
template hkbCharacterController * hkRefPtr<hkbCharacterController>::val() const;
