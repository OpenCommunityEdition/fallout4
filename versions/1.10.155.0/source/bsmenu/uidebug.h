#pragma once

namespace nsUIDebug {

class UIDebugLogger_NoOp {
public:
    void SendDebugLogEvent() {}
    void ClearLogStrings() {}
};

}  // namespace nsUIDebug
