#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/animation/animationstreamsaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

AnimationStreamLoadGame::~AnimationStreamLoadGame() {}

unsigned char AnimationStreamLoadGame::DoGetVersion() const {
    return apLoadGameBuffer->GetVersion();
}

bool AnimationStreamLoadGame::ReadImpl(BSFixedString &arString) {
    apLoadGameBuffer->LoadStringA(arString);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(unsigned __int64 &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 8, 8);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(unsigned int &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 4, 4);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(int &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 4, 4);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(unsigned short &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 2, 2);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(short &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 2, 2);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(unsigned char &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 1, 1);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(bool &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 1, 1);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(float &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 4, 4);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(hkVector4f &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 16, 4);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(hkQuaternionf &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 16, 4);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(hkQsTransformf &arString) {
    apLoadGameBuffer->LoadDataEndian(&arString, 16, 4);
    apLoadGameBuffer->LoadDataEndian(&arString.m_scale, 16, 4);
    ReadImpl(arString.m_rotation);
    return true;
}

bool AnimationStreamLoadGame::ReadImpl(SubgraphIdentifier &arIdentifier) {
    unsigned __int64 ulidentifier;
    ReadImpl(ulidentifier);
    arIdentifier = SubgraphIdentifier(ulidentifier);
    return true;
}

AnimationStreamSaveGame::~AnimationStreamSaveGame() {}

bool AnimationStreamSaveGame::WriteImpl(const unsigned int &aruiInt) {
    BGSSaveGameBuffer *c = apSaveGameBuffer;
    c->SaveData(&aruiInt, 4, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const int &ariInt) {
    BGSSaveGameBuffer *c = apSaveGameBuffer;
    c->SaveData(&ariInt, 4, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const unsigned short &arusInt) {
    apSaveGameBuffer->SaveData(&arusInt, 2, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const unsigned char &arByte) {
    apSaveGameBuffer->SaveData(&arByte, 1, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const bool &arbBool) {
    apSaveGameBuffer->SaveData(&arbBool, 1, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const float &arfFloat) {
    apSaveGameBuffer->SaveData(&arfFloat, 4, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const hkVector4f &apString) {
    apSaveGameBuffer->SaveDataEndian(&apString, 16, 4, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const hkQuaternionf &apString) {
    apSaveGameBuffer->SaveDataEndian(&apString, 16, 4, 0);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const hkQsTransformf &apString) {
    apSaveGameBuffer->SaveDataEndian(&apString, 16, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&apString.m_scale, 16, 4, 0);
    WriteImpl(apString.m_rotation);
    return true;
}

bool AnimationStreamSaveGame::WriteImpl(const SubgraphIdentifier &apString) {
    unsigned __int64 uiValue = apString;
    WriteImpl(uiValue);
    return true;
}
