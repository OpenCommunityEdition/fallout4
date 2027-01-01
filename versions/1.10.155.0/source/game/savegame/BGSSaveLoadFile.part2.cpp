#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140cda2e0
// BGSSaveLoadFile::BGSSaveLoadFile   bgssaveloadfile.cpp:18
namespace f4m_140cda2f0 {
struct Manager_140cdaaa0 {
    uint8_t unk00[0x3c];
    uint8_t disabled;       // 3c
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

extern Manager_140cdaaa0* pSaveLoadManager_f;

struct Source_140cda2f0;
struct Object_140cda2f0;

struct Holder_140cda2f0 {
    uint8_t flag;                   // 00
    uint8_t unk01[0x107];
    Object_140cda2f0* object;       // 108
    uint64_t unk110;                // 110
};

Object_140cda2f0* BSFile_ctor(void* memory, Source_140cda2f0* source, uint32_t flag, uint64_t extra, bool last);

Holder_140cda2f0* BGSSaveLoadFile_ctor(Holder_140cda2f0* holder, Source_140cda2f0* source, bool flag, uint32_t extra)
{
    holder->object = 0;
    holder->unk110 = 0;
    holder->flag = 0;
    if (!pSaveLoadManager_f->disabled) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1b0, 0, false);
        holder->object = memory ? BSFile_ctor(memory, source, flag != 0, extra, false) : 0;
    }
    return holder;
}
}   // namespace f4m_140cda2f0

// @f4 0x140cda4b0
// BGSSaveLoadFile::GetFilePosition   bgssaveloadfile.cpp:81
namespace f4m_140cda4c0 {
extern uint64_t pSaveLoadManager_f;

uint64_t BGSSaveLoadFile_GetFilePosition(uint64_t arg1)
{
    const uint64_t value1 = pSaveLoadManager_f;
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x3c);
    if (!(value2 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x114);
        return static_cast<uint64_t>(value3);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x108);
    const int32_t value4 = *reinterpret_cast<const int32_t*>(value3 + 0x60);
    if (!(static_cast<uint32_t>(static_cast<int64_t>(value4)) == 0xffffffffu)) {
        return static_cast<uint64_t>(static_cast<int64_t>(value4));
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x180);
    return value5;
}
}   // namespace f4m_140cda4c0

// @f4 0x140cda6a0
// BGSSaveLoadFileEntry::BGSSaveLoadFileEntry   bgssaveloadfile.cpp:137
namespace f4m_140cda6b0 {
// src: PC_PDB_2019 0x140cda6b0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint64_t BGSSaveLoadFileEntry_ctor(uint8_t* a0, uint8_t* a1, uint32_t a2)
{
    uint64_t v0;
    uint8_t* r0;
    *(uint32_t*)((uint8_t*)(a0 + 0x34) + 4) = (uint32_t)0xffffffff; *(uint32_t*)(a0 + 0x34) = (uint32_t)0xffffffff;
    *(uint32_t*)(a0 + 0x60) = a2;
    *(uint64_t*)(a0 + 0x8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    ((uint64_t*)(a0 + 0x18))[0] = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x30) = 0;
    *(uint64_t*)(a0 + 0x3c) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x44) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x4c) = 0;
    *(uint16_t*)(a0 + 0x64) = (uint16_t)0x0;
    *(uint8_t*)(a0 + 0x66) = (uint8_t)0x0;
    *(uint64_t*)(a0 + 0x50) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x58) = (uint64_t)0;
    v0 = strlen((const char*)a1);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = MemoryManager_Allocate(DAT_1438cc980, (v0 + (uint64_t)1), 0, false);
    *(uint64_t*)(a0) = (uint64_t)r0;
    strcpy_s((char*)r0, (v0 + (uint64_t)1), (const char*)a1);
    return (uint64_t)a0;
}
}   // namespace f4m_140cda6b0

// @f4 0x140cda9f0
// BGSSaveLoadFileEntry::GetPlayerName   bgssaveloadfile.cpp:355
namespace f4m_140cdaa00 {
struct LazyObject {
    void* source;
    void* object;

    void BGSSaveLoadFileEntry_LoadData();
    void* BGSSaveLoadFileEntry_GetPlayerName();
};

// Returns the object, creating it first when it does not exist yet.
void* LazyObject::BGSSaveLoadFileEntry_GetPlayerName()
{
    if (!object) {
        BGSSaveLoadFileEntry_LoadData();
    }
    return object;
}
}   // namespace f4m_140cdaa00

// @f4 0x140cdabf0
// BGSSaveLoadFileEntry::CalculateFileTime   bgssaveloadfile.cpp:271
namespace f4m_140cdac00 {
struct Manager_140cdaaa0;

extern Manager_140cdaaa0* pSaveLoadManager_f;

union Object_140cdac00 {
    uint64_t full;                 
    struct {
        uint32_t low;              
        uint32_t high;             
    } halves;
};

struct InputObject_140cdac00 {
    void* unk00;                   
    uint8_t unk08[0x48];           
    Object_140cdac00 cached;  
};

struct WorkBuffer_140cdac00 {
    uint8_t data[0x110];           
};

struct ParseResult_140cdac00 {
    uint32_t status;               
    uint32_t unk04;                
    uint64_t unk08;                
};

struct ExtractedValue_140cdac00 {
    uint64_t unk00;                
    uint64_t value;                
    uint64_t unk10;                
    uint64_t unk18;                
};

void BGSSaveLoadManager_GetFullPath(void* manager, void* source, WorkBuffer_140cdac00* work, uint32_t flags);
void BSSystemFile_ctor(ParseResult_140cdac00* result, WorkBuffer_140cdac00* work, uint32_t a, uint32_t b, uint8_t c, uint64_t d, uint8_t e);
uint32_t BSSystemFile_DoGetInfo(ParseResult_140cdac00* result, ExtractedValue_140cdac00* out);
void BSSystemFile_dtor(ParseResult_140cdac00* result);

void BGSSaveLoadFileEntry_CalculateFileTime(InputObject_140cdac00* object)
{
    if (object->cached.halves.high != 0 || object->cached.halves.low != 0)
        return;

    ParseResult_140cdac00 result;
    ExtractedValue_140cdac00 extracted;
    WorkBuffer_140cdac00 work;

    BGSSaveLoadManager_GetFullPath((*reinterpret_cast<void**>(&pSaveLoadManager_f)), object->unk00, &work, 0);
    BSSystemFile_ctor(&result, &work, 0, 0, 0, 0, 0);

    if ((result.status & 0x3fffffff) == 0)
    {
        uint32_t code = BSSystemFile_DoGetInfo(&result, &extracted);
        result.status = (result.status & 0x80000000u) | code;
        if (code == 0)
            object->cached.full = extracted.value;
    }

    BSSystemFile_dtor(&result);
}
}   // namespace f4m_140cdac00

// @f4 0x140cdad70
// BGSSaveLoadFileEntry::LoadData   bgssaveloadfile.cpp:224
namespace f4m_140cdad80 {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x58];
	unsigned int u60;
	unsigned char u64;
	unsigned char u65;
	unsigned char u66;
};

struct Result1
{
	char pad00[0x258];
	unsigned int u258;
};

extern unsigned __int64 pSaveLoadManager_f;
unsigned __int64 BGSSaveLoadManager_OpenSaveFile(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int);
Result1* BSSaveDataSystemUtility_QInstance();
void BGSSaveLoadFileEntry_LoadData_2(Object*, unsigned __int64);
void BGSSaveLoadManager_CloseSaveFile(unsigned __int64, unsigned __int64, unsigned int);

void BGSSaveLoadFileEntry_LoadData(Object* apThis)
{
	if (!apThis->u64)
	{
	if (!apThis->u65)
	{
	unsigned __int64 r0 = BGSSaveLoadManager_OpenSaveFile(pSaveLoadManager_f, apThis->u0, 0, 1, apThis->u60);
	if (!r0)
	{
	apThis->u65 = 1;
	return;
	}
	Result1* r1 = BSSaveDataSystemUtility_QInstance();
	if (!r1->u258)
	{
	BGSSaveLoadFileEntry_LoadData_2(apThis, r0);
	apThis->u66 = 0;
	}
	else
	{
	unsigned int v0 = r1->u258;
	if (v0 == 1)
	{
	apThis->u66 = (unsigned char)v0;
	}
	}
	BGSSaveLoadManager_CloseSaveFile(pSaveLoadManager_f, r0, 0);
	}
	}
}
}   // namespace f4m_140cdad80
