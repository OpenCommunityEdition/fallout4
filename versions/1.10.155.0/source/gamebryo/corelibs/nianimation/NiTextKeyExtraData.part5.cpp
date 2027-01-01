#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c46b60
// NiTextKeyExtraData::SaveBinary   nitextkeyextradata.cpp:90
namespace f4m_141c46b70 {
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

// src: modding community (Gamebryo NiTextKey: a time and a string, 0x10 bytes)
struct TextKeySaveKey {
    float time;
    uint32_t pad04;
    const char* text;
};

void NiTextKey_SaveBinary(TextKeySaveKey* key, PairStream& stream);  // NiTextKey::SaveBinary

// src: RTTI (.?AVNiTextKeyExtraData@@, a NiExtraData); fields from this function, names from the modding community
struct TextKeyExtraDataSaveView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t numKeys;       // 18
    uint32_t unk1C;
    TextKeySaveKey* keys;   // 20
};

void NiExtraData_SaveBinary(TextKeyExtraDataSaveView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiTextKeyExtraData) and RTTI. Saves the base
// part, the key count, then each key.
void SaveBinary(TextKeyExtraDataSaveView* data, PairStream& stream)
{
    NiExtraData_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        NiTextKey_SaveBinary(&data->keys[i], stream);
    }
}
}   // namespace f4m_141c46b70

// @f4 0x141c46d50
// NiTextKey::NiTextKey   nitextkey.inl:17
namespace f4m_141c46d60 {
void BSFixedString_ctor(void*);

void* NiTextKey_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141c46d60

// @f4 0x141c46d70
// NiTextKeyExtraData::NiTextKeyExtraData   nitextkeyextradata.inl:17
namespace f4m_141c46d80 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};
extern void* DAT_142e24018[];
void NiExtraData_ctor(Object* apThis);

Object* NiTextKeyExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = DAT_142e24018;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141c46d80

// @f4 0x142af1d00
// `dynamic initializer for 'NiTextKeyExtraData::ms_RTTI''   nitextkeyextradata.cpp:20
namespace f4m_142af1d10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTextKeyExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTextKeyExtraData type by name.  src: STRING "NiTextKeyExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTextKeyExtraData_ms_RTTI, "NiTextKeyExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af1d10
