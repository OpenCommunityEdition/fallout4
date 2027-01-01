#include <intrin.h>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgspackagedataobjectlist.local.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\AI\\BGSPackageDataObjectList.cpp"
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

const BSFixedString kPackageDataObjectListTypeName("ObjectList");

void BGSPackageDataObjectList::Copy(const IPackageData *apSource) {
    const BGSPackageDataObjectList *pPackageDataObjectList = dynamic_cast<const BGSPackageDataObjectList *>(apSource);
    if (pPackageDataObjectList) {
        pPackageDataObjectList->Array.CopyTo(Array);
        fRadius = pPackageDataObjectList->fRadius;
    }
}

bool BGSPackageDataObjectList::IsRefAtLocation(AIWorldLocationContext &arContext, TESObjectREFR *apThatRef) const {
    AutoMemContext tempMemContext(MC_AI_PROCESS, true, BS_FILE, 484);
    if (Array.QSize())
        return Array.GetFirst().IsRefAtLocation(arContext, apThatRef);
    return false;
}

unsigned int BGSPackageDataObjectList::GetAcquireType() const {
    if (Array.QSize() == 0)
        return 0xFFFFFFFF;
    return Array[0].uiAcquireType;
}

bool ObjectListValidTargetFunctor::operator()(const ObjectListItem &arArrayElement, const TESObjectREFR &arRef) const {
    NiPointer<TESObjectREFR> ref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arArrayElement.hRef, ref);
    return ref == &arRef;
}

bool BGSPackageDataObjectList::IsValidTarget(AITargetContext &, const TESObjectREFR &apRef) const {
    unsigned __int64 out;
    return Find(Array, apRef, 0, *reinterpret_cast<const ObjectListValidTargetFunctor *>(&out)) != -1;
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
