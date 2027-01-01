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

class NativeFunctionBase : public IFunction {
protected:
    virtual bool HasStub() const = 0;
    virtual bool MarshallAndDispatch(Variable &, Internal::VirtualMachine &, unsigned int, Variable &, const StackFrame &) const = 0;
public:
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
    virtual const BSFixedString &GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString &arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
    void SetUserFlags(unsigned int);
    void SetDocString(const BSFixedString &);
    virtual IFunction::CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &apStack, ErrorLogger &arkErrorLogger, Internal::VirtualMachine &arkVM, bool abInScriptTasklet) const;
protected:
    NativeFunctionBase(const NativeFunctionBase &);
    NativeFunctionBase(const char *asName, const char *asObjName, bool abStatic, unsigned int auiParamCount);
    NativeFunctionBase(const char *asName, const char *asObjName, const char *asStateName, bool abStatic, unsigned int auiParamCount);
    void InitParamNames(unsigned int auiParamCount);
    virtual ~NativeFunctionBase();
    NativeFunctionBase &operator=(const NativeFunctionBase &);
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    unsigned int uiUserFlags;
    BSFixedString sDocString;
};

}  // namespace NF_util

}  // namespace BSScript
