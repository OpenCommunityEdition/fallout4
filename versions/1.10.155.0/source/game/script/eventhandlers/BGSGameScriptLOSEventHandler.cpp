#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript { namespace Internal {

LOSEventData::~LOSEventData() {}

bool LOSEventData::Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject) const {
    return pObject == apObject;
}

bool LOSEventData::Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 aViewer,
                           unsigned __int64 aTarget) const {
    return pObject == apObject && ViewerHandle == aViewer && TargetHandle == aTarget;
}

void LOSEventData::ChangeEventType(LOSEventData::EventType aeEventType) {
    eEventType = aeEventType;
}

bool LOSEventData::UsesObject(unsigned __int64 aObject) const {
    return ViewerHandle == aObject || TargetHandle == aObject;
}

LOSEventData::LOSEventData() {
    pObject = 0;
    ViewerHandle = 0;
    TargetHandle = 0;
    eEventType = TYPE_GAIN_LOS;
}

const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &LOSEventData::QObject() const {
    return pObject;
}

TESObjectREFR *LOSEventData::GetViewer(const BSScript::IObjectHandlePolicy &aHandlePolicy) const {
    return static_cast<TESObjectREFR *>(aHandlePolicy.GetObjectForHandle(64, ViewerHandle));
}

unsigned __int64 LOSEventData::QViewerHandle() const {
    return ViewerHandle;
}

TESObjectREFR *LOSEventData::GetTarget(const BSScript::IObjectHandlePolicy &aHandlePolicy) const {
    return static_cast<TESObjectREFR *>(aHandlePolicy.GetObjectForHandle(64, TargetHandle));
}

unsigned __int64 LOSEventData::QTargetHandle() const {
    return TargetHandle;
}

LOSEventData::EventType LOSEventData::QEventType() const {
    return eEventType;
}

LOSDetectionEventData::LOSDetectionEventData() {}

LOSEventData::DataType LOSDetectionEventData::LOSType() const {
    return LOSEventData::DATA_TYPE_DETECTION;
}

LOSEventData::DataType LOSDetectionEventData::QType() {
    return LOSEventData::DATA_TYPE_DETECTION;
}

void LOSDirectEventData::ChangeNodes(const BSFixedString &asViewerNode, const BSFixedString &asTargetNode) {
    sViewerNode = asViewerNode;
    sTargetNode = asTargetNode;
}

LOSEventData::DataType LOSDirectEventData::LOSType() const {
    return LOSEventData::DATA_TYPE_DIRECT;
}

LOSEventData::DataType LOSDirectEventData::QType() {
    return LOSEventData::DATA_TYPE_DIRECT;
}

void LOSEventData::PreSave(BSScript::IVMSaveLoadInterface &arIVMSaveLoadInterface) const {}

void LOSEventData::HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject) {
    if (ViewerHandle == aOldObject)
        ViewerHandle = aNewObject;
    if (TargetHandle == aOldObject)
        TargetHandle = aNewObject;
}

}}  // namespace GameScript::Internal
