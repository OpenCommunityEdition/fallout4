#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1407fd5b0
// BGSLOSData::~BGSLOSData   bgslosdata.cpp:107
namespace f4m_1407fd5c0 {
// The live-object counter every reference-counted engine object updates.
// src: reasoned name
extern long NiRefObject_ms_uiObjects;

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// Returns the block to the engine heap.  src: reasoned name
static inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

// The engine's base class for reference-counted objects: the vtable at 0 and
// the count at 8.  src: RTTI (??_7NiRefObject@@6B@)
struct NiRefObject {
    long refCount;  // 0x08

    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
    virtual void DeleteThis();
};

// The LOD/scene data object: two heap blocks over the reference base.
// src: RTTI (??_7BGSLOSData@@6B@)
struct BGSLOSData : NiRefObject {
    void* m_pBlock10;  // 0x10
    void* m_pBlock18;  // 0x18

    ~BGSLOSData() throw();
};

// Releases both owned blocks and the reference base.
// src: RTTI (the class key names this destructor; its scalar deleting
// destructor calls it)
BGSLOSData::~BGSLOSData()
{
    FreeBlock(m_pBlock10);
    FreeBlock(m_pBlock18);
}
}   // namespace f4m_1407fd5c0

// @f4 0x1407fd650
// BGSLOSData::CheckLOS   bgslosdata.cpp:117
namespace f4m_1407fd660 {
bool IsBitSet_1407fdea0(const unsigned char* data, unsigned int bit);

static unsigned int CountZeros(unsigned int word)
{
    unsigned int zeros = 0;
    for (unsigned int probe = 1; !(word & probe); probe <<= 1)
        ++zeros;
    return zeros;
}

class BGSLOSData : public NiRefObject
{
public:
    unsigned char* pLOSData;
    unsigned short* pQuadGridOffsetArray;
    unsigned int uiLOSDataSize;
    unsigned short usIndexCount;

    bool CheckLOS(unsigned int auiOffset, unsigned short ausIndex) const;
};

// src: PC_PDB_2019 0x1407fd660
bool BGSLOSData::CheckLOS(unsigned int auiOffset, unsigned short ausIndex) const
{
    unsigned int pos = 1;
    const unsigned char* header = pLOSData + auiOffset;
    unsigned int uifactors[2];
    uifactors[0] = *header & 0xF;
    uifactors[1] = *header >> 4;
    const unsigned char* bits = header + 1;

    bool state = IsBitSet_1407fdea0(bits, 0);
    unsigned int total = 0;
    do
    {
        unsigned int factor = uifactors[!state];
        unsigned int word = *(const unsigned int*)(bits + (pos >> 3)) >> (pos & 7);
        unsigned int zeros = CountZeros(word);
        unsigned int width = zeros + factor;
        pos += width + 1 + zeros;
        state = !state;
        unsigned int mask = (1u << width) - 1;
        total += (((word >> (zeros + 1)) & mask) | (1u << width)) - (1u << factor) + 1;
    } while (total <= ausIndex);
    return state;
}
}   // namespace f4m_1407fd660

// @f4 0x1407fd740
// BGSLOSData::GetFullLOSData   bgslosdata.cpp:150
namespace f4m_1407fd750 {
// src: PC_PDB_2019 0x1407fd750
class BGSLOSData : public NiRefObject
{
public:
    void GetFullLOSData(unsigned int auiOffset, unsigned char* apFullLOSData,
        unsigned int auiStartBit, unsigned int auiCount) const;

private:
    unsigned char* pLOSData;
    unsigned short* pQuadGridOffsetArray;
    unsigned int uiLOSDataSize;
    unsigned short usIndexCount;
};

// src: PC_PDB_2019 0x1407fde70
class BGSLOSUtilities
{
public:
    static void SetBit(unsigned char* data, unsigned int bit, bool value);
    static bool TestBit(unsigned char* data, unsigned int bit);
};

// src: PC_PDB_2019 0x1407fd750
void BGSLOSData::GetFullLOSData(unsigned int auiOffset, unsigned char* apFullLOSData,
    unsigned int auiStartBit, unsigned int auiCount) const
{
    unsigned char* header = pLOSData + auiOffset;
    unsigned int uifactors[2];
    uifactors[0] = *header & 0xF;
    uifactors[1] = *header >> 4;
    unsigned char* compressedData = header + 1;

    unsigned int inputBit = 0;
    unsigned int firstBit = inputBit++;
    bool blocked = BGSLOSUtilities::TestBit(compressedData, firstBit);
    unsigned int outputBit = 0;
    while (outputBit < auiCount)
    {
        unsigned int factor = uifactors[!blocked];
        unsigned int bitOffset = inputBit & 7;
        unsigned int bits = *reinterpret_cast<const unsigned int*>(
            compressedData + (static_cast<size_t>(inputBit) >> 3)) >> bitOffset;

        unsigned int prefixLength = 0;
        unsigned int prefixMask = 1;
        while ((bits & prefixMask) == 0)
        {
            prefixMask <<= 1;
            ++prefixLength;
        }

        unsigned int payloadLength = prefixLength + factor;
        unsigned int runBase = 1u << payloadLength;
        bits >>= prefixLength + 1;
        inputBit += payloadLength + prefixLength + 1;
        unsigned int runLength = ((bits & (runBase - 1)) | runBase) - (1u << factor) + 1;
        if (!blocked)
        {
            unsigned int endBit = outputBit + runLength;
            for (unsigned int bit = outputBit; bit < endBit; ++bit)
            {
                BGSLOSUtilities::SetBit(apFullLOSData, bit + auiStartBit, true);
            }
        }
        blocked = !blocked;
        outputBit += runLength;
    }
}
}   // namespace f4m_1407fd750

// @f4 0x1407fd890
// BGSLOSData::SetLOSData   bgslosdata.cpp:188
namespace f4m_1407fd8a0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned int u20;
	unsigned short u24;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BGSLOSData_SetLOSData(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned short auiArg3)
{
	unsigned __int64 v0 = apThis->u10;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u10 = auiArg1;
	apThis->u20 = (unsigned int)auiArg2;
	apThis->u24 = (unsigned short)((unsigned short)auiArg3);
}
}   // namespace f4m_1407fd8a0

// @f4 0x1407fd920
// BGSLOSData::SetQuadGridOffsetArray   bgslosdata.cpp:200
namespace f4m_1407fd930 {
// MemoryManager::Instance globals (src: reasoned)
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void __fastcall MemoryManager_UpdateInitState(char *a1, unsigned int *a2); // MemoryManager::UpdateInitState
void __fastcall MemoryManager_Deallocate(unsigned char *a1, void *a2, int a3); // MemoryManager::Deallocate

// BGSLOSData::SetQuadGridOffsetArray  // src: PDB 1.10.155
// Sets the quad grid offset array, deallocating the previous one.
void __fastcall BGSLOSData_SetQuadGridOffsetArray(void *a_this, unsigned short *apOffsetArray)
{
    unsigned short *pQuadGridOffsetArray = *(unsigned short **)((char *)a_this + 0x18);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((char *)DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, pQuadGridOffsetArray, 0);
    *(unsigned short **)((char *)a_this + 0x18) = apOffsetArray;
}
}   // namespace f4m_1407fd930

// @f4 0x1407fd990
// BGSLOSData::`scalar deleting destructor'
namespace f4m_1407fd9a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSLOSData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLOSData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSLOSData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407fd9a0

// @f4 0x1407fda40
// BitReader::ReadGolombCode   bgslosdata.cpp:24
namespace f4m_1407fda50 {
// src: PC_PDB_2019 0x1407fda50

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, ReadGolombCode, LoadValue and CountTrailingZeros with their parameters)
class BitReader
{
public:
    unsigned int ReadGolombCode(unsigned int auiFactor);
    unsigned int LoadValue(unsigned int auiOffset) const;
    unsigned int CountTrailingZeros(unsigned int auiValue) const;

    unsigned char* pInput;
    unsigned int uiPosition;
};

unsigned int BitReader::LoadValue(unsigned int auiOffset) const
{
    return *reinterpret_cast<unsigned int*>(pInput + auiOffset);
}

unsigned int BitReader::CountTrailingZeros(unsigned int auiValue) const
{
    unsigned int uiCount = 0;
    unsigned int uiMask = 1;
    while (!(auiValue & uiMask))
    {
        uiMask += uiMask;
        ++uiCount;
    }
    return uiCount;
}

unsigned int BitReader::ReadGolombCode(unsigned int auiFactor)
{
    unsigned int uiValue = LoadValue(uiPosition >> 3) >> (uiPosition & 7);
    unsigned int uiQuotient = CountTrailingZeros(uiValue);
    unsigned int uiBits = uiQuotient + auiFactor;
    uiPosition += uiQuotient + 1 + uiBits;
    uiValue >>= uiQuotient + 1;
    return ((uiValue & ((1u << uiBits) - 1)) | (1u << uiBits)) - (1u << auiFactor);
}
}   // namespace f4m_1407fda50
