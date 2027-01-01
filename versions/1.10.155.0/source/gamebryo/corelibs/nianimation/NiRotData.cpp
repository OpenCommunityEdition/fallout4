#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>

// @f4 0x141c445f0
// NiRotData::LoadBinary   nirotdata.cpp:111
namespace f4m_141c44600 {
class StreamReader_141c44600 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c44600 {
public:
    uint64_t unk000[115];
    StreamReader_141c44600* reader;
};

typedef void* (*MakeFunc_141c44600)(Stream_141c44600*, uint32_t);
typedef void (*FillFunc_141c44600)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t DAT_145c0b7ec[];
extern MakeFunc_141c44600 DAT_145c0aac0[];
extern FillFunc_141c44600 DAT_145c0b720[];

void NiObject_LoadBinary(void* self, Stream_141c44600* stream);

struct Value_141c44600 {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void NiRotData_ReplaceAnim(Value_141c44600* value, void* data, int count, int type);

static inline void ReadBytes_141c44600(Stream_141c44600* stream, void* buffer, uint32_t size)
{
    StreamReader_141c44600* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void NiRotData_LoadBinary(Value_141c44600* self, Stream_141c44600* stream)
{
    int type;
    uint32_t count;

    NiObject_LoadBinary(self, stream);
    ReadBytes_141c44600(stream, &count, 4);
    if (count > 0) {
        ReadBytes_141c44600(stream, &type, 4);
        self->unk24 = DAT_145c0b7ec[type];
        MakeFunc_141c44600 make = DAT_145c0aac0[type];
        void* data = make(stream, count);
        DAT_145c0b720[type](data, count, self->unk24);
        NiRotData_ReplaceAnim(self, data, count, type);
    }
}
}   // namespace f4m_141c44600

// @f4 0x141c446c0
// NiRotData::LinkObject   nirotdata.cpp:137
namespace f4m_141c446d0 {
void NiObject_LinkObject();

void NiRotData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141c446d0

// @f4 0x141c446d0
// NiRotData::RegisterStreamables   nirotdata.cpp:142
namespace f4m_141c446e0 {
void NiObject_RegisterStreamables();

void NiRotData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141c446e0

// @f4 0x141c446e0
// NiRotData::SaveBinary   nirotdata.cpp:147
namespace f4m_141c446f0 {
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

// src: modding community (Gamebryo NiAnimationKey: keys of one type saved through a per-type function)
struct NiRotDataSaveKey;
typedef void (*NiRotDataKeySave)(PairStream& stream, NiRotDataSaveKey* keys, unsigned int count);

extern NiRotDataKeySave DAT_145c0b600[];  // the save function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiRotDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiRotDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiRotData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiRotDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        DAT_145c0b600[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace f4m_141c446f0

// @f4 0x141c44790
// NiRotData::IsEqual   nirotdata.cpp:163
namespace f4m_141c447a0 {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiRotDataKey;
typedef bool (*NiRotDataKeyEqual)(const NiRotDataKey& key, const NiRotDataKey& other);

extern NiRotDataKeyEqual DAT_145c0b060[];  // NiRotKey's equality function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool NiObject_IsEqual(NiRotDataView* data, NiRotDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiRotDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiRotDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiRotData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiRotDataView* data, NiRotDataView* other)
{
    if (!NiObject_IsEqual(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiRotDataKeyEqual equal = DAT_145c0b060[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c447a0

// @f4 0x141c448f0
// NiRotData::NiRotData   nirotdata.cpp:25
namespace f4m_141c44900 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142e23a98[];
void NiObject_ctor(Object* apThis);

Object* NiRotData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e23a98;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_141c44900

// @f4 0x141c44930
// NiRotData::~NiRotData   nirotdata.cpp:29
namespace f4m_141c44940 {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern void (*DAT_145c0b3c0[])(void*);   // per-type free functions

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

// src: RTTI (vtable ??_7NiRotData@@6B@)
class NiRotData : public NiRefObject
{
public:
    virtual ~NiRotData() throw();

    uint64_t pad10;
    void* data;         // 0x18
    int type;           // 0x20
};

NiRotData::~NiRotData() throw()
{
    if (data)
        DAT_145c0b3c0[type](data);
}
}   // namespace f4m_141c44940

// @f4 0x141c44980
// NiRotData::ReplaceAnim   nirotdata.cpp:41
namespace f4m_141c44990 {
extern "C" unsigned char __ImageBase[];

typedef void (*Handler)(void*);

// A typed payload holder: hands the outgoing payload to the handler for its old
// type, then installs a new payload and refreshes the cached type flag.
struct TypedValue {
    void* vtable;       // 0x00
    uint64_t reserved;  // 0x08
    int count;          // 0x10
    void* data;         // 0x18
    int type;           // 0x20
    uint8_t flag;       // 0x24

    void assign(void* a_data, int a_count, int a_type);
};

// src: reasoned name (fields 0x10/0x18/0x20/0x24 and a type-indexed handler table)
void TypedValue::assign(void* a_data, int a_count, int a_type) {
    unsigned char* base = __ImageBase;
    if (data)
        ((Handler*)(void*)&base[0x5c0b3c0])[type](data);
    if (a_data && a_count) {
        flag = base[0x5c0b7ec + a_type];
        count = a_count;
        data = a_data;
        type = a_type;
    } else {
        count = 0;
        data = 0;
        type = 0;
        flag = 0;
    }
}
}   // namespace f4m_141c44990

// @f4 0x141c44a50
// NiRotData::GuaranteeKeysAtStartAndEnd   nirotdata.cpp:74
namespace f4m_141c44a60 {
class NiAnimationKey;
class NiRotKey;

// src: reasoned names for the key category and interpolation type.
enum class KeyContent : uint32_t {
    Rotation = 1
};

enum class KeyType : uint32_t;

void NiAnimationKey_GuaranteeKeyAtStartAndEnd(KeyContent content, KeyType type, NiAnimationKey*& keys, uint32_t& keyCount,
                  float startTime, float endTime);

// src: RTTI for NiRotData. The fields reflect the rotation key count, storage and interpolation type.
class NiRotData : public NiObject {
public:
    void GuaranteeKeysAtStartAndEnd(float startTime, float endTime);

private:
    uint32_t keyCount;
    NiRotKey* keys;
    KeyType keyType;
};

// src: reasoned name, forwards the rotation keys and time interval to the key adjustment routine.
void NiRotData::GuaranteeKeysAtStartAndEnd(float startTime, float endTime) {
    if (keyCount > 0) {
        NiAnimationKey* adjustedKeys = reinterpret_cast<NiAnimationKey*>(keys);
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(KeyContent::Rotation, keyType, adjustedKeys, keyCount, startTime, endTime);
        keys = reinterpret_cast<NiRotKey*>(adjustedKeys);
    }
}
}   // namespace f4m_141c44a60

// @f4 0x141c44aa0
// NiRotData::GetSequenceData   nirotdata.cpp:85
namespace f4m_141c44ab0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    int m20;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern "C" void NiObject_CreateDeepCopy(Object2*, Object**, float, void*);
extern "C" void NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);
extern "C" void NiRotData_ReplaceAnim(Object*, void*, int, int);

void NiRotData_GetSequenceData(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    NiObject_CreateDeepCopy(apArg1, &tmp, apArg3, apArg4);
    Object* value8 = tmp;
    if (value8 != 0)
    {
        _InterlockedIncrement((long*)&value8->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        (&tmp3)[0] = 0;
        (&tmp2)[0] = 0;
        NiAnimationKey_CopySequence(2, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        NiRotData_ReplaceAnim(value8, tmp3, tmp2, apArg1->m20);
    }
    if ((void*)apArg4->m0 != (void*)value8)
    {
        Object5* value10 = apArg4->m0;
        if (value8 != 0)
        {
            void* value9 = apArg4->m0;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object5*)value9;
        }
        (&apArg4->m0)[0] = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
    Object* value12 = tmp;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace f4m_141c44ab0

// @f4 0x141c44bd0
// CreateNS_NiRotData::Create   nirotdata.cpp:108
namespace f4m_141c44be0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotData_CreateObject();

void CreateNS_NiRotData_Create(void)
{
    NiRotData_CreateObject();
    return;
}
}   // namespace f4m_141c44be0

// @f4 0x141c44be0
// NiRotData::`scalar deleting destructor'
namespace f4m_141c44bf0 {
extern const void* const DAT_142e23a98[];
extern const void* const DAT_142c4cc38[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern long NiRefObject_ms_uiObjects;
extern void (*DAT_145c0b3c0[])(void*);

struct RotData_141c44bf0
{
    const void* const* vtable;  
    uint64_t unk08;             
    uint64_t unk10;             
    void* unk18;                
    int32_t callbackIndex;      
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t* heap, RotData_141c44bf0* object, int mode);

void* NiRotData_scalar_deleting_destructor(RotData_141c44bf0* object, uint32_t flags)
{
    object->vtable = DAT_142e23a98;

    if (object->unk18)
    {
        int index = object->callbackIndex;
        DAT_145c0b3c0[index](object->unk18);
    }

    object->vtable = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&DAT_1438cc980), object, 0);
    }

    return object;
}
}   // namespace f4m_141c44bf0

// @f4 0x141c44c70
// NiRotData::GetRTTI   nirotdata.h:32
namespace f4m_141c44c80 {
struct NiRTTI;
extern const NiRTTI NiRotData_ms_RTTI;

class NiRotData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiRotData::GetRTTI() const
{
    return &NiRotData_ms_RTTI;
}
}   // namespace f4m_141c44c80

// @f4 0x142af1c30
// `dynamic initializer for 'NiRotData::ms_RTTI''   nirotdata.cpp:20
namespace f4m_142af1c40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiRotData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiRotData type by name.  src: STRING "NiRotData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiRotData_ms_RTTI, "NiRotData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1c40
