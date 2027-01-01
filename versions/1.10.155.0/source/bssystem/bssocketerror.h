#pragma once

class BSSocketError;

class BSSocketError {
public:
    int QPlatformCode() const;
    static BSSocketError FromPlatformCode(int aiPlatformCode);
    bool operator==(const BSSocketError & other) const;
    bool operator!=(const BSSocketError & other) const;
private:
    BSSocketError(int aiPlatformCode);
public:
    static const BSSocketError NONE;
    static const BSSocketError WOULDBLOCK;
    static const BSSocketError NOTCONN;
    static const BSSocketError CONNRESET;
    static const BSSocketError TIMEDOUT;
    static const BSSocketError INACTIVEDISABLED;
    static const BSSocketError OTHER;
private:
    int PlatformCode;  // 0x0
};
