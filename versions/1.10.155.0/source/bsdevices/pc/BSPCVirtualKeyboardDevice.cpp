#include "bsdevices/bsvirtualkeyboarddevice.h"
#include "bsdevices/pc/bspcvirtualkeyboarddevice.h"

BSPCVirtualKeyboardDevice::BSPCVirtualKeyboardDevice() {}

void BSPCVirtualKeyboardDevice::Initialize() {}

void BSPCVirtualKeyboardDevice::Shutdown() {}

void BSPCVirtualKeyboardDevice::ClearInputState() {}

void BSPCVirtualKeyboardDevice::Start(const BSVirtualKeyboardDevice::kbInfo *apKbInfo) {}

void BSPCVirtualKeyboardDevice::Stop() {}

void BSPCVirtualKeyboardDevice::UserCancelled() {}

void BSPCVirtualKeyboardDevice::Poll(float afPollDelta) {}
