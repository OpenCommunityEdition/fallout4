#pragma once
#include "bscore/bstsingleton.h"

class BGSSoundDescriptorForm;
class BGSWaterAudio;
class NiNode;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSWaterAudio : public BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer> {
public:
    BGSWaterAudio();
    ~BGSWaterAudio();
    void UpdateExteriorAutoWaterAudio();
    void RegisterWaterAudioEmitter(NiNode * apNode, const BGSSoundDescriptorForm * apSoundDesc);
    void UnRegisterWaterAudioEmitter(NiNode * apNode);
    bool IsSoundNode(NiNode * apNode) const;
    void SetUnderWater(bool abUnderwater);
};
