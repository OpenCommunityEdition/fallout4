#include "havok/common/base/system/io/platform/bsd/hkbsdsocket.h"
#include "havok/common/base/types/hkbasetypes.h"

void hkBsdNetworkQuit() {}

hkBsdSocket::hkBsdSocket(unsigned __int64 aiValue) : m_socket(aiValue) {
    if (aiValue == 0xFFFFFFFFFFFFFFFF)
        createSocket();
}

hkBool hkBsdSocket::isOk() const {
    return hkBool(m_socket != 0xFFFFFFFFFFFFFFFF);
}

hkBsdSocket::~hkBsdSocket() {
    hkBsdSocket::close();
}
