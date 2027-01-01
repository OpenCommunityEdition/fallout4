#pragma once
#include "bsmenu/bsmenuenums.h"
#include "bssystem/bsfixedstring.h"

class IUIMessageData;

class UIMessage {
public:
    virtual ~UIMessage();
    virtual IUIMessageData * QData() { return 0; }
    virtual const IUIMessageData * QData() const { return 0; }
protected:
    UIMessage();
public:
    UIMessage(const BSFixedString & arMenu, UI_MESSAGE_TYPE aeType);
    void SetMenuAndType(const BSFixedString & arMenu, UI_MESSAGE_TYPE aeType);
    UI_MESSAGE_TYPE QType() const { return eType; }
    const BSFixedString & QMenu() const { return Menu; }
private:
    BSFixedString Menu;  // 0x8
    UI_MESSAGE_TYPE eType;  // 0x10
};
