#include <windows.h>
#include <winsock2.h>
#include "havok/common/base/container/string/hkstringbuf.h"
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

void hkBsdSocket::close() {
    unsigned __int64 s = m_socket;
    if (s != 0xffffffffffffffff) {
        closesocket(s);
        m_socket = 0xffffffffffffffff;
    }
}

hkBsdSocket::~hkBsdSocket() {
    hkBsdSocket::close();
}

bool hkBsdSocket::canRead() {
    if (m_socket != 0xffffffffffffffff) {
        fd_set readFds;
        readFds.fd_count = 0;
        do {
            unsigned int uiValue;
            for (uiValue = 0; uiValue < readFds.fd_count; ++uiValue) {
                if (readFds.fd_array[uiValue] == m_socket)
                    break;
            }
            if (uiValue == readFds.fd_count) {
                if (readFds.fd_count < 64) {
                    readFds.fd_array[uiValue] = m_socket;
                    ++readFds.fd_count;
                }
            }
        } while (0, 0);
        timeval t;
        t.tv_sec = 0;
        t.tv_usec = 0;
        return select(static_cast<int>(m_socket + 1), &readFds, 0, 0, &t) > 0;
    }
    return false;
}

void hkBsdGetAddressString(hkStringBuf &object) {
    char hostname[256];
    gethostname(hostname, 256);
    object = hostname;
}
