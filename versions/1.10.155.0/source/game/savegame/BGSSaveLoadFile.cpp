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

// @f4 0x140cda3b0
// BGSSaveLoadFile::~BGSSaveLoadFile   bgssaveloadfile.cpp:40
namespace f4m_140cda3c0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFile_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
}
}   // namespace f4m_140cda3c0

// @f4 0x140cda3d0
// BGSSaveLoadFile::Read   bgssaveloadfile.cpp:45
namespace f4m_140cda3e0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFile_Read(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[5](value1);
    *reinterpret_cast<uint64_t*>((value1 + 0x8)) += reinterpret_cast<uint64_t>(result3);
}
}   // namespace f4m_140cda3e0

// @f4 0x140cda400
// BGSSaveLoadFile::Write   bgssaveloadfile.cpp:50
namespace f4m_140cda410 {
// A file object whose concrete write routine sits at vtable slot 0x30 (BSFile::DoWrite).
struct BSFileVtbl {
    char pad[0x30];
    __int64(__fastcall* DoWrite)(void* apFile, const void* apBuffer, unsigned __int64 aiBytes);
};

struct BSFile {
    BSFileVtbl* vtable;             // 0x00
    __int64 m_uiAbsoluteCurrentPos; // 0x08

    __int64 DoWrite(const void* apBuffer, unsigned __int64 aiBytes) {
        return vtable->DoWrite(this, apBuffer, aiBytes);
    }
};

// src: PDB 1.10.155
struct BGSSaveLoadFile {
    char pSaveFileName[260];             // 0x000
    BSFile* pFile;                       // 0x108
    unsigned int iSimulatedFileSize;     // 0x110
    unsigned int iSimulatedFilePosition; // 0x114

    unsigned __int64 Write(const void* apBuffer, unsigned __int64 aiBytes);
};

// src: PDB 1.10.155 (the save/load manager behind pSaveLoadManager)
struct BGSSaveLoadManager {
    char pad[0x3C];
    bool bSimulatedMode;
};

extern BGSSaveLoadManager* pSaveLoadManager_f; // src: PDB 1.10.155

// src: PDB 1.10.155  BGSSaveLoadFile::Write
unsigned __int64 BGSSaveLoadFile::Write(const void* apBuffer, unsigned __int64 aiBytes) {
    if (pSaveLoadManager_f->bSimulatedMode) {
        unsigned int iSize = iSimulatedFileSize;
        unsigned int iPosition = iSimulatedFilePosition;
        unsigned int iRoom = iSize - iPosition;
        if (aiBytes > iRoom) {
            iSimulatedFileSize = iSimulatedFileSize - iRoom + (unsigned int)aiBytes;
        }
        unsigned int iNewPosition = iSimulatedFilePosition + (unsigned int)aiBytes;
        iSimulatedFilePosition = iNewPosition;
        return aiBytes;
    }

    BSFile* pFile = this->pFile;
    __int64 iWritten = pFile->DoWrite(apBuffer, aiBytes);
    pFile->m_uiAbsoluteCurrentPos += iWritten;
    return iWritten;
}
}   // namespace f4m_140cda410

// @f4 0x140cda480
// BGSSaveLoadFile::Open   bgssaveloadfile.cpp:73
namespace f4m_140cda490 {
extern char* pSaveLoadManager_f;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BGSSaveLoadFile_Open(char* arg0)
{
    char* value1 = pSaveLoadManager_f;
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x3C));
    if (value2 != 0) {
        return true;
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x108));
    char* value4 = *reinterpret_cast<char**>(value3);
    return (*reinterpret_cast<bool (***)(char*, uint32_t, uint32_t)>(value3))[9](value3, 0, 0);
}
}   // namespace f4m_140cda490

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

// @f4 0x140cda4f0
// BGSSaveLoadFile::GetFileSize   bgssaveloadfile.cpp:89
namespace f4m_140cda500 {
extern char* pSaveLoadManager_f;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFile_GetFileSize(char* arg0)
{
    char* value1 = pSaveLoadManager_f;
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x3C));
    if (value2 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x110));
        return value5;
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x108));
    char* value4 = *reinterpret_cast<char**>(value3);
    return (*reinterpret_cast<uint32_t (***)(char*)>(value3))[8](value3);
}
}   // namespace f4m_140cda500

// @f4 0x140cda520
// BGSSaveLoadFile::SeekSet   bgssaveloadfile.cpp:98
namespace f4m_140cda530 {
struct Type_145a735c8;
struct Object;
class Type2_108;

struct Type_145a735c8
{
	char pad00[0x3c];
	unsigned char u3c;
};

struct Object
{
	char pad00[0x108];
	Type2_108* p108;
	char pad110[0x4];
	unsigned int u114;
};

class Type2_108
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned __int64, unsigned int);
};

extern Type_145a735c8* pSaveLoadManager_f;
extern unsigned int NiFile_ms_iSeekSet;

void BGSSaveLoadFile_SeekSet(Object* apThis, unsigned int auiArg1)
{
	Type_145a735c8* v0 = pSaveLoadManager_f;
	if (pSaveLoadManager_f->u3c)
	{
	apThis->u114 = (unsigned int)auiArg1;
	return;
	}
	apThis->p108->V7((int)((unsigned int)auiArg1), NiFile_ms_iSeekSet);
}
}   // namespace f4m_140cda530

// @f4 0x140cda560
// BGSSaveLoadFile::SeekCurrent   bgssaveloadfile.cpp:106
namespace f4m_140cda570 {
struct Type_145a735c8;
struct Object;
class Type2_108;

struct Type_145a735c8
{
	char pad00[0x3c];
	unsigned char u3c;
};

struct Object
{
	char pad00[0x108];
	Type2_108* p108;
	char pad110[0x4];
	unsigned int u114;
};

class Type2_108
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned __int64, unsigned int);
};

extern Type_145a735c8* pSaveLoadManager_f;
extern unsigned int NiFile_ms_iSeekCur;

void BGSSaveLoadFile_SeekCurrent(Object* apThis, unsigned int auiArg1)
{
	Type_145a735c8* v0 = pSaveLoadManager_f;
	if (pSaveLoadManager_f->u3c)
	{
	apThis->u114 = apThis->u114 + (unsigned int)auiArg1;
	return;
	}
	apThis->p108->V7((int)((unsigned int)auiArg1), NiFile_ms_iSeekCur);
}
}   // namespace f4m_140cda570

// @f4 0x140cda5a0
// BGSSaveLoadFile::GetFileName   bgssaveloadfile.cpp:114
namespace f4m_140cda5b0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BGSSaveLoadFile_GetFileName(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value1 != 0) {
        return (value1 + 0x6C);
    }
    return "Unknown";
}
}   // namespace f4m_140cda5b0

// @f4 0x140cda5c0
// BGSSaveLoadFile::CreateFileA   bgssaveloadfile.cpp:124
namespace f4m_140cda5d0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_140cda5d0
{
    explicit ScopedMemoryContext_140cda5d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140cda5d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSFile;

class BGSSaveLoadFile
{
public:
    BGSSaveLoadFile(const char* apFileName, bool abWrite, unsigned int aiBufferSize) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    static BGSSaveLoadFile* CreateFileA(const char* apFileName, bool abWrite, unsigned int aiBufferSize);

    char pSaveFileName[260];
    BSFile* pFile;
    unsigned int iSimulatedFileSize;
    unsigned int iSimulatedFilePosition;
};

// src: PC_PDB_2019 0x140cda5d0
BGSSaveLoadFile* BGSSaveLoadFile::CreateFileA(const char* apFileName, bool abWrite, unsigned int aiBufferSize)
{
    ScopedMemoryContext_140cda5d0 context(0x58);
    return new BGSSaveLoadFile(apFileName, abWrite, aiBufferSize);
}
}   // namespace f4m_140cda5d0

// @f4 0x140cda680
// BGSSaveLoadFile::SetSaveFileName   bgssaveloadfile.cpp:119
namespace f4m_140cda690 {
// Copies a_source into a 260-character buffer (MAX_PATH) with the bounds-checked C runtime copy.
void BGSSaveLoadFile_SetSaveFileName(char* a_buffer, const char* a_source)
{
	strcpy_s(a_buffer, 260, a_source);
}
}   // namespace f4m_140cda690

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

// @f4 0x140cda770
// BGSSaveLoadFileEntry::~BGSSaveLoadFileEntry   bgssaveloadfile.cpp:146
namespace f4m_140cda780 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_dtor(char* arg0)
{
    int value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value2, false);
    int value5 = DAT_1438cce00;
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value5 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value6, false);
    int value10 = DAT_1438cce00;
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value10 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value11, false);
    int value15 = DAT_1438cce00;
    char* value16 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value15 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value16, false);
    int value20 = DAT_1438cce00;
    char* value21 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value20 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value21, false);
    int value25 = DAT_1438cce00;
    char* value26 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value25 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value26, false);
}
}   // namespace f4m_140cda780

// @f4 0x140cda8c0
// BGSSaveLoadFileEntry::SaveGame   bgssaveloadfile.cpp:159
namespace f4m_140cda8d0 {
struct BGSSaveLoadFileEntry;

class BGSSaveLoadManager
{
public:
    void RemoveSaveGame(BGSSaveLoadFileEntry* entry);
};

struct SaveFile_140cda8d0
{
    char pad00;
};

struct BGSSaveLoadFileEntry
{
    SaveFile_140cda8d0* file;           // 0x00
    char pad08[0x60 - 8];
    uint32_t id;                        // 0x60

    bool BGSSaveLoadFileEntry_SaveGame();
};

extern BGSSaveLoadManager* pSaveLoadManager_f;

bool BGSSaveLoadManager_IsSaveFileNameGenerated(SaveFile_140cda8d0* file);
bool BGSSaveLoadManager_IsSaveFileNameAutosave(SaveFile_140cda8d0* file);
bool BGSSaveLoadManager_IsSaveFileNameQuicksave(SaveFile_140cda8d0* file);
bool BGSSaveLoadManager_IsSaveFileNameExitsave(SaveFile_140cda8d0* file);
bool BGSSaveLoadManager_SaveGame(BGSSaveLoadManager* manager, SaveFile_140cda8d0* file, uint32_t id, uint32_t flags, bool flag);
void BGSSaveLoadManager_DeleteSaveFile(BGSSaveLoadManager* manager, SaveFile_140cda8d0* file, uint32_t id, uint32_t flags);

bool BGSSaveLoadFileEntry::BGSSaveLoadFileEntry_SaveGame()
{
    if (BGSSaveLoadManager_IsSaveFileNameGenerated(file) || BGSSaveLoadManager_IsSaveFileNameAutosave(file) || BGSSaveLoadManager_IsSaveFileNameQuicksave(file) || BGSSaveLoadManager_IsSaveFileNameExitsave(file))
    {
        if (!BGSSaveLoadManager_SaveGame(pSaveLoadManager_f, 0, id, 0, true))
            return false;
        BGSSaveLoadManager_DeleteSaveFile(pSaveLoadManager_f, file, id, 0);
    }
    else
    {
        if (!BGSSaveLoadManager_SaveGame(pSaveLoadManager_f, file, id, 0, true))
            return false;
    }
    pSaveLoadManager_f->RemoveSaveGame(this);
    return true;
}
}   // namespace f4m_140cda8d0

// @f4 0x140cda980
// BGSSaveLoadFileEntry::LoadGame   bgssaveloadfile.cpp:184
namespace f4m_140cda990 {
void BGSSaveLoadManager_LoadGame(char*, char*, uint32_t, uint32_t, uint8_t, uint8_t);
extern char* pSaveLoadManager_f;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_LoadGame(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = pSaveLoadManager_f;
    BGSSaveLoadManager_LoadGame(value3, value2, value1, 0, 0x1, 0x0);
}
}   // namespace f4m_140cda990

// @f4 0x140cda9b0
// BGSSaveLoadFileEntry::DeleteGame   bgssaveloadfile.cpp:190
namespace f4m_140cda9c0 {
void BGSSaveLoadManager_DeleteSaveFile(char*, char*, uint32_t, uint32_t);
void BGSSaveLoadManager_RemoveSaveGame(char*, char*);
extern char* pSaveLoadManager_f;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_DeleteGame(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = pSaveLoadManager_f;
    BGSSaveLoadManager_DeleteSaveFile(value3, value2, value1, 0);
    char* value5 = pSaveLoadManager_f;
    BGSSaveLoadManager_RemoveSaveGame(value5, arg0);
}
}   // namespace f4m_140cda9c0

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

// @f4 0x140cdaa20
// BGSSaveLoadFileEntry::GetPlayerLevel   bgssaveloadfile.cpp:393
namespace f4m_140cdaa30 {
struct LazyIndex {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    int index;
};

void BGSSaveLoadFileEntry_LoadData(LazyIndex* self);

// BGSSaveLoadFileEntry_GetPlayerLevel: returns the index, computing it on first use (-1 means not computed).  src: reasoned name (placeholder kept)
int BGSSaveLoadFileEntry_GetPlayerLevel(LazyIndex* self)
{
    if (self->index == -1)
        BGSSaveLoadFileEntry_LoadData(self);
    return self->index;
}
}   // namespace f4m_140cdaa30

// @f4 0x140cdaa50
// BGSSaveLoadFileEntry::GetPlayTime   bgssaveloadfile.cpp:366
namespace f4m_140cdaa60 {
// A game object whose cached data pointer is created on first access.
// src: reasoned from the lazy-init getter at 0x140cdaa60 and its initializer
// at 0x140cdad80 (which allocates through the global allocator).
struct CachedDataHolder {
    char pad[0x20];
    void* data;  // +0x20
};

void BGSSaveLoadFileEntry_LoadData(CachedDataHolder* self);

// Returns the cached data, creating it on first access.
void* CachedDataHolder_GetData(CachedDataHolder* self)
{
    if (!self->data)
        BGSSaveLoadFileEntry_LoadData(self);
    return self->data;
}
}   // namespace f4m_140cdaa60

// @f4 0x140cdaa80
// BGSSaveLoadFileEntry::GetNeedsSync   bgssaveloadfile.cpp:414
namespace f4m_140cdaa90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    uint16_t unk64;
    uint8_t unk66;
};

unsigned int BGSSaveLoadFileEntry_GetNeedsSync(UnkObject* self) {
    return self->unk66;
}
}   // namespace f4m_140cdaa90

// @f4 0x140cdaa90
// BGSSaveLoadFileEntry::GetScreenshot   bgssaveloadfile.cpp:204
namespace f4m_140cdaaa0 {
struct Manager_140cdaaa0;
struct Entry_140cdaaa0;
struct Target_140cdaaa0;

struct Request_140cdaaa0 {
	void* unk00;
	uint8_t unk08[0x3c];
	uint32_t unk44;
	uint32_t unk48;
	uint32_t unk4c;
	uint8_t unk50[0x10];
	uint32_t unk60;
	uint8_t unk64;
};

extern Manager_140cdaaa0* pSaveLoadManager_f;

Entry_140cdaaa0* BGSSaveLoadManager_OpenSaveFile(Manager_140cdaaa0* manager, void* source, uint32_t first, uint32_t second, uint32_t extra);
void BGSSaveLoadFileEntry_LoadData_2(Request_140cdaaa0* request, Entry_140cdaaa0* entry);
void BGSSaveLoadHeader_LoadScreenshot(Target_140cdaaa0* target, Entry_140cdaaa0* entry, uint32_t a, uint32_t b, uint32_t c, uint32_t mode, uint32_t d);
void BGSSaveLoadManager_CloseSaveFile(Manager_140cdaaa0* manager, Entry_140cdaaa0* entry, uint32_t flags);

void BGSSaveLoadFileEntry_GetScreenshot(Request_140cdaaa0* request, uint32_t mode, Target_140cdaaa0* target, uint32_t last)
{
	uint32_t a, b, c;
	if (mode == 0) {
		a = request->unk4c;
		b = request->unk44;
		c = request->unk48;
	} else {
		c = b = a = 0;
	}
	Entry_140cdaaa0* entry = BGSSaveLoadManager_OpenSaveFile(pSaveLoadManager_f, request->unk00, 0, 0, request->unk60);
	if (entry) {
		if (!request->unk64)
			BGSSaveLoadFileEntry_LoadData_2(request, entry);
		BGSSaveLoadHeader_LoadScreenshot(target, entry, a, b, c, mode, last);
		BGSSaveLoadManager_CloseSaveFile(pSaveLoadManager_f, entry, 0);
	}
}
}   // namespace f4m_140cdaaa0

// @f4 0x140cdab60
// BGSSaveLoadFileEntry::GetScreenshotHeight   bgssaveloadfile.cpp:340
namespace f4m_140cdab70 {
struct Object;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
};

void BGSSaveLoadFileEntry_LoadData();

unsigned int BGSSaveLoadFileEntry_GetScreenshotHeight(Object* apThis, unsigned int auiArg1)
{
	BGSSaveLoadFileEntry_LoadData();
	if (!(unsigned int)auiArg1)
	{
	return apThis->u48;
	}
	return 0;
}
}   // namespace f4m_140cdab70

// @f4 0x140cdaba0
// BGSSaveLoadFileEntry::GetSaveCreationFileTime   bgssaveloadfile.cpp:378
namespace f4m_140cdabb0 {
extern "C" void BGSSaveLoadFileEntry_LoadData(void* self);

struct FUN_140cdabb0_Struct {
    uint64_t unk00[11];
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" void BGSSaveLoadFileEntry_GetSaveCreationFileTime(FUN_140cdabb0_Struct* self, uint64_t* out)
{
    if (self->unk5c == 0 && self->unk58 == 0) {
        BGSSaveLoadFileEntry_LoadData(self);
    }
    *out = *reinterpret_cast<uint64_t*>(&self->unk58);
}
}   // namespace f4m_140cdabb0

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

// @f4 0x140cdaca0
// BGSSaveLoadFileEntry::SetSaveTime   bgssaveloadfile.cpp:328
namespace f4m_140cdacb0 {
// An object holding a pair of 32-bit values at +0x58/+0x5C (its earlier fields are not known here).
struct ValuePairHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	int m_first;   // 58
	int m_second;  // 5C

	void BGSSaveLoadFileEntry_SetSaveTime(int a_first, int a_second);
};

// Sets both values of the pair.
void ValuePairHolder::BGSSaveLoadFileEntry_SetSaveTime(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
}
}   // namespace f4m_140cdacb0

// @f4 0x140cdacb0
// BGSSaveLoadFileEntry::GetScreenShotsSize   bgssaveloadfile.cpp:347
namespace f4m_140cdacc0 {
extern "C" void BGSSaveLoadFileEntry_LoadData(void* self);

extern "C" uint32_t BGSSaveLoadFileEntry_GetScreenShotsSize(void* self)
{
    BGSSaveLoadFileEntry_LoadData(self);
    uint32_t a = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x44);
    BGSSaveLoadFileEntry_LoadData(self);
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x48);
    return (a * b) << 2;
}
}   // namespace f4m_140cdacc0

// @f4 0x140cdad00
// BGSSaveLoadFileEntry::IsExitsave   bgssaveloadfile.cpp:298
namespace f4m_140cdad10 {
void BGSSaveLoadManager_IsSaveFileNameExitsave(void*);

void BGSSaveLoadFileEntry_IsExitsave(void* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameExitsave(*(void**)apArg1);
}
}   // namespace f4m_140cdad10

// @f4 0x140cdad10
// BGSSaveLoadFileEntry::IsQuicksave   bgssaveloadfile.cpp:303
namespace f4m_140cdad20 {
void BGSSaveLoadManager_IsSaveFileNameQuicksave(void*);

void BGSSaveLoadFileEntry_IsQuicksave(void* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameQuicksave(*(void**)apArg1);
}
}   // namespace f4m_140cdad20

// @f4 0x140cdad20
// BGSSaveLoadFileEntry::IsAutosave   bgssaveloadfile.cpp:308
namespace f4m_140cdad30 {
void BGSSaveLoadManager_IsSaveFileNameAutosave(void*);

void BGSSaveLoadFileEntry_IsAutosave(void* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameAutosave(*(void**)apArg1);
}
}   // namespace f4m_140cdad30

// @f4 0x140cdad30
// BGSSaveLoadFileEntry::IsModded   bgssaveloadfile.cpp:313
namespace f4m_140cdad40 {
void BGSSaveLoadManager_IsSaveFileNameModded(void*);

void BGSSaveLoadFileEntry_IsModded(void* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameModded(*(void**)apArg1);
}
}   // namespace f4m_140cdad40

// @f4 0x140cdad40
// BGSSaveLoadFileEntry::IsCorrupt   bgssaveloadfile.cpp:318
namespace f4m_140cdad50 {
struct ResourceLoad
{
    bool Failed() const
    {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x65);
    }
};

void BGSSaveLoadFileEntry_LoadData(ResourceLoad* load);

bool BGSSaveLoadFileEntry_IsCorrupt(ResourceLoad* load)
{
    if (load->Failed())
        return true;

    BGSSaveLoadFileEntry_LoadData(load);
    return load->Failed();
}
}   // namespace f4m_140cdad50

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

// @f4 0x140cdae10
// BGSSaveLoadFileEntry::LoadData   bgssaveloadfile.cpp:254
namespace f4m_140cdae20 {
extern "C" void BGSSaveLoadHeader_LoadHeaderData(void* self, void* a);
extern "C" bool BGSSaveLoadManager_IsSaveFileNameCustom(void* self, void* a);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* pSaveLoadManager_f;
extern "C" void* DAT_1438cc980;
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t size, const char* src);

struct Cls_140cdae20 {
    void* unk00;
    uint8_t unk08[0x10];
    void* unk18;
    uint8_t unk20[0x44];
    uint8_t unk64;
};

extern "C" void BGSSaveLoadFileEntry_LoadData_2(Cls_140cdae20* self, void* a)
{
    BGSSaveLoadHeader_LoadHeaderData(a, self);
    char* ptr = static_cast<char*>(self->unk00);
    if (BGSSaveLoadManager_IsSaveFileNameCustom(pSaveLoadManager_f, ptr)) {
        void* rbx = self->unk18;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        int64_t len = -1;
        char* rax = static_cast<char*>(self->unk00);
        do {
            ++len;
        } while (rax[len] != 0);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, (uint64_t)(len + 1), 0, false);
        self->unk18 = mem;
        strcpy_s(static_cast<char*>(mem), (size_t)(len + 1), static_cast<const char*>(self->unk00));
    }
    self->unk64 = 1;
}
}   // namespace f4m_140cdae20

// @f4 0x140cdaef0
// BGSSaveLoadFileEntry::GetScreenshotHeight   bgssaveloadfile.h:83
namespace f4m_140cdaf00 {
void BGSSaveLoadFileEntry_LoadData(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFileEntry_GetScreenshotHeight_2(char* arg0)
{
    BGSSaveLoadFileEntry_LoadData(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x48));
    return value2;
}
}   // namespace f4m_140cdaf00

// @f4 0x140cdaf10
// BGSSaveLoadFileEntry::GetScreenshotWidth   bgssaveloadfile.h:82
namespace f4m_140cdaf20 {
void BGSSaveLoadFileEntry_LoadData(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFileEntry_GetScreenshotWidth(char* arg0)
{
    BGSSaveLoadFileEntry_LoadData(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x44));
    return value2;
}
}   // namespace f4m_140cdaf20
