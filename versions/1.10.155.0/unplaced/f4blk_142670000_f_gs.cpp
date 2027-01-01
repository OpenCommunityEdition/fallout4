#include "f4_common.h"
#include <vector>


// 1.10.163: 0x14267f5a0
namespace f4m_14267f5a0 {
namespace bnet {
// src: RTTI ".?AVIHttpConnectionProvider@bnet@@"; slot names are reasoned.
struct IHttpConnectionProvider {
    virtual bool CanConnect(uint32_t id) = 0;
    virtual void* Connect(uint32_t argument, uint32_t id) = 0;
};
}

// Wide string with 0x80 characters of inline storage; the heap vector is used once it has capacity.
struct FixedStringW128_14267f5a0 {
    wchar_t* pBegin;
    wchar_t* pLast;
    wchar_t* pEnd;
    uint64_t length;
    wchar_t inlineText[0x80];
};

// Narrow string with 0x800 characters of inline storage (Append caps it at 0x7ff).
struct FixedString2048_14267f5a0 {
    char* pBegin;
    char* pLast;
    char* pEnd;
    uint64_t length;
    char inlineText[0x800];
};

struct HttpServer_14267f5a0;
void FUN_142644180(HttpServer_14267f5a0* server);
void FUN_1425f24f0(HttpServer_14267f5a0* server);

// Server address filled from the url text and handed to WinHttpConnect, 0xa70 bytes.
struct HttpServer_14267f5a0 {
    FixedStringW128_14267f5a0 host;     // +0x000, server name for WinHttpConnect
    FixedStringW128_14267f5a0 text120;  // +0x120, meaning unknown
    uint16_t port;                      // +0x240
    uint8_t secure;                     // +0x242, copied to the connection
    uint32_t uiUnknown244;              // meaning unknown
    FixedString2048_14267f5a0 path;     // +0x248, filled by FixedString Append
    uint64_t uiUnknownA68;              // meaning unknown
    HttpServer_14267f5a0() { FUN_142644180(this); }
    ~HttpServer_14267f5a0() { FUN_1425f24f0(this); }
};

struct Connection_14267f5a0 {
    uint64_t uiUnknown00;       // meaning unknown
};

struct Object_14267f5a0 {
    uint64_t uiUnknown00;
    uint32_t id;
    uint8_t useProvider;
    uint8_t ucUnknown0D;
    uint16_t usUnknown0E;
    char* urlBegin;             // +0x10, url text (narrow string with 0x80 inline characters)
    char* urlLast;
    char* urlEnd;
    uint64_t urlLength;
    char urlInline[0x80];       // +0x30
    uint8_t useUrl;
    uint8_t ucUnknownB1;
    uint16_t usUnknownB2;
    uint32_t uiUnknownB4;
    uint16_t port;
    uint16_t usUnknownBA;
    uint32_t uiUnknownBC;
    uint64_t uiUnknownC0;
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    uint64_t uiUnknownD8;
    uint64_t uiUnknownE0;
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    uint64_t uiUnknownF8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint64_t uiUnknown118;
    uint64_t uiUnknown120;
    uint64_t uiUnknown128;
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    bnet::IHttpConnectionProvider* provider;
    uint64_t source170;
    Connection_14267f5a0 connection;
    uint64_t field180;
    uint64_t uiUnknown188;
    uint64_t status;
};

extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_142c4bb83[];

void FUN_1425ee650(int level, const char* message);
void FUN_1426458d0(const char* url, uint16_t port, const char* format, HttpServer_14267f5a0* server);
void* FUN_14267d280(Connection_14267f5a0* connection, HttpServer_14267f5a0* server, uint64_t* source);

// src: reasoned from STRING "No connection provider or Url provided" and the WinHttpConnect callee
void* GetHttpConnection(Object_14267f5a0* self, uint32_t argument)
{
    if (self->provider && self->useProvider)
    {
        if (!self->provider->CanConnect(self->id))
        {
            self->status = 0x1000000000001ULL;
            return 0;
        }
        return self->provider->Connect(argument, self->id);
    }

    if (!self->useUrl)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
            FUN_1425ee650(5, "No connection provider or Url provided");
        self->status = 0x1000000000003ULL;
        return 0;
    }

    if (self->field180 == 0)
    {
        HttpServer_14267f5a0 server;
        const char* url = self->urlEnd == self->urlBegin ? self->urlInline : self->urlBegin;
        FUN_1426458d0(url, self->port, DAT_142c4bb83, &server);
        self->status = (uint64_t)FUN_14267d280(&self->connection, &server, &self->source170);
        if (self->status != 0)
            return 0;
    }
    return &self->connection;
}
}   // namespace f4m_14267f5a0
