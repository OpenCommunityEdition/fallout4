#include "shared/tesforms/character/teseyes.h"

TESEyes::~TESEyes() {}

void TESEyes::InitializeData() {
    cFlags = 0;
}

bool TESEyes::IsPlayable() {
    return ((cFlags & 1)) ? true : false;
}

void TESEyes::SetPlayable(bool abVal) {
    if (abVal)
        cFlags |= 1;
    else
        cFlags &= ~0x1;
}

bool TESEyes::CanBeMale() {
    return ((~(static_cast<unsigned __int64>(cFlags) >> 1) & 1)) ? true : false;
}

void TESEyes::SetCanBeMale(bool abVal) {
    if (abVal)
        cFlags &= ~0x2;
    else
        cFlags |= 2;
}

bool TESEyes::CanBeFemale() {
    return ((~(static_cast<unsigned __int64>(cFlags) >> 2) & 1)) ? true : false;
}

void TESEyes::SetCanBeFemale(bool abVal) {
    if (abVal)
        cFlags &= ~0x4;
    else
        cFlags |= 4;
}
