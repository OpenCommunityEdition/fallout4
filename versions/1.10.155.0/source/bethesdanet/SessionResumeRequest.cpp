#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b9eb0
// ??0SessionResumeRequest@bnet@@QEAA@PEBDAEBVGlobalInfo@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426b9ec0 {
extern unsigned char DAT_143059e48[];
extern unsigned char DAT_14306a8f8[];
extern unsigned char DAT_14306f028[];
extern unsigned char DAT_14306f0c8[];
void impl_JsonBuilder_AddKeyValue(__int64, __int64, __int64);
__int64 bnet_GlobalInfo_GetProduct(__int64);
void impl_JsonBuilder_ObjectBegin(__int64);
void impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBEAMKey(__int64);
void bnet_BaseHttpRequest_AddPlatform(__int64);
void bnet_SessionTokenRequest_ctor(__int64, __int64, __int64);

struct M0_1426b9ec0_FUN_1426b9c00 { __int64 d[1]; M0_1426b9ec0_FUN_1426b9c00(__int64 p0, __int64 p1) { bnet_SessionTokenRequest_ctor((__int64)this, p0, p1); } ~M0_1426b9ec0_FUN_1426b9c00(); };
struct C_1426b9ec0 {
    M0_1426b9ec0_FUN_1426b9c00 m0;
    C_1426b9ec0(__int64 value, __int64 value2);
};
C_1426b9ec0::C_1426b9ec0(__int64 value, __int64 value2)
    : m0(value2, (__int64)DAT_14306f028)
{
    __int64 self = (__int64)this;
    __int64 value5;
    *(__int64*)self = (__int64)DAT_14306f0c8;
    bnet_BaseHttpRequest_AddBEAMKey(self);
    bnet_BaseHttpRequest_AddPlatform(self);
    __int64 value3 = self + 136664;
    impl_JsonBuilder_ObjectBegin(value3);
    __int64 value4 = self + 136664;
    impl_JsonBuilder_AddKeyValue(value4, (__int64)DAT_143059e48, value);
    __int64 ptr = bnet_GlobalInfo_GetProduct(value2);
    __int64 ptr2 = ptr + 504;
    if (ptr2 != 0) {
        if (*(unsigned char*)ptr2 != 0) {
            value5 = self + 136664;
            impl_JsonBuilder_AddKeyValue(value5, (__int64)DAT_14306a8f8, ptr2);
        }
    }
    __int64 value6 = self + 136664;
    impl_JsonBuilder_ObjectEnd(value6);
}
}   // namespace f4m_1426b9ec0

// @f4 0x1426b9f80
// ??1SessionResumeRequest@bnet@@UEAA@XZ
namespace f4m_1426b9f90 {
struct Member_1426b9f90 {
    ~Member_1426b9f90();   // 0x14260c2a0
};

struct Base_1426b9f90 {
    virtual ~Base_1426b9f90();   // 0x14260c030
};

struct HttpRequest_1426b9f90 : public Base_1426b9f90 {
    char unk08[0x215d0];
    Member_1426b9f90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9f90();
};

// src: PDB 1.10.155
HttpRequest_1426b9f90::~HttpRequest_1426b9f90() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9f90

// @f4 0x1426b9fe0
// ??_GSessionResumeRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426b9ff0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426b9ff0 {
    ~Member_1426b9ff0();   // 0x14260c2a0
};

struct Base_1426b9ff0 {
    virtual ~Base_1426b9ff0();   // 0x14260c030
};

struct HttpRequest_1426b9ff0 : public Base_1426b9ff0 {
    char unk08[0x215d0];
    Member_1426b9ff0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9ff0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9ff0(HttpRequest_1426b9ff0* p, unsigned int flags) {
    p->HttpRequest_1426b9ff0::~HttpRequest_1426b9ff0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426b9ff0
