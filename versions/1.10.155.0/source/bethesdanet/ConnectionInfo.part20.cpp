#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x142643e00
// ??0ConnectionInfo@bnet@@QEAA@AEBVServerInfo@1@@Z
namespace f4m_142643e10 {
extern const char DAT_142c4bb83[];   // empty string

unsigned __int64 impl_StringUtil_CodePointLength(const char* apText);   // strlen
void ConnectionInfo_Server_ctor(void* apInfo);   // ConnectionInfo::ConnectionInfo
void ConnectionInfo_Server_dtor(void* apInfo);   // ConnectionInfo::~ConnectionInfo
void eh_vector_constructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));   // eh vector constructor iterator
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDestructor)(void*));   // eh vector destructor iterator

// The server's name as wide text.
class FixedWString_142645630 {
public:
    void AssignChar_142645630(const char* apText, unsigned __int64 auiLength);
};

// The game's unnamed ConnectionInfo constructor is at 0x142644180 and its unnamed destructor is at
// 0x1425f24f0; the namespace names make the compiler's constructor and destructor symbols resolve to them.
namespace _FUN_142644180 {
    struct ConnectionInfoBase {
        ConnectionInfoBase();
        unsigned char m_000[0x120];             // 0x000
        FixedWString_142645630 m_name;          // 0x120
        unsigned char m_121[0xa68 - 0x121];
    };
}

namespace _FUN_1425f24f0 {
    struct ConnectionInfo : public _FUN_142644180::ConnectionInfoBase {
        using _FUN_142644180::ConnectionInfoBase::ConnectionInfoBase;
        ~ConnectionInfo();
    };
}

namespace bnet {

// The services the library talks to.
enum class BNetServer {
    Count = 20
};

// src: PDB 1.10.155
// How to reach one server (0xa68 bytes).
typedef _FUN_1425f24f0::ConnectionInfo ConnectionInfo;

void bnet_ConnectionInfo_SetServer(const char* apHost, unsigned short ausProtocol, unsigned int auiPort, const char* apPath, ConnectionInfo* apInfo);
void bnet_ConnectionInfo_SetServer_2(const char* apHost, unsigned short ausProtocol, const char* apPath, ConnectionInfo* apInfo);

// One server as the configuration gives it (0x230 bytes).
struct ServerInfoEntry {
    char acHost[0x110];                     // 0x000
    char acName[0x100];                     // 0x110
    unsigned short usProtocol;              // 0x210
    unsigned int uiPort;                    // 0x214
    bool bHasPort;                          // 0x218
    unsigned char m_219[0x230 - 0x219];
};

// src: PDB 1.10.155
struct ServerInfo {
    unsigned char m_00[0x10];               // 0x00
    ServerInfoEntry kServers[20];           // 0x10
};

// The connection of every server, made from the configuration.
class ServerConnections {
public:
    explicit ServerConnections(const ServerInfo& arInfo);

private:
    ConnectionInfo m_kServers[20];
};

}   // namespace bnet

using namespace bnet;

// src: reasoned name 0x142643e10: makes the connection of every server from the configuration (ConnectionInfo.cpp).
ServerConnections::ServerConnections(const ServerInfo& arInfo)
{
    for (unsigned __int64 i = 0; i < static_cast<unsigned __int64>(BNetServer::Count); ++i) {
        const ServerInfoEntry& kEntry = arInfo.kServers[i];
        BNetServer server = static_cast<BNetServer>(i);
        if (kEntry.bHasPort) {
            unsigned int uiPort = kEntry.uiPort;
            unsigned short usProtocol = kEntry.usProtocol;
#line 200 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString_142645630* pName = &kInfo.m_name;
            pName->AssignChar_142645630(kEntry.acName, impl_StringUtil_CodePointLength(kEntry.acName) + 1);
            bnet_ConnectionInfo_SetServer(kEntry.acHost, usProtocol, uiPort, DAT_142c4bb83, &kInfo);
        } else {
            unsigned short usProtocol = kEntry.usProtocol;
#line 195 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString_142645630* pName = &kInfo.m_name;
            pName->AssignChar_142645630(kEntry.acName, impl_StringUtil_CodePointLength(kEntry.acName) + 1);
            bnet_ConnectionInfo_SetServer_2(kEntry.acHost, usProtocol, DAT_142c4bb83, &kInfo);
        }
    }
}
}   // namespace f4m_142643e10
