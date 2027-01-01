// The inline functions and templates of headers that the original's compiler wrote out for hknpManifoldEventCreator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpManifoldProcessedEvent;
struct __declspec(dllexport) hknpManifoldStatusEvent;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"

template hkEnum<hknpManifoldStatusEvent::Status, unsigned char>::hkEnum();
template void hkEnum<hknpManifoldStatusEvent::Status, unsigned char>::operator=(hknpManifoldStatusEvent::Status);
