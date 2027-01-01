#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140725110
// PackageEventAction::PackageEventAction   packageeventaction.cpp:55
namespace f4m_140725120 {
struct Memberc
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	Memberc kc;
};
void BGSTopicSubtypeUnion_ctor(void* apThis);

Object* PackageEventAction_ctor(Object* apThis)
{
	BGSTopicSubtypeUnion_ctor(&apThis->kc);
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_140725120

// @f4 0x140725140
// PackageEventAction::~PackageEventAction   packageeventaction.cpp:62
namespace f4m_140725150 {
struct Object;

struct Memberc_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x4];
	Memberc_Object kc;
};

void BGSTopicSubtypeUnion_SetTopic(void*, unsigned int);
void BGSTopicSubtypeUnion_dtor(void*);

void PackageEventAction_dtor(Object* apThis)
{
	apThis->u0 = 0;
	BGSTopicSubtypeUnion_SetTopic(&apThis->kc, 0);
	BGSTopicSubtypeUnion_dtor(&apThis->kc);
}
}   // namespace f4m_140725150

// @f4 0x140725170
// PackageEventAction::GetTopicInfo   packageeventaction.cpp:72
namespace f4m_140725180 {
extern "C" void BGSTopicSubtypeUnion_GetTopicInfo(void* param_rcx, void* param_rdx, uint32_t param_r8, void* param_r9);

void PackageEventAction_GetTopicInfo(void* param_rcx, void* param_rdx)
{
    void* stack_buffer_r9;
    BGSTopicSubtypeUnion_GetTopicInfo((uint8_t*)param_rcx + 0xC, param_rdx, 0, &stack_buffer_r9);
}
}   // namespace f4m_140725180

// @f4 0x1407251a0
// PackageEventAction::Load   packageeventaction.cpp:118
namespace f4m_1407251b0 {
struct TESFile;
struct TESIdleForm;
struct TESTopic;
struct BGSTopicSubtypeUnion;

// src: PDB 1.10.155
void BGSTopicSubtypeUnion_SetTopic(BGSTopicSubtypeUnion* aUnion, TESTopic* aTopic);
void BGSTopicSubtypeUnion_Load(BGSTopicSubtypeUnion* aUnion, TESFile* aFile);
int TESFile_GetTESChunk(TESFile* aFile);
void TESFile_NextChunk(TESFile* aFile);
void TESFile_GetChunkData(TESFile* aFile, unsigned int* outData, unsigned int aSize);

// src: PDB 1.10.155
struct BGSTopicSubtypeUnion
{
  unsigned int value;
};

// src: PDB 1.10.155
struct PackageEventAction
{
  TESIdleForm* pIdle;
  int eType;
  BGSTopicSubtypeUnion topicSubtype;
};

// PackageEventAction::Load  // src: PDB 1.10.155
void PackageEventAction_Load(PackageEventAction* aAction, TESFile* apFile)
{
  unsigned int iid;
  aAction->pIdle = nullptr;
  BGSTopicSubtypeUnion_SetTopic(&aAction->topicSubtype, nullptr);

  while (true)
  {
    int chunk = TESFile_GetTESChunk(apFile);
    switch (chunk)
    {
    case 0x4d414e49:
      TESFile_GetChunkData(apFile, &iid, 4);
      aAction->pIdle = reinterpret_cast<TESIdleForm*>(static_cast<size_t>(iid));
      break;
    case 0x4d414e54:
      TESFile_GetChunkData(apFile, &iid, 4);
      BGSTopicSubtypeUnion_SetTopic(&aAction->topicSubtype, reinterpret_cast<TESTopic*>(static_cast<size_t>(iid)));
      return;
    case 0x4f544450:
      BGSTopicSubtypeUnion_Load(&aAction->topicSubtype, apFile);
      return;
    }
    TESFile_NextChunk(apFile);
  }
}
}   // namespace f4m_1407251b0

// @f4 0x140725260
// PackageEventAction::InitItem   packageeventaction.cpp:155
namespace f4m_140725270 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BGSTopicSubtypeUnion_InitItem(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140725270_6e)(uint64_t);

extern unsigned char DAT_1436cbc98[];
extern unsigned char DAT_1436cb140[];

uint64_t PackageEventAction_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1);
    outputValue1 = value101;
    const uint64_t callResult281 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult281);
    const uint32_t value461 = outputValue1;
    const uint64_t callResult501 = TESForm_GetFormByNumericID(value461);
    const uint64_t callResult821 = RTDynamicCast(callResult501, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cbc98), 0);
    if (!(callResult821 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1) = callResult821;
    } else {
        const uint32_t value971 = outputValue1;
        if (!(value971 == 0)) {
            const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(arg2);
            (*reinterpret_cast<const MemberCallback140725270_6e*>(value1041 + 0x1c8))(arg2);
            *reinterpret_cast<uint64_t*>(arg1) = 0;
        }
    }
    const uint64_t callResult1301 = BGSTopicSubtypeUnion_InitItem(arg1 + 0xc, arg2);
    return callResult1301;
}
}   // namespace f4m_140725270

// @f4 0x140725300
// PackageEventAction::Compare   packageeventaction.cpp:94
namespace f4m_140725310 {
uint64_t BGSTopicSubtypeUnion_Compare(uint64_t, uint64_t);

bool PackageEventAction_Compare(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value2 == value1)) {
        return static_cast<bool>(1);
    }
    const uint64_t callResult1 = BGSTopicSubtypeUnion_Compare((arg1 + 12), (arg2 + 12));
    return static_cast<uint8_t>(callResult1) != 0;
}
}   // namespace f4m_140725310

// @f4 0x140725330
// PackageEventAction::Copy   packageeventaction.cpp:86
namespace f4m_140725340 {
struct Arg1;
struct Object;

struct Memberc_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	Memberc_Arg1 kc;
};

struct Memberc_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	Memberc_Object kc;
};

void BGSTopicSubtypeUnion_Copy(void*, void*);

void PackageEventAction_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	BGSTopicSubtypeUnion_Copy(&apThis->kc, &apArg1->kc);
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
}
}   // namespace f4m_140725340
