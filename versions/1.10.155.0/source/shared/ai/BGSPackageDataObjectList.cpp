#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/iaitarget.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

bool BGSPackageDataObjectList::GetHasFurtherTargets() const {
    return Array.QSize() != 0;
}

void BGSPackageDataObjectList::AdvanceToNextTarget() {
    if (Array.QSize())
        Array.Remove(0, 1);
}

bool BGSPackageDataObjectList::IsEmpty() const {
    return Array.QEmpty();
}

void BGSPackageDataObjectList::InitItem(TESForm *) {
}

void BGSPackageDataObjectList::InitLoadGame(BGSLoadFormBuffer *) {
}
