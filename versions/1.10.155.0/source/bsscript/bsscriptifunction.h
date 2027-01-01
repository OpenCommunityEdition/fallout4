#pragma once
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class Stack; class StackFrame; class TypeInfo; }
namespace BSScript { namespace Internal { class VirtualMachine; }}

namespace BSScript {

class IFunction : public BSIntrusiveRefCounted {
public:
    enum CallResult {
        CR_COMPLETED,
        CR_SETUPFORVM,
        CR_INPROGRESS,
        CR_FAILED_RETRY,
        CR_FAILED_ABORT,
    };
    enum FunctionType {
        FT_NORMAL,
        FT_PROPERTY_GETTER,
        FT_PROPERTY_SETTER,
        FT_COUNT,
    };
    virtual ~IFunction();
    virtual const BSFixedString & GetName() const = 0;
    virtual const BSFixedString & GetObjectTypeName() const = 0;
    virtual const BSFixedString & GetStateName() const = 0;
    virtual BSScript::TypeInfo GetReturnType() const = 0;
    virtual unsigned int GetParamCount() const = 0;
    virtual void GetParam(unsigned int, BSFixedString &, BSScript::TypeInfo &) const = 0;
    virtual unsigned int GetStackFrameSize() const = 0;
    virtual bool GetIsNative() const = 0;
    virtual bool GetIsStatic() const = 0;
    virtual bool GetIsEmpty() const = 0;
    virtual BSScript::IFunction::FunctionType GetFunctionType() const = 0;
    virtual unsigned int GetUserFlags() const = 0;
    virtual const BSFixedString & GetDocString() const = 0;
    virtual void InsertLocals(BSScript::StackFrame &) const = 0;
    virtual BSScript::IFunction::CallResult Call(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &, BSScript::ErrorLogger &, BSScript::Internal::VirtualMachine &, bool) const = 0;
    virtual const BSFixedString & GetSourceFilename() const = 0;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const = 0;
    virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString &) const = 0;
    virtual bool CanBeCalledFromTasklets() const = 0;
    virtual void SetCallableFromTasklets(bool) = 0;
};

}  // namespace BSScript
