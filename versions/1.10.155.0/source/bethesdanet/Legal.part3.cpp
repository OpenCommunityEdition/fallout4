// @f4 0x142600df0
// ?ListLegalDocuments@Legal@bnet@@YA?AVAsyncOperationProxy@2@W4Language@2@AEBVDocumentFormat@12@W4Country@2@_NAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegal
#include "f4_common.h"

void operator delete(void*, void*) throw();

extern void* (*impl_Memory_s_allocator)(size_t size);

struct RequestTag {
    uint8_t unused;
};

struct Source {
    void* pVtable;
};

struct Handle {
    void* pSource;
    void* pReserved;
    void* pState;
    void* pCallback;

    Handle(Source* apSource);
    ~Handle();
};

struct JobBase {
    uint64_t m_field00;
    uint64_t m_field08;
    uint64_t m_field10;
    uint64_t m_field18;
    uint64_t m_field20;
    uint64_t m_field28;
    uint64_t m_field30;
    uint64_t m_field38;
    uint64_t m_field40;
    uint64_t m_field48;
    uint64_t m_field50;
    uint64_t m_field58;
    uint64_t m_field60;
    uint64_t m_field68;
    uint64_t m_field70;
    uint64_t m_field78;
    uint64_t m_field80;
    uint64_t m_field88;
    uint64_t m_field90;
    uint64_t m_field98;
    uint64_t m_fieldA0;
    uint64_t m_fieldA8;
    uint64_t m_fieldB0;
    uint64_t m_fieldB8;
    uint64_t m_fieldC0;
    uint64_t m_fieldC8;
    uint64_t m_fieldD0;
    uint64_t m_fieldD8;
    uint64_t m_fieldE0;
    uint64_t m_fieldE8;
    uint64_t m_fieldF0;
    uint64_t m_fieldF8;
    uint64_t m_field100;
    uint64_t m_field108;
    uint64_t m_field110;
    uint64_t m_field118;
};

namespace bnet_ListLegalDocumentsFlow_ctor {
    class ListLegalDocumentsFlow : public JobBase, public Source {
    public:
        static void* operator new(size_t, void* apMem) {
            return apMem;
        }

        ListLegalDocumentsFlow(
            const void* apTag,
            uint32_t auiPlatform,
            const char* apLocale,
            uint32_t auiVersion,
            bool abFlag,
            void* const& arpTargetSlot,
            void* apAuth);

        uint64_t m_flowField128;
        uint64_t m_flowField130;
        uint64_t m_flowField138;
        uint64_t m_flowField140;
        uint64_t m_flowField148;
        uint64_t m_flowField150;
        uint64_t m_flowField158;
        uint64_t m_flowField160;
        uint64_t m_flowField168;
        uint64_t m_flowField170;
    };
}

class JobRunner;
namespace impl_UniquePtrFactory_Create {
    struct JobPtr {
        void* pObj;
        void (*pDeleter)(void*);

        explicit JobPtr(bnet_ListLegalDocumentsFlow_ctor::ListLegalDocumentsFlow* apFlow);
        void Enqueue(::JobRunner& arRunner) const;
    };
}

class JobRunner {
public:
    virtual void Submit(const impl_UniquePtrFactory_Create::JobPtr& arJob);
};

inline void impl_UniquePtrFactory_Create::JobPtr::Enqueue(JobRunner& arRunner) const {
    arRunner.Submit(*this);
}

struct RuntimeBlock {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

struct BNetClient {
    uint64_t m_header0;
    uint64_t m_header8;
    JobRunner m_runner;
    uint64_t m_after18;
    RuntimeBlock m_blk0;
    RuntimeBlock m_blk1;
    RuntimeBlock m_blk2;
    RuntimeBlock m_blk3;
    RuntimeBlock m_blk4;
    RuntimeBlock m_blk5;
    RuntimeBlock m_blk6;
    RuntimeBlock m_blk7;
    RuntimeBlock m_blk8;
    RuntimeBlock m_blk9;
    RuntimeBlock m_blk10;
    RuntimeBlock m_blk11;
    RuntimeBlock m_blk12;
    uint64_t m_tail0;
    uint64_t m_tail1;
    uint64_t m_tail2;
    uint64_t m_tail3;
    uint64_t m_tail4;
    uint64_t m_tail5;
    uint64_t m_tail6;
    uint64_t m_tail7;
    uint64_t m_tail8;
    uint64_t m_tail9;
    void* pTargetSlot;
};

extern BNetClient* bnet_g_bnet;

Handle bnet_Legal_ListLegalDocuments(uint32_t auiPlatform, const char* apLocale, uint32_t auiVersion, bool abFlag, void* apAuth) {
    RequestTag kTag;
    void* pTargetSlot = &bnet_g_bnet->pTargetSlot;
    void* pMem = impl_Memory_s_allocator(sizeof(bnet_ListLegalDocumentsFlow_ctor::ListLegalDocumentsFlow));
    bnet_ListLegalDocumentsFlow_ctor::ListLegalDocumentsFlow* pFlow =
        new (pMem) bnet_ListLegalDocumentsFlow_ctor::ListLegalDocumentsFlow(&kTag, auiPlatform, apLocale, auiVersion, abFlag, pTargetSlot, apAuth);
    BNetClient* pClient = bnet_g_bnet;
    impl_UniquePtrFactory_Create::JobPtr(pFlow).Enqueue(pClient->m_runner);
    return Handle(pFlow);
}
