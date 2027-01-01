#include "f4_common.h"


// @f4 0x140bca730
// TerminalMenu::HandleEvent   terminalmenu.cpp:2632
namespace f4m_140bca740 {
// src: PC_PDB_2019 0x140bca740

class BSFixedString
{
public:
    const char* text;
};

class ButtonEvent;

class IMenu
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

class TerminalMenu : public IMenu
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    uint8_t pad08[0x249];
    uint8_t cancelFlag;
};

struct StringHolder_140bca740
{
    const char* text;
};

struct Info_140bca740
{
    virtual void unk00();
    virtual void unk08();
    virtual StringHolder_140bca740* unk10();
    uint8_t pad08[0x20];
    void* unk28;
    uint8_t unk30[8];
    float unk38;
    float unk3c;
};

extern uint32_t DAT_145a66d78;
extern BSFixedString DAT_145a66d70;
extern uint8_t QCancel_2_destroy_CancelStr;
extern float DAT_143731be8;
extern void* DAT_1458d0ac8;

extern "C" void BSFixedString_ctor(BSFixedString* str, const char* text);
extern "C" void atexit_f(void* obj);
extern "C" StringHolder_140bca740* UserEvents_QPipboy();
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void UIMessageQueue_AddMessage(void* target, void* handle, int mode);

static inline void InitCancel_140bca740()
{
    if ((DAT_145a66d78 & 1) == 0)
    {
        DAT_145a66d78 |= 1;
        BSFixedString_ctor(&DAT_145a66d70, "Cancel");
        atexit_f(&QCancel_2_destroy_CancelStr);
    }
}

void TerminalMenu::HandleEvent(const ButtonEvent* apEvent)
{
    IMenu::HandleEvent(apEvent);

    InitCancel_140bca740();

    Info_140bca740* info = (Info_140bca740*)apEvent;
    StringHolder_140bca740* holder = info->unk10();
    if (holder->text == DAT_145a66d70.text &&
        0.0f != info->unk38 &&
        0.0f == info->unk3c)
    {
        cancelFlag = 1;
    }

    if (cancelFlag == 0)
        return;

    if (0.0f == info->unk38)
    {
        if (0.0f > info->unk3c)
            goto retry;
        if (info->unk28 == UserEvents_QPipboy()->text)
            goto finish;
    }
    else
    {
        goto retry;
    }

retry:
    InitCancel_140bca740();
    if (info->unk28 != DAT_145a66d70.text)
        return;
    if (0.0f == info->unk38)
        return;
    if (DAT_143731be8 > info->unk3c)
        return;

finish:
    void* target = DAT_1458d0ac8;
    void* handle = InterfaceStrings_QTerminalMenu();
    UIMessageQueue_AddMessage(target, handle, 3);
}
}   // namespace f4m_140bca740

// @f4 0x140bd2c50
// TerminalMenuUtils::IsCloseMenuButtonEvent   terminalmenu.cpp:369
namespace f4m_140bd2c60 {
extern int32_t DAT_145a66d78;
extern void* DAT_145a66d70;
extern uint8_t QCancel_2_destroy_CancelStr;
extern char DAT_142cde5c0;
extern float DAT_143731be8;

void BSFixedString_ctor(void* target, const char* text);
void atexit_f(void* object);

struct ActionState_140bd2c60
{
    void* unk00;                   
    void* unk08;                   
    void* unk10;                   
    void* unk18;                   
    void* unk20;                   
    void* actionName;              
    float unk30;                   
    float unk34;                   
    float unk38;                   
    float unk3c;                   
};

bool TerminalMenuUtils_IsCloseMenuButtonEvent(ActionState_140bd2c60* state)
{
    if ((DAT_145a66d78 & 1) == 0)
    {
        DAT_145a66d78 |= 1;
        BSFixedString_ctor(&DAT_145a66d70, &DAT_142cde5c0);
        atexit_f(&QCancel_2_destroy_CancelStr);
    }

    if (state->actionName == DAT_145a66d70)
    {
        if (state->unk38 != 0.0f)
        {
            if (DAT_143731be8 <= state->unk3c)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140bd2c60
