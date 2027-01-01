#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>
#include <stdexcept>

// @f4 0x14264aec0
// ??0CompressorStream@CryptLibrary@@QEAA@XZ
namespace f4m_14264aed0 {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
	char pad21[0xf];
	unsigned __int64 u30;
	unsigned short u38;
};
void CryptLibrary_CompressorStream_Reset(Object* apThis);

Object* CryptLibrary_CompressorStream_ctor(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	CryptLibrary_CompressorStream_Reset(apThis);
	return apThis;
}
}   // namespace f4m_14264aed0

// @f4 0x14264aef0
// ??1CompressorStream@CryptLibrary@@QEAA@XZ
namespace f4m_14264af00 {
// A buffer holder with two blocks, a size flag and two ownership flags.  src: reasoned name
struct BufferHolder {
    char pad00[0x10];       // +0x00
    void* first;            // +0x10
    char pad18[8];          // +0x18
    uint8_t firstOwned;     // +0x20
    char pad21[0x0f];       // +0x21
    void* second;           // +0x30
    uint8_t secondOwned;    // +0x38
    uint8_t secondShared;   // +0x39
};

// The allocator's block release entry point.  src: reasoned name
extern "C" void (*DAT_1466a3998)(void* block);

extern "C" void inflateEnd(void* block);
extern "C" void deflateEnd(void* block);

// Releases both blocks the holder owns.  src: reasoned name
void ReleaseBlocks(BufferHolder* self)
{
    if (self->second != NULL) {
        if (self->secondOwned) {
            if (self->secondShared)
                deflateEnd(self->second);
            else
                inflateEnd(self->second);
        }
        DAT_1466a3998(self->second);
    }

    if (self->firstOwned && self->first != NULL)
        DAT_1466a3998(self->first);
}
}   // namespace f4m_14264af00

// @f4 0x14264b550
// ?Decompress@Compressor@CryptLibrary@@SA?AW4ECompressorErrorCode@2@AEAUCompressorStream@2@_NPEAEI@Z
namespace f4m_14264b560 {
extern "C" int CryptLibrary_CompressorStream_SetInflateMode();
extern "C" int inflate(void* self, int mode);
extern "C" void CryptLibrary_CryptLogger_Log(const char* fmt, unsigned int code);
extern "C" const char DAT_143059050[];

struct Cls_14264b560 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
};

struct Inner_14264b560 {
    uint8_t unk00[0x10];
    void* unk10;
    uint32_t unk18;
};

extern "C" int CryptLibrary_Compressor_Decompress(Cls_14264b560* self, char flag, void* buf, uint32_t size)
{
    Inner_14264b560* inner = static_cast<Inner_14264b560*>(self->unk30);
    uint32_t esi = size;
    void* rbp = buf;
    if (flag) {
        *reinterpret_cast<void**>(inner) = *reinterpret_cast<void**>(self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner) + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    int r = CryptLibrary_CompressorStream_SetInflateMode();
    if (r != 0) {
        return r;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0;
    inner->unk18 = esi;
    inner->unk10 = rbp;
    int e = inflate(inner, 2);
    if (static_cast<unsigned int>(e) > 1U && e != -5) {
        CryptLibrary_CryptLogger_Log(DAT_143059050, static_cast<unsigned int>(e));
        return 4;
    }
    esi -= inner->unk18;
    self->unk10 = rbp;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = esi;
    return 0;
}
}   // namespace f4m_14264b560

// @f4 0x14264b5f0
// ?DeleteData@CompressorStream@CryptLibrary@@AEAAXXZ
namespace f4m_14264b600 {
struct ResourceState;

void deflateEnd(ResourceState* resource);
void inflateEnd(ResourceState* resource);

extern void (*DAT_1466a3998)(void* allocation);

struct ResourceBuffer
{
    void* storageOwner;
    size_t storageSize;
    void* buffer;
    size_t bufferSize;
    bool ownsBuffer;
    void* allocator;
    ResourceState* resource;
    bool releaseResource;
    bool releaseExtendedResource;

    void CryptLibrary_CompressorStream_DeleteData();
};

void ResourceBuffer::CryptLibrary_CompressorStream_DeleteData()
{
    ResourceState* current = resource;
    if (current)
    {
        if (releaseResource)
        {
            if (releaseExtendedResource)
                deflateEnd(current);
            else
                inflateEnd(current);
        }
        DAT_1466a3998(resource);
    }

    if (ownsBuffer)
    {
        void* allocation = buffer;
        if (allocation)
            DAT_1466a3998(allocation);
    }
}
}   // namespace f4m_14264b600

// @f4 0x14264b660
// ?Reset@CompressorStream@CryptLibrary@@QEAAXXZ
namespace f4m_14264b670 {
extern uint64_t (*CryptLibrary_CryptLibrary_sAllocator)(uint32_t);
extern uint64_t (*DAT_1466a3998)(uint64_t);

extern unsigned char CryptLibrary_CompressorAllocator_zalloc[];
extern unsigned char CryptLibrary_CompressorAllocator_zfree[];

uint64_t CryptLibrary_CompressorStream_Reset(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value131 == 0)) {
        DAT_1466a3998(value131);
    }
    const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg1 + 0x20);
    if (!(value281 == 0)) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value341 == 0)) {
            DAT_1466a3998(value341);
        }
    }
    const uint64_t callResult541 = CryptLibrary_CryptLibrary_sAllocator(0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x24) = 0xffffffffffffffffULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult541;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult541 + 0x30) = reinterpret_cast<uintptr_t>(CryptLibrary_CompressorAllocator_zalloc);
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value931 + 0x38) = reinterpret_cast<uintptr_t>(CryptLibrary_CompressorAllocator_zfree);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1081 + 0x40) = static_cast<uint64_t>(0);
    const uint64_t value1161 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1161) = static_cast<uint64_t>(0);
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint32_t*>(value1231 + 0x8) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(0);
    return value1231;
}
}   // namespace f4m_14264b670

// @f4 0x14264b6f0
// ?SetDeflateMode@CompressorStream@CryptLibrary@@AEAA?AW4ECompressorErrorCode@2@XZ
namespace f4m_14264b700 {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void CryptLibrary_CompressorStream_Reset(Object*);
extern "C" int deflateInit2_(void*, int, int, int, int, int, const char*, int);

int CryptLibrary_CompressorStream_SetDeflateMode(Object* self)
{
    if (self->m38 != 0 && self->m39 == 0)
    {
        CryptLibrary_CompressorStream_Reset(self);
    }
    if (self->m38 == 0)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        int errorCode = 4;
        int status = deflateInit2_(self->m30, self->m24, 8, 15, self->m28, 0, "1.2.8", 0x58);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            self->m38 = 1;
            self->m39 = 1;
            goto tail_p2;
        }
        return errorCode;
    }
    tail_p2:
    return 0;
}
}   // namespace f4m_14264b700

// @f4 0x14264b780
// ?SetInflateMode@CompressorStream@CryptLibrary@@AEAA?AW4ECompressorErrorCode@2@XZ
namespace f4m_14264b790 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void CryptLibrary_CompressorStream_Reset(Object*);
extern "C" int inflateInit2_(void*, int, const char*, int);

int CryptLibrary_CompressorStream_SetInflateMode(Object* apArg1)
{
    if (apArg1->m38 != 0 && apArg1->m39 != 0)
    {
        CryptLibrary_CompressorStream_Reset(apArg1);
    }
    if (apArg1->m38 == 0)
    {
        int errorCode = 4;
        int status = inflateInit2_(apArg1->m30, errorCode + 0xb, "1.2.8", errorCode + 0x54);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            apArg1->m38 = 1;
            apArg1->m39 = 0;
            break;
        }
        if (status != 0)
        {
            return errorCode;
        }
    }
    return 0;
}
}   // namespace f4m_14264b790
