#include "f4_common.h"
#include <string.h>

// @f4 0x1426d5bf0
// ??$AddHeader@AEAY09$$CB_WAEAY07$$CB_W@BaseHttpRequest@bnet@@QEAAXAEAY09$$CB_WAEAY07$$CB_W@Z
namespace f4m_1426d5c00 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const void* src) throw(...);
    void detail_FixedString_Append_2(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426d5c00 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426d5c00() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426d5c00() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426d5c00 {
    BNetBuf_1426d5c00 s0;
    BNetBuf_1426d5c00 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426d5c00 {
    Entry2040_1426d5c00* end;
    Entry2040_1426d5c00* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426d5c00* Back() {
        Entry2040_1426d5c00* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426d5c00*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426d5c00 {
    uint8_t pad00[0x1198];
    Ring_1426d5c00 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426d5c00(Container_1426d5c00* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426d5c00 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    BNetBuf_1426d5c00* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    detail_FixedString_Append(s0, pKey);

    BNetBuf_1426d5c00* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    detail_FixedString_Append_2(s1, pVal);
}
}   // namespace f4m_1426d5c00

// @f4 0x1426d5d50
// ??$AddHeader@AEAY0O@$$CB_WAEAY0BA@$$CB_W@BaseHttpRequest@bnet@@QEAAXAEAY0O@$$CB_WAEAY0BA@$$CB_W@Z
namespace f4m_1426d5d60 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const void* src) throw(...);
    void detail_FixedString_Append_2(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426d5d60 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426d5d60() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426d5d60() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426d5d60 {
    BNetBuf_1426d5d60 s0;
    BNetBuf_1426d5d60 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426d5d60 {
    Entry2040_1426d5d60* end;
    Entry2040_1426d5d60* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426d5d60* Back() {
        Entry2040_1426d5d60* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426d5d60*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426d5d60 {
    uint8_t pad00[0x1198];
    Ring_1426d5d60 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426d5d60(Container_1426d5d60* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426d5d60 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    BNetBuf_1426d5d60* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    detail_FixedString_Append(s0, pKey);

    BNetBuf_1426d5d60* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    detail_FixedString_Append_2(s1, pVal);
}
}   // namespace f4m_1426d5d60

// @f4 0x1426d5eb0
// ??$AddHeader@AEAY0P@$$CB_WAEAY06$$CB_W@BaseHttpRequest@bnet@@QEAAXAEAY0P@$$CB_WAEAY06$$CB_W@Z
namespace f4m_1426d5ec0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const void* src) throw(...);
    void detail_FixedString_Append_2(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426d5ec0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426d5ec0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426d5ec0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426d5ec0 {
    BNetBuf_1426d5ec0 s0;
    BNetBuf_1426d5ec0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426d5ec0 {
    Entry2040_1426d5ec0* end;
    Entry2040_1426d5ec0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426d5ec0* Back() {
        Entry2040_1426d5ec0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426d5ec0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426d5ec0 {
    uint8_t pad00[0x1198];
    Ring_1426d5ec0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426d5ec0(Container_1426d5ec0* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426d5ec0 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    BNetBuf_1426d5ec0* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    detail_FixedString_Append(s0, pKey);

    BNetBuf_1426d5ec0* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    detail_FixedString_Append_2(s1, pVal);
}
}   // namespace f4m_1426d5ec0
