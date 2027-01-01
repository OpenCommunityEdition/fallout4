#pragma once
#include "bscore/bstarray.h"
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

namespace BSScript {

class ObjectTypeInfo : public BSScript::IComplexType {
public:
    enum ParentTraversalOrder {
        PARENTS_FIRST,
        THIS_TYPE_ONLY,
        PARENTS_LAST,
    };
    class UserFlagInfo {
        UserFlagInfo(const BSScript::ObjectTypeInfo::UserFlagInfo &);
    public:
        UserFlagInfo(const BSFixedString & arsName, bool abSetOnObject);
        ~UserFlagInfo();
        const char * QName() const;
        void QName(BSFixedString &) const;
        bool QSetOnObject() const;
    private:
        BSScript::ObjectTypeInfo::UserFlagInfo & operator=(const BSScript::ObjectTypeInfo::UserFlagInfo &);
        unsigned __int64 uiData;  // 0x0
    };
    struct VariableInfo {
        BSFixedString name;  // 0x0
        BSScript::TypeInfo type;  // 0x8
        bool isConst;  // 0x10
    };
    struct PropertyInfo {
        BSFixedString name;  // 0x0
        BSScript::PropertyTypeInfo info;  // 0x8
    };
    struct NamedStateInfo {
        const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * QMemberFunctions() const;
        BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * QMemberFunctions();
        BSFixedString name;  // 0x0
        unsigned int uiMemberFunctionCount : 9;  // 0x8
        unsigned int uiMemberFunctionOffset : 23;  // 0x8
    };
    struct InitialValueInfo {
        InitialValueInfo(unsigned int auiVariableIndex);
        unsigned int uiVariableIndex;  // 0x0
        BSScript::Variable initialValue;  // 0x8
    };
    struct UnlinkedNativeFunction {
        UnlinkedNativeFunction(BSScript::ObjectTypeInfo::UnlinkedNativeFunction * apNext, BSScript::IFunction * apFunc);
        BSScript::ObjectTypeInfo::UnlinkedNativeFunction * pNext;  // 0x0
        BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> spFunc;  // 0x8
    };
    enum LinkValidState {
        NOT_LINKED,
        CURRENTLY_LINKING,
        LINKED_INVALID,
        LINKED_VALID,
    };
    virtual ~ObjectTypeInfo();
    virtual BSScript::TypeInfo::RawType GetRawType() const;
    static BSScript::TypeInfo::RawType GetRawTypeS();
    static const BSScript::ObjectTypeInfo * AsThisType(const BSScript::IComplexType * apComplexType);
    static BSScript::ObjectTypeInfo * AsThisType(BSScript::IComplexType * apComplexType);
    bool QValid() const;
    bool QLinked() const;
    const BSFixedString & QName() const;
    void QParent(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apParent) const;
    bool HasUserFlag(const BSFixedString & asFlagName, bool abCheckValid) const;
    unsigned int GetUserFlagValue(const BSFixedString & asFlagName, bool abCheckValid) const;
    bool QConst() const;
    const BSFixedString & QDocString() const;
    const BSFixedString & QInitialState() const;
    bool HasAnyVariables() const;
    bool HasVariable(const BSFixedString & asName, bool abCheckValid) const;
    bool HasVariableRecurse(const BSFixedString & asName, bool abCheckValid) const;
    BSScript::TypeInfo GetVariable(const BSFixedString & asName, bool abCheckValid) const;
    unsigned int GetVariableUserFlags(const BSFixedString & asName, bool abCheckValid) const;
    bool GetVariableIsConst(unsigned int asName, bool abCheckValid) const;
    bool GetVariableIsConst(const BSFixedString & asName, bool abCheckValid) const;
    bool VariableHasUserFlag(const BSFixedString & asName, const BSFixedString & asFlagName, bool abCheckValid) const;
    bool GetVariableInitialValue(unsigned int asName, BSScript::Variable & arInitialValue, bool abCheckValid) const;
    bool GetVariableInitialValue(const BSFixedString & asName, BSScript::Variable & arInitialValue, bool abCheckValid) const;
    bool HasProperty(const BSFixedString & asName, bool abCheckValid) const;
    BSScript::PropertyTypeInfo GetProperty(const BSFixedString & asName, bool abCheckValid) const;
    bool PropertyHasUserFlag(const BSFixedString & asName, const BSFixedString & asFlagName, bool abCheckValid) const;
    bool HasStaticFunction(const BSFixedString & asName, bool abCheckValid) const;
    bool GetStaticFunction(const BSFixedString & asName, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunc, bool abCheckValid) const;
    bool StaticFunctionHasUserFlag(const BSFixedString & asName, const BSFixedString & asFlagName, bool abCheckValid) const;
    bool HasState(const BSFixedString & asName, bool abCheckValid) const;
    bool HasStateFunction(const BSFixedString & asStateName, const BSFixedString & asFunctionName, bool abCheckValid) const;
    bool GetStateFunction(const BSFixedString & asStateName, const BSFixedString & asFunctionName, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunc, bool abCheckValid) const;
    bool StateFunctionHasUserFlag(const BSFixedString & asStateName, const BSFixedString & asFunctionName, const BSFixedString & asFlagName, bool abCheckValid) const;
    unsigned int GetVariableCount() const;
    unsigned int GetLocalVariableCount() const;
    void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> & arOutMemberVariableHash, bool abIncludeParents) const;
    void GetVariableNameArray(BSScrapArray<BSFixedString> & arOutVariableNameArray) const;
    bool GetNameForVariable(BSFixedString & arOutName, unsigned int auiMemberIndex) const;
    void ConstructObjectMemberVars(BSScript::Variable * apVars) const;
    unsigned int GetVariableIndex(const BSFixedString & asName) const;
    void MergePropertyGroups(BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arkMergedGroupInfos, BSScript::ObjectTypeInfo::ParentTraversalOrder aeTraverseParents) const;
    bool HasPropertyGroups() const;
    bool PropertyGroupHasUserFlag(const BSFixedString & asName, const BSFixedString & asFlagName, bool abCheckValid) const;
private:
    ObjectTypeInfo(const BSFixedString & asName);
    ObjectTypeInfo(const BSScript::ObjectTypeInfo & asName);
    BSScript::ObjectTypeInfo & operator=(const BSScript::ObjectTypeInfo &);
    void Clear(bool abForReload);
    bool CopyFromLinkedData(const BSScript::Internal::LinkedType & arLinkedData, BSScript::ErrorLogger & arErrorLogger);
    bool BindNativeFunction(BSScript::IFunction * apFunction, BSScript::ErrorLogger & arErrorLogger);
    void MergePropertyGroupsImpl(BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arkMergedGroupInfos, BSScript::ObjectTypeInfo::ParentTraversalOrder aeTraverseParents) const;
    static void FindOrCreatePropertyGroupForMerge(BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arkMergedGroupInfos, const BSFixedString & asGroupName, const BSFixedString & asDocString, BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> & arkOutput);
    const BSScript::ObjectTypeInfo::UserFlagInfo * QUserFlags() const;
    BSScript::ObjectTypeInfo::UserFlagInfo * QUserFlags();
    const BSScript::ObjectTypeInfo::UserFlagInfo * FindLinkedUserFlag(const char * aspName) const;
    BSScript::ObjectTypeInfo::UserFlagInfo * FindLinkedUserFlag(const char * aspName);
    const BSScript::ObjectTypeInfo::VariableInfo * QVariables() const;
    BSScript::ObjectTypeInfo::VariableInfo * QVariables();
    const BSScript::ObjectTypeInfo::VariableInfo * FindLinkedVariable(const char * aspName) const;
    const BSScript::ObjectTypeInfo::VariableInfo * FindLinkedVariable(const char * aspName);
    const BSScript::ObjectTypeInfo::VariableInfo * GetVariableFromIndex(unsigned int auiIndex) const;
    const BSScript::ObjectTypeInfo::InitialValueInfo * QInitialValues() const;
    BSScript::ObjectTypeInfo::InitialValueInfo * QInitialValues();
    const BSScript::ObjectTypeInfo::PropertyInfo * QProperties() const;
    BSScript::ObjectTypeInfo::PropertyInfo * QProperties();
    const BSScript::ObjectTypeInfo::PropertyInfo * FindLinkedProperty(const char * aspName) const;
    BSScript::ObjectTypeInfo::PropertyInfo * FindLinkedProperty(const char * aspName);
    const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * QStaticFunctions() const;
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * QStaticFunctions();
    const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * FindLinkedStaticFunction(const char * aspName) const;
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * FindLinkedStaticFunction(const char * aspName);
    const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * QEmptyStateMemberFunctions() const;
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * QEmptyStateMemberFunctions();
    const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * FindLinkedEmptyStateMemberFunction(const char * aspName) const;
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * FindLinkedEmptyStateMemberFunction(const char * aspName);
    const BSScript::ObjectTypeInfo::NamedStateInfo * QNamedStates() const;
    BSScript::ObjectTypeInfo::NamedStateInfo * QNamedStates();
    const BSScript::ObjectTypeInfo::NamedStateInfo * FindLinkedState(const char * aspName) const;
    const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * FindLinkedStateFunction(const BSScript::ObjectTypeInfo::NamedStateInfo * apState, const char * aspName) const;
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> * FindLinkedStateFunction(const BSScript::ObjectTypeInfo::NamedStateInfo * apState, const char * aspName);
    const void * QVariableUserFlags() const;
    void * QVariableUserFlags();
    BSScript::IFunction * FindUnlinkedFunction(bool abStatic, const BSFixedString & asState, const BSFixedString & asName) const;
    const char * GetItemName(const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & arItem) const;
    const char * GetItemName(const BSScript::ObjectTypeInfo::UserFlagInfo & arItem) const;
    const char * GetItemName(const BSScript::ObjectTypeInfo::PropertyInfo & arItem) const;
    const char * GetItemName(const BSScript::ObjectTypeInfo::NamedStateInfo & arItem) const;
    const char * GetItemName(const BSScript::ObjectTypeInfo::VariableInfo & arItem) const;
public:
    static const unsigned int uiInvalidMemberVarIndexC;
private:
    BSFixedString sName;  // 0x10
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;  // 0x18
    BSFixedString sDocString;  // 0x20
    BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;  // 0x28
    unsigned int eLinkedValid : 2;  // 0x40
    unsigned int bConst : 1;  // 0x40
    unsigned int uiUserFlagCount : 5;  // 0x40
    unsigned int uiVariableCount : 10;  // 0x40
    unsigned int uiVariableUserFlagCount : 6;  // 0x40
    unsigned int uiInitialValueCount : 10;  // 0x44
    unsigned int uiPropertyCount : 10;  // 0x44
    unsigned int uiStaticFunctionCount : 9;  // 0x44
    unsigned int uiEmptyStateMemberFunctionCount : 11;  // 0x48
    unsigned int uiNamedStateCount : 7;  // 0x48
    unsigned int uiInitialState : 7;  // 0x48
    void * pData;  // 0x50
};

class PropertyGroupInfo : public BSIntrusiveRefCounted {
public:
    ~PropertyGroupInfo();
    const BSFixedString & QName() const;
    const BSFixedString & QDocString() const;
    bool QHasProperties() const;
private:
    PropertyGroupInfo(const BSFixedString & asGroupName, const BSFixedString & asDocString, unsigned int auiUserFlags);
    PropertyGroupInfo(const BSScript::PropertyGroupInfo &);
    BSScript::PropertyGroupInfo & operator=(const BSScript::PropertyGroupInfo &);
    BSFixedString sGroupName;  // 0x8
    BSFixedString sDocString;  // 0x10
    unsigned int uiUserFlags;  // 0x18
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;  // 0x20
};

}  // namespace BSScript
