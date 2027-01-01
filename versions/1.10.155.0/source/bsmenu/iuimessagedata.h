#pragma once
#include "bsmenu/uimessage.h"

class IUIMessageData;

class IUIMessageData : public UIMessage {
public:
    IUIMessageData();
    virtual ~IUIMessageData();
    virtual const IUIMessageData * QData() const { return this; }
    virtual IUIMessageData * QData() { return this; }
};

class UIMessageDataFactory {
};
