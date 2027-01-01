#include "f4_common.h"


// @f4 0x1426c4d20
// ??$New@VTwitchAccountInfoResult@bnet@@@Memory@_impl@bnet@@SAPEAVTwitchAccountInfoResult@2@XZ
namespace f4m_1426c4d30 {
typedef uint64_t code_t(...);


extern code_t *impl_Memory_s_allocator;

static __forceinline void Help_1(uint64_t * pu1)
{
    pu1[2] = 0;
    pu1[3] = 0;
}

static __forceinline void Help_2(uint64_t * pu1)
{
    *(uint8_t *)(pu1 + 0xd) = 0;
    pu1[10] = pu1[9];
}

static __forceinline void Help_3(uint64_t *& pu1)
{
    pu1[0x16] = 0;
    *(0x17 + pu1) = 0;
}

uint64_t * impl_Memory_New(void)
{
  
  uint64_t *pu1;
  
  pu1 = (uint64_t *)(*impl_Memory_s_allocator)(0x130);
  uint64_t * ret_p2;
  if (pu1 != (uint64_t *)0x0) {
    *pu1 = 0;
    pu1[1] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        pu1_in1[2] = 0;
        pu1_in1[3u] = 0;
    }
    *(bool *)(pu1 + 4) = 0;
    pu1[1] = *pu1;
    pu1[9] = 0;
    *(10 + pu1) = 0;
    pu1[0xb] = 0;
    pu1[0xc] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        *(uint8_t *)(pu1_in1 + 0xd) = 0;
        pu1_in1[10] = pu1_in1[9];
    }
    *(pu1 + 0x15) = 0;
    {
        uint64_t *& pu1_in1 = pu1;
        pu1_in1[0x16] = 0;
        *(0x17 + pu1_in1) = 0;
    }
    pu1[0x18] = 0;
    *(uint8_t *)(0x19 + pu1) = 0;
    pu1[0x16] = pu1[0x15];
    { ret_p2 = pu1; goto exit_p2; }
  }
  ret_p2 = (uint64_t *)0x0;
  exit_p2:
  return ret_p2;
}
}   // namespace f4m_1426c4d30

// @f4 0x1426c4e40
// ?CreateTwitchAccountData@TwitchConverter@bnet@@SA?AV?$UniquePtr@VTwitchAccountInfoResult@bnet@@@2@AEBVElementNode@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_imp
namespace f4m_1426c4e50 {
namespace bnet {
class ElementNode;
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};
}

struct JsonStringView {
    const char* data;
    size_t length;
};

struct AccountData {
    uint64_t f00; uint64_t f08; uint64_t f10; uint64_t f18;
    uint64_t f20; uint64_t f28; uint64_t f30; uint64_t f38;
    uint64_t f40;
    JsonStringView username;
    uint64_t f58; uint64_t f60; uint64_t f68; uint64_t f70;
    uint64_t f78; uint64_t f80; uint64_t f88; uint64_t f90;
    uint64_t f98; uint64_t fa0;
    JsonStringView email;
    uint64_t fb8; uint64_t fc0; uint64_t fc8; uint64_t fd0;
    uint64_t fd8; uint64_t fe0; uint64_t fe8; uint64_t ff0;
    uint64_t ff8; uint64_t f100; uint64_t f108; uint64_t f110;
    uint64_t f118; uint64_t f120;
    bool hasTwitch;
};

struct ErrorMessage {
    uint64_t capacity;
    size_t length;
    char firstChar;
};

extern int bnet_ElementNode_GetNode(const bnet::ElementNode* json, const char* key, const bnet::ElementNode** out);
extern AccountData* impl_Memory_New();
extern int bnet_ElementNode_GetString(const bnet::ElementNode* json, const char* key, JsonStringView* out);
extern void bnet_JsonSubString_CopyTo(const JsonStringView* value, AccountData* account);
extern void bnet_JsonSubString_CopyTo_2(const JsonStringView* value, JsonStringView* dest);
extern void bnet_JsonSubString_CopyTo_3(const JsonStringView* value, JsonStringView* dest);
extern size_t impl_StringUtil_CodePointLength(const char* text);
extern void detail_FixedString_Append(ErrorMessage* error, const char* text, size_t length);

struct AccountHandle {
    AccountData* account;
    void (*deleter)(AccountData*);

    AccountHandle() : account(0), deleter(0) {}
    AccountHandle(AccountData* ptr, void (*del)(AccountData*)) : account(ptr), deleter(del) {}

    ~AccountHandle() {
        if (account && deleter) {
            deleter(account);
        }
    }
};

extern AccountHandle impl_UniquePtrFactory_Create(AccountData* ptr);

// bnet::UniquePtr<bnet::TwitchAccountInfoResult>, named after its destructor.
class bnet_UniquePtr_dtor {
public:
    bnet_UniquePtr_dtor() : account(0), deleter(0) {}
    bnet_UniquePtr_dtor(AccountData* ptr, void (*del)(AccountData*)) : account(ptr), deleter(del) {}
    ~bnet_UniquePtr_dtor();

    AccountData* account;
    void (*deleter)(AccountData*);
};
typedef bnet_UniquePtr_dtor TwitchAccountPtr;

namespace bnet {
class TwitchConverter {
public:
    static TwitchAccountPtr CreateTwitchAccountData(const ElementNode& json, BNetError& errorCode, ErrorMessage& error);
};
}

// src: PDB 1.10.155 0x1426c4e50
TwitchAccountPtr bnet::TwitchConverter::CreateTwitchAccountData(const ElementNode& json, BNetError& errorCode, ErrorMessage& error) {
    errorCode = BNET_OK;

    const ElementNode* accountJson;
    if (bnet_ElementNode_GetNode(&json, "account", &accountJson) != 0) {
        errorCode = static_cast<BNetError>(0x2000000000005ULL);
        error.length = 0;
        error.firstChar = 0;
        size_t len = impl_StringUtil_CodePointLength("\"account\" not found in Json");
        detail_FixedString_Append(&error, "\"account\" not found in Json", len);
        return TwitchAccountPtr();
    }

    AccountHandle handle = impl_UniquePtrFactory_Create(impl_Memory_New());
    AccountData* account = handle.account;
    account->hasTwitch = true;

    const ElementNode* authJson;
    if (bnet_ElementNode_GetNode(accountJson, "authentications", &authJson) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    const ElementNode* twitchJson;
    if (bnet_ElementNode_GetNode(authJson, "twitch", &twitchJson) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView accountId = { 0, 0 };
    if (bnet_ElementNode_GetString(twitchJson, "service_account_id", &accountId) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView username = { 0, 0 };
    if (bnet_ElementNode_GetString(twitchJson, "service_username", &username) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView email = { 0, 0 };
    if (bnet_ElementNode_GetString(twitchJson, "service_email", &email) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    bnet_JsonSubString_CopyTo(&accountId, account);
    bnet_JsonSubString_CopyTo_2(&username, &account->username);
    bnet_JsonSubString_CopyTo_3(&email, &account->email);

    handle.account = 0;
    return TwitchAccountPtr(account, handle.deleter);
}
}   // namespace f4m_1426c4e50
