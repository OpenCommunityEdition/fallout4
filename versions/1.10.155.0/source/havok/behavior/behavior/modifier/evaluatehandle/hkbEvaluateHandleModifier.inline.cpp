// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateHandleModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbHandle>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbHandle>::hkRefPtr<hkbHandle>();
template hkRefPtr<hkbHandle>::~hkRefPtr<hkbHandle>();
template void hkRefPtr<hkbHandle>::operator=(hkbHandle *);
template hkbHandle * hkRefPtr<hkbHandle>::operator->() const;
template hkbHandle * hkRefPtr<hkbHandle>::val() const;
