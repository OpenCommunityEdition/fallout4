#include "f4_common.h"
#include <new>
#include <memory>

// @f4 0x142613dd0
// ??$New@VListMessagesRequest@CMS@bnet@@VGlobalInfo@3@W4Platform@3@AEAW4ProductId@23@AEAW4TypeId@23@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@
namespace f4m_142613de0 {
class CmsListMessagesRequest {
public:
    CmsListMessagesRequest(void *, int, int, int, void *);
};
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and CmsListMessagesRequest constructor
CmsListMessagesRequest* CreateCmsListMessagesRequest(void * first, int const& second, int const& third, int const& fourth, void * fifth) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) CmsListMessagesRequest(first, second, third, fourth, fifth);
}
}   // namespace f4m_142613de0

// @f4 0x142613e90
// ?ListMessages@CMS@bnet@@YA?AVAsyncOperationProxy@2@W4ProductId@12@W4TypeId@12@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bne
namespace f4m_142613ea0 {
// src: reasoned CmsListMessagesRequest wrapper 0x142613ea0
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

class CmsListMessagesRequest
{
public:
    CmsListMessagesRequest(void* a_tag, int a_product, int a_type, int a_count, void* a_callback);
};

struct MemoryFiveArgs_1425e0000
{
    template <class T, class A, class B, class C, class D, class E>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth, E a_fifth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth, a_fifth);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

int bnet_GetCurrentPlatform();
RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_CMS_ListMessages(int a_type, int a_count, void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    int product = bnet_GetCurrentPlatform();
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(MemoryFiveArgs_1425e0000::PlacementNew<CmsListMessagesRequest, void*, int, int, int, void*>(impl_Memory_s_allocator(0x22668), &tag, product, a_type, a_count, a_callback)));
}
}   // namespace f4m_142613ea0
