#include "bscore/bscoretypes.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptobjectbindpolicy.h"
#include "game/script/bgsgamescriptobjectbindpolicy.local.h"
#include "game/script/bindings/bgstesobjectrefrbindings.local.h"
#include "shared/formcomponents/tesform.h"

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

UniqueIDCompareFunctor::UniqueIDCompareFunctor(unsigned short ausTargetID) : TargetID(ausTargetID) {}

}}  // namespace GameScript

namespace GameScript {

void ObjectBindPolicy::PostBindObject(unsigned __int64 aCObjHandle) const {
    void *pObjectForHandle = pVM->GetObjectHandlePolicy().GetObjectForHandle(64, aCObjHandle);
    if (pObjectForHandle)
        static_cast<TESForm *>(pObjectForHandle)->SetFormRetainsID(true);
}

BSContainer::ForEachResult ObjectBindPolicy::InitQueuedObjects::operator()(unsigned __int64 akHandle) {
    rObjBindPolicy.InitScripts(akHandle);
    return BSContainer::Continue;
}

}  // namespace GameScript
