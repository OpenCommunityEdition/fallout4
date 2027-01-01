#include "shared/tesforms/gameplay/bgsmusictype.h"

namespace {

void UnPackPriorityAndDucking(unsigned int auiValue, unsigned char &aucPriority, unsigned short &ausDucking) {
    aucPriority = auiValue;
    ausDucking = auiValue >> 16;
}

}  // namespace

bool BGSMusicType::SetFormEditorID(const char *apString) {
    cFormEditorID << apString;
    return true;
}
