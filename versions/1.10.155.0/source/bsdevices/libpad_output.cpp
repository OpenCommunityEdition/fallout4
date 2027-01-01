#include "f4_common.h"
#include <string.h>

// @f4 0x141b33e30
// ?_libpadGetHostBdAddr@@YAHHPEAUScePadBdAddr@@@Z
namespace f4m_141b33e40 {
struct Source_141b33e40
{
    void* unk00;
    uint32_t kind;
};

struct Buffer_141b33e40
{
    uint8_t b0;
    uint8_t rest[63];
};

void* getDeviceByHandle(void* context, uint8_t flag);
int libpadReceiveFeatureReport(uint32_t kind, void* out, uint32_t outSize);

uint32_t libpadGetHostBdAddr(void* context, uint8_t* result)
{
    Source_141b33e40* source = (Source_141b33e40*)getDeviceByHandle(context, 1);
    if (source == 0)
        return 0x80920007;

    Buffer_141b33e40 buffer;
    memset(&buffer, 0, sizeof(buffer));
    (&buffer.b0)[0] = 0x12;

    if (libpadReceiveFeatureReport(source->kind, &buffer, 0x10) != 0)
        return 0x809200ff;

    memset(result, 0, 8);
    result[0] = buffer.rest[14];
    result[1] = buffer.rest[13];
    result[2] = buffer.rest[12];
    result[3] = buffer.rest[11];
    result[4] = buffer.rest[10];
    result[5] = buffer.rest[9];
    return 0;
}
}   // namespace f4m_141b33e40

// @f4 0x141b33f20
// ?_libpadGetPadBdAddr@@YAHHPEAUScePadBdAddr@@@Z
namespace f4m_141b33f30 {
struct HidDeviceContext
{
    uint64_t unk00;
};

struct HidDeviceHandle
{
    uint64_t unk00;
    uint32_t handle;
};

HidDeviceHandle* getDeviceByHandle(HidDeviceContext* context, bool flag);
int32_t libpadReceiveFeatureReport(uint32_t handle, uint8_t* reportBuffer, uint32_t reportSize);

int32_t libpadGetPadBdAddr(HidDeviceContext* context, uint8_t* outAddress)
{
    HidDeviceHandle* device = getDeviceByHandle(context, true);
    if (device == 0)
    {
        return static_cast<int32_t>(0x80920007);
    }

    uint8_t report[64];
    memset(report, 0, sizeof(report));
    report[0] = 0x12;
    if (libpadReceiveFeatureReport(device->handle, report, 16) != 0)
    {
        return static_cast<int32_t>(0x809200ff);
    }

    memset(outAddress, 0, 8);
    outAddress[0] = report[6];
    outAddress[1] = report[5];
    outAddress[2] = report[4];
    outAddress[3] = report[3];
    outAddress[4] = report[2];
    outAddress[5] = report[1];
    return 0;
}
}   // namespace f4m_141b33f30

// @f4 0x141b341b0
// ?_libpadSetAudioOutPath@@YAHHW4ScePadAudioOutPath@@@Z
namespace f4m_141b341c0 {
struct PadDeviceSlot {
    uint64_t unk00;
    uint32_t deviceId;
};

struct PadCommandPacket {
    uint8_t command;
    uint8_t reserved;
    uint8_t param;
    uint8_t unk03;
    uint32_t unk04;
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

PadDeviceSlot* getDeviceByHandle(uint32_t handle, bool requireOpen);
int libpadSendFeatureReport(uint32_t deviceId, const void* data, uint32_t size);

// src: reasoned name 0x141b341c0
uint32_t libpadSetAudioOutPath(uint32_t handle, uint32_t param) {
    PadDeviceSlot* slot = getDeviceByHandle(handle, true);
    if (!slot) {
        return 0x80920007u;
    }

    PadCommandPacket packet;
    uint64_t* head = (uint64_t*)&packet;
    *head = 0;
    packet.command = 0xe0;
    packet.reserved = 0;
    packet.param = static_cast<uint8_t>(param);
    packet.unk08 = 0;
    packet.unk10 = 0;
    packet.unk18 = 0;
    packet.unk20 = 0;
    packet.unk28 = 0;
    packet.unk30 = 0;
    packet.unk38 = 0;

    int res = libpadSendFeatureReport(slot->deviceId, &packet, 3);
    if (res != 0) {
        res = static_cast<int>(0x809200ffu);
    }
    return static_cast<uint32_t>(res);
}
}   // namespace f4m_141b341c0

// @f4 0x141b34250
// ?_libpadSetHostBdAddr@@YAHHPEAUScePadBdAddr@@@Z
namespace f4m_141b34260 {
// A paired device's address and its 128-bit key, as handed to libpadSetHostBdAddr.  src: reasoned name
struct DeviceKeyRecord
{
    uint8_t address[6];    // 00 (most significant byte first)
    uint64_t key[2];       // 08
};

// The open connection getDeviceByHandle returns.  src: reasoned name
struct DeviceConnection
{
    void* pOwner;          // 00
    uint32_t uiHandle;     // 08
};

struct DeviceManager;

DeviceConnection* getDeviceByHandle(DeviceManager* apManager, bool abOpen);
int libpadSendFeatureReport(uint32_t auiHandle, const uint8_t* apCommand, uint32_t auiSize);

// src: reasoned name (unbound): sends command 0x13 (address in reverse byte order, then the key); returns 0 or an
// HRESULT-style error (0x80920007 = no connection, 0x809200ff = the send failed).
int libpadSetHostBdAddr(DeviceManager* apManager, const DeviceKeyRecord* apRecord)
{
    DeviceConnection* pConnection = getDeviceByHandle(apManager, true);
    if (!pConnection)
        return 0x80920007;

    uint8_t command[64];
    memset(command, 0, sizeof(command));
    command[0] = 0x13;
    command[6] = apRecord->address[0];
    command[5] = apRecord->address[1];
    command[4] = apRecord->address[2];
    command[3] = apRecord->address[3];
    command[2] = apRecord->address[4];
    command[1] = apRecord->address[5];
    memcpy(&command[7], apRecord->key, sizeof(apRecord->key));
    int iResult = libpadSendFeatureReport(pConnection->uiHandle, command, 0x17);
    if (iResult)
        iResult = 0x809200ff;
    return iResult;
}
}   // namespace f4m_141b34260
