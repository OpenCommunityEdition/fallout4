#pragma once
#include "bscore/memorymanager.h"
#include <memory>
#include "bsmenu/uimessage.h"

class IUIMessageData;

class IUIMessageData : public UIMessage {
public:
    IUIMessageData() {}
    virtual ~IUIMessageData() {}
    virtual const IUIMessageData * QData() const { return this; }
    virtual IUIMessageData * QData() { return this; }
};

class UIMessageDataFactory {
public:
    template <class T>
    static std::unique_ptr<T> CreateT() {
        return std::unique_ptr<T>(new T);
    }
};
