#pragma once
#include "shared/tesforms/gameplay/bgssoundoutput.h"

namespace {

struct OLD_ATTN_DATA {
    void ConvertToNewData(BGSSoundOutput::DynamicAttenuationCharacteristics &);
    unsigned int uiJunk;
    float fMinDistance;
    float fMaxDistance;
    unsigned char ucCurveA[5];
};

struct OLD_ATTN_DATA2 {
    float OldDistStorageToFloat(unsigned short);
    void ConvertToNewData(BGSSoundOutput::DynamicAttenuationCharacteristics &);
    unsigned short uiMinDistance;
    unsigned short uiMaxDistance;
    unsigned char ucCurveA[5];
};

}
