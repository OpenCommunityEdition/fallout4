#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>

// @f4 0x141a144c0
// hkbInternal::hks::netTransportTCPIP::Send   nettransportmscommon.cpp:90
namespace f4m_141a144d0 {
extern "C" unsigned long (__stdcall* imp_htonl)(unsigned long hostlong);   // __imp_htonl
extern "C" int (__stdcall* imp_send)(uintptr_t s, const char* buf, int len, int flags);   // __imp_send

namespace hkbInternal { namespace hks {
inline uint64_t htonll(uint64_t v) {
    union { uint64_t u64; uint32_t u32[2]; } x;
    x.u64 = v;
    uint32_t lo = x.u32[0];
    x.u32[0] = imp_htonl(static_cast<uint32_t>(x.u64 >> 32));
    x.u32[1] = imp_htonl(lo);
    return x.u64;
}
class netTransport {
public:
    virtual ~netTransport();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int Error();
    virtual int Send(size_t len, const char* data);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class netTransportTCPIP : public netTransport {
public:
    struct Header {
        char magic[8];
        uint64_t size;
    };
    virtual int Send(size_t len, const char* data);
    uintptr_t m_sock;   // 30
    int m_port;         // 38
    int m_errorCode;    // 3c
};
}}

using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a144d0
int netTransportTCPIP::Send(size_t len, const char* data) {
    Header header;
    header.size = htonll(static_cast<uint32_t>(len));
    memset(header.magic, 'l', sizeof(header.magic));
    if (imp_send(m_sock, reinterpret_cast<const char*>(&header), sizeof(header), 0) != sizeof(header))
        return Error();
    unsigned int sent = 0;
    int r = 0;
    do {
        if (sent >= len)
            break;
        r = imp_send(m_sock, data + sent, static_cast<int>(len - sent), 0);
        sent += r;
    } while (r >= 0);
    if (r < 0 || sent != len)
        return Error();
    return 0;
}
}   // namespace f4m_141a144d0
