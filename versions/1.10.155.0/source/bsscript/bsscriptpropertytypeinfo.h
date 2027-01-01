#pragma once
#include "bscore/bsassert.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptPropertyTypeInfo.h"

namespace BSScript {
class ErrorLogger;
class IFunction;
class PropertyTypeInfo;
class Stack;
class StackFrame;
}

namespace BSScript {
namespace Internal {
class AutoPropGetFunction;
class AutoPropSetFunction;
class VirtualMachine;
}}

namespace BSScript {

class PropertyTypeInfo {
public:
    enum Permissions {
        NONE,
        READ_ONLY,
        WRITE_ONLY,
        READ_WRITE,
    };
    PropertyTypeInfo(const BSFixedString &asParentObjName, const BSFixedString &asPropertyName, TypeInfo akType, Permissions aePermissions,
                     const BSTSmartPointer<IFunction> &akGetFunc, const BSTSmartPointer<IFunction> &akSetFunc, unsigned int auiAutoVarIndex,
                     unsigned int auiUserFlags, const BSFixedString &asDocString)
        : sParentObjName(asParentObjName), sPropertyName(asPropertyName), kType(akType), ePermissions(aePermissions),
          uiAutoVarIndex(auiAutoVarIndex),
          uiUserFlags(auiUserFlags), sDocString(asDocString) {
        if ((ePermissions == READ_ONLY || ePermissions == READ_WRITE) && !QIsAutoProp()) {
            BSASSERT(72, akGetFunc, "Empty get function for readable non-auto property");
            kGetFunction = akGetFunc;
        }
        if ((ePermissions == WRITE_ONLY || ePermissions == READ_WRITE) && !QIsAutoProp()) {
            BSASSERT(77, akSetFunc, "Empty set function for settable non-auto property");
            kSetFunction = akSetFunc;
        }
    }

    PropertyTypeInfo(const PropertyTypeInfo &arOther)
        : sParentObjName(arOther.sParentObjName), sPropertyName(arOther.sPropertyName), kType(arOther.kType),
          ePermissions(arOther.ePermissions),
          kGetFunction(arOther.kGetFunction), kSetFunction(arOther.kSetFunction), uiAutoVarIndex(arOther.uiAutoVarIndex),
          uiUserFlags(arOther.uiUserFlags),
          sDocString(arOther.sDocString) {}

    PropertyTypeInfo() : ePermissions(NONE), uiAutoVarIndex(uiInvalidAutoVarC), uiUserFlags(0), sDocString(BSFixedString::QEmptyString()) {}

    PropertyTypeInfo &operator=(const PropertyTypeInfo &arOther) {
        sParentObjName = arOther.sParentObjName;
        sPropertyName = arOther.sPropertyName;
        kType = arOther.kType;
        ePermissions = arOther.ePermissions;
        kGetFunction = arOther.kGetFunction;
        kSetFunction = arOther.kSetFunction;
        uiAutoVarIndex = arOther.uiAutoVarIndex;
        uiUserFlags = arOther.uiUserFlags;
        sDocString = arOther.sDocString;
        return *this;
    }

    TypeInfo QType() const { return kType; }
    Permissions QPermissions() const { return ePermissions; }
    void GetGetFunction(BSTSmartPointer<IFunction> &arkFunction) const;
    void GetSetFunction(BSTSmartPointer<IFunction> &arkFunction) const;
    bool QIsAutoProp() const { return uiAutoVarIndex != uiInvalidAutoVarC; }

    unsigned int QAutoVarIndex() const {
        BSASSERT(119, QIsAutoProp(), "Getting the variable index of a property that's not an auto-prop");
        return uiAutoVarIndex;
    }

    unsigned int QUserFlags() const { return uiUserFlags; }
    const BSFixedString &QDocString() const { return sDocString; }
    static const unsigned int uiInvalidAutoVarC = 0xffffffff;
private:
    BSFixedString sParentObjName;
    BSFixedString sPropertyName;
    TypeInfo kType;
    Permissions ePermissions;
    BSTSmartPointer<IFunction> kGetFunction;
    BSTSmartPointer<IFunction> kSetFunction;
    unsigned int uiAutoVarIndex;
    unsigned int uiUserFlags;
    BSFixedString sDocString;
};

namespace Internal {

class AutoPropGetFunction : public IFunction {
protected:
    AutoPropGetFunction(const AutoPropGetFunction &);
public:
    AutoPropGetFunction(const BSFixedString &asObjName, const BSFixedString &asPropName, const TypeInfo &akType, unsigned int auiVarIndex)
        : sObjName(asObjName), sPropName(asPropName), kRetType(akType), uiVarIndex(auiVarIndex) {}

    virtual const BSFixedString &GetName() const;
    virtual const BSFixedString &GetObjectTypeName() const;
    virtual const BSFixedString &GetStateName() const;
    virtual TypeInfo GetReturnType() const;
    virtual unsigned int GetParamCount() const;
    virtual void GetParam(unsigned int, BSFixedString &, TypeInfo &) const;
    virtual unsigned int GetStackFrameSize() const;
    virtual bool GetIsNative() const;
    virtual bool GetIsStatic() const;
    virtual bool GetIsEmpty() const;
    virtual IFunction::FunctionType GetFunctionType() const;
    virtual unsigned int GetUserFlags() const;
    virtual const BSFixedString &GetDocString() const;
    virtual void InsertLocals(StackFrame &) const;
    virtual IFunction::CallResult Call(const BSTSmartPointer<Stack> &apStack, ErrorLogger &arkErrorLogger, VirtualMachine &arkVM,
                                       bool abInScriptTasklet) const;
    virtual const BSFixedString &GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString &) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    AutoPropGetFunction &operator=(const AutoPropGetFunction &);
    BSFixedString sObjName;
    BSFixedString sPropName;
    TypeInfo kRetType;
    unsigned int uiVarIndex;
};

class AutoPropSetFunction : public IFunction {
protected:
    AutoPropSetFunction(const AutoPropSetFunction &);
public:
    AutoPropSetFunction(const BSFixedString &asObjName, const BSFixedString &asPropName, const TypeInfo &akType, unsigned int auiVarIndex)
        : sObjName(asObjName), sPropName(asPropName), kParamType(akType), uiVarIndex(auiVarIndex) {}

    virtual const BSFixedString &GetName() const;
    virtual const BSFixedString &GetObjectTypeName() const;
    virtual const BSFixedString &GetStateName() const;
    virtual TypeInfo GetReturnType() const;
    virtual unsigned int GetParamCount() const;
    virtual void GetParam(unsigned int auiParam, BSFixedString &arsParamName, TypeInfo &arkParamType) const;
    virtual unsigned int GetStackFrameSize() const;
    virtual bool GetIsNative() const;
    virtual bool GetIsStatic() const;
    virtual bool GetIsEmpty() const;
    virtual IFunction::FunctionType GetFunctionType() const;
    virtual unsigned int GetUserFlags() const;
    virtual const BSFixedString &GetDocString() const;
    virtual void InsertLocals(StackFrame &) const;
    virtual IFunction::CallResult Call(const BSTSmartPointer<Stack> &apStack, ErrorLogger &arkErrorLogger, VirtualMachine &arkVM,
                                       bool abInScriptTasklet) const;
    virtual const BSFixedString &GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString &arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    AutoPropSetFunction &operator=(const AutoPropSetFunction &);
    BSFixedString sObjName;
    BSFixedString sPropName;
    TypeInfo kParamType;
    unsigned int uiVarIndex;
};

}  // namespace Internal

}  // namespace BSScript
