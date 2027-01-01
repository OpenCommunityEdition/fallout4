#pragma once

class Setting;

namespace SettingHandlerMap {

namespace `anonymous-namespace' {

struct RemoveAtFunctor {
    RemoveAtFunctor(void (*)(const Setting &));
    bool operator()(const Setting *, void (*)(const Setting &));
    void (*pFn)(const Setting &);  // 0x0
};

}  // namespace `anonymous-namespace'

}  // namespace SettingHandlerMap
