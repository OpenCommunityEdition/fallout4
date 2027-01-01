#include "f4_common.h"


// 1.10.163: 0x141b351c0
namespace f4m_141b351c0 {
void FUN_141b38280(uint32_t handle, const void* msg, uint32_t size);

struct MsgPacket {
    uint8_t f0;
    uint8_t f1;
    uint16_t f2;
    uint8_t f4;
    uint8_t f5;
    uint8_t data[26];
};

struct MsgStruct {
    uint8_t kind;
    uint8_t pad01[0x07];
    uint32_t handle;
    uint32_t flag;
    uint8_t pad10[0x23a0];
    uint8_t data[3];
};

// src: unknown
void FUN_141b351c0(MsgStruct* self) {
    if (self->kind == 1) {
        MsgPacket pkt;
        memset(&pkt, 0, sizeof(pkt));
        pkt.f0 = 5;
        pkt.f1 = 1;
        pkt.f4 = 0;
        pkt.f5 = 0;
        FUN_141b38280(self->handle, &pkt, sizeof(pkt));
    }
    if (self->flag != 0 && self->kind == 1) {
        MsgPacket pkt;
        memset(&pkt, 0, sizeof(pkt));
        pkt.f0 = 5;
        pkt.f1 = 2;
        pkt.data[0] = self->data[0];
        pkt.data[1] = self->data[1];
        pkt.data[2] = self->data[2];
        FUN_141b38280(self->handle, &pkt, sizeof(pkt));
    }
}
}   // namespace f4m_141b351c0

// 1.10.163: 0x141b352b0
namespace f4m_141b352b0 {
// Sends a fixed output report to the pad when it is in state 1.


struct PadDevice
{
    uint8_t state;          // 0x00
    uint8_t reserved[7];    // 0x01
    int32_t padIndex;       // 0x08
};

int FUN_141b38280(int padIndex, unsigned char* report, unsigned short length);

void FUN_141b352b0(PadDevice* device)
{
    if (device->state == 1)
    {
        int padIndex = device->padIndex;
        unsigned char report[32] = {};
        report[0] = 5;
        report[2] = 3;
        FUN_141b38280(padIndex, report, sizeof(report));
    }
}
}   // namespace f4m_141b352b0

// 1.10.163: 0x141b35350
namespace f4m_141b35350 {
// One slot of a HID device table (devices are written through HidD_* output reports) (4 slots of 0x23b8 bytes at DAT_145b5ce00).
struct HidDeviceSlot
{
    unsigned char state;      // 00 1 = connected
    __declspec(align(8)) unsigned int deviceId;    // 08 id the output routine looks the device up by
    char data[0x23b8 - 0x0c];    // rest of the slot, not used here
};

extern HidDeviceSlot DAT_145b5ce00[4];

// Writes an output report of the given length to the HID device with this id.
int FUN_141b38280(unsigned int deviceId, const unsigned char* report, unsigned short length);

// Sends report 5 / command 3 to every connected device of the table.
void FUN_141b35350()
{
    for (int i = 0; i < 4; ++i) {
        HidDeviceSlot* slot = &DAT_145b5ce00[i];
        if (slot && slot->state == 1) {
            unsigned char report[32] = {};
            report[0] = 5;
            report[2] = 3;
            FUN_141b38280(slot->deviceId, report, sizeof(report));
        }
    }
}
}   // namespace f4m_141b35350

// 1.10.163: 0x141b353e0
namespace f4m_141b353e0 {
struct TargetRecord
{
    bool flag;
    unsigned char pad01[7];
    int code;
    unsigned char pad0c[4];
};

struct LocalPayload
{
    unsigned char bytes[0x20];
};

void FUN_141b38280(int code, const LocalPayload* payload, unsigned int size);

// src: PC_PDB_2019 0x141b353e0
void FUN_141b353e0(const TargetRecord* record)
{
    if (!record)
        return;

    if (record->flag == true)
    {
        LocalPayload payload = {};
        payload.bytes[0] = 5;
        payload.bytes[2] = 3;
        FUN_141b38280(record->code, &payload, 0x20);
    }
}
}   // namespace f4m_141b353e0
