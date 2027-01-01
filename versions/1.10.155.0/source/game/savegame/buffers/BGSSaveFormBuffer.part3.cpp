#include "f4_common.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d092f0
// BGSSaveFormBuffer::BGSSaveFormBuffer   bgssaveformbuffer.cpp:19
namespace f4m_140d09300 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

class BGSSaveGameBuffer {
    char* buffer;
    uint32_t capacity;
    uint32_t size;

public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

#pragma pack(push, 1)
struct BGSNumericIDIndex {
    uint8_t bytes[3];

    BGSNumericIDIndex()
    {
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
    }
};

struct BGSSaveLoadFormInfo {
    uint8_t typeAndSize;
    uint8_t version;
};

struct BGSSaveLoadFormHeader {
    BGSNumericIDIndex formID;
    struct {
        uint32_t changeFlags;
        BGSSaveLoadFormInfo formInfo;
    } changeData;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
    BGSSaveLoadFormHeader header;
    TESObjectREFR* reference;

public:
    BGSSaveFormBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

// src: PC_PDB_2019 0x140d09300
BGSSaveFormBuffer::BGSSaveFormBuffer()
{
    std::memset(&header.changeData, 0, sizeof(header.changeData));
    reference = nullptr;
}
}   // namespace f4m_140d09300

// @f4 0x140d095b0
// BGSSaveFormBuffer::GetOverhead   bgssaveformbuffer.cpp:87
namespace f4m_140d095c0 {
uint64_t GetSizeTypeForSize(uint32_t);
uint64_t GetSizeTypeSize(uint32_t);

uint64_t BGSSaveFormBuffer_GetOverhead(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint64_t callResult1 = GetSizeTypeForSize(value1);
    const uint64_t callResult2 = GetSizeTypeSize(static_cast<uint32_t>(callResult1));
    return (static_cast<uint64_t>((static_cast<uint32_t>(callResult2) + static_cast<uint32_t>(callResult2))) + 9);
}
}   // namespace f4m_140d095c0
