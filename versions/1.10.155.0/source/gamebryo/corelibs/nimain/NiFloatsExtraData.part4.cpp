#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141bd17f0
// NiFloatsExtraData::SaveBinary   nifloatsextradata.cpp:147
namespace f4m_141bd1800 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (NiStreamSaveBinary for an array, inlined: one Write of the whole block)
template <class T>
inline void PairSaveBinaryArray(PairStream& stream, const T* values, uint32_t count)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(values, static_cast<uint32_t>(sizeof(T)) * count);
}

// src: RTTI (.?AVNiFloatsExtraData@@); the array this function saves (count and data)
struct NiFloatsExtraDataArrayView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    float* data;     // 20
};

void NiExtraData_SaveBinary(NiFloatsExtraDataArrayView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiFloatsExtraData) and RTTI. Saves the base part, the
// element count, then the elements in one block.
void SaveBinary(NiFloatsExtraDataArrayView* data, PairStream& stream)
{
    NiExtraData_SaveBinary(data, stream);
    PairSaveBinary(stream, data->count);
    PairSaveBinaryArray(stream, data->data, data->count);
}
}   // namespace f4m_141bd1800

// @f4 0x142aeff10
// `dynamic initializer for 'NiFloatsExtraData::ms_RTTI''   nifloatsextradata.cpp:19
namespace f4m_142aeff20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraData type by name.  src: STRING "NiFloatsExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraData_ms_RTTI, "NiFloatsExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aeff20
