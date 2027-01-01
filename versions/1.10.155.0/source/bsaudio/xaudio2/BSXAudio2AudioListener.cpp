#include "bsaudio/bsaudiolistener.h"
#include "bsaudio/xaudio2/bsxaudio2audiolistener.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "sdk/directx/include/d3d9types.h"
#include "sdk/directx/include/x3daudio.h"

BSXAudio2AudioListener::BSXAudio2AudioListener() {
    X3DListener.OrientFront.x = 1.0f;
    X3DListener.OrientFront.y = 0.0f;
    X3DListener.pCone = 0;
    X3DListener.Position.x = 0.0f;
    X3DListener.Position.y = 0.0f;
    X3DListener.Position.z = 0.0f;
    X3DListener.OrientFront.z = 0.0f;
    X3DListener.OrientTop.x = 0.0f;
    X3DListener.OrientTop.y = 1.0f;
    X3DListener.OrientTop.z = 0.0f;
}

BSXAudio2AudioListener::~BSXAudio2AudioListener() {}

void BSXAudio2AudioListener::SetOrientation(const NiPoint3 &arFront, const NiPoint3 &arTop) {
    FrontOrientation = arFront;
    TopOrientation = arTop;
    X3DListener.OrientFront.x = arFront.x;
    X3DListener.OrientFront.y = arFront.z;
    X3DListener.OrientFront.z = arFront.y;
    X3DListener.OrientTop.x = arTop.x;
    X3DListener.OrientTop.y = arTop.z;
    X3DListener.OrientTop.z = arTop.y;
}

void BSXAudio2AudioListener::SetVelocity(const NiPoint3 &arVelocity) {
    vVelocity = arVelocity;
    X3DListener.Velocity.x = arVelocity.x;
    X3DListener.Velocity.y = arVelocity.z;
    X3DListener.Velocity.z = arVelocity.y;
}
