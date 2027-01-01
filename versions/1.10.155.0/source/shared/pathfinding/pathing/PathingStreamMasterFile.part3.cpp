#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x14077bed0
// PathingStreamMasterFileRead::GetType   pathingstreammasterfile.cpp:342
namespace f4m_14077bee0 {
extern int DAT_145a060e8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingStreamMasterFileRead_GetType()
{
    if (DAT_145a060e8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a060e8, "PathingStreamMasterFileRead", 0, 0);
    }
    return DAT_145a060e8;
}
}   // namespace f4m_14077bee0

// @f4 0x14077bf10
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:23
namespace f4m_14077bf20 {
// src: RTTI
class PathingStreamMasterFileRead
{
public:
    bool PathingStreamMasterFileRead_DoRead(uint8_t* value);

    uint64_t       unk00;
    const uint8_t* cursor; // 0x08
};

// Virtual slot 10: reads one byte.
bool PathingStreamMasterFileRead::PathingStreamMasterFileRead_DoRead(uint8_t* value)
{
    memcpy_s(value, 1, cursor, 1);
    ++cursor;
    return true;
}
}   // namespace f4m_14077bf20

// @f4 0x14077bf50
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:29
namespace f4m_14077bf60 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool PathingStreamMasterFileRead_DoRead_2(Buffer* object, uint8_t* destination)
{
    memcpy_s(destination, 1, object->unknown008, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077bf60

// @f4 0x14077bf90
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:35
namespace f4m_14077bfa0 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool PathingStreamMasterFileRead_DoRead_3(Buffer* object, uint8_t* destination)
{
    memcpy_s(destination, 1, object->unknown008, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077bfa0

// @f4 0x14077bfd0
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:41
namespace f4m_14077bfe0 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_4(Stream* object, void* destination)
{
    memcpy_s(destination, 2, object->source, 2);
    object->source += 2;
    return true;
}
}   // namespace f4m_14077bfe0

// @f4 0x14077c010
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:52
namespace f4m_14077c020 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_5(Stream* object, void* destination)
{
    memcpy_s(destination, 2, object->source, 2);
    object->source += 2;
    return true;
}
}   // namespace f4m_14077c020

// @f4 0x14077c050
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:62
namespace f4m_14077c060 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_6(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace f4m_14077c060

// @f4 0x14077c090
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:72
namespace f4m_14077c0a0 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_7(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace f4m_14077c0a0

// @f4 0x14077c0d0
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:82
namespace f4m_14077c0e0 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_8(Stream* object, void* destination)
{
    uint8_t* source = object->source;
    memcpy_s(destination, 8, source, 8);
    object->source += 8;
    return true;
}
}   // namespace f4m_14077c0e0

// @f4 0x14077c110
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:92
namespace f4m_14077c120 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_9(Stream* object, void* destination)
{
    uint8_t* source = object->source;
    memcpy_s(destination, 8, source, 8);
    object->source += 8;
    return true;
}
}   // namespace f4m_14077c120

// @f4 0x14077c150
// PathingStreamMasterFileRead::DoRead   pathingstreammasterfile.cpp:102
namespace f4m_14077c160 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_10(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace f4m_14077c160

// @f4 0x14077c190
// PathingStreamMasterFileRead::DoReadNumericID   pathingstreammasterfile.cpp:112
namespace f4m_14077c1a0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
extern "C" void TESForm_AddCompileIndex(uint32_t& index, void* file);

struct FUN_14077c1a0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
    void* unk10;
};

extern "C" bool PathingStreamMasterFileRead_DoReadNumericID(FUN_14077c1a0_Struct* self, void* file)
{
    memcpy_s(file, 4, self->unk08, 4);
    void* unk10 = self->unk10;
    self->unk08 += 4;
    TESForm_AddCompileIndex(*reinterpret_cast<uint32_t*>(file), unk10);
    return true;
}
}   // namespace f4m_14077c1a0

// @f4 0x14077c1e0
// PathingStreamMasterFileRead::DoReadNumericID   pathingstreammasterfile.cpp:124
namespace f4m_14077c1f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void PathingStreamMasterFileRead_DoReadNumericID_2(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_14077c1f0

// @f4 0x14077c300
// PathingStreamMasterFileRead::GetStaticDataVersionNumber   pathingstreammasterfile.cpp:152
namespace f4m_14077c310 {
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x2b0];
	unsigned short u2b0;
};



unsigned int PathingStreamMasterFileRead_GetStaticDataVersionNumber(Object* apThis)
{

	return apThis->p10->u2b0;
}
}   // namespace f4m_14077c310

// @f4 0x14077c320
// PathingStreamMasterFileRead::GetDynamicDataVersionNumber   pathingstreammasterfile.cpp:160
namespace f4m_14077c330 {
class PathingStreamMasterFileRead;

int PathingStreamMasterFileRead_GetDynamicDataVersionNumber(const PathingStreamMasterFileRead*)
{
    return 0;
}
}   // namespace f4m_14077c330

// @f4 0x14077c330
// MasterFilePathingStreamWriteToBuffer::GetType   pathingstreammasterfile.cpp:343
namespace f4m_14077c340 {
extern int DAT_145a0744c;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MasterFilePathingStreamWriteToBuffer_GetType()
{
    if (DAT_145a0744c == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a0744c, "MasterFilePathingStreamWriteToBuffer", 0, 0);
    }
    return DAT_145a0744c;
}
}   // namespace f4m_14077c340

// @f4 0x14077c370
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:169
namespace f4m_14077c380 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool MasterFilePathingStreamWriteToBuffer_DoWrite(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077c380

// @f4 0x14077c3b0
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:175
namespace f4m_14077c3c0 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool MasterFilePathingStreamWriteToBuffer_DoWrite_2(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077c3c0

// @f4 0x14077c3f0
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:181
namespace f4m_14077c400 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool MasterFilePathingStreamWriteToBuffer_DoWrite_3(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077c400

// @f4 0x14077c430
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:187
namespace f4m_14077c440 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c440_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_4(FUN_14077c440_Struct* self, uint16_t value)
{
    memcpy_s(self->unk08, 2, &value, 2);
    self->unk08 += 2;
    return true;
}
}   // namespace f4m_14077c440

// @f4 0x14077c470
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:197
namespace f4m_14077c480 {
class BufferWriter_14077c480
{
public:
    bool MasterFilePathingStreamWriteToBuffer_DoWrite_5(uint16_t value);

    void* start;        // 0x00
    char* cursor;       // 0x08
};

// Appends a 16-bit value at the cursor.
bool BufferWriter_14077c480::MasterFilePathingStreamWriteToBuffer_DoWrite_5(uint16_t value)
{
    memcpy_s(cursor, sizeof(value), &value, sizeof(value));
    cursor += sizeof(value);
    return true;
}
}   // namespace f4m_14077c480

// @f4 0x14077c4b0
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:207
namespace f4m_14077c4c0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c4c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_6(FUN_14077c4c0_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c4c0

// @f4 0x14077c4f0
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:217
namespace f4m_14077c500 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c4c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_7(FUN_14077c4c0_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c500

// @f4 0x14077c530
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:227
namespace f4m_14077c540 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_14077c540 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_8(Cls_14077c540* self, const void* value)
{
    memcpy_s(self->ptr08, 8, &value, 8);
    self->ptr08 += 8;
    return true;
}
}   // namespace f4m_14077c540

// @f4 0x14077c570
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:237
namespace f4m_14077c580 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_14077c540 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_9(Cls_14077c540* self, const void* value)
{
    memcpy_s(self->ptr08, 8, &value, 8);
    self->ptr08 += 8;
    return true;
}
}   // namespace f4m_14077c580

// @f4 0x14077c5b0
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:247
namespace f4m_14077c5c0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c5c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_10(FUN_14077c5c0_Struct* self, float value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c5c0

// @f4 0x14077c5f0
// MasterFilePathingStreamWriteToBuffer::DoWriteNumericID   pathingstreammasterfile.cpp:257
namespace f4m_14077c600 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c4c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWriteNumericID(FUN_14077c4c0_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c600

// @f4 0x14077c630
// MasterFilePathingStreamWriteToBuffer::DoWrite   pathingstreammasterfile.cpp:267
namespace f4m_14077c640 {
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_14077c640 {
    void** vtable;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_11(Cls_14077c640* self, void* src)
{
    uint32_t size = BSFixedString_QLength(src);
    void** vtbl = self->vtable;
    uint32_t ebx = size;
    reinterpret_cast<void(*)(Cls_14077c640*, uint32_t)>(vtbl[4])(self, size);
    if (ebx != 0) {
        void* data = BSFixedString_QString(src);
        memcpy_s(self->unk08, ebx, data, ebx);
        self->unk08 += ebx;
    }
    return true;
}
}   // namespace f4m_14077c640

// @f4 0x14077c6a0
// MasterFilePathingStreamGetSize::GetType   pathingstreammasterfile.cpp:344
namespace f4m_14077c6b0 {
extern int DAT_145a07450;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MasterFilePathingStreamGetSize_GetType()
{
    if (DAT_145a07450 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a07450, "MasterFilePathingStreamGetSize", 0, 0);
    }
    return DAT_145a07450;
}
}   // namespace f4m_14077c6b0

// @f4 0x14077c790
// MasterFilePathingStreamGetSize::DoWrite   pathingstreammasterfile.cpp:335
namespace f4m_14077c7a0 {
uint64_t BSFixedString_QLength(uint64_t);

uint8_t MasterFilePathingStreamGetSize_DoWrite(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 4);
    const uint64_t callResult1 = BSFixedString_QLength(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + static_cast<uint32_t>(callResult1));
    return 1;
}
}   // namespace f4m_14077c7a0

// @f4 0x14077c7b0
// MasterFilePathingStreamGetSize::GetClassType   pathingstreammasterfile.h:151
namespace f4m_14077c7c0 {
extern int DAT_145a07450;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MasterFilePathingStreamGetSize_GetClassType()
{
    if (DAT_145a07450 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a07450, "MasterFilePathingStreamGetSize", 0, 0);
    }
    return DAT_145a07450;
}
}   // namespace f4m_14077c7c0

// @f4 0x14077c7f0
// MasterFilePathingStreamWriteToBuffer::GetClassType   pathingstreammasterfile.h:101
namespace f4m_14077c800 {
extern int DAT_145a0744c;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MasterFilePathingStreamWriteToBuffer_GetClassType()
{
    if (DAT_145a0744c == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a0744c, "MasterFilePathingStreamWriteToBuffer", 0, 0);
    }
    return DAT_145a0744c;
}
}   // namespace f4m_14077c800
