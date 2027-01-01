#pragma once
#include "bscore/bsscraparray.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class Stack; class StackFrame; }
namespace BSScript { namespace Internal { class ScriptFunction; class VirtualMachine; }}

namespace BSScript {

namespace Internal {

class ScriptFunction : public BSScript::IFunction {
public:
    struct CreationParameters {
        CreationParameters();
    private:
        BSScript::Internal::ScriptFunction::CreationParameters & operator=(const BSScript::Internal::ScriptFunction::CreationParameters &);
    public:
        BSFixedString sName;  // 0x0
        BSFixedString sObjName;  // 0x8
        BSFixedString sStateName;  // 0x10
        BSScript::TypeInfo kRetType;  // 0x18
        BSScript::Internal::VDescTable kDescTable;  // 0x20
        bool bStatic;  // 0x30
        BSScript::IFunction::FunctionType eFunctionType;  // 0x34
        unsigned int uiUserFlags;  // 0x38
        BSFixedString sDocString;  // 0x40
        BSScript::ByteCode::PackedInstructionStream kInstructions;  // 0x48
        BSFixedString sSourceFilename;  // 0x58
        BSScrapArray<unsigned int> kLineNumbers;  // 0x60
    };
protected:
    ScriptFunction(const BSScript::Internal::ScriptFunction & akParams);
public:
    ScriptFunction(BSScript::Internal::ScriptFunction::CreationParameters & akParams);
    virtual ~ScriptFunction();
    unsigned int QLocalCount() const;
    void GetLocal(unsigned int auiLocal, BSFixedString & arsLocalName, BSScript::TypeInfo & arkLocalType) const;
    const BSScript::Internal::VDescTable & QVDescTable() const;
    const BSScript::ByteCode::PackedInstructionStream & QInstructions() const;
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
    virtual void InsertLocals(BSScript::StackFrame & arFrame) const;
    virtual BSScript::IFunction::CallResult Call(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &, BSScript::ErrorLogger &, BSScript::Internal::VirtualMachine &, bool) const;
    virtual const BSFixedString & GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int & aruiLineNumber) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString & arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    BSScript::Internal::ScriptFunction & operator=(const BSScript::Internal::ScriptFunction &);
    BSFixedString sName;  // 0x10
    BSFixedString sObjName;  // 0x18
    BSFixedString sStateName;  // 0x20
    BSScript::TypeInfo kRetType;  // 0x28
    BSScript::Internal::VDescTable kDescTable;  // 0x30
    unsigned int uiUserFlags;  // 0x40
    BSScript::ByteCode::PackedInstructionStream kInstructions;  // 0x48
    unsigned short uiFunctionType;  // 0x58
    bool bStatic;  // 0x5a
    BSFixedString sDocString;  // 0x60
    BSFixedString sSourceFilename;  // 0x68
    unsigned int uiLineNumberCount;  // 0x70
    unsigned short * pLineNumbersA;  // 0x78
};

}  // namespace Internal

}  // namespace BSScript
