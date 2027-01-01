#pragma once
#include <memory>
#include "bscore/bscoretypes.h"
#include "bsmenu/bsmenuenums.h"

class BSFixedString;
class UIMessage;

namespace `anonymous-namespace' {

class FindUIMessageFunc {
    FindUIMessageFunc(const `anonymous-namespace'::FindUIMessageFunc &);
public:
    FindUIMessageFunc(const BSFixedString &, UI_MESSAGE_TYPE);
    BSContainer::ForEachResult operator()(const std::unique_ptr<UIMessage, std::default_delete<UIMessage> > &);
    bool QFound() const;
private:
    `anonymous-namespace'::FindUIMessageFunc & operator=(const `anonymous-namespace'::FindUIMessageFunc &);
    const BSFixedString & rMenuName;  // 0x0
    UI_MESSAGE_TYPE eType;  // 0x8
    bool bFound;  // 0xc
};

}  // namespace `anonymous-namespace'
