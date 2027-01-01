#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradatalist.local.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/teshealthform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

namespace ComparisonQualifiers { bool ContainerQualifier(const BSExtraData *apExtraData); }
namespace ComparisonQualifiers { bool UIQualifier(const BSExtraData *apExtraData); }

bool BSExtraData::Compare(const BSExtraData *apCompare) const {
    if (apCompare && cEtype == apCompare->cEtype)
        return const_cast<BSExtraData *>(this)->CompareImpl(*apCompare);
    return true;
}

bool BSExtraData::CompareImpl(const BSExtraData &arCompare) const {
    return false;
}

BaseExtraList::BaseExtraList() : pHead(0), ppTail(&pHead), pFlags(0) {}

BaseExtraList::~BaseExtraList() {
    RemoveAll(true);
}

bool BaseExtraList::IsHighUseExtra(EXTRA_DATA_TYPE aeType) {
    return (aeType - 11 & ~0x22) == 0 && aeType != EXTRA_LEVELEDCREATURE;
}

bool BaseExtraList::HasExtra(unsigned char acType) const {
    unsigned char *d = pFlags;
    bool bretval = false;
    if (d) {
        int byte = acType >> 3;
        if (static_cast<unsigned int>(byte) < 27)
            bretval = (d[byte] & 1 << (acType & 7)) != 0;
    }
    return bretval;
}

void BaseExtraList::RemoveExtra(BSExtraData *apExtra, bool abDelete) {
    BSExtraData *pfound;
    if (apExtra && (pfound = UnlinkExtra(apExtra->GetExtraType()), pfound != 0) && abDelete)
        delete pfound;
}

bool ExtraDataList::CompareListForContainer(const ExtraDataList &arCompare) const {
    return const_cast<ExtraDataList *>(this)->CompareList(arCompare, ComparisonQualifiers::ContainerQualifier);
}

bool ExtraDataList::CompareListForUI(const ExtraDataList &arCompare) const {
    return const_cast<ExtraDataList *>(this)->CompareList(arCompare, ComparisonQualifiers::UIQualifier);
}

bool BSExtraData::CompareForUI(const BSExtraData *apCompare) const {
    if (apCompare && cEtype == apCompare->cEtype)
        return const_cast<BSExtraData *>(this)->CompareImpl(*apCompare);
    return true;
}

void ExtraDataList::SetHealth(const TESBoundObject *apObj, float afHealth) {
    TBO_InstanceData *object = GetInstanceData();
    unsigned int uihealth = TESHealthForm::GetFormHealth(apObj, object);
    if (uihealth) {
        float scale = afHealth / uihealth;
        SetHealthPerc(scale);
    }
}

NiPoint3 *ExtraDataList::GetStartingAnglePtr(TESObjectREFR *apObject) {
    return &SetStartingPositionPtr(apObject)->startPosition.rot;
}

NiPoint3 *ExtraDataList::GetStartingLocationPtr(TESObjectREFR *apObject) {
    return &SetStartingPositionPtr(apObject)->startPosition.pos;
}

namespace {

TESObjectREFR *LinkedRefFinder::QRef() const {
    return pRef;
}

SearchLinkedRefChildrenFunctor::SearchLinkedRefChildrenFunctor(BGSKeyword *apKeyword, TESObjectREFR *apFindAfter) : pKeyword(apKeyword),
                                                               pFindAfter(apFindAfter), pChild(0) {}

bool IsRoomMaster(const ExtraRoomRefData *apExtra) {
    return !apExtra || apExtra->pData->cMaster != 0 || (!apExtra->pData->RoomList.GetNext() && apExtra->pData->RoomList.GetItem() == 0);
}

VoiceTypeFinder::VoiceTypeFinder() : pForced(0) {}

BGSVoiceType *VoiceTypeFinder::QForcedVoice() const {
    return pForced;
}

}  // namespace

SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
