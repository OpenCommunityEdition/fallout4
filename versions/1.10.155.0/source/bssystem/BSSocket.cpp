#include <windows.h>
#include <winsock2.h>
#include "bssystem/bssocket.h"

void BSSocket::InitSDM() {
    WSAData wsaData;
    WSAStartup(514, &wsaData);
}

void BSSocket::KillSDM() {
    WSACleanup();
}

BSSocket::BSSocket() : Socket(0xFFFFFFFFFFFFFFFF) {}

bool BSSocket::QValid() const {
    return Socket != 0xFFFFFFFFFFFFFFFF;
}

void BSSocket::Disconnect() {
    shutdown(Socket, 2);
    WSAGetLastError();
    DoDisconnect();
}

void BSSocket::Disconnect(unsigned __int64 socket) {
    shutdown(socket, 2);
    WSAGetLastError();
}

void BSSocket::Close() {
    closesocket(Socket);
    Socket = 0xffffffffffffffff;
    DoClose();
}
