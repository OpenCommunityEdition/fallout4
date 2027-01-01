// The inline functions and templates of headers that the original's compiler wrote out for hkbAttachmentModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAttachmentModifier;
class __declspec(dllexport) hkbAttachmentSetup;
class __declspec(dllexport) hkbPhysicsInterface;

#include "havok/behavior/behavior/attachment/hkbattachmentsetup.h"
#include "havok/behavior/behavior/modifier/attachment/hkbattachmentmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkEnum<hkbRigidBodySetup::Type, unsigned char>::hkEnum(hkbRigidBodySetup::Type);
template hkEnum<hkbRigidBodySetup::Type, unsigned char>::hkEnum();
template hkRefPtr<hkbAttachmentSetup>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbAttachmentSetup>::hkRefPtr();
template hkRefPtr<hkbAttachmentSetup>::~hkRefPtr();
template void hkEnum<hkbRigidBodySetup::Type, unsigned char>::operator=(hkbRigidBodySetup::Type);
template void hkRefPtr<hkbAttachmentSetup>::operator=(hkbAttachmentSetup *);
template hkBool hkEnum<hkbAttachmentSetup::AttachmentType, signed char>::operator==(hkbAttachmentSetup::AttachmentType) const;
template hkBool hkEnum<hkbRigidBodySetup::Type, unsigned char>::operator!=(hkbRigidBodySetup::Type) const;
template struct EmitConversion<hkEnum<hkbRigidBodySetup::Type, unsigned char>, hkbRigidBodySetup::Type>;
template struct EmitConversion<hkRefPtr<hkbAttachmentSetup>, hkbAttachmentSetup *>;
template hkbAttachmentSetup * hkRefPtr<hkbAttachmentSetup>::operator->() const;
template void hkRefPtr<hkbAttachmentSetup>::setAndDontIncrementRefCount(hkbAttachmentSetup *);
template hkbAttachmentSetup * hkRefPtr<hkbAttachmentSetup>::val() const;
