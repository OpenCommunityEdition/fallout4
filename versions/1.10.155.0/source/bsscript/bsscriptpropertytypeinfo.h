#pragma once
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IFunction; class PropertyTypeInfo; class Stack; class StackFrame; }
namespace BSScript { namespace Internal { class AutoPropGetFunction; class AutoPropSetFunction; class VirtualMachine; }}

namespace BSScript {

class PropertyTypeInfo {
public:
    enum Permissions {
        NONE,
        READ_ONLY,
        WRITE_ONLY,
        READ_WRITE,
    };
    PropertyTypeInfo(const BSFixedString & asParentObjName, const BSFixedString & asPropertyName, BSScript::TypeInfo akType, BSScript::PropertyTypeInfo::Permissions aePermissions, const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & akGetFunc, const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & akSetFunc, unsigned int auiAutoVarIndex, unsigned int auiUserFlags, const BSFixedString & asDocString);
    PropertyTypeInfo(const BSScript::PropertyTypeInfo & arOther);
    PropertyTypeInfo();
    BSScript::PropertyTypeInfo & operator=(const BSScript::PropertyTypeInfo & arOther);
    BSScript::TypeInfo QType() const;
    BSScript::PropertyTypeInfo::Permissions QPermissions() const;
    void GetGetFunction(BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & arkFunction) const;
    void GetSetFunction(BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & arkFunction) const;
    bool QIsAutoProp() const;
    unsigned int QAutoVarIndex() const;
    unsigned int QUserFlags() const;
    const BSFixedString & QDocString() const;
    static const unsigned int uiInvalidAutoVarC;
private:
    BSFixedString sParentObjName;  // 0x0
    BSFixedString sPropertyName;  // 0x8
    BSScript::TypeInfo kType;  // 0x10
    BSScript::PropertyTypeInfo::Permissions ePermissions;  // 0x18
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;  // 0x20
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;  // 0x28
    unsigned int uiAutoVarIndex;  // 0x30
    unsigned int uiUserFlags;  // 0x34
    BSFixedString sDocString;  // 0x38
};

namespace Internal {

class AutoPropGetFunction : public BSScript::IFunction {
protected:
    AutoPropGetFunction(const BSScript::Internal::AutoPropGetFunction &);
public:
    AutoPropGetFunction(const BSFixedString & asObjName, const BSFixedString & asPropName, const BSScript::TypeInfo & akType, unsigned int auiVarIndex);
    virtual const BSFixedString & GetName() const;
    virtual const BSFixedString & GetObjectTypeName() const;
    virtual const BSFixedString & GetStateName() const;
    virtual BSScript::TypeInfo GetReturnType() const;
    virtual unsigned int GetParamCount() const;
    virtual void GetParam(unsigned int, BSFixedString &, BSScript::TypeInfo &) const;
    virtual unsigned int GetStackFrameSize() const;
    virtual bool GetIsNative() const;
    virtual bool GetIsStatic() const;
    virtual bool GetIsEmpty() const;
    virtual BSScript::IFunction::FunctionType GetFunctionType() const;
    virtual unsigned int GetUserFlags() const;
    virtual const BSFixedString & GetDocString() const;
    virtual void InsertLocals(BSScript::StackFrame &) const;
    virtual BSScript::IFunction::CallResult Call(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & apStack, BSScript::ErrorLogger & arkErrorLogger, BSScript::Internal::VirtualMachine & arkVM, bool abInScriptTasklet) const;
    virtual const BSFixedString & GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString &) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    BSScript::Internal::AutoPropGetFunction & operator=(const BSScript::Internal::AutoPropGetFunction &);
    BSFixedString sObjName;  // 0x10
    BSFixedString sPropName;  // 0x18
    BSScript::TypeInfo kRetType;  // 0x20
    unsigned int uiVarIndex;  // 0x28
};

class AutoPropSetFunction : public BSScript::IFunction {
protected:
    AutoPropSetFunction(const BSScript::Internal::AutoPropSetFunction &);
public:
    AutoPropSetFunction(const BSFixedString & asObjName, const BSFixedString & asPropName, const BSScript::TypeInfo & akType, unsigned int auiVarIndex);
    virtual const BSFixedString & GetName() const;
    virtual const BSFixedString & GetObjectTypeName() const;
    virtual const BSFixedString & GetStateName() const;
    virtual BSScript::TypeInfo GetReturnType() const;
    virtual unsigned int GetParamCount() const;
    virtual void GetParam(unsigned int auiParam, BSFixedString & arsParamName, BSScript::TypeInfo & arkParamType) const;
    virtual unsigned int GetStackFrameSize() const;
    virtual bool GetIsNative() const;
    virtual bool GetIsStatic() const;
    virtual bool GetIsEmpty() const;
    virtual BSScript::IFunction::FunctionType GetFunctionType() const;
    virtual unsigned int GetUserFlags() const;
    virtual const BSFixedString & GetDocString() const;
    virtual void InsertLocals(BSScript::StackFrame &) const;
    virtual BSScript::IFunction::CallResult Call(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & apStack, BSScript::ErrorLogger & arkErrorLogger, BSScript::Internal::VirtualMachine & arkVM, bool abInScriptTasklet) const;
    virtual const BSFixedString & GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString & arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    BSScript::Internal::AutoPropSetFunction & operator=(const BSScript::Internal::AutoPropSetFunction &);
    BSFixedString sObjName;  // 0x10
    BSFixedString sPropName;  // 0x18
    BSScript::TypeInfo kParamType;  // 0x20
    unsigned int uiVarIndex;  // 0x28
};

}  // namespace Internal

}  // namespace BSScript
