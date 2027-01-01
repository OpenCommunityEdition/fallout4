#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140d551b0
// MemoryManagerFile::MemoryManagerFile   memorymanagerfile.cpp:23
namespace f4m_140d551c0 {
void BSSystemFile_ctor(char*, char*, uint32_t, uint32_t, uint8_t, uint64_t, uint8_t);
extern char DAT_142d3d9f0[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MemoryManagerFile_ctor(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3d9f0;
    uint32_t value1 = 2 - 1;
    BSSystemFile_ctor((arg0 + 0x8), arg1, value1, 2, 0x0, 0x0, 0x0);
    return arg0;
}
}   // namespace f4m_140d551c0

// @f4 0x140d55200
// MemoryManagerFile::~MemoryManagerFile   memorymanagerfile.cpp:27
namespace f4m_140d55210 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d3d9f0[];
void BSSystemFile_dtor(void* apThis);
void IMemoryManagerFile_dtor(Object* apThis);

void MemoryManagerFile_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d3d9f0;
	BSSystemFile_dtor(&apThis->k8);
	IMemoryManagerFile_dtor(apThis);
}
}   // namespace f4m_140d55210

// @f4 0x140d55230
// MemoryManagerFile::Read   memorymanagerfile.cpp:38
namespace f4m_140d55240 {
uint32_t BSSystemFile_DoRead(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Read(char* arg0, char* arg1, char* arg2)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoRead((arg0 + 0x8), arg1, arg2, &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace f4m_140d55240

// @f4 0x140d55260
// MemoryManagerFile::Write   memorymanagerfile.cpp:52
namespace f4m_140d55270 {
uint32_t BSSystemFile_DoWrite(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Write(char* arg0, char* arg1, char* arg2)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoWrite((arg0 + 0x8), arg1, arg2, &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace f4m_140d55270

// @f4 0x140d55290
// MemoryManagerFile::Size   memorymanagerfile.cpp:64
namespace f4m_140d552a0 {
uint32_t BSSystemFile_DoGetSize(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Size(char* arg0)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoGetSize((arg0 + 0x8), &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace f4m_140d552a0

// @f4 0x140d552c0
// MemoryManagerFile::Seek   memorymanagerfile.cpp:78
namespace f4m_140d552d0 {
extern "C" int BSSystemFile_DoSeek(void* field, int64_t offset, uint32_t zero, void* out);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[8];
    uint32_t m_uFlags;  // 0x08
};

// src: reasoned name — seeks and keeps the high flag bit.
void MemoryManagerFile_Seek(Self* self, int32_t offset)
{
    int64_t newPosition;
    int result = BSSystemFile_DoSeek(&self->m_uFlags, offset, 0, &newPosition);
    self->m_uFlags = (self->m_uFlags & 0x80000000) | result;
}
}   // namespace f4m_140d552d0

// @f4 0x140d553d0
// IMemoryManagerFile::`scalar deleting destructor'
namespace f4m_140d553e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMemoryManagerFile_dtor(void*, int);

void* IMemoryManagerFile_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IMemoryManagerFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d553e0

// @f4 0x140d55430
// IMemoryManagerFileFactory::`scalar deleting destructor'
namespace f4m_140d55440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMemoryManagerFileFactory_dtor(void*, int);

void* IMemoryManagerFileFactory_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IMemoryManagerFileFactory_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d55440

// @f4 0x140d55490
// MemoryManagerFile::`scalar deleting destructor'
namespace f4m_140d554a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d3d9f0[];
void BSSystemFile_dtor(void* apThis);
void IMemoryManagerFile_dtor(Object* apThis);

Object* MemoryManagerFile_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d3d9f0;
	BSSystemFile_dtor(&apThis->k8);
	IMemoryManagerFile_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140d554a0

// @f4 0x140d55500
// `anonymous namespace'::MemoryManagerFileFactory::`scalar deleting destructor'
namespace f4m_140d55510 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142d3da20[];
void IMemoryManagerFileFactory_dtor(Object* apThis);

Object* MemoryManagerFileFactory_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d3da20;
	IMemoryManagerFileFactory_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140d55510

// @f4 0x140d55560
// `anonymous namespace'::MemoryManagerFileFactory::CloseSingletonFile   memorymanagerfile.cpp:224
namespace f4m_140d55570 {
// src: PC_PDB_2019 0x140d55570 = `anonymous namespace'::MemoryManagerFileFactory::CloseSingletonFile (facts: Mathisto). Kept as FUN_: the anonymous-namespace decorated name carries a per-file hash (?A0x89b154ec) that cannot be reproduced here.

struct Task {
    virtual void Execute(uint32_t flags);
};

struct TaskObject {
    uint8_t unk00[8];
    Task task;          // +0x08
    uint8_t unk10[0x10];
    long refCount;      // +0x20
};

bool MemoryManagerFileFactory_CloseSingletonFile(TaskObject* self, Task** out)
{
    bool closed = (*out == &self->task) && (_InterlockedCompareExchange(&self->refCount, 0, 1) == 1);
    if (closed) {
        _mm_mfence();
        (*out)->Execute(0);
        *out = 0;
    }
    return closed;
}
}   // namespace f4m_140d55570

// @f4 0x140d55690
// `anonymous namespace'::MemoryManagerFileFactory::OpenSingletonFile   memorymanagerfile.cpp:191
namespace f4m_140d556a0 {
struct FileHandle;
void BSSystemFile_ctor(FileHandle* handle, const char* path, uint32_t mode, uint32_t share, bool flag0, void* extra,
                   bool flag1) throw();

// The open file behind a memory manager file; set up by the engine's own code.
struct FileHandle {
    FileHandle(const char* path) throw() { BSSystemFile_ctor(this, path, 1, 2, false, 0, false); }

    uint64_t storage[2];
};

// A file the memory manager writes its reports to.  src: RTTI
class MemoryManagerFile {
public:
    MemoryManagerFile(const char* path) throw() : handle(path) {}

    virtual void Unk00() throw();

    FileHandle handle;
};

// A flag that one user at a time can claim.
struct ClaimFlag {
    bool TryClaim() throw()
    {
        bool claimed = _InterlockedCompareExchange(&state, 1, 0) == 0;
        if (claimed) {
            _mm_mfence();
        }
        return claimed;
    }

    long state;
};

// Hands out the one memory manager file it has room for.
struct MemoryManagerFileFactory {
    bool MemoryManagerFileFactory_OpenSingletonFile(const char* path, MemoryManagerFile** file) throw();

    uint64_t unk00;
    uint64_t storage[3];
    ClaimFlag inUse;
};

// Opens the file in the factory's own storage when it is not in use yet; false when it is.
bool MemoryManagerFileFactory::MemoryManagerFileFactory_OpenSingletonFile(const char* path, MemoryManagerFile** file) throw()
{
    bool claimed = inUse.TryClaim();
    if (claimed) {
        *file = new (storage) MemoryManagerFile(path);
    }
    return claimed;
}
}   // namespace f4m_140d556a0

// @f4 0x142aa3700
// `anonymous namespace'::`dynamic initializer for 'theFactory''   memorymanagerfile.cpp:247
namespace f4m_142aa3710 {
extern unsigned char DAT_143790290[];
extern void* DAT_145ac6420;
void atexit_f(void (*)());
void destroy_theFactory();

void init_theFactory()
{
    DAT_145ac6420 = DAT_143790290;
    atexit_f(destroy_theFactory);
}
}   // namespace f4m_142aa3710

// @f4 0x142bdc3a0
// `anonymous namespace'::`dynamic atexit destructor for 'theFactory''
namespace f4m_142bdc3b0 {
class FileFactory;
// The destructor of the base class, still without a name in the symbol map.
void IMemoryManagerFileFactory_dtor(FileFactory* factory);

namespace {
class MemoryManagerFileFactory
{
public:
    virtual ~MemoryManagerFileFactory() { IMemoryManagerFileFactory_dtor(reinterpret_cast<FileFactory*>(this)); }
};
}
extern uint64_t DAT_143790290;

// Exit-time destructor of the global file factory of the memory manager.
void destroy_theFactory()
{
    reinterpret_cast<MemoryManagerFileFactory&>(DAT_143790290).MemoryManagerFileFactory::~MemoryManagerFileFactory();
}
}   // namespace f4m_142bdc3b0
