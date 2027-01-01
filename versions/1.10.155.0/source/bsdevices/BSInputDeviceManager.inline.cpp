// The inline functions and templates of headers that the original's compiler wrote out for BSInputDeviceManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;

#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"

template BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>();
template BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>::BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>();
template BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>();
template BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>();
template BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>::~BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>();
template BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::~BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>();
template BSInputEventQueue * BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::Destroy(BSInputEventQueue *);
template void BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::InitSDM();
template void BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<BSInputEventQueue>::QBuffer();
