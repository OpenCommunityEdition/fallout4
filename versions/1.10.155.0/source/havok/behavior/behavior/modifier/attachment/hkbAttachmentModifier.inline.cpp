// The inline functions and templates of headers that the original's compiler wrote out for hkbAttachmentModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAttachmentSetup;

#include "havok/behavior/behavior/attachment/hkbattachmentsetup.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbAttachmentSetup>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbAttachmentSetup>::hkRefPtr<hkbAttachmentSetup>();
template hkRefPtr<hkbAttachmentSetup>::~hkRefPtr<hkbAttachmentSetup>();
template void hkRefPtr<hkbAttachmentSetup>::operator=(hkbAttachmentSetup *);
template hkBool hkEnum<hkbAttachmentSetup::AttachmentType, signed char>::operator==(hkbAttachmentSetup::AttachmentType) const;
template hkbAttachmentSetup * hkRefPtr<hkbAttachmentSetup>::operator->() const;
template void hkRefPtr<hkbAttachmentSetup>::setAndDontIncrementRefCount(hkbAttachmentSetup *);
template hkbAttachmentSetup * hkRefPtr<hkbAttachmentSetup>::val() const;
