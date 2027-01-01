#include "bscompanion/bscompaniondirectlistener.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bslistensocket.h"

extern SettingT<INISettingCollection> iSocketAcceptTimeoutMs;
extern SettingT<INISettingCollection> iSocketReceiveTimeoutMs;
extern SettingT<INISettingCollection> iSocketSendTimeoutMs;

BSCompanionDirectListener::BSCompanionDirectListener() : ListenSocket(BSFixedString("BSCompanionDirectListener"), 27000,
    iSocketAcceptTimeoutMs.uValue.i, iSocketSendTimeoutMs.uValue.i, iSocketReceiveTimeoutMs.uValue.i) {
}

BSCompanionDirectListener::~BSCompanionDirectListener() {
    ListenSocket.Disconnect();
    ListenSocket.Close();
}
