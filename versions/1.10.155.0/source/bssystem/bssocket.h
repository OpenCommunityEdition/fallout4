#pragma once

class BSSocketError;

class BSSocket {
public:
    virtual BSSocketError Send(const unsigned char * apBufferC, unsigned __int64 auiBufferSize);
    virtual BSSocketError Receive(unsigned char * apBuffer, unsigned __int64 auiBufferSize, unsigned __int64 & aruiBytesReceived);
protected:
    virtual void DoDisconnect();
    virtual void DoClose();
public:
    static void InitSDM();
    static void KillSDM();
    bool QValid() const;
    static void Disconnect(unsigned __int64 socket);
    void Disconnect();
    void Close();
protected:
    BSSocket();
    unsigned __int64 Socket;  // 0x8
};
