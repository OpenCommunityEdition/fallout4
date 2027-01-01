#pragma once
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bsmain/bsbitstream.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSTArrayHeapAllocator;
template <class T, class U> class BSTScrapHashMap;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IFunction; class ObjectTypeInfo; class PropertyGroupInfo; }
namespace BSScript { namespace Internal { struct LinkedType; }}

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptObjectTypeInfo.h"

namespace BSScript {

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder {
        PARENTS_FIRST,
        THIS_TYPE_ONLY,
        PARENTS_LAST,
    };
    class UserFlagInfo {
        UserFlagInfo(const UserFlagInfo &);
    public:
        UserFlagInfo(const BSFixedString &arsName, bool abSetOnObject) {
            new (&uiData) BSFixedString(arsName);
            uiData |= abSetOnObject ? uiSetOnObjectFlagC : 0;
        }

        ~UserFlagInfo() {
            uiData &= ~uiSetOnObjectFlagC;
            reinterpret_cast<BSFixedString *>(&uiData)->~BSFixedString();
        }

        const char *QName() const {
            unsigned __int64 uiNameData = uiData & ~uiSetOnObjectFlagC;
            return reinterpret_cast<const BSFixedString *>(&uiNameData)->QString();
        }

        void QName(BSFixedString &) const;

        bool QSetOnObject() const { return (uiData & uiSetOnObjectFlagC) != 0; }

    private:
        UserFlagInfo &operator=(const UserFlagInfo &);

        // A BSFixedString. The lowest bit of its pointer says that the flag is set on the object itself.
        enum { uiSetOnObjectFlagC = 1 };
        unsigned __int64 uiData;
    };
    struct VariableInfo {
        BSFixedString name;
        TypeInfo type;
        bool isConst;
    };
    struct PropertyInfo {
        BSFixedString name;
        PropertyTypeInfo info;
    };
    struct NamedStateInfo {
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *QMemberFunctions() const {
            return reinterpret_cast<const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *>(reinterpret_cast<const char *>(this) + uiMemberFunctionOffset);
        }

        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *QMemberFunctions() {
            return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *>(reinterpret_cast<char *>(this) + uiMemberFunctionOffset);
        }

        BSFixedString name;
        unsigned int uiMemberFunctionCount : 9;
        unsigned int uiMemberFunctionOffset : 23;
    };
    struct InitialValueInfo {
        InitialValueInfo(unsigned int auiVariableIndex) : uiVariableIndex(auiVariableIndex) {}
        unsigned int uiVariableIndex;
        Variable initialValue;
    };
    struct UnlinkedNativeFunction {
        UnlinkedNativeFunction(UnlinkedNativeFunction *apNext, IFunction *apFunc) : pNext(apNext), spFunc(apFunc) {}
        UnlinkedNativeFunction *pNext;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> spFunc;
    };
    enum LinkValidState {
        NOT_LINKED,
        CURRENTLY_LINKING,
        LINKED_INVALID,
        LINKED_VALID,
    };
    virtual ~ObjectTypeInfo();
    virtual TypeInfo::RawType GetRawType() const;
    static TypeInfo::RawType GetRawTypeS() { return BSScript::TypeInfo::OBJECT; }
    static const ObjectTypeInfo *AsThisType(const IComplexType *apComplexType);

    static ObjectTypeInfo *AsThisType(IComplexType *apComplexType) {
        return apComplexType && apComplexType->GetRawType() == TypeInfo::OBJECT ? static_cast<ObjectTypeInfo *>(apComplexType) : 0;
    }

    bool QValid() const { return eLinkedValid == LINKED_VALID; }
    bool QLinked() const { return eLinkedValid == LINKED_INVALID || eLinkedValid == LINKED_VALID; }
    const BSFixedString &QName() const { return sName; }
    void QParent(BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apParent) const { apParent = pParentTypeInfo; }
    bool HasUserFlag(const BSFixedString &asFlagName, bool abCheckValid) const;
    unsigned int GetUserFlagValue(const BSFixedString &asFlagName, bool abCheckValid) const;
    bool QConst() const { return bConst; }
    const BSFixedString &QDocString() const;

    const BSFixedString &QInitialState() const {
        return QValid() && uiInitialState < uiNamedStateCount ? QNamedStates()[uiInitialState].name : BSFixedString::QEmptyString();
    }

    bool HasAnyVariables() const;
    bool HasVariable(const BSFixedString &asName, bool abCheckValid) const;
    bool HasVariableRecurse(const BSFixedString &asName, bool abCheckValid) const;
    TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
    unsigned int GetVariableUserFlags(const BSFixedString &asName, bool abCheckValid) const;
    bool GetVariableIsConst(unsigned int asName, bool abCheckValid) const;
    bool GetVariableIsConst(const BSFixedString &asName, bool abCheckValid) const;
    bool VariableHasUserFlag(const BSFixedString &asName, const BSFixedString &asFlagName, bool abCheckValid) const;
    bool GetVariableInitialValue(unsigned int asName, Variable &arInitialValue, bool abCheckValid) const;
    bool GetVariableInitialValue(const BSFixedString &asName, Variable &arInitialValue, bool abCheckValid) const;
    bool HasProperty(const BSFixedString &asName, bool abCheckValid) const;
    PropertyTypeInfo GetProperty(const BSFixedString &asName, bool abCheckValid) const;
    bool PropertyHasUserFlag(const BSFixedString &asName, const BSFixedString &asFlagName, bool abCheckValid) const;
    bool HasStaticFunction(const BSFixedString &asName, bool abCheckValid) const;
    bool GetStaticFunction(const BSFixedString &asName, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFunc, bool abCheckValid) const;
    bool StaticFunctionHasUserFlag(const BSFixedString &asName, const BSFixedString &asFlagName, bool abCheckValid) const;
    bool HasState(const BSFixedString &asName, bool abCheckValid) const;
    bool HasStateFunction(const BSFixedString &asStateName, const BSFixedString &asFunctionName, bool abCheckValid) const;
    bool GetStateFunction(const BSFixedString &asStateName, const BSFixedString &asFunctionName, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFunc, bool abCheckValid) const;
    bool StateFunctionHasUserFlag(const BSFixedString &asStateName, const BSFixedString &asFunctionName, const BSFixedString &asFlagName, bool abCheckValid) const;
    unsigned int GetVariableCount() const;
    unsigned int GetLocalVariableCount() const { return uiVariableCount; }
    void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> &arOutMemberVariableHash, bool abIncludeParents) const;
    void GetVariableNameArray(BSScrapArray<BSFixedString> &arOutVariableNameArray) const;
    bool GetNameForVariable(BSFixedString &arOutName, unsigned int auiMemberIndex) const;
    void ConstructObjectMemberVars(Variable *apVars) const;
    unsigned int GetVariableIndex(const BSFixedString &asName) const;
    void MergePropertyGroups(BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &arkMergedGroupInfos, ParentTraversalOrder aeTraverseParents) const;
    bool HasPropertyGroups() const;
    bool PropertyGroupHasUserFlag(const BSFixedString &asName, const BSFixedString &asFlagName, bool abCheckValid) const;
    // These call a functor for the members of the type, and those of its parents as aeTraverseParents says, until it returns Stop.
    template <class T>
    BSContainer::ForEachResult ForEachVariable(const T &aFunctor, ParentTraversalOrder aeTraverseParents) const {
        return ForEachVariable(const_cast<T &>(aFunctor), aeTraverseParents);
    }

    template <class T>
    BSContainer::ForEachResult ForEachVariable(T &arFunctor, ParentTraversalOrder aeTraverseParents) const;

    template <class T>
    BSContainer::ForEachResult ForEachProperty(const T &aFunctor, ParentTraversalOrder aeTraverseParents) const {
        return ForEachProperty(const_cast<T &>(aFunctor), aeTraverseParents);
    }

    template <class T>
    BSContainer::ForEachResult ForEachProperty(T &arFunctor, ParentTraversalOrder aeTraverseParents) const;

    template <class T>
    BSContainer::ForEachResult ForEachState(const T &aFunctor, ParentTraversalOrder aeTraverseParents) const {
        return ForEachState(const_cast<T &>(aFunctor), aeTraverseParents);
    }

    template <class T>
    BSContainer::ForEachResult ForEachState(T &arFunctor, ParentTraversalOrder aeTraverseParents) const;

    template <class T>
    BSContainer::ForEachResult ForEachStateFunction(const BSFixedString &asStateName, const T &aFunctor, ParentTraversalOrder aeTraverseParents) const {
        return ForEachStateFunction(asStateName, const_cast<T &>(aFunctor), aeTraverseParents);
    }

    template <class T>
    BSContainer::ForEachResult ForEachStateFunction(const BSFixedString &asStateName, T &arFunctor, ParentTraversalOrder aeTraverseParents) const;

    template <class T>
    BSContainer::ForEachResult ForEachStateFunction(const T &aFunctor, ParentTraversalOrder aeTraverseParents) const {
        return ForEachStateFunction(const_cast<T &>(aFunctor), aeTraverseParents);
    }

    template <class T>
    BSContainer::ForEachResult ForEachStateFunction(T &arFunctor, ParentTraversalOrder aeTraverseParents) const;

    template <class T>
    BSContainer::ForEachResult ForEachPropertyGroup(const T &aFunctor, ParentTraversalOrder aeTraverseParents) const {
        return ForEachPropertyGroup(const_cast<T &>(aFunctor), aeTraverseParents);
    }

    template <class T>
    BSContainer::ForEachResult ForEachPropertyGroup(T &arFunctor, ParentTraversalOrder aeTraverseParents) const;

private:
    ObjectTypeInfo(const BSFixedString &asName);
    ObjectTypeInfo(const ObjectTypeInfo &asName);
    ObjectTypeInfo &operator=(const ObjectTypeInfo &);
    void Clear(bool abForReload);
    bool CopyFromLinkedData(const Internal::LinkedType &arLinkedData, ErrorLogger &arErrorLogger);
    bool BindNativeFunction(IFunction *apFunction, ErrorLogger &arErrorLogger);
    void MergePropertyGroupsImpl(BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &arkMergedGroupInfos, ParentTraversalOrder aeTraverseParents) const;
    static void FindOrCreatePropertyGroupForMerge(BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &arkMergedGroupInfos, const BSFixedString &asGroupName, const BSFixedString &asDocString, BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> &arkOutput);
    const UserFlagInfo *QUserFlags() const { return static_cast<const UserFlagInfo *>(pData); }
    UserFlagInfo *QUserFlags() { return static_cast<UserFlagInfo *>(pData); }
    const UserFlagInfo *FindLinkedUserFlag(const char *aspName) const { return LinearSearch(QUserFlags(), uiUserFlagCount, aspName); }
    UserFlagInfo *FindLinkedUserFlag(const char *aspName) { return const_cast<UserFlagInfo *>(LinearSearch(QUserFlags(), uiUserFlagCount, aspName)); }
    const VariableInfo *QVariables() const { return reinterpret_cast<const VariableInfo *>(QUserFlags() + uiUserFlagCount); }
    VariableInfo *QVariables() { return reinterpret_cast<VariableInfo *>(QUserFlags() + uiUserFlagCount); }
    const VariableInfo *FindLinkedVariable(const char *aspName) const { return BinarySearch(QVariables(), uiVariableCount, aspName); }
    const VariableInfo *FindLinkedVariable(const char *aspName) { return BinarySearch(QVariables(), uiVariableCount, aspName); }
    const VariableInfo *GetVariableFromIndex(unsigned int auiIndex) const;
    const InitialValueInfo *QInitialValues() const { return reinterpret_cast<const InitialValueInfo *>(QVariables() + uiVariableCount); }
    InitialValueInfo *QInitialValues() { return reinterpret_cast<InitialValueInfo *>(QVariables() + uiVariableCount); }
    const PropertyInfo *QProperties() const { return reinterpret_cast<const PropertyInfo *>(QInitialValues() + uiInitialValueCount); }
    PropertyInfo *QProperties() { return reinterpret_cast<PropertyInfo *>(QInitialValues() + uiInitialValueCount); }
    const PropertyInfo *FindLinkedProperty(const char *aspName) const { return BinarySearch(QProperties(), uiPropertyCount, aspName); }
    PropertyInfo *FindLinkedProperty(const char *aspName) { return const_cast<PropertyInfo *>(BinarySearch(QProperties(), uiPropertyCount, aspName)); }
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *QStaticFunctions() const { return reinterpret_cast<const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *>(QProperties() + uiPropertyCount); }
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *QStaticFunctions() { return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *>(QProperties() + uiPropertyCount); }
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *FindLinkedStaticFunction(const char *aspName) const { return BinarySearch(QStaticFunctions(), uiStaticFunctionCount, aspName); }
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *FindLinkedStaticFunction(const char *aspName) { return const_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *>(BinarySearch(QStaticFunctions(), uiStaticFunctionCount, aspName)); }
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *QEmptyStateMemberFunctions() const { return QStaticFunctions() + uiStaticFunctionCount; }
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *QEmptyStateMemberFunctions() { return QStaticFunctions() + uiStaticFunctionCount; }
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *FindLinkedEmptyStateMemberFunction(const char *aspName) const { return BinarySearch(QEmptyStateMemberFunctions(), uiEmptyStateMemberFunctionCount, aspName); }
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *FindLinkedEmptyStateMemberFunction(const char *aspName) { return const_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *>(BinarySearch(QEmptyStateMemberFunctions(), uiEmptyStateMemberFunctionCount, aspName)); }
    const NamedStateInfo *QNamedStates() const { return reinterpret_cast<const NamedStateInfo *>(QEmptyStateMemberFunctions() + uiEmptyStateMemberFunctionCount); }
    NamedStateInfo *QNamedStates() { return reinterpret_cast<NamedStateInfo *>(QEmptyStateMemberFunctions() + uiEmptyStateMemberFunctionCount); }
    const NamedStateInfo *FindLinkedState(const char *aspName) const { return BinarySearch(QNamedStates(), uiNamedStateCount, aspName); }
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *FindLinkedStateFunction(const NamedStateInfo *apState, const char *aspName) const {
        return BinarySearch(apState->QMemberFunctions(), apState->uiMemberFunctionCount, aspName);
    }
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *FindLinkedStateFunction(const NamedStateInfo *apState, const char *aspName) {
        return const_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *>(BinarySearch(apState->QMemberFunctions(), apState->uiMemberFunctionCount, aspName));
    }
    const void *QVariableUserFlags() const { return QNamedStates() + uiNamedStateCount; }
    void *QVariableUserFlags() { return QNamedStates() + uiNamedStateCount; }

    // For an array that is sorted by name, and for one that is not.
    template <class T>
    const T *BinarySearch(const T *apBase, unsigned int auiCount, const char *asName) const;
    template <class T>
    const T *LinearSearch(const T *apBase, unsigned int auiCount, const char *asName) const;

    IFunction *FindUnlinkedFunction(bool abStatic, const BSFixedString &asState, const BSFixedString &asName) const;
    const char *GetItemName(const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &arItem) const { return arItem->GetName(); }
    const char *GetItemName(const UserFlagInfo &arItem) const { return arItem.QName(); }
    const char *GetItemName(const PropertyInfo &arItem) const { return arItem.name; }
    const char *GetItemName(const NamedStateInfo &arItem) const { return arItem.name; }
    const char *GetItemName(const VariableInfo &arItem) const { return arItem.name; }
public:
    static const unsigned int uiInvalidMemberVarIndexC = 0xffffffff;
private:
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void *pData;
};

class PropertyGroupInfo : public BSIntrusiveRefCounted {
public:
    ~PropertyGroupInfo() {}
    const BSFixedString &QName() const { return sGroupName; }
    const BSFixedString &QDocString() const { return sDocString; }
    bool QHasProperties() const { return kPropertyNames.QSize() > 0; }

    template <class T>
    BSContainer::ForEachResult ForEachPropertyName(const T &aFunctor) const {
        return kPropertyNames.ForEach(aFunctor);
    }

private:
    PropertyGroupInfo(const BSFixedString &asGroupName, const BSFixedString &asDocString, unsigned int auiUserFlags)
        : sGroupName(asGroupName), sDocString(asDocString), uiUserFlags(auiUserFlags) {}
    PropertyGroupInfo(const PropertyGroupInfo &);
    PropertyGroupInfo &operator=(const PropertyGroupInfo &);
    BSFixedString sGroupName;
    BSFixedString sDocString;
    unsigned int uiUserFlags;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};

template <class T>
const T *ObjectTypeInfo::BinarySearch(const T *apBase, unsigned int auiCount, const char *asName) const {
    const T *pResult = 0;
    BSASSERT(426, eLinkedValid != NOT_LINKED, "Object must be linked or linking to use this function");
    if (auiCount > 0) {
        unsigned int uiLow = 0;
        unsigned int uiHigh = auiCount;
        do {
            unsigned int uiMid = (uiLow + uiHigh) / 2;
            const T *pItem = apBase + uiMid;
            const char *pItemName = GetItemName(*pItem);
            int iCmp = _stricmp(asName, pItemName);
            if (iCmp < 0)
                uiHigh = uiMid;
            else if (iCmp > 0)
                uiLow = uiMid + 1;
            else
                pResult = pItem;
        } while (uiLow < uiHigh && !pResult);
    }
    return pResult;
}

template <class T>
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(T &arFunctor, ParentTraversalOrder aeTraverseParents) const {
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    if (QValid()) {
        if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
            eContinue = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);

        BSBitReader flagReader(QVariableUserFlags());
        for (const VariableInfo *pVar = QVariables(), *pEnd = pVar + uiVariableCount; pVar != pEnd && eContinue == BSContainer::Continue; ++pVar) {
            unsigned int uiFlags = 0;
            if (uiVariableUserFlagCount > 0) {
                if (uiVariableUserFlagCount < 32)
                    uiFlags = static_cast<unsigned int>(flagReader.Read(uiVariableUserFlagCount));
                else
                    uiFlags = flagReader.Read32();
            }
            eContinue = arFunctor(pVar->name, pVar->type, uiFlags, pVar->isConst);
        }

        if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eContinue == BSContainer::Continue)
            eContinue = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
    }
    return eContinue;
}

template <class T>
BSContainer::ForEachResult ObjectTypeInfo::ForEachProperty(T &arFunctor, ParentTraversalOrder aeTraverseParents) const {
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    if (QValid()) {
        if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
            eContinue = pParentTypeInfo->ForEachProperty(arFunctor, aeTraverseParents);

        for (const PropertyInfo *pProp = QProperties(), *pEnd = pProp + uiPropertyCount; pProp != pEnd && eContinue == BSContainer::Continue; ++pProp)
            eContinue = arFunctor(pProp->name, pProp->info);

        if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eContinue == BSContainer::Continue)
            eContinue = pParentTypeInfo->ForEachProperty(arFunctor, aeTraverseParents);
    }
    return eContinue;
}

template <class T>
BSContainer::ForEachResult ObjectTypeInfo::ForEachState(T &arFunctor, ParentTraversalOrder aeTraverseParents) const {
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    if (QValid()) {
        if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
            eContinue = pParentTypeInfo->ForEachState(arFunctor, aeTraverseParents);

        eContinue = arFunctor(*this, Constants::sEmptyStateNameC);
        for (const NamedStateInfo *pState = QNamedStates(), *pEnd = pState + uiNamedStateCount; pState != pEnd && eContinue == BSContainer::Continue;
             ++pState)
            eContinue = arFunctor(*this, pState->name);

        if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eContinue == BSContainer::Continue)
            eContinue = pParentTypeInfo->ForEachState(arFunctor, aeTraverseParents);
    }
    return eContinue;
}

template <class T>
BSContainer::ForEachResult ObjectTypeInfo::ForEachStateFunction(const BSFixedString &asStateName, T &arFunctor,
                                                                ParentTraversalOrder aeTraverseParents) const {
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    if (QValid()) {
        if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
            eContinue = pParentTypeInfo->ForEachStateFunction(asStateName, arFunctor, aeTraverseParents);

        if (asStateName == Constants::sEmptyStateNameC) {
            for (const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *ppFunc = QEmptyStateMemberFunctions(), *pEnd = ppFunc + uiEmptyStateMemberFunctionCount; ppFunc != pEnd && eContinue == BSContainer::Continue;
                 ++ppFunc)
                eContinue = arFunctor(ppFunc->GetPtr());
        } else {
            const NamedStateInfo *pState = FindLinkedState(asStateName);
            if (pState) {
                for (const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> *ppFunc = pState->QMemberFunctions(), *pEnd = ppFunc + pState->uiMemberFunctionCount; ppFunc != pEnd && eContinue == BSContainer::Continue;
                     ++ppFunc)
                    eContinue = arFunctor(ppFunc->GetPtr());
            }
        }

        if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eContinue == BSContainer::Continue)
            eContinue = pParentTypeInfo->ForEachStateFunction(asStateName, arFunctor, aeTraverseParents);
    }
    return eContinue;
}

template <class T>
BSContainer::ForEachResult ObjectTypeInfo::ForEachStateFunction(T &arFunctor, ParentTraversalOrder aeTraverseParents) const {
    return ForEachState(
        [&arFunctor](const ObjectTypeInfo &arType, const BSFixedString &asStateName) {
            return arType.ForEachStateFunction(asStateName, arFunctor, THIS_TYPE_ONLY);
        },
        aeTraverseParents);
}

template <class T>
BSContainer::ForEachResult ObjectTypeInfo::ForEachPropertyGroup(T &arFunctor, ParentTraversalOrder aeTraverseParents) const {
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    if (QValid()) {
        if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
            eContinue = pParentTypeInfo->ForEachPropertyGroup(arFunctor, aeTraverseParents);

        if (eContinue == BSContainer::Continue)
            eContinue = kPropertyGroups.ForEach(arFunctor);

        if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eContinue == BSContainer::Continue)
            eContinue = pParentTypeInfo->ForEachPropertyGroup(arFunctor, aeTraverseParents);
    }
    return eContinue;
}

}  // namespace BSScript
