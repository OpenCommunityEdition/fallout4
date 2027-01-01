#include "f4_common.h"
#include <memory>
#include "MemoryManager.h"
#include <cstdint>
#include <string.h>

// @f4 0x140d0a360
// SaveStorageWrapper::SaveStorageWrapper   bgssaveloadstoragewrappers.cpp:16
namespace f4m_140d0a370 {
// src: PC_PDB_2019 0x140d0a370

class BGSSaveLoadFile;

namespace BSStorageDefs { class StreamBuffer; }

namespace MemoryManager
{
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned long long auiSize, unsigned long long auiAlign);
        ~AutoScrapBuffer();
        void* pBuffer;
    };
}

namespace BSStorageDefs
{
    class StreamBuffer
    {
    public:
        StreamBuffer(unsigned long long auiSize, unsigned long long auiAlign)
            : uiSize(auiSize), buffer(auiSize, auiAlign), pBuffer(buffer.pBuffer) {}
        unsigned long long uiSize;
        MemoryManager::AutoScrapBuffer buffer;
        void* pBuffer;
    };
}

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    void MemoryManager_Deallocate(char* apBuffer, void* apMemory, bool abAligned);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

inline void operator delete(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, apMemory, false);
}

class BGSSaveLoadFile
{
public:
    unsigned int GetFilePosition();
};

class BSStorageFlags
{
public:
    BSStorageFlags() : m_uiUnk08(0) {}

    unsigned int m_uiUnk08;  // 0x08
    unsigned int m_uiUnk0c;  // 0x0c
};

class BSStorage
{
public:
    BSStorage() { m_bHasBuffer = false; }
    virtual ~BSStorage();
    virtual void Unk1();
    virtual void Unk2();

    BSStorageFlags m_flags;                                  // 0x08
    std::unique_ptr<BSStorageDefs::StreamBuffer> m_upBuffer; // 0x10
    bool m_bHasBuffer;                                       // 0x18
};

class SaveStorageWrapper : public BSStorage
{
public:
    SaveStorageWrapper(BGSSaveLoadFile& arFile) throw();
    virtual ~SaveStorageWrapper();
    virtual long Cancel();
    virtual int Write(unsigned long long auiSize, const unsigned char* apData);

    BGSSaveLoadFile& rFile;              // 0x20
    unsigned int uiStartingFilePosition; // 0x28
};

SaveStorageWrapper::SaveStorageWrapper(BGSSaveLoadFile& arFile) throw()
    : rFile(arFile)
    , uiStartingFilePosition(arFile.GetFilePosition())
{
    std::unique_ptr<BSStorageDefs::StreamBuffer> upbuffer(new BSStorageDefs::StreamBuffer(0x500000, 8));
    m_upBuffer = std::move(upbuffer);
    m_bHasBuffer = (m_upBuffer != nullptr);
}
}   // namespace f4m_140d0a370

// @f4 0x140d0a490
// SaveStorageWrapper::~SaveStorageWrapper   bgssaveloadstoragewrappers.cpp:33
namespace f4m_140d0a4a0 {
extern "C" void BSStorage_dtor(void* storage);

namespace BSStorageDefs
{
enum class ErrorCode : int;

class StreamBuffer
{
public:
    size_t GetSize() const { return position - begin; }
    unsigned char* GetBuffer() const { return begin; }
    void Reset() { position = begin; }

    size_t capacity;
    unsigned char* begin;
    unsigned char* position;
};
}

class BGSSaveLoadFile;

class SaveStorageWrapper
{
public:
    virtual ~SaveStorageWrapper();
    virtual int64_t Cancel();
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data);
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* const data);

protected:
    BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        if (!streamBuffer->GetSize()) {
            return BSStorageDefs::ErrorCode();
        }
        buffering = false;
        const BSStorageDefs::ErrorCode result = Write(streamBuffer->GetSize(), streamBuffer->GetBuffer());
        buffering = true;
        streamBuffer->Reset();
        return result;
    }

    unsigned int storageFlags;
    BSStorageDefs::StreamBuffer* streamBuffer;
    bool buffering;

private:
    BGSSaveLoadFile& file;
    unsigned int startPosition;
};

// src: PC_PDB_2019 0x140d0a4a0
SaveStorageWrapper::~SaveStorageWrapper()
{
    if (streamBuffer) {
        FlushStreamBuffer();
    }
    BSStorage_dtor(this);
}
}   // namespace f4m_140d0a4a0

// @f4 0x140d0a4f0
// SaveStorageWrapper::GetSize   bgssaveloadstoragewrappers.cpp:47
namespace f4m_140d0a500 {
// SaveStorageWrapper virtual slot 1: reports failure by returning -1.
// src: RTTI

class SaveStorageWrapper
{
public:
    virtual void slot00();
    virtual long long Cancel();
};

long long SaveStorageWrapper::Cancel()
{
    return -1;
}
}   // namespace f4m_140d0a500

// @f4 0x140d0a500
// SaveStorageWrapper::GetPosition   bgssaveloadstoragewrappers.cpp:54
namespace f4m_140d0a510 {
extern "C" uint32_t BGSSaveLoadFile_GetFilePosition(void* self);

struct Obj_140d0a510 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19[7];
    void* unk20;
    uint32_t unk28;
};

struct Sub_140d0a510 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t SaveStorageWrapper_GetPosition(Obj_140d0a510* self)
{
    uint64_t rdi = 0;
    if (self->unk18 != 0) {
        Sub_140d0a510* p = static_cast<Sub_140d0a510*>(self->unk10);
        if (p != nullptr) {
            rdi = p->unk10 - p->unk08;
        }
    }
    uint32_t v = BGSSaveLoadFile_GetFilePosition(self->unk20);
    return static_cast<uint64_t>(v - self->unk28) + rdi;
}
}   // namespace f4m_140d0a510

// @f4 0x140d0a550
// SaveStorageWrapper::Seek   bgssaveloadstoragewrappers.cpp:69
namespace f4m_140d0a560 {
class SaveStorageWrapper;

unsigned int SaveStorageWrapper_Seek(const SaveStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a560

// @f4 0x140d0a560
// SaveStorageWrapper::Read   bgssaveloadstoragewrappers.cpp:78
namespace f4m_140d0a570 {
class SaveStorageWrapper;

unsigned int SaveStorageWrapper_Read(const SaveStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a570

// @f4 0x140d0a570
// SaveStorageWrapper::Write   bgssaveloadstoragewrappers.cpp:87
namespace f4m_140d0a580 {
namespace BSStorageDefs
{
enum ErrorCode // src: PDB 1.10.155
{
    NOTSUPPORTED = 2,
};

struct StreamBuffer // src: PDB 1.10.155
{
    unsigned __int64 Capacity;
    void* pBuffer; // MemoryManager::AutoScrapBuffer::pPtr
    unsigned char* pHead;
};
}

struct SaveStorageWrapper // src: PC_PDB_2019 0x140d0a580
{
    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    void* rFile;
    unsigned int uiStartingFilePosition;

    // src: PC_PDB_2019 0x140d0a580
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, unsigned char const* const aucBytes);
};

extern "C" int BSStorage_PrepareStreamBuffer(void* apStorage, unsigned __int64 auiNumBytes);
extern "C" unsigned __int64 BGSSaveLoadFile_Write(void* apFile, const unsigned char* apBytes, unsigned __int64 auiNumBytes);

BSStorageDefs::ErrorCode SaveStorageWrapper::Write(unsigned __int64 auiNumBytes, const unsigned char* const aucBytes)
{
    if (UseStreamBuffer && upStreamBuffer != nullptr)
    {
        BSStorageDefs::ErrorCode result = (BSStorageDefs::ErrorCode)BSStorage_PrepareStreamBuffer(this, auiNumBytes);
        if (result == 0)
        {
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
            memcpy_s(buffer->pHead, buffer->Capacity + (size_t)((unsigned char*)buffer->pBuffer - buffer->pHead),
                     aucBytes, auiNumBytes);
            buffer->pHead += auiNumBytes;
        }
        return result;
    }
    return (BSStorageDefs::ErrorCode)(BGSSaveLoadFile_Write(rFile, aucBytes, auiNumBytes) != auiNumBytes);
}
}   // namespace f4m_140d0a580

// @f4 0x140d0a610
// LoadStorageWrapper::LoadStorageWrapper   bgssaveloadstoragewrappers.cpp:127
namespace f4m_140d0a620 {
struct BGSSaveLoadFile;

extern uint8_t DAT_142d38ed8[];

uint32_t BGSSaveLoadFile_GetFilePosition(BGSSaveLoadFile& file);

struct BSStorage
{
    uint8_t* vftable;
    uint32_t uiState;
    uint8_t padc[0x4];
    uint64_t uPosition;
    uint8_t bOpen;
};

struct LoadStorageWrapper
{
    BSStorage base;
    BGSSaveLoadFile* rFile;
    uint32_t uiStartingFilePosition;
};

LoadStorageWrapper* LoadStorageWrapper_ctor(LoadStorageWrapper* thisObj, BGSSaveLoadFile& arFile)
{
    thisObj->base.uiState = 0;
    (&thisObj->base.uPosition)[0] = 0;
    thisObj->base.bOpen = (uint8_t)0;
    uint8_t* vftable = DAT_142d38ed8;
    thisObj->rFile = &arFile;
    thisObj->base.vftable = vftable;
    thisObj->uiStartingFilePosition = BGSSaveLoadFile_GetFilePosition(arFile);
    return thisObj;
}
}   // namespace f4m_140d0a620

// @f4 0x140d0a650
// LoadStorageWrapper::GetSize   bgssaveloadstoragewrappers.cpp:137
namespace f4m_140d0a660 {
// LoadStorageWrapper virtual slot 1: reports failure by returning -1.
// src: RTTI

class LoadStorageWrapper
{
public:
    virtual void slot00();
    virtual long long Cancel();
};

long long LoadStorageWrapper::Cancel()
{
    return -1;
}
}   // namespace f4m_140d0a660

// @f4 0x140d0a660
// LoadStorageWrapper::GetPosition   bgssaveloadstoragewrappers.cpp:144
namespace f4m_140d0a670 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	unsigned int u28;
};

unsigned int BGSSaveLoadFile_GetFilePosition(unsigned __int64);

unsigned int LoadStorageWrapper_GetPosition(Object* apThis)
{
	unsigned int r0 = BGSSaveLoadFile_GetFilePosition(apThis->u20);
	return (unsigned int)r0 - apThis->u28;
}
}   // namespace f4m_140d0a670

// @f4 0x140d0a690
// LoadStorageWrapper::Seek   bgssaveloadstoragewrappers.cpp:153
namespace f4m_140d0a6a0 {
class LoadStorageWrapper;

unsigned int LoadStorageWrapper_Seek(const LoadStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a6a0

// @f4 0x140d0a6a0
// LoadStorageWrapper::Read   bgssaveloadstoragewrappers.cpp:162
namespace f4m_140d0a6b0 {
char* BGSSaveLoadFile_Read(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t LoadStorageWrapper_Read(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    char* result2 = BGSSaveLoadFile_Read(value1, arg2, arg1);
    bool value3 = result2 != arg1;
    return value3;
}
}   // namespace f4m_140d0a6b0

// @f4 0x140d0a6e0
// LoadStorageWrapper::Write   bgssaveloadstoragewrappers.cpp:187
namespace f4m_140d0a6f0 {
class LoadStorageWrapper;

unsigned int LoadStorageWrapper_Write(const LoadStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a6f0

// @f4 0x140d0a6f0
// std::forward<std::default_delete<BSStorageDefs::StreamBuffer> >   type_traits:1775
namespace f4m_140d0a700 {
void* std_forward(void* value)
{
    return value;
}
}   // namespace f4m_140d0a700

// @f4 0x140d0a700
// std::move<std::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> > &>   type_traits:1790
namespace f4m_140d0a710 {
void* std_move(void* value)
{
    return value;
}
}   // namespace f4m_140d0a710

// @f4 0x140d0a710
// std::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> >::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> >   memory:1317
namespace f4m_140d0a720 {
void* std_unique_ptr_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140d0a720

// @f4 0x140d0a720
// BSStorageDefs::StreamBuffer::StreamBuffer   bsstorage.h:68
namespace f4m_140d0a730 {
void MemoryManager_AutoScrapBuffer_ctor(uint64_t, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSStorageDefs_StreamBuffer_ctor(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg0) = arg1;
    uint64_t value1 = reinterpret_cast<uint64_t>(arg0) + 8;
    MemoryManager_AutoScrapBuffer_ctor(value1, arg1, 8);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value3;
    return arg0;
}
}   // namespace f4m_140d0a730

// @f4 0x140d0a760
// std::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> >::operator=   memory:1381
namespace f4m_140d0a770 {
void std_unique_ptr_reset(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_unique_ptr_op_assign(char* arg0, char* arg1)
{
    if (arg0 != arg1) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(arg1) = 0;
        std_unique_ptr_reset(arg0, value1);
    }
    return arg0;
}
}   // namespace f4m_140d0a770

// @f4 0x140d0a790
// LoadStorageWrapper::`scalar deleting destructor'
namespace f4m_140d0a7a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStorage_dtor(void*, int);

void* LoadStorageWrapper_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSStorage_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d0a7a0

// @f4 0x140d0a7f0
// SaveStorageWrapper::`scalar deleting destructor'
namespace f4m_140d0a800 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140d0a800 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d38ea0[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t* DAT_142d38ec8;
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSStorage_dtor(uint8_t*);

struct Vol140d0a800_10_uint64_t
{
    uint8_t pad0[0x10];
    uint64_t volatile f;
};

uint64_t SaveStorageWrapper_scalar_deleting_destructor(uint8_t* a0, uint32_t a1)
{
    uint64_t v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    t0 = *(uint64_t*)(a0 + 0x10);
    *(uint64_t*)(a0) = (uint64_t)DAT_142d38ea0;
    if ((t0 != (uint64_t)0)) {
        t1 = ((Vol140d0a800_10_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
        if ((t1 != *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8))) {
            *(uint8_t*)(a0 + 0x18) = (uint8_t)0x0;
            ((void (*)(uint8_t*, uint64_t, uint64_t))DAT_142d38ec8)(a0, (((Vol140d0a800_10_uint64_t*)((uint8_t*)(uint8_t*)t0))->f - *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8)), *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8));
            t2 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)(a0 + 0x18) = (uint8_t)0x1;
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8);
            *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10) = t3;
            v0 = t3;
        } else {
            v0 = t1;
        }
        v1 = (uint8_t*)v0;
    } else {
        v1 = DAT_142d38ea0;
    }
    BSStorage_dtor(a0);
    if (((uint8_t)((uint8_t)a1 & (uint8_t)0x1) != (uint8_t)0x0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, a0, false);
    }
    return (uint64_t)a0;
}
}   // namespace f4m_140d0a800

// @f4 0x140d0a8b0
// std::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> >::reset   memory:1432
namespace f4m_140d0a8c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void MemoryManager_AutoScrapBuffer_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_reset(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (value1 != 0) {
            MemoryManager_AutoScrapBuffer_dtor((value1 + 0x8));
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        *reinterpret_cast<char**>(arg0) = arg1;
    }
}
}   // namespace f4m_140d0a8c0
