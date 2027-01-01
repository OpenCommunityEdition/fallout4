#pragma once
#include <memory>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsmenu\\components\\BSGFxFunctionHandler.h"

class BSFixedStringCS;
class BSGFxFunctionBase;
class BSGFxFunctionHandler;
class BSTArrayHeapAllocator;
class UsesBSGFXFunctionHandler;
namespace Scaleform { namespace GFx { class Value; }}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler {
    BSGFxFunctionHandler(const BSGFxFunctionHandler &);
public:
    BSGFxFunctionHandler();
    virtual ~BSGFxFunctionHandler();
    void InitFunctionHandler(BSGFxFunctionBase & arOwner, const BSFixedStringCS & arFuncName, const Scaleform::GFx::Value & arFlashTarget);
    void ClearFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
private:
    BSGFxFunctionHandler & operator=(const BSGFxFunctionHandler &);
    Scaleform::GFx::Value FlashTarget;  // 0x10
    Scaleform::GFx::Value OriginalFunctionDefinition;  // 0x30
    BSFixedStringCS FuncName;  // 0x50
    BSGFxFunctionBase * pOwner;  // 0x58
};

class BSGFxFunctionBase {
public:
    virtual ~BSGFxFunctionBase();
    virtual void CallFlashFunction(const Scaleform::GFx::FunctionHandler::Params &) = 0;
protected:
    BSGFxFunctionBase(const BSGFxFunctionBase &);
public:
    BSGFxFunctionBase(UsesBSGFXFunctionHandler & arOwner, const BSFixedStringCS & arFuncName, const Scaleform::GFx::Value & arFlashTarget);
protected:
    BSGFxFunctionBase & operator=(const BSGFxFunctionBase &);
    Scaleform::Ptr<BSGFxFunctionHandler> pHandler;  // 0x8
    BSFixedStringCS FuncName;  // 0x10
    UsesBSGFXFunctionHandler & rOwner;  // 0x18
};

// Calls a member function of an object when Flash calls a function.
template <class T>
class BSTFunction : public BSGFxFunctionBase {
public:
    typedef void (T::*MemberFunc)(const Scaleform::GFx::FunctionHandler::Params &);

private:
    BSTFunction(const BSTFunction<T> &);

public:
    BSTFunction(T &arParentObject, MemberFunc apMemberFunc, const BSFixedStringCS &arFuncName, const Scaleform::GFx::Value &arFlashTarget)
        : BSGFxFunctionBase(arParentObject, arFuncName, arFlashTarget), pMemberFunc(apMemberFunc), rTypedOwner(arParentObject) {
        BSASSERT(89, pMemberFunc, "pMemberFunc");
    }
    virtual ~BSTFunction() {}

    virtual void CallFlashFunction(const Scaleform::GFx::FunctionHandler::Params &arParams) {
        BSASSERT(99, pMemberFunc, "pMemberFunc");
        (rTypedOwner.*pMemberFunc)(arParams);
    }

private:
    BSTFunction<T> &operator=(const BSTFunction<T> &);

    MemberFunc pMemberFunc;
    T &rTypedOwner;
};

class UsesBSGFXFunctionHandler {
public:
    void ReleaseFunctions();

    // The target of the function is the object itself.
    template <class T>
    void AddFunction(T &arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params &),
                     const BSFixedStringCS &arFuncName) {
        pFunctionsA.Add(new BSTFunction<T>(arOwner, pMemberFunc, arFuncName, arOwner.AsGFxValue()));
    }

    template <class T>
    void AddFunction(T &arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params &), const BSFixedStringCS &arFuncName,
                     const Scaleform::GFx::Value &arFlashTarget) {
        pFunctionsA.Add(new BSTFunction<T>(arOwner, pMemberFunc, arFuncName, arFlashTarget));
    }

private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase> >, BSTArrayHeapAllocator> pFunctionsA;
};
