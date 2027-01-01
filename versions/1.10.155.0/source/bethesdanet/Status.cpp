#include "f4_common.h"
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>

// @f4 0x142613fb0
// ??$Create@VGetExtServerStatusRequest@Status@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGetExtServerStatusRequest@Status@bnet@@@2@PEAVGetExtServerStatusRequest@Status@2@@Z
namespace f4m_142613fc0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_142613fc0

// @f4 0x142613ff0
// ??$Delete@VGetExtServerStatusRequest@Status@bnet@@@Memory@_impl@bnet@@SAXPEAVGetExtServerStatusRequest@Status@2@@Z
namespace f4m_142614000 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142614000

// @f4 0x142614020
// ??$Deleter@VGetExtServerStatusRequest@Status@bnet@@@Memory@_impl@bnet@@SAXPEAVGetExtServerStatusRequest@Status@2@@Z
namespace f4m_142614030 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142614030

// @f4 0x142614050
// ??$New@VGetExtServerStatusRequest@Status@bnet@@VGlobalInfo@3@AEAW4ProductId@23@AEBV?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Memory@_impl@bnet@@SAPEAVG
namespace f4m_142614060 {
// src: RTTI (the constructor stores the bnet::Status::GetExtServerStatusRequest vftable); reasoned factory name
// bnet::CreateGetExtServerStatusRequest. Allocates the request job (0x22668 bytes) from the bnet allocation hook and
// constructs it. The constructor is unnamed in the symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace Status_GetExtServerStatusRequest_ctor
    {
        // bnet::Status::GetExtServerStatusRequest
        struct Request
        {
            Request(void* apSession, unsigned int auiId, void* apCallback);

            char data[0x22668];
        };
    }
    using Status_GetExtServerStatusRequest_ctor::Request;

    Request* CreateGetExtServerStatusRequest(void* apSession, const unsigned int& arId, void* apCallback)
    {
        return new (impl_Memory_s_allocator(sizeof(Request))) Request(apSession, arId, apCallback);
    }
}
}   // namespace f4m_142614060

// @f4 0x142614150
// ??1?$UniquePtr@VGetExtServerStatusRequest@Status@bnet@@@bnet@@QEAA@XZ
namespace f4m_142614160 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142614160

// @f4 0x1426141a0
// ?GetExtServerStatus@Status@bnet@@YA?AVAsyncOperationProxy@2@W4ProductId@12@AEBV?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426141b0 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace Status_GetExtServerStatusRequest_ctor
    {
        struct Request
        {
            Request(Tag akTag, int aiType, const void* apData);

            char data[0x22668];
        };
    }
    using Status_GetExtServerStatusRequest_ctor::Request;

    namespace impl_UniquePtrFactory_Create
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using impl_UniquePtrFactory_Create::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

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
AsyncOperationProxy bnet_Status_GetExtServerStatus(int aiType, const void* apData)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (impl_Memory_s_allocator(sizeof(Request))) Request(Tag(), aiType, apData))));
}
}
}   // namespace f4m_1426141b0

// @f4 0x1426142b0
// ?StatusEntryValueStringToEnum@Status@bnet@@YA?AV?$Optional@W4Value@StatusEntry@ExtServerStatusResult@Status@bnet@@$00@2@PEBD@Z
namespace f4m_1426142c0 {
extern "C" int impl_StringUtil_AsciiCaseCompare(const char*, const char*);

extern const char DAT_142d15058[];

struct Optional {
    int value;
    uint8_t hasValue;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* bnet_Status_StatusEntryValueStringToEnum(void* self, const char* ref)
{
    Optional* result = (Optional*)self;
    Scratch s;
    s.v = 0;
    int cmp;

    cmp = impl_StringUtil_AsciiCaseCompare(ref, DAT_142d15058);
    if (cmp == 0) {
        result->hasValue = 1;
        int v = cmp;
        (&result->value)[0] = v;
        return result;
    }

    cmp = impl_StringUtil_AsciiCaseCompare(ref, "Down");
    if (cmp == 0) {
        result->hasValue = 1;
        int v = 1;
        (&result->value)[0] = v;
        return result;
    }

    cmp = impl_StringUtil_AsciiCaseCompare(ref, "Unknown");
    if (cmp == 0) {
        result->hasValue = 1;
        int v = 2;
        (&result->value)[0] = v;
        return result;
    }

    result->hasValue = 0;
    return result;
}
}   // namespace f4m_1426142c0

// @f4 0x142614390
// ?reset@?$UniquePtr@VGetExtServerStatusRequest@Status@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426143a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426143a0
