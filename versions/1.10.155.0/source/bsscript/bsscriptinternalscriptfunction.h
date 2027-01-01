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

class ScriptFunction : public IFunction {
public:
    struct CreationParameters {
        CreationParameters();
    private:
        CreationParameters &operator=(const CreationParameters &);
    public:
        BSFixedString sName;
        BSFixedString sObjName;
        BSFixedString sStateName;
        TypeInfo kRetType;
        VDescTable kDescTable;
        bool bStatic;
        IFunction::FunctionType eFunctionType;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
        ByteCode::PackedInstructionStream kInstructions;
        BSFixedString sSourceFilename;
        BSScrapArray<unsigned int> kLineNumbers;
    };
protected:
    ScriptFunction(const ScriptFunction &akParams);
public:
    ScriptFunction(CreationParameters &akParams);
    virtual ~ScriptFunction();
    unsigned int QLocalCount() const { return kDescTable.QLocalCount(); }
    void GetLocal(unsigned int auiLocal, BSFixedString &arsLocalName, TypeInfo &arkLocalType) const {
        kDescTable.GetLocal(auiLocal, arsLocalName, arkLocalType);
    }
    const VDescTable &QVDescTable() const { return kDescTable; }
    const ByteCode::PackedInstructionStream &QInstructions() const { return kInstructions; }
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
    virtual void InsertLocals(StackFrame &arFrame) const;
    virtual IFunction::CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &, ErrorLogger &, VirtualMachine &, bool) const;
    virtual const BSFixedString &GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int &aruiLineNumber) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString &arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    ScriptFunction &operator=(const ScriptFunction &);
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    VDescTable kDescTable;
    unsigned int uiUserFlags;
    ByteCode::PackedInstructionStream kInstructions;
    unsigned short uiFunctionType;
    bool bStatic;
    BSFixedString sDocString;
    BSFixedString sSourceFilename;
    unsigned int uiLineNumberCount;
    unsigned short *pLineNumbersA;
};

}  // namespace Internal

}  // namespace BSScript
