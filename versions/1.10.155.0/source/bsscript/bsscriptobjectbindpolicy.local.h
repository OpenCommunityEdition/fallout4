#pragma once
#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BSStorage;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTSmallSharedArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class BoundScript; class MergedBoundScript; class ObjectBindPolicy; struct IFindBoundObjectFunctor; struct IHandleReaderWriter; struct IVMObjectBindInterface; }
namespace BSScript { namespace ObjBindPolicyInternal { class CalculateAttachmentSizeFunctor; class CalculatePropertySizeFunctor; class ClearBoundInfoFunctor; class CopyHandlesFunctor; class FindBoundObjectOnChildFunctor; class FindBoundObjectOnParentFunctor; class WriteAttachmentFunctor; class WritePropertyFunctor; }}

namespace BSScript {

namespace {

class ClearDiskLoadedBoundInfoFunctor {
    ClearDiskLoadedBoundInfoFunctor(const ClearDiskLoadedBoundInfoFunctor &);
public:
    ClearDiskLoadedBoundInfoFunctor(ObjectBindPolicy &);
    BSContainer::ForEachResult operator()(unsigned __int64);
private:
    ClearDiskLoadedBoundInfoFunctor &operator=(const ClearDiskLoadedBoundInfoFunctor &);
    ObjectBindPolicy &rkPolicy;
};

class ConvertScriptMapToList {
    ConvertScriptMapToList(const ConvertScriptMapToList &);
public:
    ConvertScriptMapToList(BSScrapArray<MergedBoundScript> &, bool);
    BSContainer::ForEachResult operator()(const BSFixedString &, const MergedBoundScript &);
private:
    ConvertScriptMapToList &operator=(const ConvertScriptMapToList &);
    BSScrapArray<MergedBoundScript> &rkTargetList;
    bool bIncludeDeleted;
};

class ScriptIsDeletedFunctor {
public:
    ScriptIsDeletedFunctor(const BSFixedString &);
    bool QDeleted() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSFixedString sScriptName;
    bool bDeleted;
};

}  // namespace

namespace ObjBindPolicyInternal {

class CopyHandlesFunctor {
    CopyHandlesFunctor(const CopyHandlesFunctor &arkTarget);
public:
    CopyHandlesFunctor(BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> &arkTarget);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &);
private:
    CopyHandlesFunctor &operator=(const CopyHandlesFunctor &);
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> &rkTarget;
};

class CalculatePropertySizeFunctor {
    CalculatePropertySizeFunctor(const CalculatePropertySizeFunctor &);
public:
    CalculatePropertySizeFunctor();
    BSContainer::ForEachResult operator()(const BSFixedString &asKey, const BoundScript::SimpleValue &akValue);
    unsigned int QSize() const;
private:
    CalculatePropertySizeFunctor &operator=(const CalculatePropertySizeFunctor &);
    unsigned int CalculatePropertySize(const BSFixedString &asKey, const BoundScript::SimpleValue &akValue) const;
    unsigned int CalculateSingleValueSize(const BoundScript::SimpleValue &akValue) const;
    unsigned int uiSize;
};

class CalculateAttachmentSizeFunctor {
    CalculateAttachmentSizeFunctor(const CalculateAttachmentSizeFunctor &);
public:
    CalculateAttachmentSizeFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &akObj);
    unsigned int QSize() const;
private:
    CalculateAttachmentSizeFunctor &operator=(const CalculateAttachmentSizeFunctor &);
    unsigned int uiSize;
};

class WritePropertyFunctor {
    WritePropertyFunctor(const WritePropertyFunctor &);
public:
    WritePropertyFunctor(BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSFixedString &asKey, const BoundScript::SimpleValue &aValue);
private:
    WritePropertyFunctor &operator=(const WritePropertyFunctor &);
    BSStorage &rStorage;
    const IHandleReaderWriter &HandleReaderWriter;
    bool bSuccess;
};

class WriteAttachmentFunctor {
    WriteAttachmentFunctor(const WriteAttachmentFunctor &);
public:
    WriteAttachmentFunctor(BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &apObj);
private:
    WriteAttachmentFunctor &operator=(const WriteAttachmentFunctor &);
    BSStorage &rStorage;
    const IHandleReaderWriter &HandleReaderWriter;
};

class ClearBoundInfoFunctor {
    ClearBoundInfoFunctor(const ClearBoundInfoFunctor &);
public:
    ClearBoundInfoFunctor(IVMObjectBindInterface *apBindInterface, unsigned __int64 akEmptyHandle);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &);
private:
    ClearBoundInfoFunctor &operator=(const ClearBoundInfoFunctor &);
    IVMObjectBindInterface *pBindInterface;
    unsigned __int64 kEmptyHandle;
};

class FindBoundObjectOnParentFunctor {
    FindBoundObjectOnParentFunctor(const FindBoundObjectOnParentFunctor &);
public:
    FindBoundObjectOnParentFunctor(const BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &arChildScripts, const IFindBoundObjectFunctor &akFunctor);
    bool QFound() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &akObj);
private:
    FindBoundObjectOnParentFunctor &operator=(const FindBoundObjectOnParentFunctor &);
    const BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &rChildScripts;
    const IFindBoundObjectFunctor &kFunctor;
    bool bFound;
};

class FindBoundObjectOnChildFunctor {
    FindBoundObjectOnChildFunctor(const FindBoundObjectOnChildFunctor &akFunctor);
public:
    FindBoundObjectOnChildFunctor(const IFindBoundObjectFunctor &akFunctor);
    bool QFound() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &akObj);
private:
    FindBoundObjectOnChildFunctor &operator=(const FindBoundObjectOnChildFunctor &);
    const IFindBoundObjectFunctor &kFunctor;
    bool bFound;
};

class ClearAttachedScriptsFunctor {
public:
    BSContainer::ForEachResult operator()(const unsigned __int64 &, const BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &) const;
};

}  // namespace ObjBindPolicyInternal

}  // namespace BSScript
