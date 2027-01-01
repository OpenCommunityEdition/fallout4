#pragma once

class BGSActionData;
class BSFixedString;

namespace `anonymous-namespace' {

struct ClearFunctor {
    void operator()(const BSFixedString &, const BGSActionData *);
};

}  // namespace `anonymous-namespace'
