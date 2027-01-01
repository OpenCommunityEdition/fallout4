#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x1425b6560
// BSPlatform::BSBNetAccountManager::IsValidPasswordCharacters   bsbnetaccountmanager.cpp:2061
namespace f4m_1425b6570 {
// Checks that a non-empty UTF-8 string only holds visible ASCII characters (no spaces), Latin-1 letters encoded as
// C3 xx, or the Latin Extended-A letters OE/oe, S/s with caron, Y with diaeresis and Z/z with caron (C5 92, 93, A0,
// A1, B8, BD, BE).

struct NameValidator
{
	bool BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(const char* a_text);
};

bool NameValidator::BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(const char* a_text)
{
	if (!a_text || !*a_text)
		return false;

	while (*a_text) {
		uint8_t c = (uint8_t)*a_text;
		if ((uint8_t)(c - 0x21) <= 0x5D) {
			++a_text;
		} else if (c == 0xC3) {
			if ((uint8_t)(a_text[1] + 0x80) > 0x3F)
				return false;
			a_text += 2;
		} else if (c == 0xC5) {
			uint8_t next = (uint8_t)a_text[1];
			if (next != 0x92 && next != 0x93 && next != 0xA0 && next != 0xA1 && next != 0xB8 && next != 0xBD &&
			    next != 0xBE)
				return false;
			a_text += 2;
		} else {
			return false;
		}
	}
	return true;
}
}   // namespace f4m_1425b6570

// @f4 0x1425b65c0
// BSPlatform::BSBNetAccountManager::OnAuthenticate   bsbnetaccountmanager.cpp:373
namespace f4m_1425b65d0 {
// src: PC_PDB_2019 0x1425b65d0

namespace bnet {
enum BNetError : __int64 {};

class User;

template <typename T>
class UniquePtr {
public:
    UniquePtr& operator=(UniquePtr&& other);

    void reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

class AccountResult {
public:
    UniquePtr<User> user;
};

class AccountAuthenticationStatus {
public:
    unsigned char m_systems[3000];
};
} // namespace bnet

extern "C" const char* bnet_User_GetId(bnet::User*);

namespace BSPlatform {

enum BNetResult {};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
};

template <typename T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    unsigned char pad08[0x38];
    T callback;
};

class BSBizIntEventManager {
public:
    void HandleBNetLogin(const char* userName);
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus& arAuthenticationStatus);
};

class BSBethesdaPlatform {
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    friend class BSBNetAccountManager;

public:
    unsigned __int64 RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
    bool DeleteRequest(unsigned __int64 aOperationId);

    unsigned char pad00[0xc0];
    BSBizIntEventManager eventManager;
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetAccountManager {
public:
    void OnAuthenticate(
        unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::AccountResult>&& aspResult,
        bnet::BNetError aeErrorCode,
        const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

void BSBNetAccountManager::OnAuthenticate(
    unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::AccountResult>&& aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);
    upUser.reset();

    BSAsyncRequestBase* req = pParent->GetRequest(aOperationId);
    if (!req) {
        return;
    }

    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > AuthRequest;
    AuthRequest* authReq = dynamic_cast<AuthRequest*>(req);
    if (authReq) {
        BNetResult result = GetBNetResult(aeErrorCode);
        if (aspResult.m_ptr && aspResult.m_ptr->user.m_ptr) {
            upUser = static_cast<bnet::UniquePtr<bnet::User>&&>(aspResult.m_ptr->user);
        }
        if (upUser.m_ptr) {
            pParent->RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)>());
            const char* userName = bnet_User_GetId(upUser.m_ptr);
            pParent->eventManager.HandleBNetLogin(userName);
        }
        if (authReq->callback) {
            authReq->callback(result, aOperationId);
        }
    }

    pParent->DeleteRequest(aOperationId);
}

} // namespace BSPlatform
}   // namespace f4m_1425b65d0

// @f4 0x1425b6720
// BSPlatform::BSBNetAccountManager::OnGetFirstPartyEmailAndCountryCode   bsbnetaccountmanager.cpp:561
namespace f4m_1425b6730 {
namespace bnet
{
    enum BNetError : unsigned __int64   // 64-bit: the game passes the full register on
    {
    };

    enum Country
    {
    };

    namespace _impl
    {
        template <class T> class StdAllocator;

        // Heap block of a FixedString (laid out like std::vector<char>); this layout is the <N, true, B> form (N + 32 bytes).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;
        };

        template <int N, bool B1, bool B2, class A>
        class FixedString
        {
        public:
            const char* c_str() const { return kHeap.pEnd != kHeap.pFirst ? kHeap.pFirst : aStorage; }

            HeapText kHeap;
            unsigned __int64 uiSize;
            char aStorage[N];   // inline text, used while no heap block is held
        };
    }

    template <class T, bool B>
    class Optional
    {
    public:
        ~Optional() { m_hasData = false; }   // clears the flag (the game keeps an unwind state for the returned copy)

        T m_data;          // guessed name
        bool m_hasData;    // guessed name
    };

    typedef _impl::FixedString<32, true, true, _impl::StdAllocator<char> > ExternalString;   // capacity from GetCountry offsets; flags guessed (heap form)

    // Layout from GetCountry (0x1425c0ad0): the country Optional sits at 0x100 right after the email text.
    // The fields before 0xc0 are unknown; three strings of the same capacity fill them (guess).
    class ExternalAccountInfo
    {
    public:
        Optional<Country, true> GetCountry() const;

        ExternalString m_unknown00;   // meaning unknown
        ExternalString m_unknown40;   // meaning unknown
        ExternalString m_unknown80;   // meaning unknown
        ExternalString m_email;       // guessed name
        Optional<Country, true> m_country;   // guessed name
    };

    template <class T>
    class UniquePtr
    {
    public:
        T* operator->() const { return m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class HttpResponseInfo;

    class User;
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK = 0
    };

    BNetResult GetBNetResult(bnet::BNetError aeError);

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // From the destructor (0x142593e80): a bnet Observer starts at 0x08 and a BSFixedString sits at 0x30.
        unsigned __int64 uiUnknown08;   // meaning unknown
        unsigned __int64 uiUnknown10;   // meaning unknown
        unsigned __int64 uiUnknown18;   // meaning unknown
        unsigned __int64 uiUnknown20;   // meaning unknown
        unsigned __int64 uiUnknown28;   // meaning unknown
        unsigned __int64 uiUnknown30;   // meaning unknown
        unsigned __int64 uiUnknown38;   // meaning unknown
    };

    // src: RTTI BSAsyncRequest<std::function<...> >
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback kCallback;   // guessed name
    };

    class BSBNetAccountManager;

    class BSBethesdaPlatform
    {
    public:
        bool DeleteRequest(unsigned __int64 auiRequestId);

    private:
        friend class BSBNetAccountManager;
        BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
    };

    class BSBNetLogger
    {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    class BSBNetAccountManager
    {
    private:
        void OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId,
                                                bnet::UniquePtr<bnet::ExternalAccountInfo>&& aupResult,
                                                bnet::BNetError aeErrorCode,
                                                const bnet::HttpResponseInfo& arHttpResponseInfo);

        BSBethesdaPlatform* pParent;
    };
}

const char* bnet_CountryEnumToString(bnet::Country aeCountry);   // country code text (not bound in the symbol map)

namespace BSPlatform
{
    typedef std::function<void (BNetResult, unsigned __int64, const char*, const char*)> EmailAndCountryCallback;

    // src: PC_PDB_2019 0x1425b6730
    void BSBNetAccountManager::OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId,
                                                                  bnet::UniquePtr<bnet::ExternalAccountInfo>&& aupResult,
                                                                  bnet::BNetError aeErrorCode,
                                                                  const bnet::HttpResponseInfo& arHttpResponseInfo)
    {
        BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
        BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId);
        if (pRequestBase) {
            BSAsyncRequest<EmailAndCountryCallback>* pRequest =
                dynamic_cast<BSAsyncRequest<EmailAndCountryCallback>*>(pRequestBase);
            if (pRequest) {
                BNetResult eResult = GetBNetResult(aeErrorCode);
                const char* pEmail = "";
                const char* pCountryCode = "";
                if (eResult == BNET_RESULT_OK && aupResult) {
                    pEmail = aupResult->m_email.c_str();
                    bnet::Optional<bnet::Country, true> country = aupResult->GetCountry();
                    if (country.m_hasData)
                        pCountryCode = bnet_CountryEnumToString(country.m_data);
                }
                if (pRequest->kCallback)
                    pRequest->kCallback(eResult, aOperationId, pEmail, pCountryCode);
            }
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace f4m_1425b6730

// @f4 0x1425b6880
// BSPlatform::BSBNetAccountManager::OnQuickCreate   bsbnetaccountmanager.cpp:674
namespace f4m_1425b6890 {
namespace bnet
{
class AccountAuthenticationStatus;
class AccountResult;
class User;

// src: PC_PDB_2019 0x1425b6890
enum BNetError : __int64
{
    kBNetErrorNone = 0
};

template <class T>
class UniquePtr
{
public:
    void reset(T* p = nullptr)
    {
        if (m_deleter != nullptr)
            m_deleter(m_ptr);
        m_ptr = p;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

// src: PC_PDB_2019 0x1425b6890
class AccountResult
{
public:
    UniquePtr<User> m_user;
};
}

namespace BSPlatform
{
// src: PC_PDB_2019 0x1425b6890
enum BNetResult
{
    kBNetResultNone = 0
};

// src: PC_PDB_2019 0x1425b6890
class BSBNetAccountManager
{
public:
    void OnQuickCreate(unsigned __int64 aOperationId,
                       bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                       bnet::BNetError aeErrorCode,
                       const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    void* pParent;                // BSBethesdaPlatform*
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};
}

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ade50[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned __int64, bnet::BNetError, const bnet::AccountAuthenticationStatus&);
__int64 BSPlatform_BSBethesdaPlatform_GetRequest(void*, unsigned __int64);
int BSPlatform_GetBNetResult(bnet::BNetError);
void bnet_UniquePtr_op_assign(bnet::UniquePtr<bnet::User>*, const bnet::UniquePtr<bnet::User>*);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void*, unsigned __int64);

// Request object that carries the quick-create completion callback.
struct QuickCreateRequest
{
    unsigned char m_requestBase[0x40];
    std::function<void(BSPlatform::BNetResult, unsigned __int64)> m_callback;
};

// src: PC_PDB_2019 0x1425b6890
void BSPlatform::BSBNetAccountManager::OnQuickCreate(unsigned __int64 aOperationId,
                                                     bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                                                     bnet::BNetError aeErrorCode,
                                                     const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);

    upUser.reset();

    void* pRequest = (void*)BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (pRequest != nullptr)
    {
        QuickCreateRequest* pQuickCreate = (QuickCreateRequest*)RTDynamicCast(
            (__int64)pRequest, 0, (__int64)DAT_1438adda0, (__int64)DAT_1438ade50, 0);
        if (pQuickCreate != nullptr)
        {
            BSPlatform::BNetResult eResult = (BSPlatform::BNetResult)BSPlatform_GetBNetResult(aeErrorCode);

            bnet::AccountResult* pAccountResult = aspResult.m_ptr;
            if (pAccountResult != nullptr && pAccountResult->m_user.m_ptr != nullptr)
                bnet_UniquePtr_op_assign(&upUser, &pAccountResult->m_user);

            if (pQuickCreate->m_callback)
                pQuickCreate->m_callback(eResult, aOperationId);
        }

        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace f4m_1425b6890
