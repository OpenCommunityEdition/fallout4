#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/system/io/socket/hksocket.h"
#include "havok/common/base/types/hkbasetypes.h"

hkBool hkSocket::ReaderAdapter::isOk() const {
    return m_socket->isOk();
}

hkBool hkSocket::WriterAdapter::isOk() const {
    return m_socket->isOk();
}

void hkSocket::getAddress(hkStringBuf &arStringBuf, int &arValue) const {
    s_platformGetAddressString(arStringBuf);
    arValue = -1;
}
