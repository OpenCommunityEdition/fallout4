#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesnpcdef.h"

void BGSVoiceType::SetSex(SEX aeSex) {
    if (aeSex == SEX_FEMALE)
        Data.cFlags |= 2;
    else
        Data.cFlags &= ~0x2;
}
