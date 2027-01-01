#pragma once

namespace hkbInternal {

enum tcpipErrorCodes {
    TCPIP_NO_ERROR,
    TCPIP_SOCK_ALLOC_FAILED = -15,
    TCPIP_SOCK_BIND_FAILED = -16,
};

}  // namespace hkbInternal
