// The inline functions and templates of headers that the original's compiler wrote out for hkbnpCharacterProxyController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCharacterProxy;
class __declspec(dllexport) hkbnpCharacterProxyController;

#include "havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpcharacterproxycontroller.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

template hkRefPtr<hknpCharacterProxy>::hkRefPtr();
template hkRefPtr<hknpCharacterProxy>::~hkRefPtr();
template hkBool hkEnum<hknpCharacterSurfaceInfo::SupportedState, unsigned char>::operator!=(hknpCharacterSurfaceInfo::SupportedState) const;
template hknpCharacterProxy * hkRefPtr<hknpCharacterProxy>::operator->() const;
template void hkRefPtr<hknpCharacterProxy>::setAndDontIncrementRefCount(hknpCharacterProxy *);
