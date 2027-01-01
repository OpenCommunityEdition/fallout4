#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x1425b6980
// BSPlatform::BSBNetAccountManager::OnIsAccountLinkable   bsbnetaccountmanager.cpp:783
namespace f4m_1425b6990 {
// src: PC_PDB_2019 0x1425b6990

namespace bnet {
enum BNetError : __int64 { kBNetErrorNone };
class HttpResponseInfo;
}

namespace BSPlatform {

enum BNetResult { kBNetResultNone };

class BSAsyncRequestBase
{
public:
	virtual ~BSAsyncRequestBase();
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
	unsigned __int64 unk08;
	unsigned __int64 unk10;
	unsigned __int64 unk18;
	unsigned __int64 unk20;
	unsigned __int64 unk28;
	unsigned __int64 unk30;
	unsigned __int64 unk38;
	Callback callback;  // 40
};

class BSBNetLogger
{
public:
	static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
	bool DeleteRequest(unsigned __int64 aOperationId);

private:
	friend class BSBNetAccountManager;
	BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
};

class BSBNetAccountManager
{
public:
	void OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

	BSBethesdaPlatform* pParent;  // 00
};

void BSBNetAccountManager::OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
	BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
	BSAsyncRequestBase* request = pParent->GetRequest(aOperationId);
	if (request) {
		typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > Request;
		Request* typed = dynamic_cast<Request*>(request);
		if (typed) {
			BNetResult result;
			if (!aeErrorCode)
				result = static_cast<BNetResult>(abResult ? 0x71 : 0x72);
			else
				result = GetBNetResult(aeErrorCode);
			if (typed->callback)
				typed->callback(result, aOperationId);
		}
		pParent->DeleteRequest(aOperationId);
	}
}

}
}   // namespace f4m_1425b6990

// @f4 0x1425b6a60
// BSPlatform::BSBNetAccountManager::OnLinkAccount   bsbnetaccountmanager.cpp:1010
namespace f4m_1425b6a70 {
struct BSAsyncRequestBase
{
    virtual void vf0();
    virtual void vf1();
};

struct LinkingRequest : BSAsyncRequestBase
{
    char pad[0x38];
    std::function<void(int, uint64_t)> callback;
};

struct Manager
{
    void* pParent;
    int iEntitlementsProductId;
    uint8_t padc[0x4];
    void* upUser;
};

struct CallbackArg
{
    void* pad[3];
    void* impl;
};

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ade50[];

extern "C" void* __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
void BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync(void*, void*);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void*, uint64_t);
void* BSPlatform_BSBethesdaPlatform_GetRequest(void*, uint64_t);
int BSPlatform_GetBNetResult(void*);
void BSPlatform_BSBNetLogger_SubmitResponseForLogging(uint64_t, void*, void*);

void BSPlatform_BSBNetAccountManager_OnLinkAccount(Manager* apThis, uint64_t aOperationId, void* aspResult, uint64_t aeErrorCode, void* arHttpResponseInfo)
{
    CallbackArg callbackArg;

    BSPlatform_BSBNetLogger_SubmitResponseForLogging(aOperationId, (void*)(uintptr_t)aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* request = (BSAsyncRequestBase*)BSPlatform_BSBethesdaPlatform_GetRequest(apThis->pParent, aOperationId);
    if (request != 0)
    {
        LinkingRequest* linking = (LinkingRequest*)__RTDynamicCast(request, 0, DAT_1438adda0, DAT_1438ade50, 0);
        if (linking != 0)
        {
            int result = BSPlatform_GetBNetResult((void*)(uintptr_t)aeErrorCode);
            if (apThis->upUser != 0)
            {
                callbackArg.impl = 0;
                BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync(apThis->pParent, &callbackArg);
            }
            if (linking->callback)
                linking->callback(result, aOperationId);
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(apThis->pParent, aOperationId);
    }
}
}   // namespace f4m_1425b6a70

// @f4 0x1425b6b50
// BSPlatform::BSBNetAccountManager::OnUnlinkAccount   bsbnetaccountmanager.cpp:1227
namespace f4m_1425b6b60 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425b6b60
{
    virtual ~BSAsyncRequestBase_1425b6b60();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425b6b60 : BSAsyncRequestBase_1425b6b60
{
    virtual ~BSAsyncRequest_1425b6b60();
    Callback callback;
};

typedef BSAsyncRequest_1425b6b60<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425b6b60* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_1425b6b60
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSBNetAccountManager_OnUnlinkAccount(RequestOwner_1425b6b60* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425b6b60* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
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
}   // namespace f4m_1425b6b60

// @f4 0x1425b6c20
// BSPlatform::BSBNetAccountManager::OnVerifyLink   bsbnetaccountmanager.cpp:1333
namespace f4m_1425b6c30 {
namespace BSPlatform
{
    enum BNetResult
    {
        kSuccess = 0
    };

    // src: RTTI
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        uint8_t unk08[0x38];
    };

    // src: RTTI
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback callback;
    };
}

typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned __int64)> > ResultRequest;

struct BNetError;

struct AsyncRequestManager
{
    BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(unsigned __int64 requestID);
    void BSPlatform_BSBethesdaPlatform_DeleteRequest(unsigned __int64 requestID);
};

void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned __int64 requestID, BNetError* error, void* response);
BSPlatform::BNetResult BSPlatform_GetBNetResult(BNetError* error);

struct AsyncRequestOwner
{
    AsyncRequestManager* manager;

    void BSPlatform_BSBNetAccountManager_OnVerifyLink(unsigned __int64 requestID, bool succeeded, BNetError* error, void* response);
};

void AsyncRequestOwner::BSPlatform_BSBNetAccountManager_OnVerifyLink(unsigned __int64 requestID, bool succeeded, BNetError* error, void* response)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(requestID, error, response);
    BSPlatform::BSAsyncRequestBase* base = manager->BSPlatform_BSBethesdaPlatform_GetRequest(requestID);
    if (!base)
        return;
    ResultRequest* request = dynamic_cast<ResultRequest*>(base);
    if (request)
    {
        BSPlatform::BNetResult result;
        if (!error)
            result = succeeded ? BSPlatform::kSuccess : static_cast<BSPlatform::BNetResult>(0x6B);
        else
            result = BSPlatform_GetBNetResult(error);
        if (request->callback)
            request->callback(result, requestID);
    }
    manager->BSPlatform_BSBethesdaPlatform_DeleteRequest(requestID);
}
}   // namespace f4m_1425b6c30

// @f4 0x1425b6d10
// BSPlatform::BSBNetAccountManager::OnAddFingerprint   bsbnetaccountmanager.cpp:1441
namespace f4m_1425b6d20 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425b6d20
{
    virtual ~BSAsyncRequestBase_1425b6d20();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425b6d20 : BSAsyncRequestBase_1425b6d20
{
    virtual ~BSAsyncRequest_1425b6d20();
    Callback callback;
};

typedef BSAsyncRequest_1425b6d20<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425b6d20* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_1425b6d20
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSBNetAccountManager_OnAddFingerprint(RequestOwner_1425b6d20* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425b6d20* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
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
}   // namespace f4m_1425b6d20
