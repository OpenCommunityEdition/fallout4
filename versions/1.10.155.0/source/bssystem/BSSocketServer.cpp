#include <winsock2.h>
#include "bssystem/bssocket.h"
#include "bssystem/bssocketserver.h"

BSSocketServer::BSSocketServer() {
    ServerSocket = 0xffffffffffffffff;
}

void BSSocketServer::DoDisconnect() {
    shutdown(ServerSocket, 2);
}

void BSSocketServer::DoClose() {
    closesocket(ServerSocket);
    ServerSocket = 0xffffffffffffffff;
}

void BSSocketServer::Create() {
    ServerSocket = socket(23, 1, 6);
}

void BSSocketServer::SetOptions() {}

void BSSocketServer::Accept() {
    Socket = accept(ServerSocket, 0, 0);
}
