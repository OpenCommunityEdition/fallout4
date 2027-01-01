#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"

namespace BSPlatform { class BSBethesdaPlatform; }
namespace bnet { class HttpResponseInfo; template <class T> class UniquePtr; }

namespace BSPlatform {

class BSTerminatedCallback : public bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> {
public:
    BSTerminatedCallback(BSPlatform::BSBethesdaPlatform * apBethesdaPlatform) : pBethesdaPlatform(apBethesdaPlatform) {}
    virtual bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> > Clone() const;
    virtual void Call();
protected:
    void SetParent(BSPlatform::BSBethesdaPlatform *);
private:
    BSPlatform::BSBethesdaPlatform * pBethesdaPlatform;  // 0x450
};

}  // namespace BSPlatform
