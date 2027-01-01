// The inline functions and templates of headers that the original's compiler wrote out for BSInputDeviceManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CharacterEvent;
class __declspec(dllexport) CursorMoveEvent;
class __declspec(dllexport) DeviceConnectEvent;
class __declspec(dllexport) KinectEvent;
class __declspec(dllexport) MouseMoveEvent;
class __declspec(dllexport) ThumbstickEvent;
class __declspec(dllexport) Setting;
class __declspec(dllexport) BSGamepadDevice;

#include "bscore/bstsingleton.h"
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"

template BSTSingletonSDM<BSInputDeviceManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSInputEventQueue, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSInputDeviceManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSInputEventQueue, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::~BSTSingletonSDMOpStaticBuffer();
template BSInputEventQueue * BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::Destroy(BSInputEventQueue *);
template void BSTSingletonSDM<BSInputEventQueue, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::InitSDM();
template void BSTSingletonSDM<BSInputEventQueue, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::QBuffer();
