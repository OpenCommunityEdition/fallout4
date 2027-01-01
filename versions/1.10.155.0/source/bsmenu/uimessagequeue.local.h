#pragma once
#include <memory>
#include "bscore/bscoretypes.h"
#include "bsmenu/bsmenuenums.h"

class BSFixedString;
class UIMessage;

namespace {

class FindUIMessageFunc {
    FindUIMessageFunc(const FindUIMessageFunc &);
public:
    FindUIMessageFunc(const BSFixedString &, UI_MESSAGE_TYPE);
    BSContainer::ForEachResult operator()(const std::unique_ptr<UIMessage, std::default_delete<UIMessage> > &);
    bool QFound() const;
private:
    FindUIMessageFunc & operator=(const FindUIMessageFunc &);
    const BSFixedString & rMenuName;  // 0x0
    UI_MESSAGE_TYPE eType;  // 0x8
    bool bFound;  // 0xc
};

}  // namespace
