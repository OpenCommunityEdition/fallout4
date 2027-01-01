#pragma once
#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/misc/bgsinventoryitem.h"

class BGSBaseAlias;
class BSFixedString;
class TESBoundObject;
template <class T, class U> class BSTScrapHashMap;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; class ObjectBindPolicy; class ObjectTypeInfo; class TypeInfo; class Variable; struct IObjectHandlePolicy; struct IVMObjectBindInterface; }

namespace GameScript {

namespace {

enum eBeginEndFragmentFlags {
    BEGIN_FRAGMENT_EXISTS = 1,
    END_FRAGMENT_EXISTS,
};

enum ePackageFragmentFlags {
    PACK_BEGIN_FRAGMENT_EXISTS = 1,
    PACK_END_FRAGMENT_EXISTS,
    PACK_CHANGE_FRAGMENT_EXISTS = 4,
};

enum eSceneFragmentType {
    SCENE_ACTION_FRAGMENT,
    SCENE_BEGIN_PHASE_FRAGMENT,
    SCENE_END_PHASE_FRAGMENT,
};

class ConvertPropertyFunctor {
    ConvertPropertyFunctor(const ConvertPropertyFunctor &);
public:
    ConvertPropertyFunctor(unsigned __int64, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, BSScript::IVirtualMachine &, BSScript::IVMObjectBindInterface *, bool, BSTScrapHashMap<BSFixedString, BSScript::Variable> &);
    unsigned int QNonConvertedProperties() const;
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::BoundScript::SimpleValue &);
private:
    ConvertPropertyFunctor &operator=(const ConvertPropertyFunctor &);
    bool ConvertSimpleValueToVar(const BSScript::BoundScript::SimpleValue &, const BSScript::TypeInfo &, const BSFixedString &, const char *, BSScript::Variable &);
    unsigned __int64 hCObjHandle;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pObjType;
    BSScript::IVirtualMachine &rVM;
    BSScript::IVMObjectBindInterface *pBindInterface;
    BSTScrapHashMap<BSFixedString, BSScript::Variable> &rTargetMap;
    unsigned int uiNonConvertedProperties;
    const bool bConstOnly;
};

class RemoveDiskLoadedAliasFunctor {
    RemoveDiskLoadedAliasFunctor(const RemoveDiskLoadedAliasFunctor &);
public:
    RemoveDiskLoadedAliasFunctor(BSScript::ObjectBindPolicy &, const BSScript::IObjectHandlePolicy &);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *);
private:
    RemoveDiskLoadedAliasFunctor &operator=(const RemoveDiskLoadedAliasFunctor &);
    BSScript::ObjectBindPolicy &rkBindPolicy;
    const BSScript::IObjectHandlePolicy &rkHandlePolicy;
};

class RemoveUniqueIDAndRefrFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    RemoveUniqueIDAndRefrFunctor(const RemoveUniqueIDAndRefrFunctor &);
public:
    RemoveUniqueIDAndRefrFunctor();
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    RemoveUniqueIDAndRefrFunctor &operator=(const RemoveUniqueIDAndRefrFunctor &);
};

}  // namespace

}  // namespace GameScript
