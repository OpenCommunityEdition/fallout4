#pragma once
#include "bssystem/bssocket.h"

class BSSocketError;

class BSSocketClient : public BSSocket {
public:
    BSSocketClient();
    BSSocketError Connect(const wchar_t *, unsigned int);
};
