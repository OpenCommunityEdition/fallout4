#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"

// @f4 0x1425835d0
// BSPlatform::BSModsManager::OnUnfollow   bsmodsmanager.cpp:1464
namespace f4m_1425835e0 {
namespace BSPlatform
{
    enum BNetResult { Success = 0 };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

    private:
        unsigned char requestState[0x38];
    };

    template<class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback callback;
    };
}

typedef uint64_t RequestId;
typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, RequestId)> > CompletionRequest;

struct RequestRegistry;
struct ResultPayload;
struct RequestEvent;
struct RequestManager
{
    RequestRegistry* registry;
};
struct RequestStatus
{
    int32_t httpStatus;
    int32_t serviceCode;
};

void BSPlatform_BSBNetLogger_SubmitResponseForLogging(RequestId request, const ResultPayload* payload, const RequestStatus* status);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(RequestRegistry* registry, RequestId request);
BSPlatform::BNetResult BSPlatform_GetBNetResult(const ResultPayload* payload);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(RequestRegistry* registry, RequestId request);

void BSPlatform_BSModsManager_OnUnfollow(RequestManager* manager, RequestId request, const RequestEvent*,
    const ResultPayload* payload, const RequestStatus* status)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(request, payload, status);
    BSPlatform::BSAsyncRequestBase* pendingRequest = BSPlatform_BSBethesdaPlatform_GetRequest(manager->registry, request);
    if (pendingRequest)
    {
        CompletionRequest* completion = dynamic_cast<CompletionRequest*>(pendingRequest);
        if (completion)
        {
            BSPlatform::BNetResult result = BSPlatform::Success;
            if (status->httpStatus != 400 || status->serviceCode != 0x3301)
            {
                result = BSPlatform_GetBNetResult(payload);
            }
            if (completion->callback)
            {
                completion->callback(result, request);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(manager->registry, request);
    }
}
}   // namespace f4m_1425835e0

// @f4 0x1425836c0
// BSPlatform::BSModsManager::OnRateContent   bsmodsmanager.cpp:1576
namespace f4m_1425836d0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425836d0
{
    virtual ~BSAsyncRequestBase_1425836d0();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425836d0 : BSAsyncRequestBase_1425836d0
{
    virtual ~BSAsyncRequest_1425836d0();
    Callback callback;
};

typedef BSAsyncRequest_1425836d0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425836d0* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_1425836d0
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSModsManager_OnRateContent(RequestOwner_1425836d0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425836d0* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(a_response);
            if (request->callback) {
                request->callback(result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace f4m_1425836d0
