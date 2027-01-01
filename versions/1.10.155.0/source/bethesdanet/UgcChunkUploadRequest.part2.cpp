#include "f4_common.h"
#include <emmintrin.h>
#include <stdlib.h>

// @f4 0x1426982b0
// ??$AddHeader@AEAY0M@$$CB_WV?$NetString@$0PNA@$00$00@bnet@@@BaseHttpRequest@bnet@@QEAAXAEAY0M@$$CB_W$$QEAV?$NetString@$0PNA@$00$00@1@@Z
namespace f4m_1426982c0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const void* src) throw(...);
    void detail_FixedString_op_assign(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426982c0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426982c0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426982c0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426982c0 {
    BNetBuf_1426982c0 s0;
    BNetBuf_1426982c0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426982c0 {
    Entry2040_1426982c0* end;
    Entry2040_1426982c0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426982c0* Back() {
        Entry2040_1426982c0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426982c0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426982c0 {
    uint8_t pad00[0x1198];
    Ring_1426982c0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426982c0(Container_1426982c0* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426982c0 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    Entry2040_1426982c0* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    detail_FixedString_Append(&b1->s0, pKey);

    Entry2040_1426982c0* b2 = self->ring.Back();
    detail_FixedString_op_assign(&b2->s1, pVal);
}
}   // namespace f4m_1426982c0

// @f4 0x142698400
// ??$AddHeader@AEAY0P@$$CB_WV?$NetString@$0PNA@$00$00@bnet@@@BaseHttpRequest@bnet@@QEAAXAEAY0P@$$CB_W$$QEAV?$NetString@$0PNA@$00$00@1@@Z
namespace f4m_142698410 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const void* src) throw(...);
    void detail_FixedString_op_assign(void* dst, const void* src) throw(...);
}

struct BNetBuf_142698410 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_142698410() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_142698410() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_142698410 {
    BNetBuf_142698410 s0;
    BNetBuf_142698410 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_142698410 {
    Entry2040_142698410* end;
    Entry2040_142698410* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_142698410* Back() {
        Entry2040_142698410* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_142698410*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_142698410 {
    uint8_t pad00[0x1198];
    Ring_142698410 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_142698410(Container_142698410* self, const void* pKey, const void* pVal) {
    {
        Entry2040_142698410 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    Entry2040_142698410* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    detail_FixedString_Append(&b1->s0, pKey);

    Entry2040_142698410* b2 = self->ring.Back();
    detail_FixedString_op_assign(&b2->s1, pVal);
}
}   // namespace f4m_142698410

// @f4 0x142698570
// ??0UgcChunkUploadRequest@bnet@@QEAA@AEBVInternalUser@1@AEBVGlobalInfo@1@PEBD_K3PEBE3AEBV?$Callback@_KVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142698580 {
struct CbBase_142697a10;
struct Container_142698410;
struct Container_1426982c0;

void AppendKV_142698410(Container_142698410* apContainer, const void* apKey, const void* apValue);
void AppendKV_1426982c0(Container_1426982c0* apContainer, const void* apKey, const void* apValue);

extern const void* bnet_UgcChunkUploadRequest_ENDPOINT;
extern const char DAT_14306af28[];
extern const char DAT_14306aea8[];
extern const char DAT_14306af50[];
extern const char DAT_14306af70[];
extern const char DAT_14306af80[];
extern void (*DAT_1465a34c0)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    // A pointer to heap text and its length, also addressable as one 128-bit value.
    union TextSpan
    {
        struct
        {
            char* m_data;
            uint64_t m_length;
        };
        __m128i m_bits;
    };

    // A string that formats into a stack buffer and only allocates when the text does not fit.
    class StackString
    {
    public:
        StackString()
        {
            m_text.m_data = 0;
            m_capacity = 0;
            m_reserved = 0;
            m_flags = 0;
            m_text.m_length = 0;
        }

        ~StackString()
        {
            if (m_text.m_data)
            {
                DAT_1465a34c0(m_text.m_data);
                m_text.m_bits = _mm_setzero_si128();
                m_capacity = 0;
            }
        }

        TextSpan m_text;
        uint64_t m_capacity;
        uint64_t m_reserved;
        uint16_t m_flags;
        char m_buffer[0x1f98];
    };

    void detail_FixedString_format(StackString* apResult, const char* apFormat, uint64_t auiValue);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase_142697a10& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddUserToken(const void* apBody);
        void bnet_BaseHttpRequest_AddContentType(const char* apContentType);
        void bnet_BaseHttpRequest_AddHeader(const char* apName, const uint64_t* apValue);

        uint8_t m_requestState[0x22660];
    };

    class UgcChunkUploadRequest : public HttpRequest<Callback<unsigned __int64, HttpResponseInfo> >
    {
    public:
        UgcChunkUploadRequest(const void* apBody, const void* apUrl, uint64_t auiContentLength, uint64_t auiChunkIndex,
                              uint64_t auiUploadId, void* apCompletion, void* apCompletionContext,
                              const CbBase_142697a10& arCallback);
        virtual ~UgcChunkUploadRequest();

        void* m_completion;
        void* m_completionContext;
    };
}

// Builds the chunk upload request: binary body, content length and the two query values naming the upload and chunk.
bnet::UgcChunkUploadRequest::UgcChunkUploadRequest(const void* apBody, const void* apUrl, uint64_t auiContentLength,
                                                   uint64_t auiChunkIndex, uint64_t auiUploadId, void* apCompletion,
                                                   void* apCompletionContext, const CbBase_142697a10& arCallback)
    : HttpRequest<Callback<unsigned __int64, HttpResponseInfo> >(6, apUrl, bnet_UgcChunkUploadRequest_ENDPOINT, 1, arCallback, true),
      m_completion(apCompletion),
      m_completionContext(apCompletionContext)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(apBody);
    bnet_BaseHttpRequest_AddContentType("application/octet-stream");
    bnet_BaseHttpRequest_AddHeader(DAT_14306af28, &auiContentLength);

    StackString uploadId;
    detail_FixedString_format(&uploadId, DAT_14306aea8, auiUploadId);
    AppendKV_142698410(reinterpret_cast<Container_142698410*>(this), DAT_14306af50, &uploadId);

    StackString chunkIndex;
    detail_FixedString_format(&chunkIndex, DAT_14306af70, auiChunkIndex);
    AppendKV_1426982c0(reinterpret_cast<Container_1426982c0*>(this), DAT_14306af80, &chunkIndex);
}
}   // namespace f4m_142698580
