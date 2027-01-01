#pragma once
#include "bssystem/bssocket.h"

class BSSocketServer : public BSSocket {
public:
    BSSocketServer();
    void Connect(unsigned int auiPort);
private:
    virtual void DoDisconnect();
    virtual void DoClose();
    void Create();
    void SetOptions();
    void Bind(unsigned int auiPort);
    void Listen();
    void Accept();
    unsigned __int64 ServerSocket;  // 0x10
};
