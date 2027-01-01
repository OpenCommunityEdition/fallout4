// @f4 0x140b152a0
// ExamineConfirmMenu::HandleEvent   examineconfirmmenu.cpp:272
#include "f4_common.h"

// src: PC_PDB_2019 0x140b152b0
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* aText) throw();
    const char* text;
};

class StringHolder {
public:
    const char* text;
};

class MenuObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual StringHolder* getText();
    char padding08[0x20];
    void* compareValue;
    char padding30[8];
    float minValue;
    float maxValue;
};

namespace UserEvents {
    const BSFixedString& QActivate();
    const BSFixedString& QCancel();
}
namespace UIUtils {
    void PlayMenuSound(const char* aName);
}
namespace InterfaceStrings {
    const BSFixedString& QExamineConfirmMenu();
}

enum UI_MESSAGE_TYPE : int;
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& aMessage, UI_MESSAGE_TYPE aType);
};

extern "C" {
    int atexit(void (*aFn)());
    extern unsigned int DAT_145a671a0;
    extern BSFixedString DAT_145a67198;
    extern char DAT_142cde5d0[];
    void QAccept_2_destroy_AcceptStr();
    extern char nsExamineConfirmMenu_LastResult;
    extern void* DAT_1458d0ac8;
    extern char DAT_142d17440[];
}

inline void* operator new(size_t, void* aWhere) throw() { return aWhere; }

class ButtonEvent;
class ExamineConfirmMenu {
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

void ExamineConfirmMenu::HandleEvent(const ButtonEvent* apEvent)
{
    MenuObject* menu = (MenuObject*)apEvent;
    if (0.0f != menu->minValue || 0.0f > menu->maxValue)
        return;

    unsigned int flags = DAT_145a671a0;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_145a671a0 = flags;
        new (&DAT_145a67198) BSFixedString(DAT_142cde5d0);
        atexit(&QAccept_2_destroy_AcceptStr);
    }

    if (menu->getText()->text == DAT_145a67198.text)
        goto accepted;

    const BSFixedString& active = UserEvents::QActivate();
    if (menu->compareValue == active.text)
        goto accepted;

    const BSFixedString& cancel = UserEvents::QCancel();
    if (menu->getText()->text != cancel.text)
        return;

    UIUtils::PlayMenuSound(DAT_142d17440);
    nsExamineConfirmMenu_LastResult = 0;
    goto done;

accepted:
    nsExamineConfirmMenu_LastResult = 1;

done:
    void* queue = DAT_1458d0ac8;
    const BSFixedString& name = InterfaceStrings::QExamineConfirmMenu();
    ((UIMessageQueue*)queue)->AddMessage(name, (UI_MESSAGE_TYPE)3);
}
