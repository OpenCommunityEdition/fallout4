#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <new>

// @f4 0x14264c2d0
// ??$New@VSessionRefreshRequest@bnet@@PEBDAEBVGlobalInfo@2@PEBDW4Platform@2@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVSessionRefreshRequest@2@$$QEAPEBDAEBV
namespace f4m_14264c2e0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1426b9a80 { public: _FUN_1426b9a80(void*,void*,void*,int,void*); };
_FUN_1426b9a80* impl_Memory_New(void* const& first,void* second,void* const& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22670)) _FUN_1426b9a80(first,second,third,fourth,fifth);
}
}   // namespace f4m_14264c2e0

// @f4 0x14264c360
// ??$New@VSessionResumeRequest@bnet@@PEBDAEBVGlobalInfo@2@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVSessionResumeRequest@2@$$QEAPEBDAEBVGlobalInfo@2@AEBV?$
namespace f4m_14264c370 {
// src: reasoned name, twin of CreateSessionResumeTokenRequest (0x1426bda70); the constructed object's vtable is
// ??_7SessionResumeRequest@bnet@@6B@ (path "/login/token-login").
// Allocates a Bethesda.net session-resume request (0x22670 bytes) with the bnet allocation hook and constructs it.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace bnet_SessionResumeRequest_ctor
    {
        // bnet::SessionResumeRequest; its constructor is unnamed in the symbol map.
        struct SessionResumeRequest
        {
            SessionResumeRequest(void* apSession, void* apToken, void* apCallback);
            char data[0x22670];
        };
    }
    using bnet_SessionResumeRequest_ctor::SessionResumeRequest;
}

bnet::SessionResumeRequest* CreateSessionResumeRequest(void* const* apSession, void* apToken, void* apCallback)
{
    return new (impl_Memory_s_allocator(sizeof(bnet::SessionResumeRequest)))
        bnet::SessionResumeRequest(*apSession, apToken, apCallback);
}
}   // namespace f4m_14264c370

// @f4 0x14264c420
// ?Refresh@Session@bnet@@YA?AVAsyncOperationProxy@2@AEBVInternalUser@2@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_14264c430 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}

        struct Settings* bnet_GlobalInfo_GetProduct();
    };

    struct Settings
    {
        char header[0x1f8];
        char options[1];
    };

    int bnet_GetCurrentPlatform();

    struct Session
    {
        char header[0x578];
        const char* pName;
        char pad580[8];
        const char* pNameEnd;
        char pad590[8];
        char acNameBuffer[1];

        const char* GetName() const
        {
            const char* pResult = pName;
            if (pNameEnd == pResult)
                pResult = acNameBuffer;
            return pResult;
        }
    };

    namespace bnet_SessionRefreshRequest_ctor
    {
        struct Job
        {
            Job(const char* apName, const Tag& arTag, char* apOptions, int aiValue, const void* apArg);

            static __forceinline Job* Create(Session* apSession, const Tag& arTag, char* apOptions, int aiValue, const void* apArg)
            {
                const char* pName = apSession->GetName();
                return new (impl_Memory_s_allocator(sizeof(Job))) Job(pName, arTag, apOptions, aiValue, apArg);
            }

            char data[0x22670];
        };
    }
    using bnet_SessionRefreshRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Session_Refresh(Session* apSession, const void* apArg)
{
    Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(Job::Create(apSession, kTag, kTag.bnet_GlobalInfo_GetProduct()->options,
        bnet_GetCurrentPlatform(), apArg)));
}
}
}   // namespace f4m_14264c430

// @f4 0x14264c510
// ?Resume@Session@bnet@@YA?AVAsyncOperationProxy@2@AEBVInternalUser@2@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_14264c520 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session
    {
        char header[0x15e0];
        const char* pName;
        char pad15e8[8];
        const char* pNameEnd;
        char pad15f8[8];
        char acNameBuffer[1];

        const char* GetName() const
        {
            const char* pResult = pName;
            if (pNameEnd == pResult)
                pResult = acNameBuffer;
            return pResult;
        }
    };

    namespace bnet_SessionResumeRequest_ctor
    {
        struct Job
        {
            Job(const char* apName, const Tag& arTag, const void* apArg);

            static __forceinline Job* Create(Session* apSession, const Tag& arTag, const void* apArg)
            {
                const char* pName = apSession->GetName();
                return new (impl_Memory_s_allocator(sizeof(Job))) Job(pName, arTag, apArg);
            }

            char data[0x22670];
        };
    }
    using bnet_SessionResumeRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Session_Resume(Session* apSession, const void* apArg)
{
    Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(Job::Create(apSession, kTag, apArg)));
}
}
}   // namespace f4m_14264c520

// @f4 0x14264c600
// ?SessionAuthTypeStringToEnum@bnet@@YA?AV?$Optional@W4SessionAuthType@bnet@@$00@1@PEBD@Z
namespace f4m_14264c610 {
int impl_StringUtil_AsciiCaseCompare(const char* name, const char* candidate);

namespace bnet
{
    // enumerator names are reasoned from the strings; the PDB has only the enum name
    enum SessionAuthType
    {
        SessionAuthType_Basic = 0,
        SessionAuthType_Anonymous = 1,
        SessionAuthType_LegalDocs = 2
    };

    struct NullOptT {};

    // class and method names from PDB 1.10.155 symbols
    namespace detail
    {
        template <class T>
        class Optional
        {
        public:
            Optional(NullOptT) : hasData(false) {}
            Optional(const T& a_value) : hasData(true) { new (&data) T(a_value); }  // Q14: placement new gives the flag-then-value store order
            ~Optional() { DestroyData(); }
            bool HasData() const { return hasData; }

        private:
            void DestroyData() { hasData = false; }

            T data;
            bool hasData;
        };
    }

    template <class T, int N>
    class Optional : public detail::Optional<T>
    {
    public:
        Optional(NullOptT a_null) : detail::Optional<T>(a_null) {}
        Optional(const T& a_value) : detail::Optional<T>(a_value) {}
    };

    Optional<SessionAuthType, 1> SessionAuthTypeStringToEnum(const char* name);
}

// src: PDB 1.10.155 symbol bnet::SessionAuthTypeStringToEnum
bnet::Optional<bnet::SessionAuthType, 1> bnet::SessionAuthTypeStringToEnum(const char* name)
{
    if (impl_StringUtil_AsciiCaseCompare(name, "basic") == 0)
        return SessionAuthType_Basic;
    if (impl_StringUtil_AsciiCaseCompare(name, "anonymous") == 0 || impl_StringUtil_AsciiCaseCompare(name, "anonymous-account") == 0)
        return SessionAuthType_Anonymous;
    if (impl_StringUtil_AsciiCaseCompare(name, "legal documents") == 0 || impl_StringUtil_AsciiCaseCompare(name, "legal-docs") == 0)
        return SessionAuthType_LegalDocs;
    return NullOptT();
}
}   // namespace f4m_14264c610
