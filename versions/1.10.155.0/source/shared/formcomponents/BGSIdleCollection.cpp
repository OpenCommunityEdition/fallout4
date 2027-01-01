#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/tesidleform.h"

BGSIdleCollection::BGSIdleCollection() : cIdleFlags(0), cIdleCount(0), pIdleArray(0), fTimerCheckForIdle(0.0f) {}

BGSIdleCollection::~BGSIdleCollection() {
    BGSIdleCollection::ClearDataComponent();
}

void BGSIdleCollection::InitializeDataComponent() {
    cIdleFlags = 0;
    cIdleCount = 0;
    pIdleArray = 0;
    fTimerCheckForIdle = 0.0f;
}

bool BGSIdleCollection::IsValidChunk(CHUNK_ID aeChunk) {
    return aeChunk == IDLF_ID || aeChunk == IDLA_ID || aeChunk == IDLB_ID || aeChunk == IDLC_ID || aeChunk == IDLN_ID || aeChunk == IDLT_ID;
}

BGSIdleCollection::PICK_TYPE BGSIdleCollection::GetPickType() {
    return static_cast<BGSIdleCollection::PICK_TYPE>(cIdleFlags & 1);
}

void BGSIdleCollection::SetPickType(BGSIdleCollection::PICK_TYPE aeType) {
    cIdleFlags &= ~0x3;
    unsigned char flags = cIdleFlags;
    switch (aeType) {
    case SEQUENCE:
        flags |= 1;
        cIdleFlags = flags;
        break;
    default:
        break;
    }
}

void BGSIdleCollection::SwapIdles(unsigned int aiIndex1, unsigned int aiIndex2) {
    if (aiIndex1 < cIdleCount) {
        if (aiIndex2 < cIdleCount) {
            TESIdleForm *pIdleForm = pIdleArray[aiIndex1];
            pIdleArray[aiIndex1] = pIdleArray[aiIndex2];
            pIdleArray[aiIndex2] = pIdleForm;
        }
    }
}
