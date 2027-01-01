#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptobjectbindpolicy.h"
#include "game/script/bgsgamescriptobjectbindpolicy.local.h"
#include "game/script/bindings/bgstesobjectrefrbindings.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsbasealias.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace GameScript { namespace {

ConvertPropertyFunctor::ConvertPropertyFunctor(unsigned __int64 ahCObjHandle,
                                               const BSTSmartPointer<BSScript::ObjectTypeInfo,
                                               BSTSmartPointerIntrusiveRefCount> &apObjType, BSScript::IVirtualMachine &arVM,
                                               BSScript::IVMObjectBindInterface *apBindInterface, bool abConstOnly,
                                               BSTScrapHashMap<BSFixedString, BSScript::Variable> &arTargetMap) :
                                               hCObjHandle(ahCObjHandle), pObjType(apObjType), rVM(arVM), pBindInterface(apBindInterface),
                                               rTargetMap(arTargetMap), uiNonConvertedProperties(0), bConstOnly(abConstOnly) {}

unsigned int ConvertPropertyFunctor::QNonConvertedProperties() const {
    return uiNonConvertedProperties;
}

RemoveDiskLoadedAliasFunctor::RemoveDiskLoadedAliasFunctor(BSScript::ObjectBindPolicy &arkBindPolicy,
                                                           const BSScript::IObjectHandlePolicy &arkHandlePolicy) :
                                                           rkBindPolicy(arkBindPolicy), rkHandlePolicy(arkHandlePolicy) {}

BSContainer::ForEachResult RemoveDiskLoadedAliasFunctor::operator()(const BGSBaseAlias *apkAlias) {
    if (apkAlias)
        rkBindPolicy.ClearDiskLoadedBoundInfo(rkHandlePolicy.GetHandleForObject(160, apkAlias));
    return BSContainer::Continue;
}

UniqueIDCompareFunctor::UniqueIDCompareFunctor(unsigned short ausTargetID) : TargetID(ausTargetID) {}

}}  // namespace GameScript

namespace GameScript {

void ObjectBindPolicy::StartSaveLoad() {
    BSAutoLock<BSSpinLock> autoLock(kQueueLock);
    bResolveCalled = false;
    bIgnoringClear = true;
}

void ObjectBindPolicy::EndSaveLoad() {
    BSAutoLock<BSSpinLock> autoLock(kQueueLock);
    bIgnoringClear = false;
    ResolveScriptProperties();
}

void ObjectBindPolicy::PostBindObject(unsigned __int64 aCObjHandle) const {
    void *pObjectForHandle = pVM->GetObjectHandlePolicy().GetObjectForHandle(64, aCObjHandle);
    if (pObjectForHandle)
        static_cast<TESForm *>(pObjectForHandle)->SetFormRetainsID(true);
}

bool ObjectBindPolicy::IsIgnoringClear() const {
    BSAutoLock<BSSpinLock> autoLock(kQueueLock);
    return bIgnoringClear;
}

void ObjectBindPolicy::ReadFragment(const BSStorage &akStorage, BSFixedString &arsObjName, BSFixedString &arsFuncName) {
    AutoMemContext memContext(MC_VM_BINDING, true, __FILE__, __LINE__);
    unsigned char ucValue;
    akStorage.Read(1, &ucValue);
    BSScript::ObjectBindPolicy::ReadString(akStorage, arsObjName);
    BSScript::ObjectBindPolicy::ReadString(akStorage, arsFuncName);
}

BSContainer::ForEachResult ObjectBindPolicy::InitQueuedObjects::operator()(unsigned __int64 akHandle) {
    rObjBindPolicy.InitScripts(akHandle);
    return BSContainer::Continue;
}

}  // namespace GameScript
