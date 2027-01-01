#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x141b3e8e0
// NiFile::~NiFile   nifile_win32.cpp:143
namespace f4m_141b3e8f0 {
extern "C" void* DAT_142e0f0c8;
extern "C" void NiFile_Flush(void* self);
extern "C" void NiFree(void* self);
extern "C" void BSSystemFile_dtor(void* self);
extern "C" void NiBinaryStream_dtor(void* self);

struct NiFile_141b3e8f0 {
    void* vtable;
    uint8_t unk08[0x28];
    void* ptr30;
    uint8_t unk38[0x14];
    uint8_t flag4c;
};

extern "C" void NiFile_dtor(NiFile_141b3e8f0* self)
{
    self->vtable = &DAT_142e0f0c8;
    if (self->flag4c != 0) {
        NiFile_Flush(self);
    }
    NiFree(self->ptr30);
    BSSystemFile_dtor(&self->unk38);
    NiBinaryStream_dtor(self);
}
}   // namespace f4m_141b3e8f0

// @f4 0x141b3e930
// NiFile::Seek   nifile_win32.cpp:160
namespace f4m_141b3e940 {
// src: RTTI (.?AVNiFile@@, a NiBinaryStream); fields from this function, names from the modding community (Gamebryo NiFile)
struct NiFileSeekView {
    void* vtable;                // 00
    int64_t absolutePosition;    // 08
    void* unk10;
    int64_t bufferAllocSize;     // 18 bytes held in the buffer
    int64_t bufferPos;           // 20
    int64_t bufferStart;         // 28 file offset of the buffer
    void* unk30;
    struct SystemFile {
        uint32_t status;         // low 31 bits: last system error; top bit kept
        uint32_t pad04;
    } system;                    // 38
    void* unk40;
    int32_t mode;                // 48 0 = read
    bool good;                   // 4C
};

void NiFile_Flush(NiFileSeekView* file);  // NiFile::Flush (modding-community name): writes or drops the buffer
uint32_t BSSystemFile_DoSeek(NiFileSeekView::SystemFile* system, int64_t offset, int whence, int64_t* newPosition);  // system seek; 0 on success

// src: modding community (NiFile::Seek(offset, whence), slot 7) and RTTI. Seeks within the buffer when it can,
// otherwise flushes and seeks the underlying file.
void Seek(NiFileSeekView* file, int64_t offset, int whence)
{
    if (!file->good) {
        return;
    }
    if (whence == 1) {
        int64_t inBuffer = file->bufferPos + offset;
        if (inBuffer >= 0 && inBuffer < file->bufferAllocSize) {
            file->bufferPos = inBuffer;
            file->absolutePosition += offset;
            return;
        }
        if (file->mode == 0) {
            offset += file->bufferPos - file->bufferAllocSize;
        }
    }
    NiFile_Flush(file);
    int64_t newPosition;
    uint32_t error = BSSystemFile_DoSeek(&file->system, offset, whence, &newPosition);
    file->system.status = (file->system.status & 0x80000000) | error;
    file->good = error == 0;
    if (file->good) {
        file->bufferStart = newPosition;
        file->absolutePosition = newPosition;
    }
}
}   // namespace f4m_141b3e940

// @f4 0x141b3e9f0
// NiFile::GetFileSize   nifile_win32.cpp:369
namespace f4m_141b3ea00 {
uint64_t BSSystemFile_DoGetSize(uint64_t, uint64_t);

uint64_t NiFile_GetFileSize(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = BSSystemFile_DoGetSize(arg1 + 0x38, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value4 = outputValue1;
    return value4;
}
}   // namespace f4m_141b3ea00

// @f4 0x141b3ea20
// NiFile::DoRead   nifile_win32.cpp:211
namespace f4m_141b3ea30 {
class NiFile;
void NiFile_Flush(NiFile* file);
uint64_t NiFile_DiskRead(NiFile* file, void* buffer, uint64_t size);

class NiFile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual uint64_t NiFile_DoRead(void* dst, uint64_t size);

    char pad08[0x10 - 0x08];
    uint64_t bufferSize;        // 0x10
    uint64_t bytesInBuffer;     // 0x18
    uint64_t position;          // 0x20
    char pad28[0x30 - 0x28];
    char* buffer;               // 0x30
    char pad38[0x4c - 0x38];
    bool isOpen;                // 0x4c
};

uint64_t NiFile::NiFile_DoRead(void* dst, uint64_t size)
{
    if (isOpen) {
        char* out = (char*)dst;
        uint64_t available = bytesInBuffer - position;
        uint64_t copied = 0;
        if (size > available) {
            if (available != 0) {
                memcpy_s(out, available, buffer + position, available);
                out += available;
                size -= available;
                copied = available;
            }
            NiFile_Flush(this);
            if (size > bufferSize)
                return NiFile_DiskRead(this, out, size) + copied;
            uint64_t got = NiFile_DiskRead(this, buffer, bufferSize);
            bytesInBuffer = got;
            if (got < size)
                size = got;
        }
        memcpy_s(out, size, buffer + position, size);
        position += size;
        return copied + size;
    }
    return 0;
}
}   // namespace f4m_141b3ea30

// @f4 0x141b3eb10
// NiFile::DoWrite   nifile_win32.cpp:257
namespace f4m_141b3eb20 {
// src: PC_PDB_2019 0x141b3eb20
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool GetGood() const = 0;
    virtual unsigned __int64 GetBufferAllocSize() const = 0;
    virtual unsigned __int64 GetBufferReadSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual void SetEndianSwap(bool bDoSwap) = 0;

    void* m_pvUserData;
};

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };

    // slot 6 of the vtable
    virtual unsigned __int64 DoWrite(void const* pBuffer, unsigned __int64 uiBytes);

protected:
    bool Flush();
    unsigned __int64 DiskWrite(void const* pBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    void* m_kSystemFile;
    unsigned __int64 m_kSystemFileSize;
    OpenMode m_eMode;
    bool m_bGood;
};

unsigned __int64 NiFile::DoWrite(void const* pBuffer, unsigned __int64 uiBytes)
{
    if (m_bGood)
    {
        unsigned __int64 uiWritten = 0;
        unsigned __int64 uiAvail = m_uiBufferAllocSize - m_uiPos;
        if (uiBytes > uiAvail)
        {
            if (uiAvail)
            {
                memcpy_s(m_pBuffer + m_uiPos, uiAvail, pBuffer, uiAvail);
                pBuffer = (char*)pBuffer + uiAvail;
                uiBytes -= uiAvail;
                uiWritten = uiAvail;
                m_uiPos = m_uiBufferAllocSize;
            }

            if (!Flush())
                return 0;

            if (uiBytes >= m_uiBufferAllocSize)
                return uiWritten + DiskWrite(pBuffer, uiBytes);
        }

        memcpy_s(m_pBuffer + m_uiPos, uiBytes, pBuffer, uiBytes);
        m_uiPos += uiBytes;
        return uiWritten + uiBytes;
    }
    return 0;
}
}   // namespace f4m_141b3eb20

// @f4 0x141b3ec00
// NiFile::DiskRead   nifile_win32.cpp:311
namespace f4m_141b3ec10 {
uint64_t BSSystemFile_DoRead(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t NiFile_DiskRead(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = BSSystemFile_DoRead((arg1 + 0x38), arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value5 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + static_cast<uint64_t>(static_cast<uint32_t>(value5)));
    return value5;
}
}   // namespace f4m_141b3ec10

// @f4 0x141b3ec50
// NiFile::GetActualFilePosition   nifile_win32.cpp:438
namespace f4m_141b3ec60 {
extern "C" uint32_t BSSystemFile_DoSeek(void* self, uint32_t a, uint32_t b, void* out);

extern "C" uint64_t NiFile_GetActualFilePosition(void* self)
{
    uint64_t out = 0;
    uint32_t* field = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
    uint32_t result = BSSystemFile_DoSeek(field, 0, 1, &out);
    *field = (*field & 0x80000000U) | result;
    return out;
}
}   // namespace f4m_141b3ec60

// @f4 0x141b3ec90
// NiFile::NiFile   nifile_win32.cpp:44
namespace f4m_141b3eca0 {
struct Object;

struct Member38_Object
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	Member38_Object k38;
	unsigned int u48;
	unsigned char u4c;
};

extern void* DAT_142e0f0c8[];
void NiBinaryStream_ctor();
void BSSystemFile_ctor(void*);

Object* NiFile_ctor(Object* apThis)
{
	NiBinaryStream_ctor();
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->pVtable = DAT_142e0f0c8;
	apThis->u30 = 0;
	BSSystemFile_ctor(&apThis->k38);
	apThis->u48 = 0;
	apThis->u4c = 0;
	return apThis;
}
}   // namespace f4m_141b3eca0

// @f4 0x141b3ecf0
// NiFile::Flush   nifile_win32.cpp:337
namespace f4m_141b3ed00 {
struct NiFile;

struct NiFile
{
    bool Flush();

    uint8_t unknown000[0x18];
    uint64_t m_uiBufferReadSize;
    int64_t m_uiPos;
    uint8_t unknown028[0x8];
    uint64_t unknown030;
    uint32_t unknown038;
    uint8_t unknown03c[0xc];
    int unknown048;
    uint8_t m_bGood;
};

uint32_t BSSystemFile_DoWrite(uint32_t*, uint64_t, int64_t, int64_t*);

// src: PDB 1.10.155 (function name, class names, member names)
bool NiFile::Flush()
{
    uint32_t value;
    int64_t count;

    if (this->unknown048 == 0)
    {
        this->m_uiBufferReadSize = 0;
    }
    else if (this->m_uiPos != 0)
    {
        count = 0;
        value = BSSystemFile_DoWrite(&this->unknown038, this->unknown030, this->m_uiPos, &count);
        this->unknown038 = this->unknown038 & 0x80000000;
        this->unknown038 = this->unknown038 | value;
        if (count != this->m_uiPos)
        {
            this->m_bGood = 0;
            return false;
        }
    }
    this->m_uiPos = 0;
    return true;
}
}   // namespace f4m_141b3ed00

// @f4 0x141b3ed70
// NiFile::DiskWrite   nifile_win32.cpp:299
namespace f4m_141b3ed80 {
uint64_t BSSystemFile_DoWrite(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t NiFile_DiskWrite(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = BSSystemFile_DoWrite(arg1 + 0x38, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value5 = outputValue1;
    return value5;
}
}   // namespace f4m_141b3ed80

// @f4 0x141b3edb0
// NiFile::DefaultCreateDirectoryFunc   nifile_win32.cpp:389
namespace f4m_141b3edc0 {
extern "C" int BSSystemDir_MakeDir();
bool NiFile_DefaultCreateDirectoryFunc() { return BSSystemDir_MakeDir() == 0; }
}   // namespace f4m_141b3edc0

// @f4 0x141b3edd0
// NiFile::DefaultDirectoryExistsFunc   nifile_win32.cpp:422
namespace f4m_141b3ede0 {
void BSSystemDir_ctor(void* info, void* path);
void BSSystemDir_dtor(void* info);

// src: reasoned; a file information block with its error code at +0x254
struct FileInfo_141b3ede0 {
    char data[0x254];
    int error;          // 254
    char rest[4];
};

// src: reasoned; true when the file information for the path loads without an error. Name unknown.
bool NiFile_DefaultDirectoryExistsFunc(void* path)
{
    FileInfo_141b3ede0 info;
    BSSystemDir_ctor(&info, path);
    int error = info.error;
    BSSystemDir_dtor(&info);
    return error == 0;
}
}   // namespace f4m_141b3ede0

// @f4 0x141b3ee10
// NiFile::`scalar deleting destructor'
namespace f4m_141b3ee20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x13];
    unsigned char m4c; // +0x4c
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0f0c8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree(void*);
void* NiFile_Flush(Object*, int);
void* NiBinaryStream_dtor(Object*);
void* BSSystemFile_dtor(void*);

Object* NiFile_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0f0c8;
    if (apArg1->m4c != 0)
    {
        NiFile_Flush(apArg1, apArg2);
    }
    NiFree(apArg1->m30);
    BSSystemFile_dtor(&apArg1->m38);
    NiBinaryStream_dtor(apArg1);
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
}   // namespace f4m_141b3ee20
