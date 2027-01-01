#include "f4_common.h"
#include <utility>
#include <algorithm>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14292a140
// BSSystemMonitorMessageTargetInfo::BSSystemMonitorMessageTargetInfo   bssystemmonitormessage.cpp:251
namespace f4m_14292a150 {
// A small record whose string field is copied in from a caller-supplied source.
struct NameRecord {
    int count;        // +0x00
    int capacity;     // +0x04
    int flags;        // +0x08
    char name[0x20];  // +0x0c

    NameRecord* BSSystemMonitorMessageTargetInfo_ctor(const char* source);
};

NameRecord* NameRecord::BSSystemMonitorMessageTargetInfo_ctor(const char* source) {
    capacity = 0x2c;
    flags = 1;
    count = 1;
    name[0] = '\0';
    if (source)
        strcpy_s(name, sizeof(name), source);
    return this;
}
}   // namespace f4m_14292a150

// @f4 0x14292a200
// BSSystemMonitorMessageNewSession::BSSystemMonitorMessageNewSession   bssystemmonitormessage.cpp:271
namespace f4m_14292a210 {
struct Version_14292a210 {
    uint32_t major;  // 00
    uint32_t minor;  // 04
    uint32_t patch;  // 08
};

// Initializes to 1.12.2.
Version_14292a210* BSSystemMonitorMessageNewSession_ctor(Version_14292a210* version)
{
    version->minor = 12;
    version->patch = 2;
    version->major = 1;
    return version;
}
}   // namespace f4m_14292a210

// @f4 0x14292a220
// BSSystemMonitorMessageNewSession::DoEndianConvert   bssystemmonitormessage.cpp:278
namespace f4m_14292a230 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292a230

// @f4 0x14292a290
// BSSystemMonitorMessageRequest::DoEndianConvert   bssystemmonitormessage.cpp:286
namespace f4m_14292a2a0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords_14292a2a0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_14292a2a0

// @f4 0x14292a320
// BSSystemMonitorMessageRequestScreenShot::DoEndianConvert   bssystemmonitormessage.cpp:296
namespace f4m_14292a330 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords_14292a330(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292a330

// @f4 0x14292a390
// BSSystemMonitorMessageReplyFPS::DoEndianConvert   bssystemmonitormessage.cpp:305
namespace f4m_14292a3a0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords_14292a3a0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_14292a3a0

// @f4 0x14292a420
// BSSystemMonitorMessageReplyMemoryStats::DoEndianConvert   bssystemmonitormessage.cpp:315
namespace f4m_14292a430 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace f4m_14292a430

// @f4 0x14292a4e0
// BSSystemMonitorMessageVRAMHeapStats::DoEndianConvert   bssystemmonitormessage.cpp:326
namespace f4m_14292a4f0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords_14292a4f0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace f4m_14292a4f0

// @f4 0x14292a5a0
// BSSystemMonitorMessageVRAMAllocation::DoEndianConvert   bssystemmonitormessage.cpp:337
namespace f4m_14292a5b0 {
// src: PC_PDB_2019 0x14292a5b0

inline void BSByteSwap(char* p)
{
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
};

class BSSystemMonitorMessageVRAMAllocation : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    char          cObjectName[64];              // 0x0c
    OBJECT_TYPE   eObjectType;                  // 0x4c
    unsigned int  uiObjectEffectiveAddress;     // 0x50
    unsigned int  uiObjectOffsetAddress;        // 0x54
    unsigned int  uiObjectAlignment;            // 0x58
    unsigned int  uiObjectSize;                 // 0x5c
};

void BSSystemMonitorMessageVRAMAllocation::DoEndianConvert()
{
    BSByteSwap((char*)&uiMessageType);
    BSByteSwap((char*)&uiMessageSize);
    BSByteSwap((char*)&uiMessageFlags);
    BSByteSwap((char*)&eObjectType);
    BSByteSwap((char*)&uiObjectEffectiveAddress);
    BSByteSwap((char*)&uiObjectOffsetAddress);
    BSByteSwap((char*)&uiObjectAlignment);
    BSByteSwap((char*)&uiObjectSize);
}
}   // namespace f4m_14292a5b0

// @f4 0x14292a6c0
// BSSystemMonitorMessageVRAMFree::DoEndianConvert   bssystemmonitormessage.cpp:351
namespace f4m_14292a6d0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords_14292a6d0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_14292a6d0

// @f4 0x14292a750
// BSSystemMonitorMessageVRAMWrite::DoEndianConvert   bssystemmonitormessage.cpp:361
namespace f4m_14292a760 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords_14292a760(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace f4m_14292a760

// @f4 0x14292a810
// BSSystemMonitorMessageVRAMDefragment::DoEndianConvert   bssystemmonitormessage.cpp:372
namespace f4m_14292a820 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf6Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
    std::swap(bytes[20], bytes[23]);
    std::swap(bytes[21], bytes[22]);
}
}   // namespace f4m_14292a820

// @f4 0x14292a8f0
// BSSystemMonitorMessageVRAMDegrade::DoEndianConvert   bssystemmonitormessage.cpp:384
namespace f4m_14292a900 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf7Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
    std::swap(bytes[20], bytes[23]);
    std::swap(bytes[21], bytes[22]);
    std::swap(bytes[24], bytes[27]);
    std::swap(bytes[25], bytes[26]);
}
}   // namespace f4m_14292a900

// @f4 0x14292a9f0
// BSSystemMonitorMessageFileOp::DoEndianConvert   bssystemmonitormessage.cpp:397
namespace f4m_14292aa00 {
namespace endian_record {
struct Record {
    uint32_t prefix[3];
    uint8_t payload[256];
    uint32_t trailingWord;
    uint64_t trailingValues[4];
};

template<class T>
void ReverseBytes(T& field) {
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&field);
    for (unsigned i = 0; i < sizeof(T) / 2; ++i) {
        std::swap(bytes[i], bytes[sizeof(T) - 1 - i]);
    }
}
}

// src: reasoned from reversing each 32- and 64-bit field around the byte payload.
void SwapRecordEndianness(endian_record::Record* record) {
    using endian_record::ReverseBytes;
    ReverseBytes(record->prefix[0]);
    ReverseBytes(record->prefix[1]);
    ReverseBytes(record->prefix[2]);
    ReverseBytes(record->trailingWord);
    ReverseBytes(record->trailingValues[0]);
    ReverseBytes(record->trailingValues[1]);
    ReverseBytes(record->trailingValues[2]);
    ReverseBytes(record->trailingValues[3]);
}
}   // namespace f4m_14292aa00

// @f4 0x14292ac80
// BSSystemMonitorMessageRequestMemoryCapture::DoEndianConvert   bssystemmonitormessage.cpp:410
namespace f4m_14292ac90 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords_14292ac90(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292ac90

// @f4 0x14292acf0
// BSSystemMonitorMessageMemoryCaptureBegin::DoEndianConvert   bssystemmonitormessage.cpp:418
namespace f4m_14292ad00 {
static inline void SwapBytes_14292ad00(uint8_t* a, uint8_t* b)
{
    uint8_t temp = *a;
    *a = *b;
    *b = temp;
}

void BSSystemMonitorMessageMemoryCaptureBegin_DoEndianConvert(uint8_t* data)
{
    SwapBytes_14292ad00(&data[0], &data[3]);
    SwapBytes_14292ad00(&data[1], &data[2]);
    SwapBytes_14292ad00(&data[4], &data[7]);
    SwapBytes_14292ad00(&data[5], &data[6]);
    SwapBytes_14292ad00(&data[8], &data[11]);
    SwapBytes_14292ad00(&data[9], &data[10]);
    SwapBytes_14292ad00(&data[16], &data[19]);
    SwapBytes_14292ad00(&data[17], &data[18]);
    SwapBytes_14292ad00(&data[24], &data[27]);
    SwapBytes_14292ad00(&data[25], &data[26]);
    SwapBytes_14292ad00(&data[32], &data[35]);
    SwapBytes_14292ad00(&data[33], &data[34]);
}
}   // namespace f4m_14292ad00

// @f4 0x14292add0
// BSSystemMonitorMessageMemoryCaptureContainer::DoEndianConvert   bssystemmonitormessage.cpp:429
namespace f4m_14292ade0 {
struct ByteSwapTarget_14292ade0
{
    uint8_t unk00;   
    uint8_t unk01;   
    uint8_t unk02;   
    uint8_t unk03;   
    uint8_t unk04;   
    uint8_t unk05;   
    uint8_t unk06;   
    uint8_t unk07;   
    uint8_t unk08;   
    uint8_t unk09;   
    uint8_t unk0A;   
    uint8_t unk0B;   
    uint8_t unk0C;   
    uint8_t unk0D;   
    uint8_t unk0E;   
    uint8_t unk0F;   
    uint8_t unk10;   
    uint8_t unk11;   
    uint8_t unk12;   
    uint8_t unk13;   
    uint8_t unk14;   
    uint8_t unk15;   
    uint8_t unk16;   
    uint8_t unk17;   
    uint8_t unk18;   
    uint8_t unk19;   
    uint8_t unk1A;   
    uint8_t unk1B;   
    uint8_t unk1C;   
    uint8_t unk1D;   
    uint8_t unk1E;   
    uint8_t unk1F;   
    uint8_t unk20;   
    uint8_t unk21;   
    uint8_t unk22;   
    uint8_t unk23;   
    uint8_t unk24;   
    uint8_t unk25;   
    uint8_t unk26;   
    uint8_t unk27;   
    uint8_t unk28;   
    uint8_t unk29;   
    uint8_t unk2A;   
    uint8_t unk2B;   
    uint8_t unk2C;   
    uint8_t unk2D;   
    uint8_t unk2E;   
    uint8_t unk2F;   
    uint8_t unk30;   
    uint8_t unk31;   
    uint8_t unk32;   
    uint8_t unk33;   
    uint8_t unk34;   
    uint8_t unk35;   
    uint8_t unk36;   
    uint8_t unk37;   
    uint8_t unk38;   
    uint8_t unk39;   
    uint8_t unk3A;   
    uint8_t unk3B;   
    uint8_t unk3C;   
    uint8_t unk3D;   
    uint8_t unk3E;   
    uint8_t unk3F;   
    uint8_t unk40;   
    uint8_t unk41;   
    uint8_t unk42;   
    uint8_t unk43;   
    uint8_t unk44;   
    uint8_t unk45;   
    uint8_t unk46;   
    uint8_t unk47;   
    uint8_t unk48;   
    uint8_t unk49;   
    uint8_t unk4A;   
    uint8_t unk4B;   
    uint8_t unk4C;   
    uint8_t unk4D;   
    uint8_t unk4E;   
    uint8_t unk4F;   
    uint8_t unk50;   
    uint8_t unk51;   
    uint8_t unk52;   
    uint8_t unk53;   
};

static inline void SwapBytes_14292ade0(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

void BSSystemMonitorMessageMemoryCaptureContainer_DoEndianConvert(ByteSwapTarget_14292ade0* target)
{
    SwapBytes_14292ade0(target->unk00, target->unk03);
    SwapBytes_14292ade0(target->unk01, target->unk02);
    SwapBytes_14292ade0(target->unk04, target->unk07);
    SwapBytes_14292ade0(target->unk05, target->unk06);
    SwapBytes_14292ade0(target->unk08, target->unk0B);
    SwapBytes_14292ade0(target->unk09, target->unk0A);
    SwapBytes_14292ade0(target->unk4C, target->unk4F);
    SwapBytes_14292ade0(target->unk4D, target->unk4E);
    SwapBytes_14292ade0(target->unk50, target->unk53);
    SwapBytes_14292ade0(target->unk51, target->unk52);
}
}   // namespace f4m_14292ade0

// @f4 0x14292ae90
// BSSystemMonitorMessageMemoryCaptureModule::DoEndianConvert   bssystemmonitormessage.cpp:439
namespace f4m_14292aea0 {
// Byte-swapped file header: three dwords at the start and one at +0x10c.  src: reasoned layout (swap offsets)
struct SwappedHeader14292aea0 {
    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint8_t unk0C[0x100];
    uint8_t count[4];
};

inline void SwapBytes(uint8_t& first, uint8_t& second)
{
    uint8_t temp = first;
    first = second;
    second = temp;
}

inline void SwapDword(uint8_t* bytes)
{
    SwapBytes(bytes[0], bytes[3]);
    SwapBytes(bytes[1], bytes[2]);
}

// src: reasoned name (reverses the byte order of the header's four dword fields in place)
void SwappedHeader_SwapByteOrder_14292aea0(SwappedHeader14292aea0* header)
{
    SwapDword(header->magic);
    SwapDword(header->version);
    SwapDword(header->size);
    SwapDword(header->count);
}
}   // namespace f4m_14292aea0

// @f4 0x14292af40
// BSSystemMonitorMessageMemoryCaptureMisc::DoEndianConvert   bssystemmonitormessage.cpp:448
namespace f4m_14292af50 {
// Byte-swapped file header: three dwords at the start and one at +0x10c.  src: reasoned layout (swap offsets)
struct SwappedHeader14292af50 {
    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint8_t unk0C[0x100];
    uint8_t count[4];
};

inline void SwapBytes_14292af50(uint8_t& first, uint8_t& second)
{
    uint8_t temp = first;
    first = second;
    second = temp;
}

inline void SwapDword_14292af50(uint8_t* bytes)
{
    SwapBytes_14292af50(bytes[0], bytes[3]);
    SwapBytes_14292af50(bytes[1], bytes[2]);
}

// src: reasoned name (reverses the byte order of the header's four dword fields in place)
void SwappedHeader_SwapByteOrder_14292af50(SwappedHeader14292af50* header)
{
    SwapDword_14292af50(header->magic);
    SwapDword_14292af50(header->version);
    SwapDword_14292af50(header->size);
    SwapDword_14292af50(header->count);
}
}   // namespace f4m_14292af50

// @f4 0x14292aff0
// BSSystemMonitorMessageMemoryCaptureAddressSpace::DoEndianConvert   bssystemmonitormessage.cpp:457
namespace f4m_14292b000 {
// src: PC_PDB_2019 0x14292b000

// Byte-reverses a 32-bit field, in place.
inline void BSByteSwap32(char* pBytes)
{
    std::swap(pBytes[0], pBytes[3]);
    std::swap(pBytes[1], pBytes[2]);
}

// Byte-reverses a 64-bit field, in place.
inline void BSByteSwap64(char* pBytes)
{
    std::swap(pBytes[0], pBytes[7]);
    std::swap(pBytes[1], pBytes[6]);
    std::swap(pBytes[2], pBytes[5]);
    std::swap(pBytes[3], pBytes[4]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
    unsigned int uiMessageExtra;     // 0x0c
};

namespace AddressSpaceInfo
{
enum TYPE
{
    TYPE_UNKNOWN = 0
};
}

class BSSystemMonitorMessageMemoryCaptureAddressSpace : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    unsigned __int64    uiAddress;          // 0x10
    char                NameA[128];         // 0x18
    AddressSpaceInfo::TYPE eType;           // 0x98
    unsigned int        uiReserved;         // 0x9c
    unsigned __int64    uiPageSize;         // 0xa0
    unsigned __int64    uiNumPages;         // 0xa8
    bool                bPagingEnabled;     // 0xb0
};

void BSSystemMonitorMessageMemoryCaptureAddressSpace::DoEndianConvert()
{
    BSByteSwap32((char*)&uiMessageType);
    BSByteSwap32((char*)&uiMessageSize);
    BSByteSwap32((char*)&uiMessageFlags);
    BSByteSwap64((char*)&uiAddress);
    BSByteSwap32((char*)&uiPageSize);
    BSByteSwap32((char*)&uiNumPages);
}
}   // namespace f4m_14292b000

// @f4 0x14292b120
// BSSystemMonitorMessageMemoryCaptureReserve::DoEndianConvert   bssystemmonitormessage.cpp:468
namespace f4m_14292b130 {
struct ByteBlock_14292b130 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
};

template <class T>
static inline void Swap_14292b130(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

void BSSystemMonitorMessageMemoryCaptureReserve_DoEndianConvert(ByteBlock_14292b130* block)
{
    Swap_14292b130(block->unk00, block->unk03);
    Swap_14292b130(block->unk01, block->unk02);
    Swap_14292b130(block->unk04, block->unk07);
    Swap_14292b130(block->unk05, block->unk06);
    Swap_14292b130(block->unk08, block->unk0b);
    Swap_14292b130(block->unk09, block->unk0a);
    Swap_14292b130(block->unk10, block->unk17);
    Swap_14292b130(block->unk11, block->unk16);
    Swap_14292b130(block->unk12, block->unk15);
    Swap_14292b130(block->unk13, block->unk14);
    Swap_14292b130(block->unk18, block->unk1b);
    Swap_14292b130(block->unk19, block->unk1a);
}
}   // namespace f4m_14292b130

// @f4 0x14292b200
// BSSystemMonitorMessageMemoryCapturePool::DoEndianConvert   bssystemmonitormessage.cpp:478
namespace f4m_14292b210 {
struct Bytes_14292b210 {
    uint8_t data[0xa4];
};

static inline void SwapBytes_14292b210(uint8_t* a, uint8_t* b)
{
    uint8_t t = *a;
    *a = *b;
    *b = t;
}

static inline void Reverse4_14292b210(uint8_t* p)
{
    SwapBytes_14292b210(p + 0, p + 3);
    SwapBytes_14292b210(p + 1, p + 2);
}

void BSSystemMonitorMessageMemoryCapturePool_DoEndianConvert(Bytes_14292b210* self)
{
    uint8_t* p = self->data;
    Reverse4_14292b210(p + 0x00);
    Reverse4_14292b210(p + 0x04);
    Reverse4_14292b210(p + 0x08);
    SwapBytes_14292b210(p + 0x10, p + 0x17);
    SwapBytes_14292b210(p + 0x11, p + 0x16);
    SwapBytes_14292b210(p + 0x12, p + 0x15);
    SwapBytes_14292b210(p + 0x13, p + 0x14);
    Reverse4_14292b210(p + 0x18);
    Reverse4_14292b210(p + 0xa0);
}
}   // namespace f4m_14292b210

// @f4 0x14292b320
// BSSystemMonitorMessageMemoryCaptureWalkingBlocks::DoEndianConvert   bssystemmonitormessage.cpp:489
namespace f4m_14292b330 {
__forceinline void SwapBytes(uint8_t& left, uint8_t& right) {
    uint8_t temp = left;
    left = right;
    right = temp;
}

__forceinline void SwapEndian32(uint8_t* bytes) {
    SwapBytes(bytes[0], bytes[3]);
    SwapBytes(bytes[1], bytes[2]);
}

struct PackedHeader {
    void BSSystemMonitorMessageMemoryCaptureWalkingBlocks_DoEndianConvert();

    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint32_t unk0c;
    uint8_t offset[4];
    uint32_t unk14;
    uint8_t count[4];
};

// Converts the big-endian header fields in place.
void PackedHeader::BSSystemMonitorMessageMemoryCaptureWalkingBlocks_DoEndianConvert() {
    SwapEndian32(magic);
    SwapEndian32(version);
    SwapEndian32(size);
    SwapEndian32(offset);
    SwapEndian32(count);
}
}   // namespace f4m_14292b330

// @f4 0x14292b3e0
// BSSystemMonitorMessageMemoryCaptureOverlayBlocks::Block::EndianConvert   bssystemmonitormessage.cpp:499
namespace f4m_14292b3f0 {
struct ByteSwapTarget_14292b3f0
{
    uint8_t unk00;   
    uint8_t unk01;   
    uint8_t unk02;   
    uint8_t unk03;   
    uint8_t unk04;   
    uint8_t unk05;   
    uint8_t unk06;   
    uint8_t unk07;   
    uint8_t unk08;   
    uint8_t unk09;   
    uint8_t unk0A;   
    uint8_t unk0B;   
    uint8_t unk0C;   
    uint8_t unk0D;   
    uint8_t unk0E;   
    uint8_t unk0F;   
    uint8_t unk10;   
    uint8_t unk11;   
    uint8_t unk12;   
    uint8_t unk13;   
};

static inline void SwapBytes_14292b3f0(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

void BSSystemMonitorMessageMemoryCaptureOverlayBlocks_Block_EndianConvert(ByteSwapTarget_14292b3f0* target)
{
    SwapBytes_14292b3f0(target->unk00, target->unk03);
    SwapBytes_14292b3f0(target->unk01, target->unk02);
    SwapBytes_14292b3f0(target->unk08, target->unk0B);
    SwapBytes_14292b3f0(target->unk09, target->unk0A);
    SwapBytes_14292b3f0(target->unk10, target->unk13);
    SwapBytes_14292b3f0(target->unk11, target->unk12);
}
}   // namespace f4m_14292b3f0

// @f4 0x14292b450
// BSSystemMonitorMessageMemoryCaptureOverlayBlocks::DoEndianConvert   bssystemmonitormessage.cpp:509
namespace f4m_14292b460 {
// Exchanges two bytes.
inline void SwapByte(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

// Reverses the byte order of the 32-bit value at bytes.
inline void SwapBytes32(uint8_t* bytes)
{
    SwapByte(bytes[0], bytes[3]);
    SwapByte(bytes[1], bytes[2]);
}

// One 32-byte record: three 32-bit fields at 0, 8 and 16 need swapping.
struct SwapRecord {
    uint32_t a;
    uint32_t pad04;
    uint32_t b;
    uint32_t pad0c;
    uint32_t c;
    uint8_t pad14[0xc];
};

// A header of four 32-bit fields (the last is the record count) followed by the records.
struct SwapTable {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t count;
    SwapRecord records[1];
};

// Converts the table between byte orders: the header first, then each record's three fields.
void BSSystemMonitorMessageMemoryCaptureOverlayBlocks_DoEndianConvert(SwapTable* table)
{
    SwapBytes32((uint8_t*)&table->field0);
    SwapBytes32((uint8_t*)&table->field4);
    SwapBytes32((uint8_t*)&table->field8);
    SwapBytes32((uint8_t*)&table->count);
    for (uint32_t i = 0; i < table->count; ++i) {
        SwapRecord& record = table->records[i];
        SwapBytes32((uint8_t*)&record.a);
        SwapBytes32((uint8_t*)&record.b);
        SwapBytes32((uint8_t*)&record.c);
    }
}
}   // namespace f4m_14292b460

// @f4 0x14292b560
// BSSystemMonitorMessageMemoryCaptureEnd::DoEndianConvert   bssystemmonitormessage.cpp:520
namespace f4m_14292b570 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords_14292b570(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292b570

// @f4 0x14292b5d0
// BSSystemMonitorMessagePageFault::BSSystemMonitorMessagePageFault   bssystemmonitormessage.cpp:535
namespace f4m_14292b5e0 {
struct Request_14292b5e0 {
    uint32_t kind;   // 00
    uint32_t a;      // 04
    uint32_t b;      // 08
    char pad0c[4];
    void* x;         // 10
    void* y;         // 18
    void* z;         // 20
    uint32_t c;      // 28
};

// Initializes a kind-1 request (240, 29) with the three pointers.
Request_14292b5e0* BSSystemMonitorMessagePageFault_ctor(Request_14292b5e0* request, void* x, void* y, void* z)
{
    request->a = 0xF0;
    request->b = 0x1D;
    request->kind = 1;
    request->x = x;
    request->y = y;
    request->z = z;
    request->c = 0;
    return request;
}
}   // namespace f4m_14292b5e0

// @f4 0x14292b610
// BSSystemMonitorMessagePageFault::DoEndianConvert   bssystemmonitormessage.cpp:543
namespace f4m_14292b620 {
// src: PC_PDB_2019 0x14292b620

// Byte-reverses a 32-bit field, in place.
inline void BSByteSwap32(char* pBytes)
{
    std::swap(pBytes[0], pBytes[3]);
    std::swap(pBytes[1], pBytes[2]);
}

// Byte-reverses a 64-bit field, in place.
inline void BSByteSwap64(char* pBytes)
{
    std::swap(pBytes[0], pBytes[7]);
    std::swap(pBytes[1], pBytes[6]);
    std::swap(pBytes[2], pBytes[5]);
    std::swap(pBytes[3], pBytes[4]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
    unsigned int uiMessageExtra;     // 0x0c
};

// The stack a page fault was taken on: a depth and that many 32-bit frames.
class BSSystemMonitorStackTrace
{
public:
    void DoEndianConvert()
    {
        BSByteSwap32((char*)&uiDepth);

        for (unsigned int i = 0; i < uiDepth; i++)
            BSByteSwap32((char*)&uiFrames[i]);
    }

    unsigned int uiDepth;            // 0x00
    unsigned int uiFrames[45];       // 0x04
};

class BSSystemMonitorMessagePageFault : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    unsigned __int64        uiThreadID;             // 0x10
    unsigned __int64        uiAddress;              // 0x18
    unsigned __int64        uiAddressSpaceStart;    // 0x20
    BSSystemMonitorStackTrace StackTrace;           // 0x28
};

void BSSystemMonitorMessagePageFault::DoEndianConvert()
{
    BSByteSwap32((char*)&uiMessageType);
    BSByteSwap32((char*)&uiMessageSize);
    BSByteSwap32((char*)&uiMessageFlags);
    BSByteSwap64((char*)&uiThreadID);
    BSByteSwap64((char*)&uiAddress);
    BSByteSwap64((char*)&uiAddressSpaceStart);
    StackTrace.DoEndianConvert();
}
}   // namespace f4m_14292b620

// @f4 0x14292b7c0
// `anonymous namespace'::Swap   bssystemmonitormessage.cpp:21
namespace f4m_14292b7d0 {
// Swaps two bytes.
void Swap_f(uint8_t* a, uint8_t* b)
{
    uint8_t t = *a;
    *a = *b;
    *b = t;
}
}   // namespace f4m_14292b7d0

// @f4 0x14292b7e0
// `anonymous namespace'::Swap32   bssystemmonitormessage.cpp:32
namespace f4m_14292b7f0 {
inline void swapByte(char& a,char& b){char hi=b;char lo=a;a=hi;b=lo;} void Swap32_f(char* p){swapByte(p[0],p[3]);swapByte(p[1],p[2]);}
}   // namespace f4m_14292b7f0

// @f4 0x14292b810
// `anonymous namespace'::Swap64   bssystemmonitormessage.cpp:42
namespace f4m_14292b820 {
// Reverses the eight bytes of the buffer in place.
void Swap64_f(uint8_t* a)
{
    std::swap(a[0], a[7]);
    std::swap(a[1], a[6]);
    std::swap(a[2], a[5]);
    std::swap(a[3], a[4]);
}
}   // namespace f4m_14292b820
