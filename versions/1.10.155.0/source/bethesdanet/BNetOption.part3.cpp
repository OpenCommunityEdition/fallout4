#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>

// @f4 0x1425ae1e0
// ??0BNetOption@bnet@@QEAA@AEBVAllocator@1@P6AXW4LoggerSeverity@1@W4LoggerChannel@1@PEBD@ZI_N@Z
namespace f4m_1425ae1f0 {
namespace bnet_Allocator_ctor { struct Base { Base(uint64_t,uint64_t,uint32_t); }; }
struct Held_1425ae1f0 {
    uint64_t value;
    Held_1425ae1f0() : value(0) {}
};
// Two slots that are emptied when the client goes away.
struct UserSlot_1425ae1f0
{
    UserSlot_1425ae1f0() : p(0) {}
    ~UserSlot_1425ae1f0() { p = 0; }
    void* p;
    char text[0x100];
};
struct HeaderSlot_1425ae1f0
{
    HeaderSlot_1425ae1f0() : p(0) {}
    ~HeaderSlot_1425ae1f0() { p = 0; }
    void* p;
    char text[0x80];
};
struct OptionalTimeout_1425ae1f0
{
    OptionalTimeout_1425ae1f0(const __int64& aValue) : hasValue(true) { value = aValue; }
    ~OptionalTimeout_1425ae1f0() { if (hasValue) hasValue = false; }
    __int64 value;
    bool hasValue;
};
struct Object_1425ae1f0 : bnet_Allocator_ctor::Base {
    uint64_t unk00; uint64_t unk08; Held_1425ae1f0 unk10; uint64_t unk18;
    uint32_t unk20; uint32_t unk24; void (*unk28)(); uint32_t unk30; uint32_t unk34;
    UserSlot_1425ae1f0 unk38; HeaderSlot_1425ae1f0 unk140;
    uint32_t unk1c8; uint16_t unk1cc; uint8_t unk1ce[0xa]; uint64_t unk1d8;
    uint8_t unk1e0; uint8_t unk1e1[0xf]; uint8_t unk1f0; uint8_t unk1f1[0x7];
    OptionalTimeout_1425ae1f0 unk1f8; uint32_t unk208;
    uint8_t unk20c[0xc]; uint64_t unk218; uint8_t unk220; uint8_t unk221[0x10f];
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint32_t unk350;

    Object_1425ae1f0(uint64_t a2, uint64_t a3, uint32_t a4, uint8_t a5);
};
extern __int64 DAT_1438b0ad8;
void bnet_DefaultAssertHandler();
uint32_t bnet_GetDefaultPlatform();
void bnet_BNetOption_UpdateArraySizes(void* self);

Object_1425ae1f0::Object_1425ae1f0(uint64_t a2, uint64_t a3, uint32_t a4, uint8_t a5) : bnet_Allocator_ctor::Base(a2,a3,a4),
      unk18(a3), unk20(2), unk28(bnet_DefaultAssertHandler), unk30(a4), unk1c8(10), unk1cc(0), unk1d8(0),
      unk1f8((unk1e0 = 0, unk1f0 = a5, DAT_1438b0ad8)), unk208(226), unk218(0)
{
    unk220 = 0;
    unk330 = 0;
    unk338 = 0;
    unk340 = 0;
    unk348 = 0;
    unk350 = bnet_GetDefaultPlatform();
    bnet_BNetOption_UpdateArraySizes(this);
    unk10.value = 0;
}
}   // namespace f4m_1425ae1f0

// @f4 0x1425ae2e0
// ??0BNetOption@bnet@@QEAA@XZ
namespace f4m_1425ae2f0 {
// src: reasoned. A bnet client-settings object: logging callback/level, a 30 s timeout read from a global default,
// and a few buffers, set up by its constructor; no name is known, so the class keeps its FUN_ address.
// Field names other than the logging callback and the timeout are guesses from their initial values.

// The base part's constructor and destructor (not yet named).
void bnet_Allocator_ctor_2(void* apThis);

// The owned request handle; released by its destructor.
struct RequestHandle_1425ae2f0
{
    RequestHandle_1425ae2f0() : p(0) {}

    void* p;
};

// Logging callback (prints "(%s, line %d ) %s : %s").
void bnet_DefaultAssertHandler(const char* apFile, int aLine, const char* apFunc, const char* apMessage);

int bnet_GetDefaultPlatform();                    // returns the default protocol version
extern __int64 DAT_1438b0ad8;           // default timeout (ms)

struct ClientBase_1425ae2f0
{
    ClientBase_1425ae2f0() { bnet_Allocator_ctor_2(this); }

    void* pImpl;      // 00
    void* pOwner;     // 08
};

// Two slots that are emptied when the client goes away.
struct UserSlot_1425ae2f0
{
    UserSlot_1425ae2f0() : p(0) {}
    ~UserSlot_1425ae2f0() { p = 0; }
    void* p;
    char text[0x100];
};
struct HeaderSlot_1425ae2f0
{
    HeaderSlot_1425ae2f0() : p(0) {}
    ~HeaderSlot_1425ae2f0() { p = 0; }
    void* p;
    char text[0x80];
};
struct OptionalTimeout_1425ae2f0
{
    OptionalTimeout_1425ae2f0(const __int64& aValue) : hasValue(true) { value = aValue; }
    ~OptionalTimeout_1425ae2f0() { if (hasValue) hasValue = false; }
    __int64 value;
    bool hasValue;
};
class FUN_1425ae2f0_Client : public ClientBase_1425ae2f0
{
public:
    FUN_1425ae2f0_Client();
    void bnet_BNetOption_UpdateArraySizes();   // resets the connection state

    RequestHandle_1425ae2f0 request;                      // 010
    void* pResponse;                                      // 018
    int logTarget;                                        // 020
    void (*pLogCallback)(const char*, int, const char*, const char*);   // 028
    int logLevel;                                         // 030
    UserSlot_1425ae2f0 url;                               // 038
    HeaderSlot_1425ae2f0 host;                            // 140
    int maxRedirects;                                     // 1c8
    short port;                                           // 1cc
    char unknown1ce[0x1d8 - 0x1ce];
    void* pProxy;                                         // 1d8
    char proxyName[0x10];                                 // 1e0
    char proxyUser[0x8];                                  // 1f0
    OptionalTimeout_1425ae2f0 timeout;                    // 1f8
    int bufferSize;                                       // 208
    char unknown20c[0x218 - 0x20c];
    void* pCertificate;                                   // 218
    char certificatePath[0x330 - 0x220];                  // 220
    void* pCallbacks[4];                                  // 330
    int protocolVersion;                                  // 350
};

// src: reasoned 0x1425ae2f0
FUN_1425ae2f0_Client::FUN_1425ae2f0_Client()
    : pResponse(0), logTarget(2), pLogCallback(bnet_DefaultAssertHandler), logLevel(4), maxRedirects(10), port(0), pProxy(0),
      timeout((proxyName[0] = 0, proxyUser[0] = 0, DAT_1438b0ad8)), bufferSize(0xe2), pCertificate(0)
{
    certificatePath[0] = 0;
    pCallbacks[0] = 0;
    pCallbacks[1] = 0;
    pCallbacks[2] = 0;
    pCallbacks[3] = 0;
    protocolVersion = bnet_GetDefaultPlatform();
    bnet_BNetOption_UpdateArraySizes();
    request.p = 0;
}
}   // namespace f4m_1425ae2f0

// @f4 0x1425ae430
// ??A?$bitset@$0BE@@std@@QEBA_N_K@Z
namespace f4m_1425ae440 {
// std::bitset<20>::test  // src: PDB 1.10.155

namespace std { __declspec(dllimport) void __cdecl _Xout_of_range(const char* msg); }

struct bitset20 {
    unsigned long _Array[1];
    __declspec(noreturn) void _Xran() const;
    bool test(unsigned __int64 pos) const;
};

__declspec(noreturn) inline void bitset20::_Xran() const
{
    std::_Xout_of_range("invalid bitset<N> position");
}

bool bitset20::test(unsigned __int64 pos) const
{
    if (0x14 <= pos)
        _Xran();
    return (_Array[pos / 32] & (1u << pos % 32)) != 0;
}
}   // namespace f4m_1425ae440

// @f4 0x1425ae490
// ??Breference@?$bitset@$0BE@@std@@QEBA_NXZ
namespace f4m_1425ae4a0 {
// std::bitset<20>::reference: the set and the bit position.
struct Reference_1425ae4a0
{
    bool bitset_reference_op_convert() const; // operator bool

    std::bitset<20>* bits;     // 0x00
    size_t           position; // 0x08
};

bool Reference_1425ae4a0::bitset_reference_op_convert() const
{
    return bits->test(position);
}
}   // namespace f4m_1425ae4a0

// @f4 0x1425ae500
// ?IsAnySystemEnabled@BNetOption@bnet@@QEBA_NXZ
namespace f4m_1425ae510 {
// src: bitset<20> scan; reports whether any flag bit is set.
struct FlagSet20 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    std::bitset<20> flags;

    bool bnet_BNetOption_IsAnySystemEnabled();
};

bool FlagSet20::bnet_BNetOption_IsAnySystemEnabled()
{
    bool found = false;
    for (int i = 0; !found && i < 20; ++i)
        found = flags.test(i);
    return found;
}
}   // namespace f4m_1425ae510

// @f4 0x1425ae580
// ?IsSystemEnabled@BNetOption@bnet@@QEBA_NW4BNetServer@2@@Z
namespace f4m_1425ae590 {
struct Object_1425ae590
{
    bool bnet_BNetOption_IsSystemEnabled(int position) const;

    uint8_t        unk00[0x14];
    std::bitset<20> flags; // 0x14
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object_1425ae590::bnet_BNetOption_IsSystemEnabled(int position) const
{
    return flags.test(position);
}
}   // namespace f4m_1425ae590

// @f4 0x1425ae600
// ?SetJobThreadCount@BNetOption@bnet@@QEAAAEAV12@I@Z
namespace f4m_1425ae610 {
struct InlineBufferPair {
    uint64_t state00;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint32_t requestedCount;
};

void bnet_BNetOption_UpdateArraySizes(InlineBufferPair* buffers);

InlineBufferPair* bnet_BNetOption_SetJobThreadCount(InlineBufferPair* buffers, uint32_t count)
{
    buffers->requestedCount = count;
    bnet_BNetOption_UpdateArraySizes(buffers);
    return buffers;
}
}   // namespace f4m_1425ae610

// @f4 0x1425ae8e0
// ?_Xran@?$bitset@$0BE@@std@@AEBAXXZ
namespace f4m_1425ae8f0 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message); // src: the msvcp import
}

// std::bitset<N>::_Xran: throws out_of_range.
__declspec(noreturn) void std_bitset_Xran()
{
    std::_Xout_of_range("invalid bitset<N> position");
}
}   // namespace f4m_1425ae8f0

// @f4 0x1425aea80
// ?set@?$bitset@$0BE@@std@@QEAAAEAV12@_K_N@Z
namespace f4m_1425aea90 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xout_of_range(const char*); }

struct Bitset20 {
    Bitset20& std_bitset_set(size_t position, bool value);

    uint32_t words[1];
};

// src: VS2012 <bitset> (bitset<20>::set(pos, val))
Bitset20& Bitset20::std_bitset_set(size_t position, bool value) {
    if (20 <= position) {
        std::_Xout_of_range("invalid bitset<N> position");
    }
    if (value) {
        words[position / 32] |= static_cast<uint32_t>(1) << position % 32;
    } else {
        words[position / 32] &= ~(static_cast<uint32_t>(1) << position % 32);
    }
    return *this;
}
}   // namespace f4m_1425aea90
