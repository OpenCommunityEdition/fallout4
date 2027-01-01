#pragma once
#include <memory>
#include "bscore/bsspinlock.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmenu/bsmenuenums.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class UIMessage;
class UIMessageQueue;
template <class T, class U> class BSTArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer> {
public:
    UIMessageQueue();
    ~UIMessageQueue();
    void AddMessage(const BSFixedString & arMenu, UI_MESSAGE_TYPE aeType);
    bool HasMessage(const BSTArray<BSFixedString, BSTArrayHeapAllocator> & arMenusNamesA, UI_MESSAGE_TYPE aeType) const;
    bool HasMessage(const BSFixedString & arMenusNamesA, UI_MESSAGE_TYPE aeType) const;
    void CopyOutCurrentMessages(BSTSmallArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage> >, 64> & arOutArray);
private:
    BSTSmallArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage> >, 64> MessagesA;  // 0x8
    BSSpinLock UIMessagesLock;  // 0x218
};
