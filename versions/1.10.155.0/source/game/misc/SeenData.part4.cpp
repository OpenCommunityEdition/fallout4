#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140d56bb0
// SeenData::IsSeenBitTrue   seendata.cpp:54
namespace f4m_140d56bc0 {
struct Bits
{
    uint8_t unknown000[8];
    uint32_t words[1];
};

bool SeenData_IsSeenBitTrue(Bits* object, uint32_t index, uint32_t slot)
{
    uint32_t position = (slot << 4) + index;
    uint32_t word_index = position >> 5;
    uint32_t word = object->words[word_index];
    uint32_t bit = position - (word_index << 5);
    return (word & (1u << bit)) != 0;
}
}   // namespace f4m_140d56bc0

// @f4 0x140d56be0
// SeenData::IsSeenBitTrue   seendata.cpp:64
namespace f4m_140d56bf0 {
struct Bitset_140d56bf0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t words[1];
};

bool SeenData_IsSeenBitTrue_2(Bitset_140d56bf0* bitset, int index)
{
    int wordIndex = (int)((uint32_t)index >> 5);
    int bitIndex = (int)(index - ((uint32_t)wordIndex << 5));

    return (bitset->words[wordIndex] & (1 << bitIndex)) != 0;
}
}   // namespace f4m_140d56bf0

// @f4 0x140d56c10
// SeenData::SetSeenBit   seendata.cpp:83
namespace f4m_140d56c20 {
class SeenData
{
public:
    virtual ~SeenData();
    bool SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal);

    unsigned int pSeenBits[8];
};

// src: PC_PDB_2019 0x140d56c20
bool SeenData::SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal)
{
    unsigned int uiIndex = aiX + (aiY << 4);
    unsigned int uiWord = uiIndex / 32;
    unsigned int uiBit = uiIndex - uiWord * 32;
    unsigned int* pBits = &pSeenBits[uiWord];
    bool bWasSet = (*pBits & (1 << uiBit)) != 0;
    if (abVal)
        *pBits |= 1 << uiBit;
    else
        *pBits &= ~(1 << uiBit);
    return bWasSet;
}
}   // namespace f4m_140d56c20

// @f4 0x140d56c60
// SeenData::SetSeenBit   seendata.cpp:94
namespace f4m_140d56c70 {
struct Bitset_140d56c70
{
    char pad00[8];
    uint32_t words[1];      // 0x08

    bool SeenData_SetSeenBit(uint32_t index, bool value);
};

bool Bitset_140d56c70::SeenData_SetSeenBit(uint32_t index, bool value)
{
    uint32_t word = index >> 5;
    uint32_t bit = index - (word << 5);
    uint32_t* p = &words[word];
    bool old = (*p & (1 << bit)) != 0;
    if (value)
        *p |= 1 << bit;
    else
        *p &= ~(1 << bit);
    return old;
}
}   // namespace f4m_140d56c70

// @f4 0x140d56f80
// SeenData::GetPosForCoord   seendata.cpp:199
namespace f4m_140d56f90 {
// src: PC_PDB_2019 0x140d56f90

extern "C" float SeenData_fPosSize;

class SeenData {
public:
    virtual ~SeenData();
    unsigned int* pSeenBits;

    static void GetPosForCoord(NiPoint3 const& aCoord, bool abInterior, int& aiOutX, int& aiOutY);
};

static __forceinline float FastFloor(float f) {
    float fi = (float)(int)f;
    if (f - fi >= 0.0f)
        return fi;
    return fi - 1.0f;
}
void SeenData::GetPosForCoord(NiPoint3 const& aCoord, bool abInterior, int& aiOutX, int& aiOutY) {
    if (abInterior) {
        int xGrid = ((int)aCoord.x - 2048) & 0xFFFFF000;
        int yGrid = ((int)aCoord.y - 2048) & 0xFFFFF000;
        aiOutX = (int)aCoord.x - xGrid - 2048;
        aiOutX /= (int)SeenData_fPosSize;
        aiOutY = (int)aCoord.y - yGrid - 2048;
        aiOutY /= (int)SeenData_fPosSize;
    } else {
        int xFloor = (int)FastFloor(aCoord.x);
        int yFloor = (int)FastFloor(aCoord.y);
        aiOutX = (int)FastFloor(aCoord.x) - (xFloor & 0xFFFFF000);
        aiOutX /= (int)SeenData_fPosSize;
        aiOutY = (int)FastFloor(aCoord.y) - (yFloor & 0xFFFFF000);
        aiOutY /= (int)SeenData_fPosSize;
    }
}
}   // namespace f4m_140d56f90

// @f4 0x140d57100
// IntSeenData::IntSeenData   seendata.cpp:269
namespace f4m_140d57110 {
// src: PC_PDB_2019 0x140d57110 (class layout from the same build)
class SeenData
{
public:
    SeenData() { memset(unk08, 0, sizeof(unk08)); }
    virtual ~SeenData();

    uint8_t unk08[32];   // 08
};

class IntSeenData : public SeenData
{
public:
    IntSeenData(char acSectionX, char acSectionY);

    char cSectionX;              // 28
    char cSectionY;              // 29
    IntSeenData* pNextSection;   // 30
};

IntSeenData::IntSeenData(char acSectionX, char acSectionY)
    : cSectionX(acSectionX), cSectionY(acSectionY), pNextSection(0)
{
}
}   // namespace f4m_140d57110

// @f4 0x140d57180
// IntSeenData::SaveGame   seendata.cpp:305
namespace f4m_140d57190 {
struct ByteWriter_140d57190
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

int BGSSaveGameBuffer_StartVariableSizedValue(ByteWriter_140d57190* writer);
void BGSSaveGameBuffer_SaveVariableSizedValue(ByteWriter_140d57190* writer, uint32_t count, int marker);
void BGSSaveGameBuffer_SaveDataEndian(ByteWriter_140d57190* writer, const void* src, uint32_t elemSize, uint32_t count, int flags);
void BGSSaveGameBuffer_ExpandBuffer(ByteWriter_140d57190* writer, uint32_t newCapacity);

// src: RTTI (class name; virtual slot 1)
class IntSeenData
{
public:
    virtual ~IntSeenData();
    virtual void IntSeenData_SaveGame(ByteWriter_140d57190* writer);

    char pad08[0x28 - 0x8];
    uint8_t flag28;             // 0x28
    uint8_t flag29;             // 0x29
    char pad2A[0x30 - 0x2A];
    IntSeenData* next;          // 0x30
};

void IntSeenData::IntSeenData_SaveGame(ByteWriter_140d57190* writer)
{
    uint32_t count = 0;
    int marker = BGSSaveGameBuffer_StartVariableSizedValue(writer);
    for (IntSeenData* node = this; node; node = node->next)
    {
        uint8_t value = node->flag28;
        uint32_t newSize = writer->size + 1;
        if (newSize > writer->capacity)
            BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
        writer->data[writer->size] = value;
        writer->size = newSize;
        value = node->flag29;
        newSize = writer->size + 1;
        if (newSize > writer->capacity)
            BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
        writer->data[writer->size] = value;
        writer->size = newSize;
        BGSSaveGameBuffer_SaveDataEndian(writer, &node->pad08, 0x20, 4, 0);
        ++count;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, count, marker);
}
}   // namespace f4m_140d57190

// @f4 0x140d57270
// IntSeenData::LoadGame   seendata.cpp:327
namespace f4m_140d57280 {
// src: PC_PDB_2019 0x140d57280
// Game/misc/SeenData.cpp

class BGSLoadFormBuffer;

struct SEEN_DATA
{
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
};

class SeenData
{
public:
    SeenData() : Data() {}

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;

    SEEN_DATA Data; // +0x08
};

class IntSeenData : public SeenData
{
public:
    IntSeenData(char acSectionX, char acSectionY)
        : cSectionX(acSectionX), cSectionY(acSectionY), pNextSection(0) {}

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    char cSectionX;            // +0x28
    char cSectionY;            // +0x29
    IntSeenData* pNextSection; // +0x30
};

extern "C"
{
    void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElemSize);
    unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadFormBuffer* apBuffer);
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

void IntSeenData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    IntSeenData* pData = this;

    for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
    {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->cSectionX, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->cSectionY, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->Data, 0x20, 4);

        if (uiIndex < uiCount - 1)
            pData->pNextSection = new IntSeenData(0, 0);

        pData = pData->pNextSection;
    }
}
}   // namespace f4m_140d57280

// @f4 0x142aa3b10
// `dynamic initializer for 'SeenData::fPosSize''   seendata.cpp:33
namespace f4m_142aa3b20 {
extern float CELL_WIDTH_FLOAT;
extern float DAT_142c6a45c;
extern float SeenData_fPosSize;

void init_fPosSize()
{
	SeenData_fPosSize = DAT_142c6a45c * CELL_WIDTH_FLOAT;
}
}   // namespace f4m_142aa3b20
