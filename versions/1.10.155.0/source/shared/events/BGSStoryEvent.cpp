#include <intrin.h>
#include <string.h>
#include "bsmain/bspointerhandle.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmember.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSStoryEvent::BGSStoryEvent() {
    uiID = 0xFFFFFFFF;
    uiIndex = 0xFFFFFFFF;
    MemberArray[0] = 0;
    MemberArray[1] = 0;
    MemberArray[2] = 0;
    MemberArray[3] = 0;
    MemberArray[4] = 0;
    MemberArray[5] = 0;
}

BGSStoryEvent::BGSStoryEvent(const BGSStoryEvent &arEvent) {
    uiID = arEvent.uiID;
    uiIndex = arEvent.uiIndex;
    uiID = arEvent.uiID;
    uiIndex = arEvent.uiIndex;
    BSmemcpy(MemberArray, 48, arEvent.MemberArray, 48);
}

namespace {

unsigned int GetDataSize(BGSStoryEventMember::DATA_TYPE aeType) {
    return aeType != BGSStoryEventMember::REF && aeType != BGSStoryEventMember::VALUE ? 8 : 4;
}

}  // namespace

BGSStoryEvent &BGSStoryEvent::operator=(const BGSStoryEvent &arEvent) {
    uiID = arEvent.uiID;
    uiIndex = arEvent.uiIndex;
    BSmemcpy(MemberArray, 48, arEvent.MemberArray, 48);
    return *this;
}

unsigned int BGSStoryEvent::AssignNextID() {
    if (uiID == -1)
        uiID = BSAtomicIncrement(uiNextID);
    return uiID;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSStoryEvent::QRef(unsigned int auiMemberIndex) const {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > kPointerHandle;
    kPointerHandle.SetViaFormIDAndConvertLater(MemberArray[auiMemberIndex]);
    return kPointerHandle;
}

TESForm *BGSStoryEvent::QForm(unsigned int auiMemberIndex) const {
    return reinterpret_cast<TESForm *>(MemberArray[auiMemberIndex]);
}

BGSLocation *BGSStoryEvent::QLocation(unsigned int auiMemberIndex) const {
    return reinterpret_cast<BGSLocation *>(MemberArray[auiMemberIndex]);
}

unsigned int BGSStoryEvent::QValue(unsigned int auiMemberIndex) const {
    return MemberArray[auiMemberIndex];
}

BGSKeyword *BGSStoryEvent::QKeyword(unsigned int auiMemberIndex) const {
    return reinterpret_cast<BGSKeyword *>(MemberArray[auiMemberIndex]);
}

TESForm *BGSStoryEvent::QBaseForm(unsigned int auiMemberIndex) const {
    return reinterpret_cast<TESForm *>(MemberArray[auiMemberIndex]);
}
