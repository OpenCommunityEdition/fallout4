#pragma once

namespace HTMLCallbackHash { struct HandlerNode; }

namespace HTMLCallbackHash {

struct HandlerNode {
    typedef void (*RegCallback)();
    HandlerNode(void (*apFn)());
    void (*pFn)();
    HTMLCallbackHash::HandlerNode *pNext;
};

}  // namespace HTMLCallbackHash
