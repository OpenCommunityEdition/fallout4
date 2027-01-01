#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;

ObjectListItem::ObjectListItem() : hRef(BSUntypedPointerHandle<21, 5>::hNull), pObject(0), iAmount(1), uiAcquireType(0xFFFFFFFF),
                               fSortDist(0.0f), fRadius(fAIDistanceRadiusMinLocation.Float()) {}

ObjectListItem::~ObjectListItem() {
    hRef = BSUntypedPointerHandle<21, 5>::hNull;
    uiAcquireType = 0xFFFFFFFF;
    pObject = 0;
    iAmount = 0;
    fSortDist = 0.0f;
    fRadius = fAIDistanceRadiusMinLocation.Float();
}

bool ObjectListItem::operator>(const ObjectListItem &arThat) const {
    if (uiAcquireType == arThat.uiAcquireType)
        return arThat.fSortDist < fSortDist;
    return uiAcquireType > arThat.uiAcquireType;
}

bool ObjectListItem::operator>=(const ObjectListItem &arThat) const {
    if (uiAcquireType == arThat.uiAcquireType)
        return arThat.fSortDist <= fSortDist;
    return uiAcquireType >= arThat.uiAcquireType;
}

ObjectListItem &ObjectListItem::operator=(const ObjectListItem &arThat) {
    if (this != &arThat) {
        hRef = arThat.hRef;
        pObject = arThat.pObject;
        uiAcquireType = arThat.uiAcquireType;
        iAmount = arThat.iAmount;
        fRadius = arThat.fRadius;
    }
    return *this;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectListItem::GetRefOrContainer(AITargetContext &arAITargetContext) const {
    return hRef;
}

unsigned int ObjectListItem::GetAcquireType() const {
    return uiAcquireType;
}

int ObjectListItem::GetCount() const {
    return iAmount;
}

bool ObjectListItem::IsValidTarget(AITargetContext &arTargContext, const TESObjectREFR &apRef) const {
    return apRef.GetObjectReference() == const_cast<ObjectListItem *>(this)->GetObjectA(arTargContext);
}

bool ObjectListItem::GetHasFurtherTargets() const {
    return false;
}

void ObjectListItem::AdvanceToNextTarget() {
}

const BSFixedString &ObjectListItem::QType() const {
    return kPackageDataObjectListTypeName;
}

void ObjectListItem::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSPackageDataObjectList::Copy(const IPackageData *apSource) {
    const BGSPackageDataObjectList *pPackageDataObjectList = dynamic_cast<const BGSPackageDataObjectList *>(apSource);
    if (pPackageDataObjectList) {
        pPackageDataObjectList->Array.CopyTo(Array);
        fRadius = pPackageDataObjectList->fRadius;
    }
}

unsigned int BGSPackageDataObjectList::GetAcquireType() const {
    if (Array.QSize() == 0)
        return 0xFFFFFFFF;
    return Array[0].uiAcquireType;
}

bool BGSPackageDataObjectList::GetHasFurtherTargets() const {
    return Array.QSize() != 0;
}

void BGSPackageDataObjectList::AdvanceToNextTarget() {
    if (Array.QSize())
        Array.Remove(0, 1);
}

int BGSPackageDataObjectList::GetCount() const {
    if (Array.QSize() == 0)
        return 0;
    return Array[0].GetCount();
}

bool BGSPackageDataObjectList::IsEmpty() const {
    return Array.QEmpty();
}

void BGSPackageDataObjectList::InitItem(TESForm *) {
}

void BGSPackageDataObjectList::InitLoadGame(BGSLoadFormBuffer *) {
}
