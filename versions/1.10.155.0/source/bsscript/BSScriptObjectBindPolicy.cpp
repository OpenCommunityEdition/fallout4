#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallsharedarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjectbindpolicy.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"

extern MEM_CONTEXT etMemContextS;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace BSScript { namespace {

ClearDiskLoadedBoundInfoFunctor::ClearDiskLoadedBoundInfoFunctor(ObjectBindPolicy &arkPolicy) : rkPolicy(arkPolicy) {}

BSContainer::ForEachResult ClearDiskLoadedBoundInfoFunctor::operator()(unsigned __int64 akHandle) {
    rkPolicy.ClearDiskLoadedBoundInfo(akHandle);
    return BSContainer::Continue;
}

ConvertScriptMapToList::ConvertScriptMapToList(BSScrapArray<MergedBoundScript> &arkTargetList, bool abIncludeDeleted) :
                                               rkTargetList(arkTargetList), bIncludeDeleted(abIncludeDeleted) {}

BSContainer::ForEachResult ConvertScriptMapToList::operator()(const BSFixedString &arFixedString,
                                                            const MergedBoundScript &arMergedBoundScript) {
    AutoMemContext memContext(MC_VM_BINDING, true, __FILE__, __LINE__);
    if (arMergedBoundScript.GetDiffType() != BoundScript::DIFF_DELETE || bIncludeDeleted)
        rkTargetList.Add(arMergedBoundScript);
    return BSContainer::Continue;
}

ScriptIsDeletedFunctor::ScriptIsDeletedFunctor(const BSFixedString &asScriptName) : sScriptName(asScriptName), bDeleted(false) {}

bool ScriptIsDeletedFunctor::QDeleted() const {
    return bDeleted;
}

}}  // namespace BSScript

namespace BSScript { namespace ObjBindPolicyInternal {

CopyHandlesFunctor::CopyHandlesFunctor(BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> &arkTarget) : rkTarget(arkTarget) {}

CalculatePropertySizeFunctor::CalculatePropertySizeFunctor() : uiSize(0) {}

unsigned int CalculatePropertySizeFunctor::QSize() const {
    return uiSize;
}

BSContainer::ForEachResult CalculatePropertySizeFunctor::operator()(const BSFixedString &asKey, const BoundScript::SimpleValue &akValue) {
    uiSize += CalculatePropertySize(asKey, akValue);
    return BSContainer::Continue;
}

CalculateAttachmentSizeFunctor::CalculateAttachmentSizeFunctor() : uiSize(0) {}

unsigned int CalculateAttachmentSizeFunctor::QSize() const {
    return uiSize;
}

WritePropertyFunctor::WritePropertyFunctor(BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter) : rStorage(arStorage),
                                           HandleReaderWriter(aHandleReaderWriter), bSuccess(true) {}

bool WritePropertyFunctor::QSuccess() const {
    return bSuccess;
}

WriteAttachmentFunctor::WriteAttachmentFunctor(BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter) : rStorage(arStorage),
                                               HandleReaderWriter(aHandleReaderWriter) {}

ClearBoundInfoFunctor::ClearBoundInfoFunctor(IVMObjectBindInterface *apBindInterface, unsigned __int64 akEmptyHandle) :
                                             pBindInterface(apBindInterface), kEmptyHandle(akEmptyHandle) {}

BSContainer::ForEachResult ClearBoundInfoFunctor::operator()(unsigned __int64 aiValue,
                                                           const BSTSmallSharedArray<BSTSmartPointer<BoundScript,
                                                           BSTSmartPointerIntrusiveRefCount> > &arTSmallSharedArray) {
    if (aiValue != kEmptyHandle) {
        AutoMemContext memContext(MC_VM_BINDING, true, __FILE__, __LINE__);
        pBindInterface->RemoveAllBoundObjects(aiValue);
    }
    return BSContainer::Continue;
}

FindBoundObjectOnParentFunctor::FindBoundObjectOnParentFunctor(const BSTSmallSharedArray<BSTSmartPointer<BoundScript,
                                                               BSTSmartPointerIntrusiveRefCount> > &arChildScripts,
                                                               const IFindBoundObjectFunctor &akFunctor) : rChildScripts(arChildScripts),
                                                               kFunctor(akFunctor), bFound(false) {}

bool FindBoundObjectOnParentFunctor::QFound() const {
    return bFound;
}

FindBoundObjectOnChildFunctor::FindBoundObjectOnChildFunctor(const IFindBoundObjectFunctor &akFunctor) : kFunctor(akFunctor),
                                                             bFound(false) {}

bool FindBoundObjectOnChildFunctor::QFound() const {
    return bFound;
}

}}  // namespace BSScript::ObjBindPolicyInternal

namespace BSScript {

IFindBoundObjectFunctor::~IFindBoundObjectFunctor() {}

IVMObjectBindInterface::~IVMObjectBindInterface() {}

void ObjectBindPolicy::BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apObj, unsigned __int64 auiCObjHandle) {
    AutoMemContext memContext(MC_VM_BINDING, true, __FILE__, __LINE__);
    if (pBindInterface) {
        pBindInterface->BindObject(apObj, auiCObjHandle, false);
        PostBindObject(auiCObjHandle);
    }
}

void ObjectBindPolicy::UnbindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apObj) {
    if (apObj && pBindInterface) {
        AutoMemContext memContext(MC_VM_BINDING, true, __FILE__, __LINE__);
        pBindInterface->UnbindObject(apObj);
    }
}

void ObjectBindPolicy::HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apObj,
                                           unsigned __int64 auiCObjHandle, bool abLoadedFromDisk) {
    AutoMemContext memContext(MC_VM_BINDING, true, __FILE__, __LINE__);
    if (pBindInterface)
        pBindInterface->HandleLoadedBinding(apObj, auiCObjHandle, abLoadedFromDisk);
}

bool ObjectBindPolicy::WriteObjectHandle(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter,
                                         unsigned __int64 ahHandle) {
    return akHandleReaderWriter.WriteHandle(arkStorage, ahHandle);
}

}  // namespace BSScript
