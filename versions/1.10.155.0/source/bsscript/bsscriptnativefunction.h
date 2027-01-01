#pragma once
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class Stack; class StackFrame; class Variable; }
namespace BSScript { namespace Internal { class VirtualMachine; }}
namespace BSScript { namespace NF_util { class NativeFunctionBase; }}

namespace BSScript {

namespace NF_util {

class NativeFunctionBase : public BSScript::IFunction {
protected:
    virtual bool HasStub() const = 0;
    virtual bool MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, const BSScript::StackFrame &) const = 0;
public:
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
    virtual const BSFixedString & GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString & arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
    void SetUserFlags(unsigned int);
    void SetDocString(const BSFixedString &);
    virtual BSScript::IFunction::CallResult Call(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & apStack, BSScript::ErrorLogger & arkErrorLogger, BSScript::Internal::VirtualMachine & arkVM, bool abInScriptTasklet) const;
protected:
    NativeFunctionBase(const BSScript::NF_util::NativeFunctionBase &);
    NativeFunctionBase(const char * asName, const char * asObjName, bool abStatic, unsigned int auiParamCount);
    NativeFunctionBase(const char * asName, const char * asObjName, const char * asStateName, bool abStatic, unsigned int auiParamCount);
    void InitParamNames(unsigned int auiParamCount);
    virtual ~NativeFunctionBase();
    BSScript::NF_util::NativeFunctionBase & operator=(const BSScript::NF_util::NativeFunctionBase &);
    BSFixedString sName;  // 0x10
    BSFixedString sObjName;  // 0x18
    BSFixedString sStateName;  // 0x20
    BSScript::TypeInfo kRetType;  // 0x28
    BSScript::Internal::VDescTable kDescTable;  // 0x30
    bool bStatic;  // 0x40
    bool bCallableFromTasklet;  // 0x41
    bool bLatent;  // 0x42
    unsigned int uiUserFlags;  // 0x44
    BSFixedString sDocString;  // 0x48
};

}  // namespace NF_util

}  // namespace BSScript
