#pragma once

class BGSActionData;
class BSFixedString;

namespace {

struct ClearFunctor {
    void operator()(const BSFixedString &, const BGSActionData *);
};

}  // namespace
