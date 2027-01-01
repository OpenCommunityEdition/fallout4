#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSTArrayHeapAllocator;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ObjectTypeInfo; class StructTypeInfo; }

namespace BSScript {

class StructTypeInfo : public BSScript::IComplexType {
public:
    struct StructVar {
        StructVar(BSScript::TypeInfo aType, unsigned int auiUserFlags, bool abIsConst, BSScript::Variable aInitialValue, const BSFixedString & asDocString);
        BSScript::Variable InitialValue;  // 0x0
        BSScript::TypeInfo VarType;  // 0x10
        BSFixedString sDocString;  // 0x18
        unsigned int uiUserFlags;  // 0x20
        bool bIsConst;  // 0x24
    };
    enum LinkValidState {
        NOT_LINKED,
        CURRENTLY_LINKING,
        LINKED_INVALID,
        LINKED_VALID,
    };
    virtual ~StructTypeInfo();
    virtual BSScript::TypeInfo::RawType GetRawType() const;
    static BSScript::TypeInfo::RawType GetRawTypeS();
    static const BSScript::StructTypeInfo * AsThisType(const BSScript::IComplexType * apComplexType);
    static BSScript::StructTypeInfo * AsThisType(BSScript::IComplexType * apComplexType);
    bool QValid() const;
    bool QLinked() const;
    const BSFixedString & QName() const;
    void QContainingObj(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apContainingObj) const;
    unsigned int GetUserFlagValue(const BSFixedString & asFlagName, bool abCheckValid) const;
    unsigned int QVariableCount() const;
    bool HasVariable(const BSFixedString & asName, bool abCheckValid) const;
    BSScript::TypeInfo GetVariable(const BSFixedString & asName, bool abCheckValid) const;
    unsigned int GetVariableUserFlags(const BSFixedString & asName, bool abCheckValid) const;
    bool GetVariableIsConst(unsigned int asName, bool abCheckValid) const;
    bool GetVariableIsConst(const BSFixedString & asName, bool abCheckValid) const;
    bool VariableHasUserFlag(const BSFixedString & asName, const BSFixedString & asFlagName, bool abCheckValid) const;
    bool GetVariableInitialValue(const BSFixedString & asName, BSScript::Variable & arInitialValue, bool abCheckValid) const;
    bool GetVariableDocString(const BSFixedString & asName, BSFixedString & arsDocString, bool abCheckValid) const;
    bool GetNameForVariable(BSFixedString & arOutName, unsigned int auiMemberIndex) const;
    void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> & arOutMemberVariableHash) const;
    void ConstructInstanceVars(BSScript::Variable * apVars) const;
    unsigned int GetVariableIndex(const BSFixedString & asName) const;
private:
    StructTypeInfo(const BSFixedString & asName, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apContainingObjType);
    StructTypeInfo(const BSScript::StructTypeInfo &);
    BSScript::StructTypeInfo & operator=(const BSScript::StructTypeInfo &);
    void Clear();
    void ReserveVarSize(unsigned int aSize);
    void SetVar(const BSFixedString & asName, BSScript::TypeInfo aType, unsigned int uiUserFlags, bool abIsConst, BSScript::Variable aInitialValue, const BSFixedString & asDocString);
public:
    static const unsigned int uiInvalidMemberVarIndexC;
private:
    BSFixedString sName;  // 0x10
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;  // 0x18
    BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator> VariablesA;  // 0x20
    BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;  // 0x38
    BSScript::StructTypeInfo::LinkValidState eLinkedValid;  // 0x68
};

}  // namespace BSScript
