// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterControllerDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbCharacterControllerInstanceSetup;
class __declspec(dllexport) hkbCharacterControllerDriver;
class __declspec(dllexport) hkbCharacter;

#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkbCharacterController>::hkRefPtr();
template hkRefPtr<hkbCharacterController>::~hkRefPtr();
template void hkRefPtr<hkbCharacterController>::operator=(hkbCharacterController *);
template struct EmitConversion<hkRefPtr<hkbCharacterController>, hkbCharacterController *>;
template hkbCharacterController * hkRefPtr<hkbCharacterController>::operator->() const;
template void hkRefPtr<hkbCharacterController>::setAndDontIncrementRefCount(hkbCharacterController *);
template hkbCharacterController * hkRefPtr<hkbCharacterController>::val() const;
