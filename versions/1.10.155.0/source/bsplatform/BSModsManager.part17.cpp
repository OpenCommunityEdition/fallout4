#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"

// @f4 0x1425833f0
// BSPlatform::BSModsManager::OnUnsubscribe   bsmodsmanager.cpp:1248
namespace f4m_142583400 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_142583400
{
    virtual ~BSAsyncRequestBase_142583400();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_142583400 : BSAsyncRequestBase_142583400
{
    virtual ~BSAsyncRequest_142583400();
    Callback callback;
};

typedef BSAsyncRequest_142583400<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* message);
extern "C" BSAsyncRequestBase_142583400* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" int BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_142583400
{
    void* manager;
};

// The two integers the response message carries.
struct NetworkMessage
{
    int type;
    int sub;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void BSPlatform_BSModsManager_OnUnsubscribe(RequestOwner_142583400* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, NetworkMessage* a_message)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_message);
    BSAsyncRequestBase_142583400* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (a_message->type != 0x190 || a_message->sub != 0x32d8) {
                result = BSPlatform_GetBNetResult(a_response);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace f4m_142583400

// @f4 0x1425834e0
// BSPlatform::BSModsManager::OnFollow   bsmodsmanager.cpp:1356
namespace f4m_1425834f0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425834f0
{
    virtual ~BSAsyncRequestBase_1425834f0();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425834f0 : BSAsyncRequestBase_1425834f0
{
    virtual ~BSAsyncRequest_1425834f0();
    Callback callback;
};

typedef BSAsyncRequest_1425834f0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* message);
extern "C" BSAsyncRequestBase_1425834f0* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" int BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_1425834f0
{
    void* manager;
};

// The two integers the response message carries.
struct NetworkMessage
{
    int type;
    int sub;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void BSPlatform_BSModsManager_OnFollow(RequestOwner_1425834f0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, NetworkMessage* a_message)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_message);
    BSAsyncRequestBase_1425834f0* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (a_message->type != 0x199 || a_message->sub != 0x3300) {
                result = BSPlatform_GetBNetResult(a_response);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace f4m_1425834f0
