#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> iKeepAliveSendDelayMs("iKeepAliveSendDelayMs:Companion", 1000);
SettingT<INISettingCollection> fKeepAliveReceiveTimeoutMs("fKeepAliveReceiveTimeoutMs:Companion", 10000.0f);
SettingT<INISettingCollection> iMaxIncomingMessageSize("iMaxIncomingMessageSize:Companion", 1000000);
SettingT<INISettingCollection> iReceiveBufferInitialSize("iReceiveBufferInitialSize:Companion", 256);
SettingT<INISettingCollection> iSmartglassReceiveTimeoutMs("iSmartglassReceiveTimeoutMs:Companion", 2000);
SettingT<INISettingCollection> iSocketAcceptTimeoutMs("iSocketAcceptTimeoutMs:Companion", 800);
SettingT<INISettingCollection> iSocketSendTimeoutMs("iSocketSendTimeoutMs:Companion", 5000);
SettingT<INISettingCollection> iSocketReceiveTimeoutMs("iSocketReceiveTimeoutMs:Companion", 2000);
