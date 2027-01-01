#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptStructTypeInfo.h"

template <class T, class U> class BSTScrapHashMap;

namespace BSScript {
class ObjectTypeInfo;
class StructTypeInfo;
}

namespace BSScript {

class StructTypeInfo : public IComplexType {
public:
    struct StructVar {
        StructVar(TypeInfo aType, unsigned int auiUserFlags, bool abIsConst, Variable aInitialValue, const BSFixedString &asDocString)
        : InitialValue(aInitialValue), VarType(aType), sDocString(asDocString), uiUserFlags(auiUserFlags), bIsConst(abIsConst) {}

        Variable InitialValue;
        TypeInfo VarType;
        BSFixedString sDocString;
        unsigned int uiUserFlags;
        bool bIsConst;
    };
    enum LinkValidState {
        NOT_LINKED,
        CURRENTLY_LINKING,
        LINKED_INVALID,
        LINKED_VALID,
    };
    virtual ~StructTypeInfo();
    virtual TypeInfo::RawType GetRawType() const;
    static TypeInfo::RawType GetRawTypeS() { return TypeInfo::STRUCT; }
    static const StructTypeInfo *AsThisType(const IComplexType *apComplexType);

    static StructTypeInfo *AsThisType(IComplexType *apComplexType) {
        return apComplexType && apComplexType->GetRawType() == TypeInfo::STRUCT ? static_cast<StructTypeInfo *>(apComplexType) : 0;
    }

    bool QValid() const { return eLinkedValid == LINKED_VALID; }
    bool QLinked() const { return eLinkedValid == LINKED_INVALID || eLinkedValid == LINKED_VALID; }
    const BSFixedString &QName() const { return sName; }

    void QContainingObj(BSTSmartPointer<ObjectTypeInfo> &apContainingObj) const {
        apContainingObj = pContainingObjTypeInfo;
    }

    unsigned int GetUserFlagValue(const BSFixedString &asFlagName, bool abCheckValid) const;
    unsigned int QVariableCount() const { return VariablesA.QSize(); }
    bool HasVariable(const BSFixedString &asName, bool abCheckValid) const;
    TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
    unsigned int GetVariableUserFlags(const BSFixedString &asName, bool abCheckValid) const;
    bool GetVariableIsConst(unsigned int asName, bool abCheckValid) const;
    bool GetVariableIsConst(const BSFixedString &asName, bool abCheckValid) const;
    bool VariableHasUserFlag(const BSFixedString &asName, const BSFixedString &asFlagName, bool abCheckValid) const;
    bool GetVariableInitialValue(const BSFixedString &asName, Variable &arInitialValue, bool abCheckValid) const;
    bool GetVariableDocString(const BSFixedString &asName, BSFixedString &arsDocString, bool abCheckValid) const;
    bool GetNameForVariable(BSFixedString &arOutName, unsigned int auiMemberIndex) const;
    void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> &arOutMemberVariableHash) const;
    void ConstructInstanceVars(Variable *apVars) const;

    unsigned int GetVariableIndex(const BSFixedString &asName) const {
        unsigned int uiIndex = uiInvalidMemberVarIndexC;
        VarNameIndexMap.GetAt(asName, uiIndex);
        return uiIndex;
    }
private:
    StructTypeInfo(const BSFixedString &asName, const BSTSmartPointer<ObjectTypeInfo> &apContainingObjType)
        : sName(asName), pContainingObjTypeInfo(apContainingObjType), eLinkedValid(NOT_LINKED) {
        BSASSERT(172, pContainingObjTypeInfo, "Papyrus structs cannot have null parent object types");
    }

    StructTypeInfo(const StructTypeInfo &);
    StructTypeInfo &operator=(const StructTypeInfo &);
    void Clear();
    void ReserveVarSize(unsigned int aSize);
    void SetVar(const BSFixedString &asName, TypeInfo aType, unsigned int uiUserFlags, bool abIsConst, Variable aInitialValue,
                const BSFixedString &asDocString);

public:
    template <class T>
    BSContainer::ForEachResult ForEachVariable(const T &aFunctor) const {
        return VarNameIndexMap.ForEach([this, &aFunctor](const BSFixedString &asName, unsigned int auiIndex) {
            const StructVar &var = VariablesA[auiIndex];
            return aFunctor(asName, var.VarType, var.uiUserFlags, var.bIsConst);
        });
    }

    static const unsigned int uiInvalidMemberVarIndexC = 0xffffffff;
private:
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pContainingObjTypeInfo;
    BSTArray<StructVar> VariablesA;
    BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
    LinkValidState eLinkedValid;
};

}  // namespace BSScript
