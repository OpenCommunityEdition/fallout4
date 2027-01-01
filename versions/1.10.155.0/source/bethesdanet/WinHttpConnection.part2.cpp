#include "f4_common.h"
#include <new>
#include <vector>
#include <stdlib.h>
#include <string.h>

// @f4 0x14267d180
// ??0HttpConnection@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14267d190 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned char u10;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned char u10;
};



Object* bnet_HttpConnection_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	unsigned char v0 = apArg1->u10;
	apThis->u10 = (unsigned char)v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace f4m_14267d190

// @f4 0x14267d1b0
// ??0HttpConnection@bnet@@QEAA@XZ
namespace f4m_14267d1c0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10_14267d1c0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    fields[16] = 0;
    return fields;
}
}   // namespace f4m_14267d1c0

// @f4 0x14267d1c0
// ??1HttpConnection@bnet@@QEAA@XZ
namespace f4m_14267d1d0 {
extern "C" __declspec(dllimport) bool __stdcall WinHttpCloseHandle(void* handle);
extern "C" void* imp_WinHttpCloseHandle;

struct Cls_14267d1d0 {
    void* handle0;
    void* handle8;
};

extern "C" void bnet_HttpConnection_dtor(Cls_14267d1d0* self)
{
    void* h = self->handle8;
    if (h != nullptr) {
        WinHttpCloseHandle(h);
        self->handle8 = nullptr;
    }
    void* h0 = self->handle0;
    if (h0 != nullptr) {
        WinHttpCloseHandle(h0);
        self->handle0 = nullptr;
    }
}
}   // namespace f4m_14267d1d0

// @f4 0x14267d230
// ?Close@HttpConnection@bnet@@QEAA?AW4BNetError@2@XZ
namespace f4m_14267d240 {
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(void* handle);

struct Cls_14267d240 {
    void* handle0;
    void* handle8;
};

extern "C" int bnet_HttpConnection_Close(Cls_14267d240* self)
{
    if (self->handle8 != nullptr) {
        WinHttpCloseHandle(self->handle8);
        self->handle8 = nullptr;
    }
    if (self->handle0 != nullptr) {
        WinHttpCloseHandle(self->handle0);
        self->handle0 = nullptr;
    }
    return 0;
}
}   // namespace f4m_14267d240

// @f4 0x14267d270
// ?Connect@HttpConnection@bnet@@QEAA?AW4BNetError@2@AEBUServer@ConnectionInfo@2@AEBUPlatformInfo@52@@Z
namespace f4m_14267d280 {
extern "C" __declspec(dllimport) void* __stdcall WinHttpOpen(const wchar_t* agent, unsigned long accessType, const wchar_t* proxy, const wchar_t* bypass, unsigned long flags);
extern "C" __declspec(dllimport) int __stdcall WinHttpSetOption(void* handle, unsigned long option, void* buffer, unsigned long length);
extern "C" __declspec(dllimport) void* __stdcall WinHttpConnect(void* session, const wchar_t* server, unsigned short port, unsigned long reserved);

extern const wchar_t DAT_143066fd8[];

struct Config_14267d280
{
    wchar_t* host;              // 0x00
    char pad08[8];
    wchar_t* hostEnd;           // 0x10
    char pad18[8];
    wchar_t hostInline[1];      // 0x20
    char pad22[0x240 - 0x22];
    uint16_t port;              // 0x240
    char pad242[1];

    const wchar_t* Name() const
    {
        ptrdiff_t count = hostEnd - host;
        __assume(count >= 0);
        return count != 0 ? host : hostInline;
    }
    size_t Length() const { return hostEnd - host; }
};

struct Session_14267d280
{
    void* session;              // 0x00
    void* connection;           // 0x08
    uint8_t flag;               // 0x10

    uint64_t bnet_HttpConnection_Connect(Config_14267d280* config);
    void bnet_HttpConnection_Close();
};

uint64_t bnet_WindowsToSDKError_GetLastError();

uint64_t Session_14267d280::bnet_HttpConnection_Connect(Config_14267d280* config)
{
    if (connection)
        return 0x3000000000004ULL;
    flag = *((uint8_t*)config + 0x242);
    session = WinHttpOpen(DAT_143066fd8, 0, 0, 0, 0x10000000);
    if (!session)
        return bnet_WindowsToSDKError_GetLastError();
    unsigned long option = 0xa80;
    WinHttpSetOption(session, 0x54, &option, 4);
    uint16_t port = config->port;
    const wchar_t* server = config->Name();
    connection = WinHttpConnect(session, server, port, 0);
    if (!connection)
    {
        uint64_t error = bnet_WindowsToSDKError_GetLastError();
        bnet_HttpConnection_Close();
        return error;
    }
    WinHttpSetOption(connection, 0x54, &option, 4);
    return 0;
}
}   // namespace f4m_14267d280
