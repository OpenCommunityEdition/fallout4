#include "f4_common.h"
#include <vector>

// @f4 0x14267d4f0
// ??$AddHeader@AEAPEB_WAEAPEBD@BaseHttpRequest@bnet@@QEAAXAEAPEB_WAEAPEBD@Z
namespace f4m_14267d500 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const char* src) throw(...);
    size_t impl_StringUtil_CodePointLength(const char* s) throw(...);
    void impl_FixedWString_Set(void* dst, const char* src, size_t len) throw(...);
}

struct BNetBuf_14267d500 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_14267d500() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_14267d500() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_14267d500 {
    BNetBuf_14267d500 s0;
    BNetBuf_14267d500 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_14267d500 {
    Entry2040_14267d500* end;
    Entry2040_14267d500* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_14267d500* Back() {
        Entry2040_14267d500* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_14267d500*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_14267d500 {
    uint8_t pad00[0x1198];
    Ring_14267d500 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_14267d500(Container_14267d500* self, const char* const* pKey, const char* const* pVal) {
    {
        Entry2040_14267d500 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    Entry2040_14267d500* b1 = self->ring.Back();
    const char* k = *pKey;
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    detail_FixedString_Append(&b1->s0, k);

    Entry2040_14267d500* b2 = self->ring.Back();
    const char* v = *pVal;
    size_t len = impl_StringUtil_CodePointLength(v);
    impl_FixedWString_Set(&b2->s1, v, len + 1);
}
}   // namespace f4m_14267d500

// @f4 0x14267d650
// ??$AddHeader@AEAPEB_WPEBD@BaseHttpRequest@bnet@@QEAAXAEAPEB_W$$QEAPEBD@Z
namespace f4m_14267d660 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const char* src) throw(...);
    size_t impl_StringUtil_CodePointLength(const char* s) throw(...);
    void impl_FixedWString_Set(void* dst, const char* src, size_t len) throw(...);
}

struct BNetBuf_14267d660 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_14267d660() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_14267d660() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_14267d660 {
    BNetBuf_14267d660 s0;
    BNetBuf_14267d660 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_14267d660 {
    Entry2040_14267d660* end;
    Entry2040_14267d660* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_14267d660* Back() {
        Entry2040_14267d660* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_14267d660*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_14267d660 {
    uint8_t pad00[0x1198];
    Ring_14267d660 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_14267d660(Container_14267d660* self, const char* const* pKey, const char* const* pVal) {
    {
        Entry2040_14267d660 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    Entry2040_14267d660* b1 = self->ring.Back();
    const char* k = *pKey;
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    detail_FixedString_Append(&b1->s0, k);

    Entry2040_14267d660* b2 = self->ring.Back();
    const char* v = *pVal;
    size_t len = impl_StringUtil_CodePointLength(v);
    impl_FixedWString_Set(&b2->s1, v, len + 1);
}
}   // namespace f4m_14267d660

// @f4 0x14267d7b0
// ??$AddHeader@AEAPEB_WPEB_W@BaseHttpRequest@bnet@@QEAAXAEAPEB_W$$QEAPEB_W@Z
namespace f4m_14267d7c0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const void* src) throw(...);
    void detail_FixedString_Append_2(void* dst, const void* src) throw(...);
}

struct BNetBuf_14267d7c0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_14267d7c0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_14267d7c0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_14267d7c0 {
    BNetBuf_14267d7c0 s0;
    BNetBuf_14267d7c0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_14267d7c0 {
    Entry2040_14267d7c0* end;
    Entry2040_14267d7c0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_14267d7c0* Back() {
        Entry2040_14267d7c0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_14267d7c0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_14267d7c0 {
    uint8_t pad00[0x1198];
    Ring_14267d7c0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_14267d7c0(Container_14267d7c0* self, const void* const* pKey, const void* const* pVal) {
    {
        Entry2040_14267d7c0 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    BNetBuf_14267d7c0* s0 = &self->ring.Back()->s0;
    const void* k = *pKey;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    detail_FixedString_Append(s0, k);

    Entry2040_14267d7c0* e = self->ring.Back();
    const void* v = *pVal;
    BNetBuf_14267d7c0* s1 = &e->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    detail_FixedString_Append_2(s1, v);
}
}   // namespace f4m_14267d7c0

// @f4 0x14267ea20
// ?AddServiceToken@BaseHttpRequest@bnet@@QEAAXW4BNetServer@2@@Z
namespace f4m_14267ea30 {
extern "C" {
extern int DAT_1438bb3c0;
extern int DAT_1438bb3c8;

void* bnet_GlobalInfo_GetProduct(void* source);
void bnet_Product_ctor(uint8_t* destination, void* source);
void bnet_BaseHttpRequest_AddHeader(void* owner, void* info, void** data);
}

struct LocalData_14267ea30
{
    uint8_t unk00[0x1b8];     
    uint64_t countA;          
    void* dataA;              
    uint8_t unk1c8[0x280];    
    uint64_t countB;          
    void* dataB;              
    uint8_t unk458[0x1e8];    
};

struct Owner_14267ea30
{
    uint8_t unk00[0x215c0];   
    void* source;             
};

void bnet_BaseHttpRequest_AddServiceToken(Owner_14267ea30* owner, int tag)
{
    LocalData_14267ea30 local;
    bnet_Product_ctor(local.unk00, bnet_GlobalInfo_GetProduct(owner->source));

    switch (tag)
    {
    case 0x10:
        if (local.countA != 0)
        {
            void* data = &local.dataA;
            bnet_BaseHttpRequest_AddHeader(owner, &DAT_1438bb3c8, &data);
        }
        break;
    case 0x12:
        if (local.countB > 0)
        {
            void* data = &local.dataB;
            bnet_BaseHttpRequest_AddHeader(owner, &DAT_1438bb3c0, &data);
        }
        break;
    }
}
}   // namespace f4m_14267ea30

// @f4 0x14267f240
// ?FullEndpointPath@BaseHttpRequest@bnet@@KA?AV?$NetString@$0HNA@$00$00@2@PEBVIHttpConnectionProvider@2@W4BNetServer@2@PEBD@Z
namespace f4m_14267f250 {
extern void (*DAT_1465a34c0)(void*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern void bnet_Logger_Log(int, const char*, ...);
extern size_t impl_StringUtil_CodePointLength(const char*);
extern size_t impl_StringUtil_CodePointLength_2(const wchar_t*);

namespace bnet {
class FixedWideString;
extern void detail_FixedString_Append_3(FixedWideString*, const wchar_t*, size_t);
extern void impl_FixedWString_Set_2(FixedWideString*, const char*, size_t);
extern void std_vector_op_assign(FixedWideString*, const FixedWideString&);
template<class T> class HeapAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef HeapAllocator<U> other; };
    HeapAllocator() {}
    template<class U> HeapAllocator(const HeapAllocator<U>&) {}
    T* allocate(size_t count);
    void deallocate(T* memory, size_t) { DAT_1465a34c0(memory); }
};
class FixedWideString {
    std::vector<wchar_t, HeapAllocator<wchar_t> > heap;
public:
    size_t length;
    wchar_t buffer[2000];
    bool hasHeapStorage() const { return heap.capacity() > 0; }
    const wchar_t* data() const { return hasHeapStorage() ? heap.data() : buffer; }
    FixedWideString(const wchar_t* text) : length(0) {
        buffer[0] = 0;
        heap.clear();
        if (!text) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
            return;
        }
        detail_FixedString_Append_3(this, text, impl_StringUtil_CodePointLength_2(text));
    }
    FixedWideString(const char* text) : length(0) {
        buffer[0] = 0;
        heap.clear();
        impl_FixedWString_Set_2(this, text, impl_StringUtil_CodePointLength(text) + 1);
    }
    FixedWideString(const FixedWideString& rhs) : length(0) {
        buffer[0] = 0;
        heap.clear();
        if (rhs.hasHeapStorage()) {
            std_vector_op_assign(this, rhs);
            length = rhs.length;
        } else {
            detail_FixedString_Append_3(this, rhs.buffer, rhs.length);
        }
    }
    void append(const FixedWideString& rhs) { detail_FixedString_Append_3(this, rhs.data(), rhs.length); }
};
struct ContentLocation {
    char metadata[0x120];
    FixedWideString root;
};
class ContentProvider {
public:
    virtual ~ContentProvider();
    virtual unsigned count() const = 0;
    virtual const ContentLocation& location(unsigned index) const = 0;
};
}
bnet::FixedWideString bnet_BaseHttpRequest_FullEndpointPath(const bnet::ContentProvider* provider, unsigned index, const char* name) {
    if (provider) {
        bnet::FixedWideString path(provider->location(index).root.data());
        path.append(bnet::FixedWideString(name));
        return path;
    }
    return bnet::FixedWideString(name);
}
}   // namespace f4m_14267f250
