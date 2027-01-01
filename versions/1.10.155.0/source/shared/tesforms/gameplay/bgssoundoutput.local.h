#pragma once
#include "shared/tesforms/gameplay/bgssoundoutput.h"

namespace `anonymous-namespace' {

struct OLD_ATTN_DATA {
    void ConvertToNewData(BGSSoundOutput::DynamicAttenuationCharacteristics &);
    unsigned int uiJunk;  // 0x0
    float fMinDistance;  // 0x4
    float fMaxDistance;  // 0x8
    unsigned char ucCurveA[5];  // 0xc
};

struct OLD_ATTN_DATA2 {
    float OldDistStorageToFloat(unsigned short);
    void ConvertToNewData(BGSSoundOutput::DynamicAttenuationCharacteristics &);
    unsigned short uiMinDistance;  // 0x0
    unsigned short uiMaxDistance;  // 0x2
    unsigned char ucCurveA[5];  // 0x4
};

}  // namespace `anonymous-namespace'
