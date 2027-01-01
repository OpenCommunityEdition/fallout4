#pragma once
#include <winsock2.h>
#include <ws2def.h>
#include "bscompanion/bscompanionthread.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsudpsocket.h"

class BSCompanionAutodiscover;
class BSFixedString;
class BSSocketError;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSCompanionAutodiscover : public BSTSingletonSDM<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~BSCompanionAutodiscover();
    BSCompanionAutodiscover();
    static void InitSDM();
    static void KillSDM();
    bool QIsBusy() const { return bIsBusy; }
    static void SetIsBusy(bool aIsBusy);
private:
    void Initialize();
    void Shutdown();
    void WaitForRequest();
    void RespondToRequest(const sockaddr_in & clientAddr) const;
    void Run();
    static unsigned int sRun(void * apArg);
    static bool ContinueOnError(BSSocketError socketError);
    static const BSFixedString IS_BUSY_KEY;
    static const BSFixedString MACHINE_TYPE_KEY;
    BSUDPSocket Socket;  // 0x10
    BSCompanionThread Thread;  // 0x18
    bool bShouldRun;  // 0x78
    volatile bool bIsBusy;  // 0x79
};
