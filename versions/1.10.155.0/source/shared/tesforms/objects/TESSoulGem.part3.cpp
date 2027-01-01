#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>

// @f4 0x14035b940
// TESSoulGem::GetSoulLevelValue   tessoulgem.cpp:151
namespace f4m_14035b950 {
extern uint32_t DAT_1436e78f0;
extern uint32_t DAT_1436e7920;
extern uint32_t DAT_1436e7950;
extern uint32_t DAT_1436e7980;
extern uint32_t DAT_1436e79b0;
// src: reasoned selection of a configured value by its one-based category.
uint32_t GetConfiguredCategoryValue(uint32_t category) {
  uint32_t value = 0;
  switch (category) {
  case 1:
    value = DAT_1436e78f0;
    break;
  case 2:
    value = DAT_1436e7920;
    break;
  case 3:
    value = DAT_1436e7950;
    break;
  case 4:
    value = DAT_1436e7980;
    break;
  case 5:
    value = DAT_1436e79b0;
    break;
  default:
    break;
  }
  return value;
}
}   // namespace f4m_14035b950

// @f4 0x14035b980
// TESSoulGem::LoadImpl   tessoulgem.cpp:65
namespace f4m_14035b990 {
// The parsed record the chunk handler reads from.  src: reasoned name
struct Record {
    uint8_t m_pad00[0x2b8];
    uint32_t m_field2b8;  // +0x2b8
};

// The object the chunk data is stored on.  src: reasoned name
struct ChunkTarget {
    uint8_t m_pad00[0x168];
    uint64_t m_field168;  // +0x168
    uint8_t m_field170;   // +0x170
    uint8_t m_field171;   // +0x171
};

// Reads the record's chunk type.  src: traced callee
extern "C" int TESFile_GetTESForm(Record* record);
// Reads a chunk payload into a buffer.  src: traced callee
extern "C" void TESFile_GetChunkData(Record* record, void* buffer, int size);

// Handles the sound chunks of a record.  src: reasoned name
void HandleSoundChunk(ChunkTarget* self, Record* record, uint32_t chunkType)
{
    if (record == 0)
        return;

    int kind = TESFile_GetTESForm(record);
    if (kind != 0x36)
        return;

    switch (chunkType) {
    case 0x304d414e:  // 'NAM0'
        if (record->m_field2b8 == 8) {
            uint32_t value;
            TESFile_GetChunkData(record, &value, 4);
            self->m_field168 = value;
        }
        break;
    case 0x4c554f53:  // 'SOUL'
        if (record->m_field2b8 == 1)
            TESFile_GetChunkData(record, &self->m_field170, 1);
        break;
    case 0x50434c53:  // 'SLCP'
        if (record->m_field2b8 == 1)
            TESFile_GetChunkData(record, &self->m_field171, kind - 0x35);
        break;
    }
}
}   // namespace f4m_14035b990

// @f4 0x14035ba60
// TESSoulGem::InitItemImpl   tessoulgem.cpp:100
namespace f4m_14035ba70 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e79d0[];
extern unsigned char DAT_1436cb140[];

void TESSoulGem_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x168);
    outputValue1 = value1;
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value5);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e79d0), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = callResult4;
    return;
}
}   // namespace f4m_14035ba70

// @f4 0x1429ca780
// `anonymous namespace'::`dynamic initializer for 'sSoulGemFactory''   tessoulgem.cpp:17
namespace f4m_1429ca790 {
extern void* sSoulGemFactory_f;
extern void* DAT_142c82138[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoulGemFactory();
int atexit_f(void (*apFunc)());

void init_sSoulGemFactory()
{
	IFormFactory_RegisterFormFactory(0x36, &sSoulGemFactory_f);
	sSoulGemFactory_f = DAT_142c82138;
	atexit_f(destroy_sSoulGemFactory);
}
}   // namespace f4m_1429ca790
