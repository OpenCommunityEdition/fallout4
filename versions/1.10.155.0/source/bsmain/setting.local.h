#pragma once

class Setting;

namespace SettingHandlerMap {

namespace {

struct RemoveAtFunctor {
    RemoveAtFunctor(void (*)(const Setting &));
    bool operator()(const Setting *, void (*)(const Setting &));
    void (*pFn)(const Setting &);
};

}  // namespace

}  // namespace SettingHandlerMap
