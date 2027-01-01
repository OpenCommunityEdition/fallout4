#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <new>

// @f4 0x140f8f900
// AnimationStreamLoadGame::~AnimationStreamLoadGame   animationstreamsaveloadgame.cpp:21
namespace f4m_140f8f910 {
// src: RTTI
class IAnimationStreamRead
{
public:
    IAnimationStreamRead() {}
    virtual ~IAnimationStreamRead();

    void AnimationStreamLoadGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamRead::AnimationStreamLoadGame_dtor()
{
    this->IAnimationStreamRead::IAnimationStreamRead();
}
}   // namespace f4m_140f8f910

// @f4 0x140f8f920
// AnimationStreamLoadGame::DoGetVersion   animationstreamsaveloadgame.cpp:25
namespace f4m_140f8f930 {
// AnimationStreamLoadGame_DoGetVersion: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140f8f930 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_140f8f930 {
    uint64_t unk00;  // 00
    Inner_140f8f930* inner;  // 08

    void AnimationStreamLoadGame_DoGetVersion();
};

void Object_140f8f930::AnimationStreamLoadGame_DoGetVersion()
{
    inner->Unk01();
}
}   // namespace f4m_140f8f930

// @f4 0x140f8f940
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:34
namespace f4m_140f8f950 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BGSLoadGameBuffer_LoadStringA(void* target);

bool AnimationStreamLoadGame_ReadImpl(Object* object)
{
    BGSLoadGameBuffer_LoadStringA(object->unknown008);
    return true;
}
}   // namespace f4m_140f8f950

// @f4 0x140f8f960
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:42
namespace f4m_140f8f970 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_2(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 8, 8);
    return true;
}
}   // namespace f4m_140f8f970

// @f4 0x140f8f990
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:50
namespace f4m_140f8f9a0 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_3(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f8f9a0

// @f4 0x140f8f9c0
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:59
namespace f4m_140f8f9d0 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream_140f8f9d0(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f8f9d0

// @f4 0x140f8f9f0
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:68
namespace f4m_140f8fa00 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_4(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f8fa00

// @f4 0x140f8fa20
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:76
namespace f4m_140f8fa30 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream_140f8fa30(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f8fa30

// @f4 0x140f8fa50
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:84
namespace f4m_140f8fa60 {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f8fa60 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool AnimationStreamLoadGame_ReadImpl_5(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f8fa60::AnimationStreamLoadGame_ReadImpl_5(void* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f8fa60

// @f4 0x140f8fa80
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:92
namespace f4m_140f8fa90 {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f8fa90 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool AnimationStreamLoadGame_ReadImpl_6(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f8fa90::AnimationStreamLoadGame_ReadImpl_6(void* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f8fa90

// @f4 0x140f8fab0
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:100
namespace f4m_140f8fac0 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

uint8_t AnimationStreamLoadGame_ReadImpl_7(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BGSLoadGameBuffer_LoadDataEndian(value1, arg2, 4, 4);
    return 1;
}
}   // namespace f4m_140f8fac0

// @f4 0x140f8fae0
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:108
namespace f4m_140f8faf0 {
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* out, uint32_t size, uint32_t elemSize);
};

namespace BSResource {
    struct FileID {
        uint32_t file;
        uint32_t ext;
        FileID() {}
        FileID(uint32_t a, uint32_t b);
    };
    struct ID : public FileID {
        uint32_t dir;
        ID(uint32_t f, uint32_t e, uint32_t d) : FileID(f, e), dir(d) {}
        void SetFile(FileID fid) {
            file = fid.file;
            ext = fid.ext;
        }
    };
}

struct Loader {
    uint64_t pad00;
    BGSLoadGameBuffer* buf;
};

bool AnimationStreamLoadGame_ReadImpl_8(Loader* self, BSResource::ID* out) {
    uint32_t dir;
    uint32_t file;
    uint32_t ext;
    self->buf->LoadDataEndian(&dir, 4, 4);
    self->buf->LoadDataEndian(&file, 4, 4);
    self->buf->LoadDataEndian(&ext, 4, 4);
    BSResource::ID id(file, ext, dir);
    uint64_t packed = (static_cast<uint64_t>(id.ext) << 32) | id.file;
    out->dir = id.dir;
    out->file = static_cast<uint32_t>(packed);
    out->ext = static_cast<uint32_t>(packed >> 32);
    return true;
}
}   // namespace f4m_140f8faf0

// @f4 0x140f8fb80
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:122
namespace f4m_140f8fb90 {
extern "C" {
    void BGSLoadGameBuffer_LoadDataEndian(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t AnimationStreamLoadGame_ReadImpl_9(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void**)((uint8_t*)param_rcx + 8);
    uint32_t param_r8_adj = 0x10; 

    BGSLoadGameBuffer_LoadDataEndian(param_rcx_8, param_rdx, param_r8_adj, 4);

    return 1;
}
}   // namespace f4m_140f8fb90

// @f4 0x140f8fbb0
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:130
namespace f4m_140f8fbc0 {
extern "C" {
    void BGSLoadGameBuffer_LoadDataEndian(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t AnimationStreamLoadGame_ReadImpl_10(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void**)((uint8_t*)param_rcx + 8);
    uint32_t param_r8_adj = 0x10; 

    BGSLoadGameBuffer_LoadDataEndian(param_rcx_8, param_rdx, param_r8_adj, 4);

    return 1;
}
}   // namespace f4m_140f8fbc0

// @f4 0x140f8fbe0
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:138
namespace f4m_140f8fbf0 {
// AnimationStreamLoadGame, virtual function slot 3 (src: RTTI, owner tag in pack).
// Appends two 16-byte records to the stream's buffer and dispatches the payload
// at offset 0x10 to the next virtual method.
void BGSLoadGameBuffer_LoadDataEndian(void* dest, void* src, uint32_t size, uint32_t count);

class AnimationStreamLoadGame {
public:
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(void* p) = 0;

    void* mBuffer;

    bool LoadGame(void* data);
};

bool AnimationStreamLoadGame::LoadGame(void* data)
{
    BGSLoadGameBuffer_LoadDataEndian(mBuffer, data, 16, 4);
    BGSLoadGameBuffer_LoadDataEndian(mBuffer, (char*)data + 0x20, 16, 4);
    vfn4((char*)data + 0x10);
    return true;
}
}   // namespace f4m_140f8fbf0

// @f4 0x140f8fc40
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:148
namespace f4m_140f8fc50 {
struct AnimationHandle {
    void* value;
};

class AnimationLoadStream {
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
    virtual void Slot13();
    virtual void ReadHandle(void** value);
};

extern AnimationHandle* SubgraphIdentifier_ctor(AnimationHandle* handle, void* value);

bool AnimationStreamLoadGame_ReadImpl_11(AnimationLoadStream* stream, AnimationHandle* result)
{
    void* value;
    stream->ReadHandle(&value);

    AnimationHandle handle;
    *result = *SubgraphIdentifier_ctor(&handle, value);
    return true;
}
}   // namespace f4m_140f8fc50

// @f4 0x140f8fc80
// AnimationStreamSaveGame::~AnimationStreamSaveGame   animationstreamsaveloadgame.cpp:156
namespace f4m_140f8fc90 {
// src: RTTI
class IAnimationStreamWrite
{
public:
    IAnimationStreamWrite() {}
    virtual ~IAnimationStreamWrite();

    void AnimationStreamSaveGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamWrite::AnimationStreamSaveGame_dtor()
{
    this->IAnimationStreamWrite::IAnimationStreamWrite();
}
}   // namespace f4m_140f8fc90

// @f4 0x140f8fca0
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:164
namespace f4m_140f8fcb0 {
extern "C" {
    void BGSSaveGameBuffer_SaveString(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

uint8_t AnimationStreamSaveGame_WriteImpl(void* param_rcx, void* param_rdx)
{
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_1 = *(void**)((uint8_t*)param_rcx + 0x8);

    BGSSaveGameBuffer_SaveString(param_rcx_deref_1, param_rdx_deref, 0);

    return 1;
}
}   // namespace f4m_140f8fcb0

// @f4 0x140f8fcc0
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:173
namespace f4m_140f8fcd0 {
struct AnimationSaveBuffer_140f8fcd0 {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer_140f8fcd0* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer_140f8fcd0* buffer;

    bool AnimationStreamSaveGame_WriteImpl_2(const uint64_t& value);
};

bool AnimationStreamSaveGame::AnimationStreamSaveGame_WriteImpl_2(const uint64_t& value)
{
    AnimationSaveBuffer_140f8fcd0* writer = buffer;
    const uint64_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace f4m_140f8fcd0

// @f4 0x140f8fd20
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:182
namespace f4m_140f8fd30 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Container_140f8fd30 {
    uint32_t unk00;
    uint32_t unk04;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f8fd30 {
    uint64_t unk00;
    Container_140f8fd30* container;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_3(Owner_140f8fd30* self, uint32_t* value)
{
    Container_140f8fd30* c = self->container;
    uint32_t v = *value;
    uint32_t newSize = c->size + 4;
    if (newSize > c->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(c, newSize);
    }
    uint32_t offset = c->size;
    uint8_t* data = static_cast<uint8_t*>(c->data);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->size = newSize;
    return true;
}
}   // namespace f4m_140f8fd30

// @f4 0x140f8fd70
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:191
namespace f4m_140f8fd80 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Container_140f8fd30 {
    uint32_t unk00;
    uint32_t unk04;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f8fd30 {
    uint64_t unk00;
    Container_140f8fd30* container;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_4(Owner_140f8fd30* self, uint32_t* value)
{
    Container_140f8fd30* c = self->container;
    uint32_t v = *value;
    uint32_t newSize = c->size + 4;
    if (newSize > c->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(c, newSize);
    }
    uint32_t offset = c->size;
    uint8_t* data = static_cast<uint8_t*>(c->data);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->size = newSize;
    return true;
}
}   // namespace f4m_140f8fd80

// @f4 0x140f8fdc0
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:200
namespace f4m_140f8fdd0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_140f8fdd0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_5(void* self, uint16_t* value)
{
    Cls_140f8fdd0* arr = *reinterpret_cast<Cls_140f8fdd0**>(reinterpret_cast<uint8_t*>(self) + 8);
    uint16_t val = *value;
    uint32_t newSize = arr->size + 2;
    if (newSize > arr->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(arr, newSize);
    }
    uint32_t idx = arr->size;
    *reinterpret_cast<uint16_t*>(arr->data + idx) = val;
    arr->size = newSize;
    return true;
}
}   // namespace f4m_140f8fdd0

// @f4 0x140f8fe20
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:208
namespace f4m_140f8fe30 {
struct AnimationSaveBuffer_140f8fe30 {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer_140f8fe30* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer_140f8fe30* buffer;

    bool AnimationStreamSaveGame_WriteImpl_6(const uint16_t& value);
};

bool AnimationStreamSaveGame::AnimationStreamSaveGame_WriteImpl_6(const uint16_t& value)
{
    AnimationSaveBuffer_140f8fe30* writer = buffer;
    const uint16_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace f4m_140f8fe30

// @f4 0x140f8fe80
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:216
namespace f4m_140f8fe90 {
// The growing byte buffer.  src: reasoned name
struct ByteBuffer {
    char pad00[0x08];
    uint8_t* data;       // +0x08
    uint32_t capacity;   // +0x10
    uint32_t count;      // +0x14
};

// The owner of the buffer.  src: reasoned name
struct BufferOwner {
    char pad00[0x08];
    ByteBuffer* buffer;  // +0x08
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t needed);

// Appends the byte to the owner's buffer.
bool AnimationStreamSaveGame_WriteImpl_7(BufferOwner* self, const uint8_t* value)
{
    ByteBuffer* buffer = self->buffer;
    uint8_t byte = *value;

    uint32_t needed = buffer->count + 1;
    if (needed > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, needed);

    buffer->data[buffer->count] = byte;
    buffer->count = needed;

    return true;
}
}   // namespace f4m_140f8fe90

// @f4 0x140f8fed0
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:224
namespace f4m_140f8fee0 {
// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
    char* pBuffer;
};

// src: PDB 1.10.155
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
};

// src: PDB 1.10.155
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    bool AnimationStreamSaveGame_WriteImpl_8(const bool* arbBool);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int newSize); // BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155

// AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
bool AnimationStreamSaveGame::AnimationStreamSaveGame_WriteImpl_8(const bool* arbBool)
{
    BGSSaveGameBuffer* apSaveGameBuffer = this->apSaveGameBuffer;
    bool value = *arbBool;
    unsigned int iNewPosition = apSaveGameBuffer->iBufferPosition + 1;

    if (iNewPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, iNewPosition);

    apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = value;
    apSaveGameBuffer->iBufferPosition = iNewPosition;
    return true;
}
}   // namespace f4m_140f8fee0

// @f4 0x140f8ff20
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:233
namespace f4m_140f8ff30 {
struct AnimationSaveBuffer {
    char base[8];
    char* data;
    uint32_t capacity;
    uint32_t used;
};

struct AnimationSaveStream {
    char base[8];
    AnimationSaveBuffer* buffer;
};

extern void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer*, uint32_t);

bool AnimationStreamSaveGame_WriteImpl_9(AnimationSaveStream* stream, const float* sample)
{
    AnimationSaveBuffer* buffer = stream->buffer;
    const float value = *sample;
    const uint32_t next = buffer->used + sizeof(value);
    if (next > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, next);

    *reinterpret_cast<float*>(buffer->data + buffer->used) = value;
    buffer->used = next;
    return true;
}
}   // namespace f4m_140f8ff30

// @f4 0x140f8ff80
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:241
namespace f4m_140f8ff90 {
namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // name guessed: file name hash
        unsigned int uiExt;    // name guessed: extension
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };
}

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
};

class AnimationStreamSaveGame : public IAnimationStreamWrite
{
private:
    virtual bool WriteImpl(const BSResource::ID& arResourceID);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

// src: PC_PDB_2019 0x140f8ff90
bool AnimationStreamSaveGame::WriteImpl(const BSResource::ID& arResourceID)
{
    unsigned int uitemp = arResourceID.uiDir;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiFile;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiExt;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    return true;
}
}   // namespace f4m_140f8ff90

// @f4 0x140f90040
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:255
namespace f4m_140f90050 {
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* data, unsigned int size,
                              unsigned int count, int endianFlag);

struct AnimationStreamSaveGame {
    void* vtable;
    void* apSaveGameBuffer;
};

char AnimationStreamSaveGame_WriteImpl_10(AnimationStreamSaveGame* self, const void* arVector)  // AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
{
    BGSSaveGameBuffer_SaveDataEndian(self->apSaveGameBuffer, arVector, 16, 4, 0);
    return 1;
}
}   // namespace f4m_140f90050

// @f4 0x140f90070
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:263
namespace f4m_140f90080 {
// AnimationStreamSaveGame, virtual function slot 3 (src: RTTI). The real name of
// this slot is not published, so the address placeholder is kept.
class AnimationStreamSaveGame {
public:
    void* unk00;
    void* unk08;
};

extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* a1, void* a2, unsigned int a3, unsigned int a4, unsigned int a5);

bool AnimationStreamSaveGame_WriteImpl_11(AnimationStreamSaveGame* self, void* arg)
{
    BGSSaveGameBuffer_SaveDataEndian(self->unk08, arg, 16u, 4u, 0u);
    return true;
}
}   // namespace f4m_140f90080

// @f4 0x140f900a0
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:271
namespace f4m_140f900b0 {
struct AnimationSaveBuffer;

struct AnimationTransform {
    float translation[4];
    float rotation[4];
    float scale[4];
};

void BGSSaveGameBuffer_SaveDataEndian(AnimationSaveBuffer* buffer, const void* data, uint32_t bytes,
    uint32_t elementSize, uint32_t writeFlags);

class AnimationStreamSaveGame {
public:
    virtual void Destroy();
    virtual void WriteValue();
    virtual bool AnimationStreamSaveGame_WriteImpl_12(const AnimationTransform& transform);
    virtual bool WriteRotation(const float* rotation);

    AnimationSaveBuffer* buffer;
};

bool AnimationStreamSaveGame::AnimationStreamSaveGame_WriteImpl_12(const AnimationTransform& transform)
{
    BGSSaveGameBuffer_SaveDataEndian(buffer, transform.translation, sizeof(transform.translation), sizeof(float), 0);
    BGSSaveGameBuffer_SaveDataEndian(buffer, transform.scale, sizeof(transform.scale), sizeof(float), 0);
    WriteRotation(transform.rotation);
    return true;
}
}   // namespace f4m_140f900b0

// @f4 0x140f90110
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:281
namespace f4m_140f90120 {
class DispatchInterface140f90120_14 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t AnimationStreamSaveGame_WriteImpl_13(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = value1;
    reinterpret_cast<DispatchInterface140f90120_14*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return 1;
}
}   // namespace f4m_140f90120

// @f4 0x140f90160
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.h:97
namespace f4m_140f90170 {
void BGSSaveGameBuffer_SaveDataEndian(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BGSSaveGameBuffer_SaveData(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	BGSSaveGameBuffer_SaveDataEndian(auiArg0, auiArg1, auiArg2, 4, (unsigned int)auiArg3);
}
}   // namespace f4m_140f90170

// @f4 0x142ab38e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab38f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab38f0
