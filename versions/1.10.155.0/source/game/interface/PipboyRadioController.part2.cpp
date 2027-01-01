#include "f4_common.h"
#include <float.h>

// @f4 0x140c3f2b0
// PipboyRadioController::SetRadioStation   pipboyradiocontroller.cpp:33
namespace f4m_140c3f2c0 {
struct BSFixedString_140c3f2c0
{
    void* data;
};

struct PipboyRadioController
{
    float fChaseStation;

    void SetRadioStation(float afStation, bool abTemporary);
};

struct RadioNode_140c3f2c0
{
    void* entries;
};

struct RadioEntry_140c3f2c0
{
    uint8_t pad00[0x40];
    void* graphHolder;
};

struct RadioHolderVtbl_140c3f2c0
{
    uint8_t pad00[0x508];
    RadioNode_140c3f2c0* (*getNode)(void* holder, bool flag);
};

struct RadioHolder_140c3f2c0
{
    RadioHolderVtbl_140c3f2c0** vtbl;
};

extern int DAT_145a69b28;
extern BSFixedString_140c3f2c0 strRadioTuneVar;
extern uint8_t SetRadioStation_2_destroy_strRadioTuneVar;
extern float DAT_142c48d60;
extern float DAT_143785f90;
extern RadioHolder_140c3f2c0* pPlayer;

extern "C" void BSFixedString_ctor(BSFixedString_140c3f2c0* str, const char* text);
extern "C" void atexit_f(void* func);
extern "C" float RadioManager_QCurrentPlayerFreq();
extern "C" float BGSAudio_QPipboyRadioMaxFrequency();
extern "C" float BGSAudio_QPipboyRadioMinFrequency();
extern "C" void RadioManager_TunePlayerRadio(float freq, bool flag);
extern "C" bool IAnimationGraphManagerHolder_SetGraphVariable(void* holder, const BSFixedString_140c3f2c0& name, float value);
extern "C" int TESObjectREFR_GetPipboyObject(void* holder);
extern "C" void UIUtils_PlayPipboySound(const char* sound);

// src: PC_PDB_2019 0x140c3f2c0
void PipboyRadioController::SetRadioStation(float afStation, bool abTemporary)
{
    if ((DAT_145a69b28 & 1) == 0)
    {
        DAT_145a69b28 |= 1;
        BSFixedString_ctor(&strRadioTuneVar, "fRadioTune");
        atexit_f(&SetRadioStation_2_destroy_strRadioTuneVar);
    }

    float current = RadioManager_QCurrentPlayerFreq();
    float maxFreq = BGSAudio_QPipboyRadioMaxFrequency();
    float minFreq = BGSAudio_QPipboyRadioMinFrequency();

    float target = afStation;
    if (target > maxFreq)
        target = maxFreq;
    else if (target < minFreq)
        target = minFreq;

    if (current != target)
    {
        float currentPos = (BGSAudio_QPipboyRadioMaxFrequency() - current) / (BGSAudio_QPipboyRadioMaxFrequency() - BGSAudio_QPipboyRadioMinFrequency());
        float base = DAT_142c48d60;
        currentPos = base - currentPos;

        float weight = (BGSAudio_QPipboyRadioMaxFrequency() - target) / (BGSAudio_QPipboyRadioMaxFrequency() - BGSAudio_QPipboyRadioMinFrequency());
        weight = base - weight;

        RadioManager_TunePlayerRadio(target, abTemporary);

        RadioHolder_140c3f2c0* holder = pPlayer;
        IAnimationGraphManagerHolder_SetGraphVariable((uint8_t*)holder + 0x48, strRadioTuneVar, weight);
        RadioNode_140c3f2c0* node = ((RadioHolderVtbl_140c3f2c0*)pPlayer->vtbl)->getNode(pPlayer, true);
        if (node->entries != 0)
        {
            RadioHolder_140c3f2c0* holder2 = pPlayer;
            RadioNode_140c3f2c0* node2 = ((RadioHolderVtbl_140c3f2c0*)holder2->vtbl)->getNode(holder2, true);
            uint8_t* entriesBase = (uint8_t*)node2->entries;
            int index = TESObjectREFR_GetPipboyObject(holder2);
            RadioEntry_140c3f2c0* entry = (RadioEntry_140c3f2c0*)(entriesBase + 0x10 + (int64_t)index * 0x58);
            if (entry != 0 && entry->graphHolder != 0)
                IAnimationGraphManagerHolder_SetGraphVariable(entry->graphHolder, strRadioTuneVar, weight);
        }

        float step = DAT_143785f90;
        if (step != 0.0f)
        {
            float scale = base / step;
            if ((int)(scale * weight) != (int)(scale * currentPos))
                UIUtils_PlayPipboySound("UIPipBoyRadioStaticBurst");
        }
    }
}
}   // namespace f4m_140c3f2c0

// @f4 0x140c3f4a0
// PipboyRadioController::UpdateStationChase   pipboyradiocontroller.cpp:60
namespace f4m_140c3f4b0 {
extern float DAT_143785fa8;
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;

namespace RadioManager
{
    float QCurrentPlayerFreq();
}

class PipboyRadioController
{
public:
    void SetRadioStation(float afFrequency, bool abChasing);
    void UpdateStationChase();

    float fChaseStation;    // 0x00
};

// src: PC_PDB_2019 0x140c3f4b0
void PipboyRadioController::UpdateStationChase()
{
    if (fChaseStation != FLT_MAX)
    {
        float cur = RadioManager::QCurrentPlayerFreq();
        float diff = cur - fChaseStation;
        diff = diff < 0.0f ? -diff : diff;
        float threshold = DAT_143785fa8;
        if (diff <= threshold)
        {
            cur = fChaseStation;
            fChaseStation = FLT_MAX;
        }
        else
        {
            float scale = fChaseStation > cur ? DAT_142c48d60 : DAT_142c4b1f0;
            cur += scale * threshold;
        }
        SetRadioStation(cur, fChaseStation != FLT_MAX);
    }
}
}   // namespace f4m_140c3f4b0
