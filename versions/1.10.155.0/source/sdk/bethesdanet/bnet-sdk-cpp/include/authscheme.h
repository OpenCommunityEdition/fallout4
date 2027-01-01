#pragma once

namespace bnet {

enum AuthScheme {
    DURANGO,
    ORBIS,
    STEAM,
    GOOGLE,
    UNKNOWN_SCHEME,
};

namespace _impl {

struct AuthSchemes {
private:
    AuthSchemes();
public:
    static const char * const DURANGO_STATIC_PAYLOAD;
};

}  // namespace _impl

}  // namespace bnet
