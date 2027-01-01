#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b670a0
// BSSocket::InitSDM   bssocket.cpp:30
namespace f4m_141b670b0 {
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short version, void* data);

// src: reasoned; the 408-byte WSADATA block
struct WSAData_141b670b0 {
    char data[0x198];
};

// src: Windows import (WSAStartup); starts Winsock 2.2. Name unknown.
int BSSocket_InitSDM()
{
    WSAData_141b670b0 data;
    return WSAStartup(0x202, &data);
}
}   // namespace f4m_141b670b0

// @f4 0x141b670d0
// BSSocket::KillSDM   bssocket.cpp:54
namespace f4m_141b670e0 {
extern void (*imp_WSACleanup)(void);

void BSSocket_KillSDM(void)
{
    imp_WSACleanup();
    return;
}
}   // namespace f4m_141b670e0

// @f4 0x141b670e0
// BSSocket::QValid   bssocket.cpp:85
namespace f4m_141b670f0 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt8DiffersWithFFFFFFFFFFFFFFFF(const uint64_t* fields) {
    return fields[1] != 0xffffffffffffffff;
}
}   // namespace f4m_141b670f0

// @f4 0x141b670f0
// BSSocket::Disconnect   bssocket.cpp:99
namespace f4m_141b67100 {
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

class Socket_141b67100 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    unsigned long long socket;  // 08
};

// src: Windows import (shutdown with SD_BOTH, WSAGetLastError); shuts the socket down, then vtable slot 2. Name unknown.
void BSSocket_Disconnect(Socket_141b67100* s)
{
    shutdown(s->socket, 2);
    WSAGetLastError();
    s->Slot02();
}
}   // namespace f4m_141b67100

// @f4 0x141b67130
// BSSocket::Close   bssocket.cpp:126
namespace f4m_141b67140 {
extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned long long socket);

class Socket_141b67140 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    unsigned long long socket;  // 08
};

// src: Windows import (closesocket); closes the socket, marks it invalid and runs vtable slot 3. Name unknown.
void BSSocket_Close(Socket_141b67140* s)
{
    closesocket(s->socket);
    s->socket = (unsigned long long)-1;
    s->Slot03();
}
}   // namespace f4m_141b67140

// @f4 0x141b67160
// BSSocket::Send   bssocket.cpp:151
namespace f4m_141b67170 {
extern "C" __declspec(dllimport) int __stdcall send(void* s, const char* buf, int len, int flags);
extern "C" void BSSocketError_FromPlatformCode(void* self, int result);

extern "C" void* BSSocket_Send(void* self, void* a2, const char* buf, uint64_t len)
{
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    int result = send(s, buf, static_cast<int>(len), 0);
    BSSocketError_FromPlatformCode(a2, result);
    return a2;
}
}   // namespace f4m_141b67170

// @f4 0x141b671a0
// BSSocket::Receive   bssocket.cpp:169
namespace f4m_141b671b0 {
// Socket handle of the connection.  src: reasoned name
extern "C" uint32_t BSSocketError_NONE;

// Receives data on a socket.  src: reasoned name
extern "C" __declspec(dllimport) int __stdcall recv(uint64_t socket, char* buffer, int length, int flags);

// Records the receive result.  src: reasoned name
void BSSocketError_FromPlatformCode(int* result, int value);

// Connection object handled here.  src: reasoned name
struct Connection {
    char pad000[8];
    uint64_t socket;    // +8
};

// Receives a packet and reports the received length.  src: reasoned name
int* BSSocket_Receive(Connection* self, int* result, char* buffer, size_t length, int64_t* received)
{
    int count = recv(self->socket, buffer, (int)length, 0);
    BSSocketError_FromPlatformCode(result, count);

    *received = ((int32_t)BSSocketError_NONE == *result) ? count : 0;
    return result;
}
}   // namespace f4m_141b671b0

// @f4 0x141b67200
// BSSocket::Disconnect   bssocket.cpp:110
namespace f4m_141b67210 {
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

// src: Windows import (shutdown with SD_BOTH, then WSAGetLastError); shuts the socket down both ways. Name unknown.
int BSSocket_Disconnect_2(unsigned long long socket)
{
    shutdown(socket, 2);
    return WSAGetLastError();
}
}   // namespace f4m_141b67210

// @f4 0x141b67220
// BSSocket::BSSocket   bssocket.cpp:77
namespace f4m_141b67230 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};
extern void* DAT_142e105b8[];

Object* BSSocket_ctor(Object* apThis)
{
	apThis->u8 = 0xffffffffffffffff;
	apThis->pVtable = DAT_142e105b8;
	return apThis;
}
}   // namespace f4m_141b67230
