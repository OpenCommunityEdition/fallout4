#pragma once
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bssocketserver.h"

class BGSHotLoadingSocketMessage;

class BGSHotLoadingSocketMessage {
public:
    enum TYPE {
        TYPE_NONE,
        TYPE_FORCE_CLOSE_FILES,
        TYPE_HOT_LOAD_PLUGIN,
        NUM_TYPES,
    };
    BGSHotLoadingSocketMessage(unsigned int, BGSHotLoadingSocketMessage::TYPE);
    unsigned int QMsgSize() const { return MsgSize; }
    BGSHotLoadingSocketMessage::TYPE QType() const { return eType; }
protected:
    unsigned int MsgSize;
    BGSHotLoadingSocketMessage::TYPE eType;
};

class BGSForceCloseFilesSocketMessage : public BGSHotLoadingSocketMessage {
public:
    BGSForceCloseFilesSocketMessage();
};

class BGSHotLoadPluginSocketMessage : public BGSHotLoadingSocketMessage {
public:
    BGSHotLoadPluginSocketMessage(const char *);
    const char *QPluginName() const { return cPluginA; }
protected:
    char cPluginA[260];
};

class BGSHotLoadingSocketServer : public BSTSingletonSDM<BGSHotLoadingSocketServer, BSTSingletonSDMOpStaticBuffer> {
public:
    class SocketThread : public BSThread {
    public:
        virtual unsigned int ThreadProc();
        BGSHotLoadingSocketServer *pHotLoadingSocketServer;
    };
    BGSHotLoadingSocketServer();
    void Initialize();
    void Destroy();
private:
    void CreateThread();
    void TerminateThread();
    unsigned __int64 ProcessSocketBuffer(const unsigned char *apSocketBufferC, unsigned __int64 aSocketBufferSize);
    void ProcessClientMessage(const BGSHotLoadingSocketMessage &arMsgC);
    void DoSocketThreadProc();
public:
    static const unsigned int SocketPortSC;
    static const unsigned __int64 SocketBufferSizeSC;
private:
    BGSHotLoadingSocketServer::SocketThread ThreadSocket;
    BSSocketServer Socket;
};
