#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140a01420
// ButtonHintBar::ButtonHintBar   buttonhintbar.cpp:27
namespace f4m_140a01430 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    Value() : pObjectInterface(0), Type(0) {}

    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
class FunctionHandler { public: struct Params; };
} }

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* s) throw();
    ~BSFixedStringCS() throw();
    void* pNode;
};

class BSGFxObject
{
public:
    bool Invoke(const char* name, Scaleform::GFx::Value* result) throw();
    bool GetMemberBool(const char* name) const throw();

    Scaleform::GFx::Value value;
};

class ButtonHintBar;

class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void AddFunction(T& obj, void (T::*func)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name) throw();

    unsigned char state[0x28];
};

class BSGFxDisplayObject : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    virtual void UpdateDisplay() = 0;
};

struct ApplyColorUpdateEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    unsigned char effects[0x58];
};

class ButtonHintBar : public BSGFxShaderFXTarget
{
public:
    ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName);

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    Scaleform::GFx::Value SourceButtons;    // 0xb0
    bool bRedirectToButtonBarMenu;          // 0xd0
    bool bIsTopButtonBar;                   // 0xd1

private:
    void Redirect_SetButtonHintData(const Scaleform::GFx::FunctionHandler::Params& params);
};

// src: PC_PDB_2019 0x140a01430
ButtonHintBar::ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName)
    : BSGFxShaderFXTarget(arFlashObject, pMemberName)
{
    bRedirectToButtonBarMenu = GetMemberBool("bRedirectToButtonBarMenu");
    bIsTopButtonBar = false;
    if (bRedirectToButtonBarMenu) {
        AddFunction(*this, &ButtonHintBar::Redirect_SetButtonHintData, BSFixedStringCS("SetButtonHintData"));
        Invoke("onAcquiredByNativeCode", 0);
    }
}
}   // namespace f4m_140a01430
