#include "bscore/bsstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

extern BGSDefaultObject DefaultFemaleVoice;
extern BGSDefaultObject DefaultMaleVoice;

BGSDefaultObject DefaultFemaleVoice("DefaultFemaleVoice_DO", 101, "Default female voice type.");
BGSDefaultObject DefaultMaleVoice("DefaultMaleVoice_DO", 101, "Default male voice type.");

BGSVoiceType *BGSVoiceType::QDefaultVoiceType(SEX aeSex) {
    return static_cast<BGSVoiceType *>(aeSex == SEX_MALE ? DefaultMaleVoice.QForm() : DefaultFemaleVoice.QForm());
}

BGSVoiceType::BGSVoiceType() {
    Data.cFlags = '\0';
    SetFormType(VTYP_ID);
}

void BGSVoiceType::SetSex(SEX aeSex) {
    if (aeSex == SEX_FEMALE)
        Data.cFlags |= 2;
    else
        Data.cFlags &= ~0x2;
}
