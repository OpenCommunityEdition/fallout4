#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <atomic>
#include <windows.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "NiPointer_NiTexture.h"
#include <memory>
#include <math.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141caeb20
// BSTextureStreamer::ChunkDesc::ChunkDesc   bstexturestreamer.cpp:90
namespace f4m_141caeb30 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" TargetStruct* BSTextureStreamer_ChunkDesc_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_141caeb30

// @f4 0x141caeb70
// BSTextureStreamer::ChunkDesc::~ChunkDesc   bstexturestreamer.cpp:101
namespace f4m_141caeb80 {
// Does nothing (an empty override or callback).
void BSTextureStreamer_ChunkDesc_dtor()
{
}
}   // namespace f4m_141caeb80

// @f4 0x141caeb80
// BSTextureStreamer::ChunkDesc::operator=   bstexturestreamer.cpp:104
namespace f4m_141caeb90 {
struct DataBlock
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" DataBlock* BSTextureStreamer_ChunkDesc_op_assign(DataBlock* self, DataBlock* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    self->unk0c = source->unk0c;
    self->unk10 = source->unk10;
    self->unk12 = source->unk12;

    return self;
}
}   // namespace f4m_141caeb90

// @f4 0x141caebb0
// BSTextureStreamer::TextureDescHeader::TextureDescHeader   bstexturestreamer.cpp:117
namespace f4m_141caebc0 {
// The four fields this routine writes, back to back with nothing between them: eight bytes, four bytes,
// and two two-byte fields.
struct Block
{
    unsigned long long at0;
    unsigned int at8;
    unsigned short atC;
    unsigned short atE;
};

// BSTextureStreamer_TextureDescHeader_ctor  // src: unknown
//
// Starts the block over: the eight-byte field at the front, the four-byte field below it and the first
// of the two two-byte fields are all set to zero - one zero value, each field written at its own width -
// and the last two bytes take the incoming value instead. Then the block is handed back to the caller,
// the same block it came in as: nothing here copies or reallocates it, and nothing reads it before
// overwriting it, so this fills the block out rather than amending what it already held. The eight
// bytes at the front go as one value, the four below them as one value, and the last four as two
// two-byte writes, which is the widest way each of these fields can be written.
Block* BSTextureStreamer_TextureDescHeader_ctor(Block* block, unsigned short value)
{
    unsigned long long& head = block->at0;
    head = 0;
    block->at8 = 0;
    block->atC = 0;
    block->atE = value;
    return block;
}
}   // namespace f4m_141caebc0

// @f4 0x141caebd0
// BSTextureStreamer::TextureDescHeader::TextureDescHeader   bstexturestreamer.cpp:125
namespace f4m_141caebe0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned short ue;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned short ue;
};



Object* BSTextureStreamer_TextureDescHeader_ctor_2(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned short)apArg1->ue;
	return apThis;
}
}   // namespace f4m_141caebe0

// @f4 0x141caec00
// BSTextureStreamer::TextureDescHeader::~TextureDescHeader   bstexturestreamer.cpp:129
namespace f4m_141caec10 {
// Does nothing (an empty override or callback).
void BSTextureStreamer_TextureDescHeader_dtor()
{
}
}   // namespace f4m_141caec10

// @f4 0x141caec10
// BSTextureStreamer::TextureDescHeader::operator=   bstexturestreamer.cpp:141
namespace f4m_141caec20 {
struct FUN_141caec20_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

extern "C" FUN_141caec20_Struct* BSTextureStreamer_TextureDescHeader_op_assign(FUN_141caec20_Struct* self, FUN_141caec20_Struct* src)
{
    self->unk08 = src->unk08;
    uint64_t packed = (static_cast<uint64_t>(src->unk04) << 32) | src->unk00;
    self->unk00 = static_cast<uint32_t>(packed);
    self->unk04 = static_cast<uint32_t>(packed >> 32);
    self->unk0c = src->unk0c;
    self->unk0d = src->unk0d;
    self->unk0e = src->unk0e;
    return self;
}
}   // namespace f4m_141caec20

// @f4 0x141caec50
// BSTextureStreamer::TextureDescHeader::QChunkA   bstexturestreamer.cpp:133
namespace f4m_141caec60 {
// Returns a pointer to data embedded in the object: the 16-bit relative
// offset stored at +0xE is added to the object's base address.
void* BSTextureStreamer_TextureDescHeader_QChunkA(void* obj)
{
    return (char*)obj + *(uint16_t*)((char*)obj + 0xE);
}
}   // namespace f4m_141caec60

// @f4 0x141caec60
// BSTextureStreamer::TextureDescHeader::QChunkA   bstexturestreamer.cpp:137
namespace f4m_141caec70 {
// An entry of a small record holder: the 16-bit field offsets from the
// entry's base to its record buffer.
struct RecordEntry
{
    void*          unk00;
    int            unk08;
    unsigned short unk0C;
    unsigned short unk0E;
};

static_assert(offsetof(RecordEntry, unk0E) == 0xE, "");

// Returns the entry's record buffer.
unsigned char* BSTextureStreamer_TextureDescHeader_QChunkA_2(RecordEntry* entry)
{
    return (unsigned char*)entry + entry->unk0E;
}
}   // namespace f4m_141caec70

// @f4 0x141cb2a80
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Reader::Reader   bstextureindex.h:125
namespace f4m_141cb2a90 {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForRead(void*);

Object* Index_Reader_ctor(Object* apThis, Arg1* apArg1)
{
	Index_CursorWithEntry_ctor();
	apThis->p1c8 = &apArg1->kc58;
	BSReadWriteLock_LockForRead(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace f4m_141cb2a90

// @f4 0x141cb2cc0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Writer::Writer   bstextureindex.h:105
namespace f4m_141cb2cd0 {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForWrite(void*);

Object* Index_Writer_ctor(Object* apThis, Arg1* apArg1)
{
	Index_CursorWithEntry_ctor();
	apThis->p1c8 = &apArg1->kc58;
	BSReadWriteLock_LockForWrite(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace f4m_141cb2cd0

// @f4 0x141cb3510
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Reader::~Reader   bstextureindex.h:127
namespace f4m_141cb3520 {
struct BSFixedString
{
    ~BSFixedString();
};

void BSReadWriteLock_UnlockRead(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void Index_Reader_dtor(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        BSReadWriteLock_UnlockRead(link);
    object->string.~BSFixedString();
}
}   // namespace f4m_141cb3520

// @f4 0x141cb36e0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Writer::~Writer   bstextureindex.h:107
namespace f4m_141cb36f0 {
struct BSFixedString
{
    ~BSFixedString();
};

void BSReadWriteLock_UnlockWrite(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void Index_Writer_dtor(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        BSReadWriteLock_UnlockWrite(link);
    object->string.~BSFixedString();
}
}   // namespace f4m_141cb36f0
