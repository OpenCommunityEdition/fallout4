#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradatalist.local.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BaseExtraList::BaseExtraList() : pHead(0), ppTail(&pHead), pFlags(0) {}

BaseExtraList::~BaseExtraList() {
    RemoveAll(true);
}

bool BaseExtraList::IsHighUseExtra(EXTRA_DATA_TYPE aeType) {
    return (aeType - 11 & ~0x22) == 0 && aeType != EXTRA_LEVELEDCREATURE;
}

namespace {

TESObjectREFR *LinkedRefFinder::QRef() const {
    return pRef;
}

SearchLinkedRefChildrenFunctor::SearchLinkedRefChildrenFunctor(BGSKeyword *apKeyword, TESObjectREFR *apFindAfter) : pKeyword(apKeyword), pFindAfter(apFindAfter), pChild(0) {}

bool IsRoomMaster(const ExtraRoomRefData *apExtra) {
    return !apExtra || apExtra->pData->cMaster != 0 || (!apExtra->pData->RoomList.GetNext() && apExtra->pData->RoomList.GetItem() == 0);
}

VoiceTypeFinder::VoiceTypeFinder() : pForced(0) {}

BGSVoiceType *VoiceTypeFinder::QForcedVoice() const {
    return pForced;
}

}  // namespace

SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
