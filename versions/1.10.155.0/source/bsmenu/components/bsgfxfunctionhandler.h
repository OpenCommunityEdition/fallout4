#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

class BSFixedStringCS;
class BSGFxFunctionBase;
class BSGFxFunctionHandler;
class BSTArrayHeapAllocator;
class UsesBSGFXFunctionHandler;
template <class T> class BSTFunction;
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

template <class T>
class BSTFunction : public BSGFxFunctionBase {
public:
    typedef void (T::*MemberFunc)(const Scaleform::GFx::FunctionHandler::Params &);
private:
    BSTFunction(const BSTFunction<T> &);
public:
    BSTFunction(T & arParentObject, void (T::*apMemberFunc)(const Scaleform::GFx::FunctionHandler::Params &), const BSFixedStringCS & arFuncName, const Scaleform::GFx::Value & arFlashTarget);
    virtual ~BSTFunction();
    virtual void CallFlashFunction(const Scaleform::GFx::FunctionHandler::Params & arParams);
private:
    BSTFunction<T> & operator=(const BSTFunction<T> &);
    void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params &);
    T & rTypedOwner;
};

class UsesBSGFXFunctionHandler {
public:
    void ReleaseFunctions();
private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase> >, BSTArrayHeapAllocator> pFunctionsA;  // 0x0
};
