#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallsharedarray.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjectbindpolicy.local.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript { namespace {

ClearDiskLoadedBoundInfoFunctor::ClearDiskLoadedBoundInfoFunctor(ObjectBindPolicy &arkPolicy) : rkPolicy(arkPolicy) {}

ConvertScriptMapToList::ConvertScriptMapToList(BSScrapArray<MergedBoundScript> &arkTargetList, bool abIncludeDeleted) : rkTargetList(arkTargetList), bIncludeDeleted(abIncludeDeleted) {}

}}  // namespace BSScript

namespace BSScript { namespace ObjBindPolicyInternal {

CopyHandlesFunctor::CopyHandlesFunctor(BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> &arkTarget) : rkTarget(arkTarget) {}

CalculatePropertySizeFunctor::CalculatePropertySizeFunctor() : uiSize(0) {}

CalculateAttachmentSizeFunctor::CalculateAttachmentSizeFunctor() : uiSize(0) {}

WritePropertyFunctor::WritePropertyFunctor(BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter) : rStorage(arStorage), HandleReaderWriter(aHandleReaderWriter), bSuccess(true) {}

WriteAttachmentFunctor::WriteAttachmentFunctor(BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter) : rStorage(arStorage), HandleReaderWriter(aHandleReaderWriter) {}

ClearBoundInfoFunctor::ClearBoundInfoFunctor(IVMObjectBindInterface *apBindInterface, unsigned __int64 akEmptyHandle) : pBindInterface(apBindInterface), kEmptyHandle(akEmptyHandle) {}

FindBoundObjectOnParentFunctor::FindBoundObjectOnParentFunctor(const BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &arChildScripts, const IFindBoundObjectFunctor &akFunctor) : rChildScripts(arChildScripts), kFunctor(akFunctor), bFound(false) {}

FindBoundObjectOnChildFunctor::FindBoundObjectOnChildFunctor(const IFindBoundObjectFunctor &akFunctor) : kFunctor(akFunctor), bFound(false) {}

}}  // namespace BSScript::ObjBindPolicyInternal

namespace BSScript {

bool ObjectBindPolicy::WriteObjectHandle(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter, unsigned __int64 ahHandle) {
    return akHandleReaderWriter.WriteHandle(arkStorage, ahHandle);
}

}  // namespace BSScript
