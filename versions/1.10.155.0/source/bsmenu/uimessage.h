#pragma once
#include "bsmenu/bsmenuenums.h"
#include "bssystem/bsfixedstring.h"

class IUIMessageData;

class UIMessage {
public:
    virtual ~UIMessage();
    virtual IUIMessageData * QData();
    virtual const IUIMessageData * QData() const;
protected:
    UIMessage();
public:
    UIMessage(const BSFixedString & arMenu, UI_MESSAGE_TYPE aeType);
    void SetMenuAndType(const BSFixedString & arMenu, UI_MESSAGE_TYPE aeType);
    UI_MESSAGE_TYPE QType() const;
    const BSFixedString & QMenu() const;
private:
    BSFixedString Menu;  // 0x8
    UI_MESSAGE_TYPE eType;  // 0x10
};
