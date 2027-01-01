#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba9910
// NiColor::Scale   nicolor.cpp:61
namespace f4m_141ba9920 {
extern float DAT_142c48d60;

struct Vector3
{
    float x;
    float y;
    float z;
};

void NiColor_Scale(Vector3* vector)
{
    float maxComponent = vector->x;
    if (vector->y > maxComponent)
        maxComponent = vector->y;
    if (vector->z > maxComponent)
        maxComponent = vector->z;
    if (maxComponent > DAT_142c48d60)
    {
        float scale = DAT_142c48d60 / maxComponent;
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
}
}   // namespace f4m_141ba9920

// @f4 0x141ba9970
// NiColor::LoadBinary   nicolor.cpp:121
namespace f4m_141ba9980 {
struct Stream_141b8f960 {
    void** vtable;
    uint64_t unk08;
};

struct Writer_141b8f960 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Context_141b8f960 {
    uint8_t unk00[0x398];
    Stream_141b8f960* stream;
};

extern "C" uint64_t NiColor_LoadBinary(Writer_141b8f960* self, Context_141b8f960* ctx)
{
    Stream_141b8f960* stream = ctx->stream;
    uint64_t n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, self, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 4, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 8, 4);
    stream->unk08 += n;
    return n;
}
}   // namespace f4m_141ba9980

// @f4 0x141ba9a00
// NiColor::SaveBinary   nicolor.cpp:128
namespace f4m_141ba9a10 {
// A stream that reports how many bytes each write consumed.  src: reasoned name
struct Stream
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual int64_t Write(const void* data, uint32_t size);  // 0x30

    int64_t position;  // 0x08
};

// The owner's stream pointer sits at +0x3a0.  src: reasoned name
struct Owner
{
    unsigned char unknown000[0x3a0];
    Stream* stream;  // 0x3a0
};

// Writes three consecutive 32-bit words through the owner's stream.
// src: reasoned name
void NiColor_SaveBinary(const uint32_t* values, Owner* owner)
{
    Stream* stream = owner->stream;
    stream->position += stream->Write(values, 4);
    stream = owner->stream;
    stream->position += stream->Write(values + 1, 4);
    stream = owner->stream;
    stream->position += stream->Write(values + 2, 4);
}
}   // namespace f4m_141ba9a10

// @f4 0x141ba9a90
// NiColor::LoadBinary   nicolor.cpp:148
namespace f4m_141ba9aa0 {
// NiColor_LoadBinary_2
struct Stream_141ba9aa0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int64_t Write(const void* data, uint64_t size);
    int64_t position;
};

struct Writer_141ba9aa0 {
    char pad[0x398];
    Stream_141ba9aa0* stream;
};

void NiColor_LoadBinary_2(Writer_141ba9aa0* self, const void* data, uint32_t count)
{
    Stream_141ba9aa0* s = self->stream;
    s->position += s->Write(data, (uint64_t)(count * 3) << 2);
}
}   // namespace f4m_141ba9aa0

// @f4 0x141ba9ac0
// NiColor::SaveBinary   nicolor.cpp:154
namespace f4m_141ba9ad0 {
class NiBinaryStream;

typedef unsigned __int64 (__fastcall* DoWriteFn)(NiBinaryStream*, const void*, unsigned __int64);

class NiBinaryStreamVtbl
{
public:
    void* reserved[6];    // 0x00 .. 0x2f
    DoWriteFn DoWrite;    // 0x30
};

class NiBinaryStream
{
public:
    NiBinaryStreamVtbl* vtable;    // 0x00
    unsigned __int64 position;     // 0x08
};

class NiStream
{
public:
    unsigned char pad[0x3a0];
    NiBinaryStream* stream;        // 0x3a0
};

class NiColor
{
public:
    float r, g, b;

    // src: PC_PDB_2019 0x141ba9ad0
    static void SaveBinary(NiStream& stream, NiColor* values, unsigned int count);
};

void NiColor::SaveBinary(NiStream& stream, NiColor* values, unsigned int count)
{
    NiBinaryStream* out = stream.stream;
    out->position += out->vtable->DoWrite(out, values, count * 12u);
}
}   // namespace f4m_141ba9ad0

// @f4 0x141ba9bb0
// NiColorA::LoadBinary   nicolor.cpp:161
namespace f4m_141ba9bc0 {
class Stream_141ba9bc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141ba9bc0 {
    uint8_t unk00[0x398];
    Stream_141ba9bc0* stream;
};

struct Values_141ba9bc0 {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

void NiColorA_LoadBinary(Values_141ba9bc0* values, Loader_141ba9bc0* loader)
{
    Stream_141ba9bc0* stream = loader->stream;
    stream->position += stream->Read(&values->first, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->second, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->third, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->fourth, 4);
}
}   // namespace f4m_141ba9bc0

// @f4 0x141ba9c60
// NiColorA::SaveBinary   nicolor.cpp:169
namespace f4m_141ba9c70 {
class DispatchInterface141ba9c70_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiColorA_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba9c70_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ba9c70_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141ba9c70_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141ba9c70_85*>(value13)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141ba9c70

// @f4 0x141ba9d10
// NiColorA::LoadBinary   nicolor.cpp:179
namespace f4m_141ba9d20 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t context, uint64_t byteCount);

    uint64_t totalSize;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void NiColorA_LoadBinary_2(Object* object, uint64_t context, uint32_t count)
{
    SubObject* child = object->unknown398;
    child->totalSize += child->unknown028(context, (uint64_t)(count * 4) * 4);
}
}   // namespace f4m_141ba9d20

// @f4 0x141ba9d50
// NiColorA::SaveBinary   nicolor.cpp:185
namespace f4m_141ba9d60 {
class DispatchInterface141ba9d60_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiColorA_SaveBinary_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba9d60_17*>(value1)->Invoke(arg2, (static_cast<uint32_t>(arg3) << 4));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141ba9d60

// @f4 0x141ba9d80
// NiStreamLoadBinary<float>   nistream.inl:28
namespace f4m_141ba9d90 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<float>(NiStream& stream, float* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace f4m_141ba9d90

// @f4 0x141ba9db0
// NiStreamSaveBinary<float>   nistream.inl:55
namespace f4m_141ba9dc0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<float>(NiStream& stream, float* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace f4m_141ba9dc0
