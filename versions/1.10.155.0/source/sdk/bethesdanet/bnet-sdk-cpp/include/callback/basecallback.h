#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { class BaseCallback; template <class T> class UniquePtr; }

namespace bnet {

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
    virtual bnet::UniquePtr<bnet::BaseCallback> BaseClone() const = 0;
    virtual bnet::BNetError GetError() const;
    BaseCallback(bnet::BaseCallback &&);
    BaseCallback(const bnet::BaseCallback &);
    BaseCallback();
    bnet::BaseCallback & operator=(bnet::BaseCallback &&);
    bnet::BaseCallback & operator=(const bnet::BaseCallback &);
};

}  // namespace bnet
