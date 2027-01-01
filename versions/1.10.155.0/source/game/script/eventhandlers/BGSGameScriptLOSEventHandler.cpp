#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptLOSEventHandler.cpp"

namespace {

const BSFixedString sOnGainLOSEvent("OnGainLOS");
const BSFixedString sOnLostLOSEvent("OnLostLOS");

}  // namespace

namespace GameScript { namespace Internal {

LOSEventData::LOSEventData(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget,
                           EventType aeEventType)
    : pObject(apObject), ViewerHandle(aViewer), TargetHandle(aTarget), eEventType(aeEventType) {}

LOSEventData::~LOSEventData() {}

bool LOSEventData::Matches(const BSTSmartPointer<BSScript::Object> &apObject) const {
    return pObject == apObject;
}

bool LOSEventData::Matches(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer,
                           const unsigned __int64 aTarget) const {
    return pObject == apObject && ViewerHandle == aViewer && TargetHandle == aTarget;
}

void LOSEventData::ChangeEventType(EventType aeEventType) {
    eEventType = aeEventType;
}

bool LOSEventData::UsesObject(const unsigned __int64 aObject) const {
    return ViewerHandle == aObject || TargetHandle == aObject;
}

LOSEventData::LOSEventData() : ViewerHandle(0), TargetHandle(0), eEventType(TYPE_GAIN_LOS) {}

const BSTSmartPointer<BSScript::Object> &LOSEventData::QObject() const {
    return pObject;
}

TESObjectREFR *LOSEventData::GetViewer(const BSScript::IObjectHandlePolicy &aHandlePolicy) const {
    return static_cast<TESObjectREFR *>(aHandlePolicy.GetObjectForHandle(REFR_ID, ViewerHandle));
}

unsigned __int64 LOSEventData::QViewerHandle() const {
    return ViewerHandle;
}

TESObjectREFR *LOSEventData::GetTarget(const BSScript::IObjectHandlePolicy &aHandlePolicy) const {
    return static_cast<TESObjectREFR *>(aHandlePolicy.GetObjectForHandle(REFR_ID, TargetHandle));
}

unsigned __int64 LOSEventData::QTargetHandle() const {
    return TargetHandle;
}

LOSEventData::EventType LOSEventData::QEventType() const {
    return eEventType;
}

LOSDetectionEventData::LOSDetectionEventData() {}

LOSDetectionEventData::LOSDetectionEventData(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer,
                                             const unsigned __int64 aTarget, LOSEventData::EventType aeEventType)
    : LOSEventData(apObject, aViewer, aTarget, aeEventType) {}

LOSEventData::DataType LOSDetectionEventData::LOSType() const {
    return QType();
}

LOSEventData::DataType LOSDetectionEventData::QType() {
    return DATA_TYPE_DETECTION;
}

LOSDirectEventData::LOSDirectEventData() {}

LOSDirectEventData::LOSDirectEventData(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer,
                                       const unsigned __int64 aTarget, LOSEventData::EventType aeEventType, const BSFixedString &asViewerNode,
                                       const BSFixedString &asTargetNode)
    : LOSEventData(apObject, aViewer, aTarget, aeEventType), sViewerNode(asViewerNode), sTargetNode(asTargetNode) {}

void LOSDirectEventData::ChangeNodes(const BSFixedString &asViewerNode, const BSFixedString &asTargetNode) {
    sViewerNode = asViewerNode;
    sTargetNode = asTargetNode;
}

LOSEventData::DataType LOSDirectEventData::LOSType() const {
    return QType();
}

LOSEventData::DataType LOSDirectEventData::QType() {
    return DATA_TYPE_DIRECT;
}

void LOSEventData::PreSave(BSScript::IVMSaveLoadInterface &) const {}

bool LOSEventData::Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                        const BSScript::IHandleReaderWriter &aHandleReaderWriter) const {
    bool bRetVal = arStorage.Write(static_cast<unsigned char>(LOSType())) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(pObject.GetPtr())) == BSStorageDefs::NONE;
    bRetVal = bRetVal && aHandleReaderWriter.WriteHandle(arStorage, ViewerHandle);
    bRetVal = bRetVal && aHandleReaderWriter.WriteHandle(arStorage, TargetHandle);
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(eEventType)) == BSStorageDefs::NONE;
    return bRetVal;
}

bool LOSEventData::LoadAndCreate(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                 const BSScript::IHandleReaderWriter &aHandleReaderWriter, unsigned short aLoadedVersion,
                                 BSScript::IVirtualMachine &arVM, BSTSmartPointer<LOSEventData> &arNewData) {
    unsigned char ucType;
    bool bRetVal = aStorage.Read(ucType) == BSStorageDefs::NONE;
    if (ucType >= DATA_TYPE_COUNT) {
        arVM.PostErrorToLogger(
            [&ucType](BSFixedString &arsError) {
                char sBuffer[1024];
                BSsprintf(sBuffer, sizeof(sBuffer), "Unknown LOS event type %u", ucType);
                arsError << sBuffer;
            },
            BSScript::ErrorLogger::ERR_ERROR);
        bRetVal = false;
    }

    if (bRetVal) {
        if (ucType == LOSDetectionEventData::QType())
            arNewData = new LOSDetectionEventData;
        else if (ucType == LOSDirectEventData::QType())
            arNewData = new LOSDirectEventData;
        if (arNewData) {
            bRetVal = arNewData->Load(aStorage, aSaveLoadInterface, aHandleReaderWriter, aLoadedVersion, arVM);
            if (!arNewData->pObject)
                arNewData = 0;
        }
    }
    return bRetVal;
}

bool LOSEventData::Load(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                        const BSScript::IHandleReaderWriter &aHandleReaderWriter, const unsigned short aLoadedVersion,
                        BSScript::IVirtualMachine &arVM) {
    unsigned __int64 uiObjectID = 0;
    bool bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
    if (aLoadedVersion < 13) {
        // only references could be registered, by their form ID
        unsigned int uiViewerFormID = 0;
        unsigned int uiTargetFormID = 0;
        bRetVal = bRetVal && ReadFormIDFromSave(aStorage, uiViewerFormID);
        bRetVal = bRetVal && ReadFormIDFromSave(aStorage, uiTargetFormID);
        if (bRetVal) {
            ViewerHandle = HandlePolicy::GetHandleForFormID(uiViewerFormID);
            TargetHandle = HandlePolicy::GetHandleForFormID(uiTargetFormID);
        }
    } else {
        bRetVal = bRetVal && aHandleReaderWriter.ReadHandle(aStorage, ViewerHandle);
        bRetVal = bRetVal && aHandleReaderWriter.ReadHandle(aStorage, TargetHandle);
    }

    unsigned char ucType;
    bRetVal = bRetVal && aStorage.Read(ucType) == BSStorageDefs::NONE && ucType < TYPE_COUNT;
    if (bRetVal)
        eEventType = static_cast<EventType>(ucType);

    if (!aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, pObject)) {
        pObject = 0;
        arVM.PostErrorToLogger(
            [&uiObjectID](BSFixedString &arsError) {
                char sBuffer[1024];
                BSsprintf(sBuffer, sizeof(sBuffer), "Object with save ID 0x%016I64X is missing, discarding LOS event registration", uiObjectID);
                arsError << sBuffer;
            },
            BSScript::ErrorLogger::ERR_ERROR);
    }
    return bRetVal;
}

void LOSEventData::HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject) {
    auto changeHandle = [aOldObject, aNewObject](unsigned __int64 &arHandle) {
        if (arHandle == aOldObject)
            arHandle = aNewObject;
    };
    changeHandle(ViewerHandle);
    changeHandle(TargetHandle);
}

bool LOSDetectionEventData::Update(
    bool &arPerformedLOSCheck, const BSScript::IObjectHandlePolicy &aHandlePolicy,
    const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object> const &, bool, TESObjectREFR *, TESObjectREFR *)>
        &aSendEventFunctor) {
    TESObjectREFR *pSourceRefr = GetViewer(aHandlePolicy);
    TESObjectREFR *pTargetRefr = GetTarget(aHandlePolicy);
    Actor *pActorViewer = pSourceRefr ? pSourceRefr->IsActor() : 0;
    bool bRetVal = false;
    if (pActorViewer && pTargetRefr) {
        bool bHasLos = DetectionLOSToTarget(pActorViewer, pTargetRefr, arPerformedLOSCheck);
        if ((bHasLos && QEventType() == TYPE_GAIN_LOS) || (!bHasLos && QEventType() == TYPE_LOST_LOS)) {
            aSendEventFunctor.Functor(QObject(), bHasLos, pActorViewer, pTargetRefr);
            bRetVal = true;
        }
    }
    return bRetVal;
}

void LOSDetectionEventData::ConvertToLogMessage(BSFixedString &arsMessage, const BSScript::IObjectHandlePolicy &aHandlePolicy) const {
    char sObjectName[1024];
    if (QObject())
        QObject()->CastToString(sObjectName, sizeof(sObjectName), false);
    else
        BSstrcpy(sObjectName, sizeof(sObjectName), "<nullptr>");

    BSFixedString ViewerString, TargetString;
    aHandlePolicy.ConvertHandleToString(QViewerHandle(), ViewerString);
    aHandlePolicy.ConvertHandleToString(QTargetHandle(), TargetString);

    BSStaticStringT<1024> sMessageBuffer;
    sMessageBuffer.SPrintF("\t%s Viewer: %s Target: %s Detection LOS %s", sObjectName, static_cast<const char *>(ViewerString), static_cast<const char *>(TargetString),
                           QEventType() == TYPE_GAIN_LOS ? "gained" : "lost");
    arsMessage << sMessageBuffer;
}

void LOSDetectionEventData::DumpToLogIfMatches(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                               const BSScript::IObjectHandlePolicy &aHandlePolicy, BSScript::ErrorLogger &arLogger) const {
    const BSTSmartPointer<BSScript::Object> &spTargetObject = QObject();
    if (spTargetObject && spTargetObject->GetHandle() == aObject) {
        // without a name, all scripts of the object
        if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *spTargetObject)) {
            arLogger.PostError(
                [apLinePrefix, &spTargetObject, &aHandlePolicy, this](BSFixedString &arMessage) {
                    char pObjectName[1024];
                    spTargetObject->CastToString(pObjectName, sizeof(pObjectName), false);

                    BSFixedString ViewerString, TargetString;
                    aHandlePolicy.ConvertHandleToString(QViewerHandle(), ViewerString);
                    aHandlePolicy.ConvertHandleToString(QTargetHandle(), TargetString);

                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("%s%s registered for detection LOS %s between viewer %s and target %s", apLinePrefix, pObjectName,
                                   QEventType() == TYPE_GAIN_LOS ? "gained" : "lost", static_cast<const char *>(ViewerString), static_cast<const char *>(TargetString));
                    arMessage << buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
        }
    }
}

bool LOSDirectEventData::Update(
    bool &arPerformedLOSCheck, const BSScript::IObjectHandlePolicy &aHandlePolicy,
    const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object> const &, bool, TESObjectREFR *, TESObjectREFR *)>
        &aSendEventFunctor) {
    TESObjectREFR *pSourceRefr = GetViewer(aHandlePolicy);
    TESObjectREFR *pTargetRefr = GetTarget(aHandlePolicy);
    bool bRetVal = false;
    if (pSourceRefr && pTargetRefr) {
        bool bHasLos = DirectLOSToTarget(pSourceRefr, sViewerNode, pTargetRefr, sTargetNode, arPerformedLOSCheck);
        if ((bHasLos && QEventType() == TYPE_GAIN_LOS) || (!bHasLos && QEventType() == TYPE_LOST_LOS)) {
            aSendEventFunctor.Functor(QObject(), bHasLos, pSourceRefr, pTargetRefr);
            bRetVal = true;
        }
    }
    return bRetVal;
}

void LOSDirectEventData::ConvertToLogMessage(BSFixedString &arsMessage, const BSScript::IObjectHandlePolicy &aHandlePolicy) const {
    char sObjectName[1024];
    if (QObject())
        QObject()->CastToString(sObjectName, sizeof(sObjectName), false);
    else
        BSstrcpy(sObjectName, sizeof(sObjectName), "<nullptr>");

    BSFixedString ViewerString, TargetString;
    aHandlePolicy.ConvertHandleToString(QViewerHandle(), ViewerString);
    aHandlePolicy.ConvertHandleToString(QTargetHandle(), TargetString);

    BSStaticStringT<1024> sMessageBuffer;
    sMessageBuffer.SPrintF("\t%s Viewer: %s Node: \"%s\" Target: %s Node: \"%s\" Direct LOS %s", sObjectName, static_cast<const char *>(ViewerString),
                           static_cast<const char *>(sViewerNode), static_cast<const char *>(TargetString), static_cast<const char *>(sTargetNode),
                           QEventType() == TYPE_GAIN_LOS ? "gained" : "lost");
    arsMessage << sMessageBuffer;
}

void LOSDirectEventData::DumpToLogIfMatches(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                            const BSScript::IObjectHandlePolicy &aHandlePolicy, BSScript::ErrorLogger &arLogger) const {
    const BSTSmartPointer<BSScript::Object> &spTargetObject = QObject();
    if (spTargetObject && spTargetObject->GetHandle() == aObject) {
        if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *spTargetObject)) {
            arLogger.PostError(
                [apLinePrefix, &spTargetObject, &aHandlePolicy, this](BSFixedString &arMessage) {
                    char pObjectName[1024];
                    spTargetObject->CastToString(pObjectName, sizeof(pObjectName), false);

                    BSFixedString ViewerString, TargetString;
                    aHandlePolicy.ConvertHandleToString(QViewerHandle(), ViewerString);
                    aHandlePolicy.ConvertHandleToString(QTargetHandle(), TargetString);

                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("%s%s registered for direct LOS %s between viewer %s node \"%s\" and target %s node \"%s\"", apLinePrefix,
                                   pObjectName, QEventType() == TYPE_GAIN_LOS ? "gained" : "lost", static_cast<const char *>(ViewerString),
                                   static_cast<const char *>(sViewerNode), static_cast<const char *>(TargetString), static_cast<const char *>(sTargetNode));
                    arMessage << buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
        }
    }
}

void LOSDirectEventData::PreSave(BSScript::IVMSaveLoadInterface &arSaveLoadInterface) const {
    arSaveLoadInterface.GetWritableStringTable().AddToStringTable(sViewerNode);
    arSaveLoadInterface.GetWritableStringTable().AddToStringTable(sTargetNode);
}

bool LOSDirectEventData::Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                              const BSScript::IHandleReaderWriter &aHandleReaderWriter) const {
    bool bRetVal = LOSEventData::Save(arStorage, aSaveLoadInterface, aHandleReaderWriter);
    bRetVal = bRetVal && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, sViewerNode);
    bRetVal = bRetVal && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, sTargetNode);
    return bRetVal;
}

bool LOSDirectEventData::Load(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                              const BSScript::IHandleReaderWriter &aHandleReaderWriter, const unsigned short aLoadedVersion,
                              BSScript::IVirtualMachine &arVM) {
    bool bRetVal = LOSEventData::Load(aStorage, aSaveLoadInterface, aHandleReaderWriter, aLoadedVersion, arVM);
    bRetVal = bRetVal && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, sViewerNode);
    bRetVal = bRetVal && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, sTargetNode);
    return bRetVal;
}

}}  // namespace GameScript::Internal

namespace GameScript {

LOSEventHandler::LOSEventHandler() {
    QGlobalScriptVM(pVM);
}

LOSEventHandler::~LOSEventHandler() {}

// Checks the events in turn until one of them needed a ray cast, which is all that one frame has time for.
void LOSEventHandler::Update(unsigned int &aruiTotalLOSCount) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 619);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    aruiTotalLOSCount = LOSEventA.QSize();
    if (LOSEventA.QSize() > 0) {
        if (uiNextLOSEventToCheck >= LOSEventA.QSize())
            uiNextLOSEventToCheck = 0;

        unsigned int uiFirstEventChecked = uiNextLOSEventToCheck;
        bool bDone = false;
        while (LOSEventA.QSize() > 0 && !bDone) {
            bool bRemoveCurItem = true;
            BSTSmartPointer<Internal::LOSEventData> pCurData(LOSEventA[uiNextLOSEventToCheck]);
            if (pCurData) {
                bRemoveCurItem = pCurData->Update(
                    bDone, pVM->GetObjectHandlePolicy(),
                    [this](const BSTSmartPointer<BSScript::Object> &apObject, bool abGained, TESObjectREFR *apSource, TESObjectREFR *apTarget) {
                        pVM->DispatchMethodCall(apObject, abGained ? sOnGainLOSEvent : sOnLostLOSEvent,
                                                [&](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                                                    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 643);
                                                    arArgs.SetSize(2);
                                                    arArgs[0] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(apSource, *pVM);
                                                    arArgs[1] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(apTarget, *pVM);
                                                    return true;
                                                });
                    });
            }

            if (bRemoveCurItem) {
                LOSEventA.RemoveFast(uiNextLOSEventToCheck);
                if (uiNextLOSEventToCheck >= LOSEventA.QSize())
                    uiNextLOSEventToCheck = 0;
                if (uiFirstEventChecked >= LOSEventA.QSize())
                    uiFirstEventChecked = LOSEventA.QSize() - 1;
            } else {
                uiNextLOSEventToCheck = ++uiNextLOSEventToCheck % LOSEventA.QSize();
                bDone = bDone || uiNextLOSEventToCheck == uiFirstEventChecked;
            }
        }
    }
}

void LOSEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 674);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    LOSEventA.Clear(true);
}

void LOSEventHandler::PreSave(BSScript::IVMSaveLoadInterface &arSaveLoadInterface) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 683);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    for (const BSTSmartPointer<Internal::LOSEventData> &rEvent : LOSEventA)
        rEvent->PreSave(arSaveLoadInterface);
}

bool LOSEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 696);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    bool bRetVal = arStorage.Write(LOSEventA.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        for (const BSTSmartPointer<Internal::LOSEventData> &rEvent : LOSEventA) {
            bRetVal = rEvent->Save(arStorage, aSaveLoadInterface, aHandleReaderWriter);
            if (!bRetVal)
                break;
        }
    }
    return bRetVal;
}

bool LOSEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter &aHandleReaderWriter, unsigned short aLoadedVersion,
                               const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 725);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    unsigned int uiEventCount = 0;
    bool bRetVal = aStorage.Read(uiEventCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurEvent = 0; uiCurEvent < uiEventCount && bRetVal; ++uiCurEvent) {
        BSTSmartPointer<Internal::LOSEventData> spData;
        bRetVal = Internal::LOSEventData::LoadAndCreate(aStorage, aSaveLoadInterface, aHandleReaderWriter, aLoadedVersion, *pVM, spData);
        if (spData)
            LOSEventA.Add(spData);
        else
            arDataValid = false;
    }
    return bRetVal;
}

void LOSEventHandler::RegisterForDetectGainLOSEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 aViewer,
                                                    unsigned __int64 aTarget) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 755);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    RegisterForDetectLOSEventsImpl(apObject, aViewer, aTarget, Internal::LOSEventData::TYPE_GAIN_LOS);
}

void LOSEventHandler::RegisterForDetectLostLOSEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 aViewer,
                                                    unsigned __int64 aTarget) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 766);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    RegisterForDetectLOSEventsImpl(apObject, aViewer, aTarget, Internal::LOSEventData::TYPE_LOST_LOS);
}

void LOSEventHandler::RegisterForDirectGainLOSEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 aViewer,
                                                    const BSFixedString &asSourceNode, unsigned __int64 aTarget,
                                                    const BSFixedString &asTargetNode) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 779);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    RegisterForDirectLOSEventsImpl(apObject, aViewer, asSourceNode, aTarget, asTargetNode, Internal::LOSEventData::TYPE_GAIN_LOS);
}

void LOSEventHandler::RegisterForDirectLostLOSEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 aViewer,
                                                    const BSFixedString &asSourceNode, unsigned __int64 aTarget,
                                                    const BSFixedString &asTargetNode) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 792);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    RegisterForDirectLOSEventsImpl(apObject, aViewer, asSourceNode, aTarget, asTargetNode, Internal::LOSEventData::TYPE_LOST_LOS);
}

void LOSEventHandler::UnregisterForLOSEvents(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 aViewer,
                                             unsigned __int64 aTarget) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 803);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    LOSEventA.ConditionalRemove(
        [&apObject, &aViewer, &aTarget](const BSTSmartPointer<Internal::LOSEventData> &apEvent, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = apEvent->Matches(apObject, aViewer, aTarget);
            return arbRemove ? BSContainer::Stop : BSContainer::Continue;
        },
        true);
}

void LOSEventHandler::UnregisterForAllLOSEvents(const BSTSmartPointer<BSScript::Object> &apObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 816);
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    LOSEventA.ConditionalRemove(
        [&apObject](const BSTSmartPointer<Internal::LOSEventData> &apEvent, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = apEvent->Matches(apObject);
            return BSContainer::Continue;
        },
        true);
}

void LOSEventHandler::ForceReleaseObject(unsigned __int64 aObject) {
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    LOSEventA.ConditionalRemove(
        [aObject](const BSTSmartPointer<Internal::LOSEventData> &apEvent, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = apEvent && apEvent->UsesObject(aObject);
            return BSContainer::Continue;
        });
}

void LOSEventHandler::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    for (BSTSmartPointer<Internal::LOSEventData> &rEvent : LOSEventA) {
        if (rEvent)
            rEvent->HandleChanged(aOldHandle, aNewHandle);
    }
}

void LOSEventHandler::DumpLOSInfoToLog() const {
    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    pVM->PostErrorToLogger("LOS registrations:", BSScript::ErrorLogger::ERR_INFO);
    for (const BSTSmartPointer<Internal::LOSEventData> &pCurEvent : LOSEventA) {
        if (pCurEvent) {
            pVM->PostErrorToLogger(
                [&pCurEvent, this](BSFixedString &arsMessage) { pCurEvent->ConvertToLogMessage(arsMessage, pVM->GetObjectHandlePolicy()); },
                BSScript::ErrorLogger::ERR_INFO);
        }
    }
}

void LOSEventHandler::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sLOS Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    BSAutoLock<BSSpinLock> autoLock(LOSLock);
    for (const BSTSmartPointer<Internal::LOSEventData> &rEvent : LOSEventA) {
        if (rEvent)
            rEvent->DumpToLogIfMatches(indentedPrefix.QString(), aObject, aScriptName, pVM->GetObjectHandlePolicy(), arLogger);
    }
}

void LOSEventHandler::RegisterForDetectLOSEventsImpl(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer,
                                                     const unsigned __int64 aTarget, unsigned char aeType) {
    if (aeType < Internal::LOSEventData::TYPE_COUNT) {
        // an object has one event for the same viewer and target: change it, or replace one of the other kind
        bool bFound = false;
        LOSEventA.ConditionalRemove(
            [&apObject, &aViewer, &aTarget, &aeType, &bFound](const BSTSmartPointer<Internal::LOSEventData> &apEvent,
                                                              bool &arbRemove) -> BSContainer::ForEachResult {
                arbRemove = false;
                BSContainer::ForEachResult eResult = BSContainer::Continue;
                if (apEvent->Matches(apObject, aViewer, aTarget)) {
                    if (apEvent->LOSType() == Internal::LOSDetectionEventData::QType()) {
                        apEvent->ChangeEventType(static_cast<Internal::LOSEventData::EventType>(aeType));
                        bFound = true;
                    } else {
                        arbRemove = true;
                    }
                    eResult = BSContainer::Stop;
                }
                return eResult;
            },
            true);

        if (!bFound) {
            BSTSmartPointer<Internal::LOSEventData> pNewEvent(
                new Internal::LOSDetectionEventData(apObject, aViewer, aTarget, static_cast<Internal::LOSEventData::EventType>(aeType)));
            LOSEventA.Add(pNewEvent);
        }
    }
}

void LOSEventHandler::RegisterForDirectLOSEventsImpl(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer,
                                                     const BSFixedString &asSourceNode, const unsigned __int64 aTarget,
                                                     const BSFixedString &asTargetNode, unsigned char aeType) {
    if (aeType < Internal::LOSEventData::TYPE_COUNT) {
        bool bFound = false;
        LOSEventA.ConditionalRemove(
            [&apObject, &aViewer, &aTarget, &aeType, &asSourceNode, &asTargetNode,
             &bFound](const BSTSmartPointer<Internal::LOSEventData> &apEvent, bool &arbRemove) -> BSContainer::ForEachResult {
                BSContainer::ForEachResult eResult = BSContainer::Continue;
                if (apEvent->Matches(apObject, aViewer, aTarget)) {
                    if (apEvent->LOSType() == Internal::LOSDirectEventData::QType()) {
                        apEvent->ChangeEventType(static_cast<Internal::LOSEventData::EventType>(aeType));
                        Internal::LOSDirectEventData *pCurDirectEvent = static_cast<Internal::LOSDirectEventData *>(apEvent.GetPtr());
                        pCurDirectEvent->ChangeNodes(asSourceNode, asTargetNode);
                        bFound = true;
                    } else {
                        arbRemove = true;
                    }
                    eResult = BSContainer::Stop;
                }
                return eResult;
            },
            true);

        if (!bFound) {
            BSTSmartPointer<Internal::LOSEventData> pNewEvent(new Internal::LOSDirectEventData(
                apObject, aViewer, aTarget, static_cast<Internal::LOSEventData::EventType>(aeType), asSourceNode, asTargetNode));
            LOSEventA.Add(pNewEvent);
        }
    }
}

}  // namespace GameScript
