#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140d06990
// BGSLoadGameBuffer::BGSLoadGameBuffer   bgsloadgamebuffer.cpp:21
namespace f4m_140d069a0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};
extern void* DAT_142d38b38[];

Object* BGSLoadGameBuffer_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142d38b38;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_140d069a0

// @f4 0x140d069c0
// BGSLoadGameBuffer::~BGSLoadGameBuffer   bgsloadgamebuffer.cpp:25
namespace f4m_140d069d0 {
extern uint8_t DAT_142d38b38[];
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BGSLoadGameBuffer_dtor(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_142d38b38;
  ScrapHeap_Deallocate((uint64_t)(argument1[2]),(uint64_t)(argument1[1]));
  argument1[1] = 0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  return;
}
}   // namespace f4m_140d069d0

// @f4 0x140d06a00
// BGSLoadGameBuffer::Load   bgsloadgamebuffer.cpp:37
namespace f4m_140d06a10 {
extern "C" void LoadGameDataFromFileFunction(void* self, void* src, uint32_t size);
extern "C" void BGSLoadGameBuffer_Load(void* self, void* dst, uint32_t size);

extern "C" void BGSLoadGameBuffer_Load_2(void* self, void* dst)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    LoadGameDataFromFileFunction(dst, p + 0x20, 4);
    uint32_t size = *reinterpret_cast<uint32_t*>(p + 0x20);
    BGSLoadGameBuffer_Load(self, dst, size);
}
}   // namespace f4m_140d06a10

// @f4 0x140d06a50
// BGSLoadGameBuffer::Load   bgsloadgamebuffer.cpp:47
namespace f4m_140d06a60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Scope_140d06a60
{
    uint32_t saved;
    Scope_140d06a60(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope_140d06a60() throw() { etMemContextS = saved; }
};

void BGSSaveLoadScrapBuffer_AllocateBuffer(void* buffer, uint32_t count) throw();
void BGSSaveLoadFile_Read(void* dst, void* src, uint32_t count) throw();

struct Obj_140d06a60
{
    uint64_t pad0;
    void* data;
    uint64_t pad10;
    uint64_t pad18;
    uint32_t count;

    void BGSLoadGameBuffer_Load(void* dst, uint32_t n);
};

void Obj_140d06a60::BGSLoadGameBuffer_Load(void* dst, uint32_t n)
{
    Scope_140d06a60 scope(0x58);
    count = n;
    BGSSaveLoadScrapBuffer_AllocateBuffer(&data, n);
    BGSSaveLoadFile_Read(dst, data, count);
}
}   // namespace f4m_140d06a60

// @f4 0x140d06ae0
// BGSLoadGameBuffer::SetBuffer   bgsloadgamebuffer.cpp:62
namespace f4m_140d06af0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSLoadGameBuffer_SetBuffer(char* arg0, char* arg1, uint32_t arg2, uint32_t arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value2;
    char* value3 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = arg2;
    *reinterpret_cast<char**>((arg0 + 0x18)) = value3;
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = arg3;
}
}   // namespace f4m_140d06af0

// @f4 0x140d06b10
// BGSLoadGameBuffer::SetBufferSize   bgsloadgamebuffer.cpp:73
namespace f4m_140d06b20 {
class BGSSaveLoadScrapBuffer
{
public:
    void AllocateBuffer(unsigned int auiSize);

    void* data;
    void* heap;
    unsigned int capacity;
};

void ScrapHeap_Deallocate(void* heap, void* pData);

class BGSLoadGameBuffer
{
public:
    virtual void Unk00();
    void SetBufferSize(unsigned int auiSize);

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d06b20
void BGSLoadGameBuffer::SetBufferSize(unsigned int auiSize)
{
    BGSSaveLoadScrapBuffer* buffer = &Buffer;
    if (buffer->capacity < auiSize)
    {
        if (buffer->data)
        {
            ScrapHeap_Deallocate(buffer->heap, buffer->data);
            buffer->data = 0;
            buffer->heap = 0;
            buffer->capacity = 0;
        }

        buffer->AllocateBuffer(auiSize);
    }

    iBufferSize = auiSize;
    iBufferPosition = 0;
}
}   // namespace f4m_140d06b20

// @f4 0x140d06b90
// BGSLoadGameBuffer::GetVersion   bgsloadgamebuffer.cpp:30
namespace f4m_140d06ba0 {
extern void* pSaveLoadGame;
void BGSSaveLoadGame_GetCurrentMinorVersion(void*);

void BGSLoadGameBuffer_GetVersion()
{
    BGSSaveLoadGame_GetCurrentMinorVersion(pSaveLoadGame);
}
}   // namespace f4m_140d06ba0

// @f4 0x140d06bb0
// BGSLoadGameBuffer::LoadFormID   bgsloadgamebuffer.cpp:98
namespace f4m_140d06bc0 {
struct Bytes3_FUN_140d06bc0 { uint8_t a, b, c; };

uint32_t BGSNumericIDIndex_GetNumericID(Bytes3_FUN_140d06bc0* v);

struct Reader_FUN_140d06bc0
{
    char pad0[8];
    char* buffer;       // 0x08
    char pad10[0x14];
    uint32_t pos;       // 0x24

    bool BGSLoadGameBuffer_LoadFormID(uint32_t* out);
};

bool Reader_FUN_140d06bc0::BGSLoadGameBuffer_LoadFormID(uint32_t* out)
{
    Bytes3_FUN_140d06bc0 v = {0, 0, 0};
    uint32_t p = pos;
    const Bytes3_FUN_140d06bc0* src = (const Bytes3_FUN_140d06bc0*)(p + buffer);
    v = *src;
    pos = p + 3;
    uint32_t r = BGSNumericIDIndex_GetNumericID(&v);
    *out = r;
    return (v.a || v.b || v.c) && r == 0;
}
}   // namespace f4m_140d06bc0

// @f4 0x140d06d30
// BGSLoadGameBuffer::LoadStringA   bgsloadgamebuffer.cpp:135
namespace f4m_140d06d40 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
};

extern "C" void BGSLoadGameBuffer_LoadStringA(void* object, char* buffer);

void BGSLoadGameBuffer_LoadStringA_2(void* object, BSFixedString* result)
{
    char buffer[0x3f0];
    BGSLoadGameBuffer_LoadStringA(object, buffer);
    *result = buffer;
}
}   // namespace f4m_140d06d40

// @f4 0x140d06d70
// BGSLoadGameBuffer::LoadStringA   bgsloadgamebuffer.cpp:144
namespace f4m_140d06d80 {
// The parsed description the reader fills.  src: reasoned name
struct ParsedDescription {
    char bytes[0x3F0];
};

// Reads the description from the source.  src: reasoned name
extern "C" void BGSLoadGameBuffer_LoadStringA(void* source, ParsedDescription* description);

// Applies the description to the target.  src: reasoned name
extern "C" void BSFixedStringCS_op_shift_left(void* target, ParsedDescription* description);

// Reads the description and applies it to the target.  src: reasoned name
void BGSLoadGameBuffer_LoadStringA_3(void* source, void* target)
{
    ParsedDescription description;
    BGSLoadGameBuffer_LoadStringA(source, &description);
    BSFixedStringCS_op_shift_left(target, &description);
}
}   // namespace f4m_140d06d80

// @f4 0x140d06db0
// BGSLoadGameBuffer::LoadVariableSizedValue   bgsloadgamebuffer.cpp:203
namespace f4m_140d06dc0 {
// src: PC_PDB_2019 0x140d06dc0
// v18: off, then self=this, then Buffer.pData via implicit this ([rcx+8]), then add off.
// Case 0 reads through a second summed pointer so the tag peek is not reused.

class BGSSaveLoadScrapBuffer {
public:
	uint8_t* pData;
	uint8_t _pad[16];
};

class BGSLoadGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadScrapBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	unsigned int LoadVariableSizedValue();
};

unsigned int BGSLoadGameBuffer::LoadVariableSizedValue()
{
	unsigned int off = iBufferPosition;
	BGSLoadGameBuffer* self = this;
	uint8_t* p = Buffer.pData;
	p = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(p) + off);
	uint8_t* q = self->Buffer.pData;
	q = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(q) + off);
	switch (static_cast<int8_t>(*p) & 3) {
	case 0: {
		unsigned char cvalue = *q;
		unsigned int newPos = off + 1;
		self->iBufferPosition = newPos;
		return static_cast<unsigned int>(cvalue) >> 2;
	}
	case 1: {
		unsigned short svalue = *reinterpret_cast<unsigned short*>(p);
		unsigned int newPos = off + 2;
		self->iBufferPosition = newPos;
		return static_cast<unsigned int>(svalue) >> 2;
	}
	case 2: {
		unsigned int ivalue = *reinterpret_cast<unsigned int*>(p);
		self->iBufferPosition = off + 4;
		return ivalue >> 2;
	}
	}
	return 0;
}
}   // namespace f4m_140d06dc0

// @f4 0x140d06e10
// BGSLoadGameBuffer::LoadDataEndian   bgsloadgamebuffer.cpp:179
namespace f4m_140d06e20 {
// Copies the next bytes of the save data into the caller's storage and moves the read position past them; the
// element size is not used here.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-in until include/ has the type (the buffer LoadGame receives, CommonLibF4 TESForms.h); the field
// names are our own words.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);

    uint8_t unknown000[0x8];
    const uint8_t* buffer;   // 08
    uint8_t unknown010[0x14];
    uint32_t position;       // 24
};

void BGSLoadFormBuffer::BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize)
{
    memcpy(data, buffer + position, size);
    position += size;
}
}   // namespace f4m_140d06e20

// @f4 0x140d06e50
// BGSLoadGameBuffer::LoadData   bgsloadgamebuffer.cpp:154
namespace f4m_140d06e60 {
// addr: 0x140d06e60
// src: PC_PDB_2019 0x140d06e60
// src: reasoned from the loader layout, reads packed quaternions and expands them to rotation matrices

struct NiMatrix3_140d06e60 { float m[12]; };
struct NiQuaternion_140d06e60 { unsigned long long q[2]; };

extern "C" void NiQuaternion_ToRotation(const NiQuaternion_140d06e60* self, NiMatrix3_140d06e60* out);

struct BGSLoadGameBuffer_140d06e60
{
    char pad00[8];
    char* Buffer;
    char pad10[0x14];
    unsigned int iBufferPosition;
};

void BGSLoadGameBuffer_LoadData_f(BGSLoadGameBuffer_140d06e60* self, NiMatrix3_140d06e60* out, unsigned int auiSize)
{
    unsigned int n = (unsigned int)(auiSize / 0x30ULL);
    if (n)
    {
        unsigned long long i = n;
        do
        {
            unsigned int pos = self->iBufferPosition;
            char* p = self->Buffer + pos;
            NiQuaternion_140d06e60 quat = *(NiQuaternion_140d06e60*)p;
            self->iBufferPosition = pos + 0x10;
            NiQuaternion_ToRotation(&quat, out);
            ++out;
        } while (--i);
    }
}
}   // namespace f4m_140d06e60

// @f4 0x140d06ed0
// BGSLoadGameBuffer::LoadData   bgsloadgamebuffer.cpp:168
namespace f4m_140d06ee0 {
// src: PC_PDB_2019 0x140d06ee0
struct NiPoint3A { uint8_t pad[0xc]; };

struct Buffer
{
    uint8_t pad[8];
    uint8_t* data;
    uint8_t pad2[0x14];
    uint32_t offset;
};

void BGSLoadGameBuffer_LoadData(Buffer* self, NiPoint3A* apData, unsigned int auiSize)
{
    unsigned int n = auiSize >> 4;
    for (unsigned int i = 0; i < n; ++i)
    {
        uint8_t* src = self->data + self->offset;
        uint8_t* dst = (uint8_t*)apData + i * 0x10;
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint32_t*)(dst + 8) = *(uint32_t*)(src + 8);
        self->offset += 0xc;
    }
}
}   // namespace f4m_140d06ee0

// @f4 0x140d06f10
// BGSLoadGameBuffer::LoadDataHalf   bgsloadgamebuffer.cpp:249
namespace f4m_140d06f20 {
namespace BSUtilities
{
float BSUtilities_ConvertHalfToFloat(unsigned short half); // ConvertHalfToFloat
}

class ScrapHeap;

class BGSSaveLoadScrapBuffer
{
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;
};

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    void LoadDataHalf(float* apData, unsigned int auiSize);

private:
    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.pBuffer + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d06f20
void BGSLoadGameBuffer::LoadDataHalf(float* apData, unsigned int auiSize)
{
    const unsigned int count = auiSize / sizeof(float);
    for (unsigned int index = 0; index < count; ++index) {
        unsigned short half;
        LoadData(&half, sizeof(half));
        *apData++ = BSUtilities::BSUtilities_ConvertHalfToFloat(half);
    }
}
}   // namespace f4m_140d06f20

// @f4 0x140d06f70
// BGSLoadGameBuffer::LoadDataHalf   bgsloadgamebuffer.cpp:266
namespace f4m_140d06f80 {
class NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiQuaternion {
public:
    float x;
    float y;
    float z;
    float w;
};

class BGSSaveLoadScrapBuffer {
public:
    uint8_t* data;
};

float BSUtilities_ConvertHalfToFloat(uint16_t value);
void NiQuaternion_ToRotation(const NiQuaternion* quat, NiMatrix3* matrix);

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    BGSSaveLoadScrapBuffer Buffer;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.data + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }
    void LoadDataHalf(NiMatrix3* apData, unsigned int);
};

// src: PC_PDB_2019 0x140d06f80
void BGSLoadGameBuffer::LoadDataHalf(NiMatrix3* apData, unsigned int)
{
    NiQuaternion quat;
    float* out = &quat.x;
    for (unsigned int i = 0; i < 4; ++i) {
        uint16_t half;
        LoadData(&half, sizeof(half));
        out[i] = BSUtilities_ConvertHalfToFloat(half);
    }
    NiQuaternion_ToRotation(&quat, apData);
}
}   // namespace f4m_140d06f80

// @f4 0x140d06ff0
// BGSLoadGameBuffer::LoadDataFromBuffer   bgsloadgamebuffer.cpp:80
namespace f4m_140d07000 {
// An output stream over a fixed buffer.  src: reasoned name
struct ByteStream {
    uint8_t m_pad00[8];         // 0x00
    uint8_t* m_pBase;           // 0x08
    uint8_t m_pad10[0x14];      // 0x10
    uint32_t m_uOffset;         // 0x24
};

// Copies the buffer contents to the destination and advances the cursor.
// src: reasoned name
void BGSLoadGameBuffer_LoadDataFromBuffer(ByteStream* self, void* destination, uint32_t size)
{
    memcpy(destination, self->m_pBase + self->m_uOffset, size);
    self->m_uOffset += size;
}
}   // namespace f4m_140d07000

// @f4 0x140d07040
// BGSLoadGameBuffer::`scalar deleting destructor'
namespace f4m_140d07050 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d38b38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Deallocate(void*, void*);

void* BGSLoadGameBuffer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d38b38;
    ScrapHeap_Deallocate(apArg1->m10, (&apArg1->m8)[0]);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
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
}   // namespace f4m_140d07050

// @f4 0x140d070e0
// BGSLoadGameBuffer::LoadDataHalf   bgsloadgamebuffer.h:105
namespace f4m_140d070f0 {
namespace BSUtilities
{
float BSUtilities_ConvertHalfToFloat(unsigned short half); // ConvertHalfToFloat
}

class ScrapHeap;

class BGSSaveLoadScrapBuffer
{
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;
};

class NiQuaternion
{
public:
    float w, x, y, z;
};

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    void LoadDataHalf(NiQuaternion* apData, unsigned int auiSize);

private:
    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.pBuffer + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d070f0
void BGSLoadGameBuffer::LoadDataHalf(NiQuaternion* apData, unsigned int auiSize)
{
    const unsigned int count = auiSize / sizeof(float);
    float* components = reinterpret_cast<float*>(apData);
    for (unsigned int index = 0; index < count; ++index) {
        unsigned short half;
        LoadData(&half, sizeof(half));
        *components++ = BSUtilities::BSUtilities_ConvertHalfToFloat(half);
    }
}
}   // namespace f4m_140d070f0
