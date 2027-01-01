#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <errno.h>
#include <stdio.h>

// @f4 0x14241bfb0
// Scaleform::FILEFile::FILEFile   sf_filefile.cpp:207
namespace f4m_14241bfc0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14241bfc0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142f1a690[];
uint8_t* Scaleform_String_ctor(uint8_t*);
void Scaleform_String_op_assign(uint8_t*, uint8_t*);

struct Vol14241bfc0_0_uint32_t
{
    uint32_t volatile f;
};

uint64_t Scaleform_FILEFile_ctor(uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3)
{
    uint32_t v0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142d274a0;
    ((Vol14241bfc0_0_uint32_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x8))->f = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142f1a690;
    Scaleform_String_ctor((uint8_t*)(a0 + (uint64_t)0x10));
    Scaleform_String_op_assign((uint8_t*)(a0 + (uint64_t)0x10), (uint8_t*)a2);
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = (uint8_t)0x1;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) = 3;
    if ((a3 != 0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) = 0x1003;
        v0 = a3;
    } else {
        v0 = 0;
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = a1;
    *(uint32_t*)((uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x2c) + 4) = (uint32_t)0x0; *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x2c) = (uint32_t)0x0;
    return a0;
}
}   // namespace f4m_14241bfc0

// @f4 0x14241c0a0
// Scaleform::SysErrorModeDisabler::SysErrorModeDisabler   sf_filefile.cpp:70
namespace f4m_14241c0b0 {
struct DriveErrorMode_14241c0b0
{
    uint32_t active;
    uint32_t previousMode;
};

DriveErrorMode_14241c0b0* Scaleform_SysErrorModeDisabler_ctor(DriveErrorMode_14241c0b0* state, const char* path)
{
    if (path != 0 && path[0] != 0 && path[1] == ':')
    {
        state->active = 1;
        state->previousMode = SetErrorMode(1);
    }
    else
    {
        state->active = 0;
    }
    return state;
}
}   // namespace f4m_14241c0b0

// @f4 0x14241c0f0
// Scaleform::FILEFile::~FILEFile   sf_filefile.cpp:152
namespace f4m_14241c100 {
// Class vftable, addressed directly (checker compares resolved addresses).
extern char DAT_142f1a690;

// Stand-ins (Q5 flagged until include/ has the classes).
struct RefCnt14241c100 {
    void* unk00;
    long refc;          // +0x08
};

class Glob14241c100 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
};

extern Glob14241c100* Scaleform_Memory_pGlobalHeap;

class Cls14241c100 {
public:
    void* vtbl;         // +0x00
    void* unk08;        // +0x08
    uint64_t f10;       // +0x10
    uint8_t f18;        // +0x18

    void Scaleform_FILEFile_dtor();
};

extern void Scaleform_FILEFile_Close(Cls14241c100*);
extern void Scaleform_RefCountImplCore_dtor(Cls14241c100*);

void Cls14241c100::Scaleform_FILEFile_dtor()
{
    vtbl = &DAT_142f1a690;
    if (f18) {
        Scaleform_FILEFile_Close(this);
    }
    uint64_t p = f10 & ~(uint64_t)3;
    if (_InterlockedDecrement(&((RefCnt14241c100*)p)->refc) == 0) {
        Scaleform_Memory_pGlobalHeap->Slot12();
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace f4m_14241c100

// @f4 0x14241c160
// Scaleform::FILEFile::`scalar deleting destructor'
namespace f4m_14241c170 {
// The reference count block an intrusive pointer points at.  src: reasoned name
struct RefCount {
    uint8_t m_pad00[8];
    long m_count;  // +0x08
};

// The engine allocator reached through its global instance.  src: reasoned name
class Allocator {
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Free(void* pointer);  // vtable slot 0x60

    uint8_t m_pad08[8];
};

// The destructed object.  src: reasoned name
struct RefObject {
    void* m_vtbl;        // +0x00
    uint8_t m_pad08[8];
    uintptr_t m_ref;     // +0x10
    uint8_t m_bool18;    // +0x18
};

// The derived vtable installed before the members are torn down.
// src: reasoned name
extern "C" uint8_t DAT_142f1a690[];
// The engine allocator singleton.  src: reasoned name
extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

// Releases the object's optional resource.  src: reasoned name
extern "C" void Scaleform_FILEFile_Close(RefObject* self);
// Runs the base class destructor.  src: reasoned name
extern "C" void Scaleform_RefCountImplCore_dtor(RefObject* self);

// Tears the object down and optionally frees its storage.  src: reasoned name
void* DestroyObject(RefObject* self, uint32_t flags)
{
    self->m_vtbl = DAT_142f1a690;

    if (self->m_bool18)
        Scaleform_FILEFile_Close(self);

    RefCount* ref = (RefCount*)(self->m_ref & ~(uintptr_t)3);
    if (_InterlockedDecrement(&ref->m_count) == 0)
        Scaleform_Memory_pGlobalHeap->Free(ref);

    Scaleform_RefCountImplCore_dtor(self);

    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(self);

    return self;
}
}   // namespace f4m_14241c170

// @f4 0x14241c1d0
// Scaleform::FILEFile::BytesAvailable   sf_filefile.cpp:427
namespace f4m_14241c1e0 {
// _errno (direct CRT call, not through the import table)
int* errno_f();

class FileStream_14241c1e0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int64_t GetPosition();      // +0x28
    virtual void v06();
    virtual int64_t GetEnd();           // +0x38

    int64_t Scaleform_FILEFile_BytesAvailable();

    char pad08[0x2c - 8];
    int32_t error;                      // 0x2c
};

int64_t FileStream_14241c1e0::Scaleform_FILEFile_BytesAvailable()
{
    int64_t start = GetPosition();
    int64_t end = GetEnd();
    int code;
    if (start != -1 && end != -1)
    {
        code = 0;
        error = code;
        return end - start;
    }
    if (*errno_f() == ENOENT)
        code = 0x1001;
    else if (*errno_f() == EACCES || *errno_f() == EPERM)
        code = 0x1002;
    else
        code = (*errno_f() == ENOSPC) + 0x1003;
    error = code;
    return 0;
}
}   // namespace f4m_14241c1e0

// @f4 0x14241c280
// Scaleform::FILEFile::ChangeSize   sf_filefile.cpp:490
namespace f4m_14241c290 {
struct Record_14241c290
{
    unsigned __int64 field00, field08, field10, field18, field20;
    unsigned int field28;
    unsigned int state;
};

// src: reasoned - assigns state 0x1003 and returns false.
bool SetRecordState1003(Record_14241c290* record)
{
    record->state = 0x1003;
    return false;
}
}   // namespace f4m_14241c290

// @f4 0x14241c290
// Scaleform::FILEFile::Close   sf_filefile.cpp:522
namespace f4m_14241c2a0 {
int fclose_f(FILE* file);
int* errno_f();

struct FileStream {
    const void* dispatch;
    void* path;
    uint64_t flags;
    bool open;
    FILE* file;
    uint32_t mode;
    uint32_t error;
};

static inline uint32_t CloseError()
{
    if (*errno_f() == ENOENT)
        return 0x1001;
    if (*errno_f() == EACCES || *errno_f() == EPERM)
        return 0x1002;
    return *errno_f() == ENOSPC ? 0x1004 : 0x1003;
}

bool Scaleform_FILEFile_Close(FileStream* stream)
{
    if (fclose_f(stream->file) != 0) {
        stream->error = CloseError();
        return false;
    }

    stream->open = false;
    stream->file = 0;
    stream->error = 0;
    return true;
}
}   // namespace f4m_14241c2a0

// @f4 0x14241c3f0
// Scaleform::FileFILEOpen   sf_filefile.cpp:610
namespace f4m_14241c400 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14241c400 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142f1a690[];
uint8_t* Scaleform_String_ctor_2(uint8_t*, uint8_t*);
void Scaleform_FILEFile_init(uint8_t*);

struct Vol14241c400_0_uint64_t
{
    uint64_t volatile f;
};

uint8_t* Scaleform_FileFILEOpen(uint8_t* a0, int32_t a1, int32_t a2)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x38, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        ((Vol14241c400_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142d274a0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142f1a690;
        Scaleform_String_ctor_2((uint8_t*)(r2 + (uint64_t)0x10), a0);
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x28) = (uint32_t)a1;
        Scaleform_FILEFile_init((uint8_t*)r2);
        return (uint8_t*)r2;
    } else {
        return (uint8_t*)(uint64_t)0;
    }
}
}   // namespace f4m_14241c400

// @f4 0x14241c480
// Scaleform::FileFILEOpen   sf_filefile.cpp:615
namespace f4m_14241c490 {
// src: PC_PDB_2019 0x14241c490

class FileObject {
public:
    char m_pad[56];
};

class MemoryHeap {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void* Alloc(unsigned long long size, unsigned int alignment);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_FILEFile_ctor(void* self, struct _iobuf* file, char const* path, int closeFd);

namespace Scaleform {
    class File;

    File* FileFILEOpen(struct _iobuf* file, char const* path, int closeFd) {
        void* memory = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FileObject), 0);
        if (memory)
            return static_cast<File*>(Scaleform_FILEFile_ctor(memory, file, path, closeFd));
        return 0;
    }
}
}   // namespace f4m_14241c490

// @f4 0x14241c4f0
// Scaleform::FILEFile::Flush   sf_filefile.cpp:445
namespace f4m_14241c500 {
uint64_t fflush(uint64_t);

bool Scaleform_FILEFile_Flush(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult1 = fflush(value1);
    return static_cast<uint32_t>(callResult1) == 0;
}
}   // namespace f4m_14241c500

// @f4 0x14241c510
// Scaleform::FILEFile::GetErrorCode   sf_filefile.cpp:359
namespace f4m_14241c520 {
struct Record_14241c520
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int Scaleform_FILEFile_GetErrorCode(const Record_14241c520* record)
{
    return record->unk2c;
}
}   // namespace f4m_14241c520

// @f4 0x14241c520
// Scaleform::FILEFile::GetFilePath   sf_filefile.cpp:303
namespace f4m_14241c530 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};



unsigned __int64 Scaleform_FILEFile_GetFilePath(Object* apThis)
{

	return (apThis->u10 & 0xfffffffffffffffc) + 0xc;
}
}   // namespace f4m_14241c530

// @f4 0x14241c600
// Scaleform::FILEFile::GetLength   sf_filefile.cpp:342
namespace f4m_14241c610 {
struct Interface_14241c610 {
    virtual int unk00() = 0;
    virtual int unk08() = 0;
    virtual int unk10() = 0;
    virtual int unk18() = 0;
    virtual int unk20() = 0;
    virtual int unk28() = 0;
    virtual int unk30() = 0;
    virtual int unk38() = 0;
    virtual int unk40() = 0;
    virtual int unk48() = 0;
    virtual int unk50() = 0;
    virtual int unk58() = 0;
    virtual int unk60() = 0;
    virtual int unk68() = 0;
    virtual int unk70(int a, int b) = 0;
};

int Scaleform_FILEFile_GetLength(Interface_14241c610* self)
{
    int first = self->unk20();
    if (first >= 0)
    {
        self->unk70(0, 2);
        int second = self->unk20();
        self->unk70(first, 0);
        return second;
    }
    return -1;
}
}   // namespace f4m_14241c610

// @f4 0x14241c670
// Scaleform::FILEFile::IsValid   sf_filefile.cpp:310
namespace f4m_14241c680 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int Scaleform_FILEFile_IsValid(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14241c680

// @f4 0x14241c680
// Scaleform::FILEFile::IsWritable   sf_filefile.cpp:314
namespace f4m_14241c690 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned char V2();
	char pad08[0x20];
	unsigned char u28;
};



unsigned char Scaleform_FILEFile_IsWritable(Object* apThis)
{
	unsigned char r0 = apThis->V2();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	if ((apThis->u28 & 2))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14241c690

// @f4 0x14241c6b0
// Scaleform::FILEFile::LGetLength   sf_filefile.cpp:354
namespace f4m_14241c6c0 {
class DispatchInterface14241c6c0_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

int64_t Scaleform_FILEFile_LGetLength(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14241c6c0_7*>(arg1)->Invoke();
    return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)));
}
}   // namespace f4m_14241c6c0

// @f4 0x14241c6d0
// Scaleform::FILEFile::LSeek   sf_filefile.cpp:485
namespace f4m_14241c6e0 {
class DispatchInterface14241c6e0_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke() = 0;
};

int64_t Scaleform_FILEFile_LSeek(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14241c6e0_7*>(arg1)->Invoke();
    return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)));
}
}   // namespace f4m_14241c6e0

// @f4 0x14241c6f0
// Scaleform::FILEFile::LTell   sf_filefile.cpp:334
namespace f4m_14241c700 {
extern "C" int ftell_f(void* stream);
extern "C" int* errno_f();

namespace Scaleform
{
class File
{
public:
    virtual ~File() {}
};

class String
{
public:
    uint8_t data[8];
};

class FILEFile : public File
{
public:
    String FileName;
    bool Opened;
    uint8_t pad19[7];
    uint8_t pad20[8];
    void* fs;
    int OpenFlags;
    int ErrorCode;
    int LastOp;

    virtual __int64 LTell();
};
}

// src: PC_PDB_2019 0x14241c700
__int64 Scaleform::FILEFile::LTell()
{
    __int64 result = ftell_f(fs);
    if (result < 0)
    {
        int errorCode;
        if (*errno_f() == 2)
        {
            errorCode = 0x1001;
        }
        else if (*errno_f() == 0xd || *errno_f() == 1)
        {
            errorCode = 0x1002;
        }
        else
        {
            errorCode = 0x1003 + (*errno_f() == 0x1c);
        }
        ErrorCode = errorCode;
    }
    return result;
}
}   // namespace f4m_14241c700

// @f4 0x14241c780
// Scaleform::FILEFile::Read   sf_filefile.cpp:382
namespace f4m_14241c790 {
void fflush(uint64_t);
uint64_t fread(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t errno_f();

uint64_t Scaleform_FILEFile_Read(int64_t argument1,uint64_t argument2,int argument3)

{
  uint64_t value1;
  int *destination2;
  int value3;
  
  if (1 < *(uint32_t *)(argument1 + 0x30)) {
    fflush((uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  }
  *(uint32_t *)(argument1 + 0x30) = 1;
  value1 = fread((uint64_t)(argument2),(uint64_t)(1),(uint64_t)((int64_t)argument3),(uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  if ((int)value1 < argument3) {
    destination2 = (int *)errno_f();
    if (*destination2 == 2) {
      value3 = 0x1001;
    }
    else {
      destination2 = (int *)errno_f();
      if ((*destination2 == 0xd) || (destination2 = (int *)errno_f(), *destination2 == 1)) {
        value3 = 0x1002;
      }
      else {
        destination2 = (int *)errno_f();
        value3 = (*destination2 == 0x1c) + 0x1003;
      }
    }
    *(int *)(argument1 + 0x2c) = value3;
    return value1 & 0xffffffff;
  }
  return value1;
}
}   // namespace f4m_14241c790

// @f4 0x14241c820
// Scaleform::SFerror   sf_filefile.cpp:48
namespace f4m_14241c830 {
uint64_t errno_f();

uint32_t Scaleform_SFerror()
{
    const uint64_t callResult41 = errno_f();
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(callResult41);
    if (!(value91 != 2)) {
        return 0x1001;
    } else {
        const uint64_t callResult241 = errno_f();
        const uint32_t value291 = *reinterpret_cast<const uint32_t*>(callResult241);
        if (!(value291 == 13)) {
            const uint64_t callResult341 = errno_f();
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(callResult341);
            if (!(value391 == 1)) {
                const uint64_t callResult441 = errno_f();
                const uint32_t value511 = *reinterpret_cast<const uint32_t*>(callResult441);
                return static_cast<uint32_t>(static_cast<uint8_t>(value511 == 0x1c) + 0x1003);
            } else {
                return 0x1002;
            }
        } else {
            return 0x1002;
        }
    }
}
}   // namespace f4m_14241c830

// @f4 0x14241c870
// Scaleform::FILEFile::Seek   sf_filefile.cpp:450
namespace f4m_14241c880 {
int fseek_f(void* stream, int offset, int whence);

namespace Scaleform
{
class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();

    int RefCount;  // 0x08
};

class FILEFile : public File
{
public:
    // Moves the file position; returns the new position or -1 on failure.
    // src: PC_PDB_2019 0x14241c880
    virtual int Seek(int offset, int origin);

    char* FileName;  // 0x10, a Scaleform::String in the original layout
    bool Opened;     // 0x18
    char pad19[7];   // 0x19
    void* fs;        // 0x20, the C file handle
    int OpenFlags;   // 0x28
    int ErrorCode;   // 0x2c
    int LastOp;      // 0x30
};
}  // namespace Scaleform

int Scaleform::FILEFile::Seek(int offset, int origin)
{
    int whence = 0;
    switch (origin)
    {
    case 1:
        whence = 1;
        goto Seek;
    case 2:
        whence = 2;
        goto Seek;
    case 0:
        goto Tell;
    }
Tell:
    // An absolute seek to the current position needs no system call.
    if (offset == Tell())
        return Tell();
Seek:
    if (fseek_f(fs, offset, whence) != 0)
        return -1;
    return Tell();
}
}   // namespace f4m_14241c880

// @f4 0x14241c8f0
// Scaleform::FILEFile::SkipBytes   sf_filefile.cpp:411
namespace f4m_14241c900 {
// The object's vtable, addressed by the two slots the game calls.  src: reasoned name
struct ObjectVtable {
    void* pad00[5];
    int64_t (*getFirst)(void* self);                              // +0x28
    void* pad30[9];
    int64_t (*getSecond)(void* self, int64_t arg, int64_t flag);  // +0x78
};

// The object whose two positions are compared.  src: reasoned name
struct PositionObject {
    ObjectVtable* vtable;   // +0x00
};

// Returns the distance between the two positions, or -1 when either is unknown.
int Scaleform_FILEFile_SkipBytes(PositionObject* self, int32_t arg)
{
    int64_t first = self->vtable->getFirst(self);
    int64_t second = self->vtable->getSecond(self, arg, 1);

    if (first == -1 || second == -1)
        return -1;

    return (int)(second - first);
}
}   // namespace f4m_14241c900

// @f4 0x14241c960
// Scaleform::FILEFile::Tell   sf_filefile.cpp:326
namespace f4m_14241c970 {
long ftell_f(FILE* file);
int* errno_f();

enum StreamError
{
    MissingFile = 0x1001,
    AccessDenied = 0x1002,
    IoError = 0x1003,
    OutOfSpace = 0x1004
};

struct FileStream
{
    uint8_t streamState[0x20];
    FILE* file;
    uint32_t mode;
    StreamError error;

    long Scaleform_FILEFile_Tell();
};

inline StreamError CurrentStreamError()
{
    if (*errno_f() == ENOENT)
        return MissingFile;
    if (*errno_f() == EACCES || *errno_f() == EPERM)
        return AccessDenied;
    return *errno_f() == ENOSPC ? OutOfSpace : IoError;
}

long FileStream::Scaleform_FILEFile_Tell()
{
    const long position = ftell_f(file);
    if (position < 0)
        error = CurrentStreamError();
    return position;
}
}   // namespace f4m_14241c970

// @f4 0x14241c9f0
// Scaleform::FILEFile::Write   sf_filefile.cpp:365
namespace f4m_14241ca00 {
void fflush(uint64_t);
uint64_t fwrite(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t errno_f();

uint64_t Scaleform_FILEFile_Write(int64_t argument1,uint64_t argument2,int argument3)

{
  uint64_t value1;
  int *destination2;
  int value3;
  
  if ((*(uint32_t *)(argument1 + 0x30) & 0xfffffffd) != 0) {
    fflush((uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  }
  *(uint32_t *)(argument1 + 0x30) = 2;
  value1 = fwrite((uint64_t)(argument2),(uint64_t)(1),(uint64_t)((int64_t)argument3),(uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  if ((int)value1 < argument3) {
    destination2 = (int *)errno_f();
    if (*destination2 == 2) {
      value3 = 0x1001;
    }
    else {
      destination2 = (int *)errno_f();
      if ((*destination2 == 0xd) || (destination2 = (int *)errno_f(), *destination2 == 1)) {
        value3 = 0x1002;
      }
      else {
        destination2 = (int *)errno_f();
        value3 = (*destination2 == 0x1c) + 0x1003;
      }
    }
    *(int *)(argument1 + 0x2c) = value3;
    return value1 & 0xffffffff;
  }
  return value1;
}
}   // namespace f4m_14241ca00
