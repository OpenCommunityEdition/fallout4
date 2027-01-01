#pragma once

namespace bnet {

enum PlatformCode {
    InternalResponseFirstError = -101,
    InternalResponseStatusParseError = -101,
    InternalResponseHeaderParseError = -102,
    NotSet = -1,
    Unknown,
};

enum CdpRequestType {
    General,
    Auth,
    Depots,
    Gamecode,
};

}  // namespace bnet
