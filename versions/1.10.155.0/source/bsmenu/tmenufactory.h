#pragma once

class IMenu;
class UIMessage;

template <class T, class U>
class TMenuFactory {
public:
    TMenuFactory(void (*apfStaticUpdate)());
    static IMenu * CreateMenu(const UIMessage & arMessage);
};
