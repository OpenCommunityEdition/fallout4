#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142573890
// BSPlatform::BSBethesdaPlatform::RequestCodeAsync   bsbethesdaplatform.cpp:1115
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425738a0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x1425738a0
//
// BSBethesdaPlatform::RequestCodeAsync forwards the caller's completion handler to the
// account manager and reports its request id; an uninitialised platform answers with an
// invalid id.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSBNetAccountManager
{
public:
	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform
{
public:
	virtual ~BSBethesdaPlatform();

	char pad_0008[1];
	bool bEnablePlatform;
	bool bInitialized;
	bool bEditor;
	char pad_000c[4];
	char pad_0010[0x90];
	BSBNetAccountManager* pAccountManager;

	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

unsigned __int64 BSBethesdaPlatform::RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
	unsigned __int64 uiRequest = (unsigned __int64)-1;
	if (bEnablePlatform && pAccountManager)
		uiRequest = pAccountManager->RequestCodeAsync(aCallback);
	return uiRequest;
}
}
}   // namespace f4m_1425738a0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573990
// BSPlatform::BSBethesdaPlatform::VerifyCodeAsync   bsbethesdaplatform.cpp:1164
namespace f4m_1425739a0 {
// The singleton base holds one byte of its own state (not used here).
template <class T, class Policy> struct BSTSingletonSDM
{
	char state;
};

struct BSTSingletonSDMOpStaticBuffer
{
};

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBNetAccountManager
	{
	public:
		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
	{
	public:
		virtual ~BSBethesdaPlatform();

		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;

		BSBNetAccountManager* AccountManager() const { return *(BSBNetAccountManager* const*)((const char*)this + 0xa0); }

		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	// src: PC_PDB_2019 0x1425739a0
	unsigned __int64 BSBethesdaPlatform::VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback)
	{
		unsigned __int64 requestID = (unsigned __int64)-1;
		if (bEnablePlatform && AccountManager())
			requestID = AccountManager()->VerifyCodeAsync(apOTPCode, aCallback);
		return requestID;
	}
}
}   // namespace f4m_1425739a0

// @f4 0x142573aa0
// BSPlatform::BSBethesdaPlatform::GetLegalDocumentsListAsync   bsbethesdaplatform.cpp:1214
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573ab0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573ab0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573ab0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync(void* apMgr, bool, Fn_t);

namespace BSPlatform {

struct SubMgr_142573ab0 {
    uint8_t dummy;
};

struct Platform_142573ab0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573ab0* pMgr;

    uint64_t GetLegalDocumentsListAsync(bool bArg, Fn_t cb);
};

// Forwards GetLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ab0
uint64_t Platform_142573ab0::GetLegalDocumentsListAsync(bool bArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync(pMgr, bArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573ab0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573bb0
// BSPlatform::BSBethesdaPlatform::GetUnacceptedLegalDocumentsListAsync   bsbethesdaplatform.cpp:1262
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573bc0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573bc0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573bc0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142573bc0 {
    uint8_t dummy;
};

struct Platform_142573bc0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573bc0* pMgr;

    uint64_t GetUnacceptedLegalDocumentsListAsync(Fn_t cb);
};

// Forwards GetUnacceptedLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573bc0
uint64_t Platform_142573bc0::GetUnacceptedLegalDocumentsListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573bc0
#pragma pop_macro("_VARIADIC_MAX")
