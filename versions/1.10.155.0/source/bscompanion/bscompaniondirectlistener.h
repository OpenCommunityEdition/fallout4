#pragma once
#include "bscompanion/bscompanionilistener.h"
#include "bssystem/bslistensocket.h"

class BSCompanionConnection;
class BSCompanionDirectListener;

class BSCompanionDirectListener : public BSCompanionIListener {
    BSCompanionDirectListener(const BSCompanionDirectListener &);
public:
    BSCompanionDirectListener();
    virtual ~BSCompanionDirectListener();
    virtual BSCompanionConnection * Accept(bool & arRenewed);
private:
    BSCompanionDirectListener & operator=(const BSCompanionDirectListener &);
    static const unsigned short LISTEN_PORT;
public:
    BSListenSocket ListenSocket;  // 0x8
};
