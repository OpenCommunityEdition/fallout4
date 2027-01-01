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

namespace `anonymous-namespace' {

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
    ConvertPropertyFunctor(const GameScript::`anonymous-namespace'::ConvertPropertyFunctor &);
public:
    ConvertPropertyFunctor(unsigned __int64, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, BSScript::IVirtualMachine &, BSScript::IVMObjectBindInterface *, bool, BSTScrapHashMap<BSFixedString, BSScript::Variable> &);
    unsigned int QNonConvertedProperties() const;
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::BoundScript::SimpleValue &);
private:
    GameScript::`anonymous-namespace'::ConvertPropertyFunctor & operator=(const GameScript::`anonymous-namespace'::ConvertPropertyFunctor &);
    bool ConvertSimpleValueToVar(const BSScript::BoundScript::SimpleValue &, const BSScript::TypeInfo &, const BSFixedString &, const char *, BSScript::Variable &);
    unsigned __int64 hCObjHandle;  // 0x0
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pObjType;  // 0x8
    BSScript::IVirtualMachine & rVM;  // 0x10
    BSScript::IVMObjectBindInterface * pBindInterface;  // 0x18
    BSTScrapHashMap<BSFixedString, BSScript::Variable> & rTargetMap;  // 0x20
    unsigned int uiNonConvertedProperties;  // 0x28
    const bool bConstOnly;  // 0x2c
};

class RemoveDiskLoadedAliasFunctor {
    RemoveDiskLoadedAliasFunctor(const GameScript::`anonymous-namespace'::RemoveDiskLoadedAliasFunctor &);
public:
    RemoveDiskLoadedAliasFunctor(BSScript::ObjectBindPolicy &, const BSScript::IObjectHandlePolicy &);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *);
private:
    GameScript::`anonymous-namespace'::RemoveDiskLoadedAliasFunctor & operator=(const GameScript::`anonymous-namespace'::RemoveDiskLoadedAliasFunctor &);
    BSScript::ObjectBindPolicy & rkBindPolicy;  // 0x0
    const BSScript::IObjectHandlePolicy & rkHandlePolicy;  // 0x8
};

class RemoveUniqueIDAndRefrFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    RemoveUniqueIDAndRefrFunctor(const GameScript::`anonymous-namespace'::RemoveUniqueIDAndRefrFunctor &);
public:
    RemoveUniqueIDAndRefrFunctor();
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    GameScript::`anonymous-namespace'::RemoveUniqueIDAndRefrFunctor & operator=(const GameScript::`anonymous-namespace'::RemoveUniqueIDAndRefrFunctor &);
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
