#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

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
