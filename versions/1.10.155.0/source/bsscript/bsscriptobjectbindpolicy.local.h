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

namespace `anonymous-namespace' {

class ClearDiskLoadedBoundInfoFunctor {
    ClearDiskLoadedBoundInfoFunctor(const BSScript::`anonymous-namespace'::ClearDiskLoadedBoundInfoFunctor &);
public:
    ClearDiskLoadedBoundInfoFunctor(BSScript::ObjectBindPolicy &);
    BSContainer::ForEachResult operator()(unsigned __int64);
private:
    BSScript::`anonymous-namespace'::ClearDiskLoadedBoundInfoFunctor & operator=(const BSScript::`anonymous-namespace'::ClearDiskLoadedBoundInfoFunctor &);
    BSScript::ObjectBindPolicy & rkPolicy;  // 0x0
};

class ConvertScriptMapToList {
    ConvertScriptMapToList(const BSScript::`anonymous-namespace'::ConvertScriptMapToList &);
public:
    ConvertScriptMapToList(BSScrapArray<BSScript::MergedBoundScript> &, bool);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::MergedBoundScript &);
private:
    BSScript::`anonymous-namespace'::ConvertScriptMapToList & operator=(const BSScript::`anonymous-namespace'::ConvertScriptMapToList &);
    BSScrapArray<BSScript::MergedBoundScript> & rkTargetList;  // 0x0
    bool bIncludeDeleted;  // 0x8
};

class ScriptIsDeletedFunctor {
public:
    ScriptIsDeletedFunctor(const BSFixedString &);
    bool QDeleted() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSFixedString sScriptName;  // 0x0
    bool bDeleted;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace ObjBindPolicyInternal {

class CopyHandlesFunctor {
    CopyHandlesFunctor(const BSScript::ObjBindPolicyInternal::CopyHandlesFunctor & arkTarget);
public:
    CopyHandlesFunctor(BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> & arkTarget);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> > &);
private:
    BSScript::ObjBindPolicyInternal::CopyHandlesFunctor & operator=(const BSScript::ObjBindPolicyInternal::CopyHandlesFunctor &);
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> & rkTarget;  // 0x0
};

class CalculatePropertySizeFunctor {
    CalculatePropertySizeFunctor(const BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor &);
public:
    CalculatePropertySizeFunctor();
    BSContainer::ForEachResult operator()(const BSFixedString & asKey, const BSScript::BoundScript::SimpleValue & akValue);
    unsigned int QSize() const;
private:
    BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor & operator=(const BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor &);
    unsigned int CalculatePropertySize(const BSFixedString & asKey, const BSScript::BoundScript::SimpleValue & akValue) const;
    unsigned int CalculateSingleValueSize(const BSScript::BoundScript::SimpleValue & akValue) const;
    unsigned int uiSize;  // 0x0
};

class CalculateAttachmentSizeFunctor {
    CalculateAttachmentSizeFunctor(const BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor &);
public:
    CalculateAttachmentSizeFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & akObj);
    unsigned int QSize() const;
private:
    BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor & operator=(const BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor &);
    unsigned int uiSize;  // 0x0
};

class WritePropertyFunctor {
    WritePropertyFunctor(const BSScript::ObjBindPolicyInternal::WritePropertyFunctor &);
public:
    WritePropertyFunctor(BSStorage & arStorage, const BSScript::IHandleReaderWriter & aHandleReaderWriter);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSFixedString & asKey, const BSScript::BoundScript::SimpleValue & aValue);
private:
    BSScript::ObjBindPolicyInternal::WritePropertyFunctor & operator=(const BSScript::ObjBindPolicyInternal::WritePropertyFunctor &);
    BSStorage & rStorage;  // 0x0
    const BSScript::IHandleReaderWriter & HandleReaderWriter;  // 0x8
    bool bSuccess;  // 0x10
};

class WriteAttachmentFunctor {
    WriteAttachmentFunctor(const BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor &);
public:
    WriteAttachmentFunctor(BSStorage & arStorage, const BSScript::IHandleReaderWriter & aHandleReaderWriter);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & apObj);
private:
    BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor & operator=(const BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor &);
    BSStorage & rStorage;  // 0x0
    const BSScript::IHandleReaderWriter & HandleReaderWriter;  // 0x8
};

class ClearBoundInfoFunctor {
    ClearBoundInfoFunctor(const BSScript::ObjBindPolicyInternal::ClearBoundInfoFunctor &);
public:
    ClearBoundInfoFunctor(BSScript::IVMObjectBindInterface * apBindInterface, unsigned __int64 akEmptyHandle);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> > &);
private:
    BSScript::ObjBindPolicyInternal::ClearBoundInfoFunctor & operator=(const BSScript::ObjBindPolicyInternal::ClearBoundInfoFunctor &);
    BSScript::IVMObjectBindInterface * pBindInterface;  // 0x0
    unsigned __int64 kEmptyHandle;  // 0x8
};

class FindBoundObjectOnParentFunctor {
    FindBoundObjectOnParentFunctor(const BSScript::ObjBindPolicyInternal::FindBoundObjectOnParentFunctor &);
public:
    FindBoundObjectOnParentFunctor(const BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> > & arChildScripts, const BSScript::IFindBoundObjectFunctor & akFunctor);
    bool QFound() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & akObj);
private:
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnParentFunctor & operator=(const BSScript::ObjBindPolicyInternal::FindBoundObjectOnParentFunctor &);
    const BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> > & rChildScripts;  // 0x0
    const BSScript::IFindBoundObjectFunctor & kFunctor;  // 0x8
    bool bFound;  // 0x10
};

class FindBoundObjectOnChildFunctor {
    FindBoundObjectOnChildFunctor(const BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor & akFunctor);
public:
    FindBoundObjectOnChildFunctor(const BSScript::IFindBoundObjectFunctor & akFunctor);
    bool QFound() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & akObj);
private:
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor & operator=(const BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor &);
    const BSScript::IFindBoundObjectFunctor & kFunctor;  // 0x0
    bool bFound;  // 0x8
};

class ClearAttachedScriptsFunctor {
public:
    BSContainer::ForEachResult operator()(const unsigned __int64 &, const BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> > &) const;
};

}  // namespace ObjBindPolicyInternal

}  // namespace BSScript
