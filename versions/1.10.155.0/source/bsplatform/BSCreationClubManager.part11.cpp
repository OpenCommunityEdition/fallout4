#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1425c89b0
// BSPlatform::BSCreationClubManager::OnPurchaseCreation   bscreationclubmanager.cpp:301
namespace f4m_1425c89c0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c89c0
{
    virtual ~BSAsyncRequestBase_1425c89c0();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c89c0 : BSAsyncRequestBase_1425c89c0
{
    virtual ~BSAsyncRequest_1425c89c0();
    Callback callback;
};

typedef BSAsyncRequest_1425c89c0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c89c0* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_1425c89c0
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSCreationClubManager_OnPurchaseCreation(RequestOwner_1425c89c0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c89c0* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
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
}   // namespace f4m_1425c89c0

// @f4 0x1425c8a80
// BSPlatform::BSCreationClubManager::OnGetWalletBalance   bscreationclubmanager.cpp:399
namespace f4m_1425c8a90 {
namespace BSPlatform {
enum BNetResult { BNET_OK = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    T callback;
};
}

struct Pending {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t code;
};

struct Manager;
void BSPlatform_BSBNetLogger_SubmitResponseForLogging(uint64_t id, void* a, void* b);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(Manager* m, uint64_t id);
int BSPlatform_GetBNetResult(void* a);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(Manager* m, uint64_t id);

typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, int)> NetCallback;

struct Owner {
    Manager* manager;
};

void BSPlatform_BSCreationClubManager_OnGetWalletBalance(Owner* self, uint64_t id, Pending** pending, void* a, void* b)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(id, a, b);
    BSPlatform::BSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(self->manager, id);
    if (base) {
        BSPlatform::BSAsyncRequest<NetCallback>* req = dynamic_cast<BSPlatform::BSAsyncRequest<NetCallback>*>(base);
        if (req) {
            int result = BSPlatform_GetBNetResult(a);
            int code = 0;
            if (result == 0 && *pending)
                code = (*pending)->code;
            if (req->callback)
                req->callback((BSPlatform::BNetResult)result, id, code);
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(self->manager, id);
    }
}
}   // namespace f4m_1425c8a90
