#include "bsaudio/bsaudiolistener.h"
#include "bsaudio/xaudio2/bsxaudio2audiolistener.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "sdk/directx/include/d3d9types.h"
#include "sdk/directx/include/x3daudio.h"

BSXAudio2AudioListener::~BSXAudio2AudioListener() {}

void BSXAudio2AudioListener::SetVelocity(const NiPoint3 &arVelocity) {
    vVelocity = arVelocity;
    X3DListener.Velocity.x = arVelocity.x;
    X3DListener.Velocity.y = arVelocity.z;
    X3DListener.Velocity.z = arVelocity.y;
}
