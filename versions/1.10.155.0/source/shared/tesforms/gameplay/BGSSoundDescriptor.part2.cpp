#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x1404be960
// BGSSoundDescriptor::~BGSSoundDescriptor   bgssounddescriptor.cpp:18
namespace f4m_1404be970 {
// The destructor of BSISoundDescriptor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

BSISoundDescriptor::~BSISoundDescriptor()
{
}
}   // namespace f4m_1404be970

// @f4 0x1404be980
// BGSSoundDescriptor::InitItem   bgssounddescriptor.cpp:24
namespace f4m_1404be990 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d14d8[];
extern unsigned char DAT_1436cb140[];

void BGSSoundDescriptor_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d14d8), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
        }
    }
}
}   // namespace f4m_1404be990

// @f4 0x1404be9f0
// BGSSoundDescriptor::Load   bgssounddescriptor.cpp:43
namespace f4m_1404bea00 {
struct RecordReader;
uint32_t TESFile_GetTESChunk(RecordReader* reader);
bool TESFile_GetChunkData(RecordReader* reader, void* destination, uint32_t bytes);

struct MovementSettings
{
    void* dispatch;
    uint64_t managerId;
    uint32_t state;

    void BGSSoundDescriptor_Load(RecordReader* reader);
};

void MovementSettings::BGSSoundDescriptor_Load(RecordReader* reader)
{
    if (reader)
    {
        const uint32_t tag = TESFile_GetTESChunk(reader);
        uint32_t savedManagerId;
        if (tag == 'MANG')
        {
            savedManagerId = 0;
            TESFile_GetChunkData(reader, &savedManagerId, sizeof(savedManagerId));
            managerId = savedManagerId;
        }
        else if (tag == 'MANS')
        {
            TESFile_GetChunkData(reader, &state, sizeof(state));
        }
    }
}
}   // namespace f4m_1404bea00

// @f4 0x1404bea70
// BGSSoundDescriptor::DoHasChildForm   bgssounddescriptor.cpp:64
namespace f4m_1404bea80 {
class BGSSoundDescriptor;

bool BGSSoundDescriptor_DoHasChildForm(const BGSSoundDescriptor*)
{
    return false;
}
}   // namespace f4m_1404bea80
