#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x141c2fb90
// NiPosData::LoadBinary   niposdata.cpp:107
namespace f4m_141c2fba0 {
class StreamReader_141c2fba0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c2fba0 {
public:
    uint64_t unk000[115];
    StreamReader_141c2fba0* reader;
};

typedef void* (*MakeFunc_141c2fba0)(Stream_141c2fba0*, uint32_t);
typedef void (*FillFunc_141c2fba0)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t DAT_145c0b7e6;
extern void* DAT_145c0aa90;
extern void* DAT_145c0b6f0;

void NiObject_LoadBinary(void* self, Stream_141c2fba0* stream);

struct Value_141c2fba0 {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void NiPosData_ReplaceAnim(Value_141c2fba0* value, void* data, int count, int type);

static inline void ReadBytes_141c2fba0(Stream_141c2fba0* stream, void* buffer, uint32_t size)
{
    StreamReader_141c2fba0* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void NiPosData_LoadBinary(Value_141c2fba0* self, Stream_141c2fba0* stream)
{
    int type;
    uint32_t count;

    NiObject_LoadBinary(self, stream);
    ReadBytes_141c2fba0(stream, &count, 4);
    if (count > 0) {
        ReadBytes_141c2fba0(stream, &type, 4);
        self->unk24 = (&DAT_145c0b7e6)[type];
        MakeFunc_141c2fba0 make = reinterpret_cast<MakeFunc_141c2fba0*>(&DAT_145c0aa90)[type];
        void* data = make(stream, count);
        reinterpret_cast<FillFunc_141c2fba0*>(&DAT_145c0b6f0)[type](data, count, self->unk24);
        NiPosData_ReplaceAnim(self, data, count, type);
    }
}
}   // namespace f4m_141c2fba0

// @f4 0x141c2fc60
// NiPosData::LinkObject   niposdata.cpp:135
namespace f4m_141c2fc70 {
void NiObject_LinkObject();

void NiPosData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141c2fc70

// @f4 0x141c2fc70
// NiPosData::RegisterStreamables   niposdata.cpp:140
namespace f4m_141c2fc80 {
void NiObject_RegisterStreamables();

void NiPosData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141c2fc80

// @f4 0x141c2fc80
// NiPosData::SaveBinary   niposdata.cpp:145
namespace f4m_141c2fc90 {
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
struct NiPosDataSaveKey;
typedef void (*NiPosDataKeySave)(PairStream& stream, NiPosDataSaveKey* keys, unsigned int count);

extern NiPosDataKeySave DAT_145c0b5d0[];  // the save function for each key type

// src: RTTI (.?AVNiPosData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiPosDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiPosDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiPosDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPosData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiPosDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        DAT_145c0b5d0[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace f4m_141c2fc90

// @f4 0x141c2fd30
// NiPosData::IsEqual   niposdata.cpp:163
namespace f4m_141c2fd40 {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiPosDataKey;
typedef bool (*NiPosDataKeyEqual)(const NiPosDataKey& key, const NiPosDataKey& other);

extern NiPosDataKeyEqual DAT_145c0b030[];  // NiPosKey's equality function for each key type

// src: RTTI (.?AVNiPosData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiPosDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool NiObject_IsEqual(NiPosDataView* data, NiPosDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiPosDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiPosDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiPosData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiPosDataView* data, NiPosDataView* other)
{
    if (!NiObject_IsEqual(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiPosDataKeyEqual equal = DAT_145c0b030[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c2fd40

// @f4 0x141c2fdd0
// NiPosData::CreateObject   niposdata.cpp:104
namespace f4m_141c2fde0 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct NiPosData {
    void* vtable;
    void* base;
    uint32_t a;
    uint8_t pad14[0x4];
    uint64_t b;
    uint32_t c;
    uint8_t d;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1d818[];
extern __declspec(thread) int etMemContextS;
void NiObject_ctor(void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiPosData_CreateObject()
{
    ContextGuard guard(0x74);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    NiPosData* obj = (NiPosData*)DAT_1438cc980.Allocate(0x28, 0, false);
    if (obj)
    {
        NiObject_ctor(obj);
        ((void**)obj)[0] = (void*)DAT_142e1d818;
        obj->a = 0;
        obj->b = 0;
        obj->c = 0;
        obj->d = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141c2fde0

// @f4 0x141c2fee0
// NiPosData::ReplaceAnim   niposdata.cpp:36
#pragma push_macro("ms_deletes")
#pragma push_macro("ms_keysizes")
namespace f4m_141c2fef0 {
// NiPosData::ReplaceAnim // src: PC_PDB_2019 0x141c2fef0
// Replaces the position key array of the data block. The per-key-type delete helpers and key sizes are
// static tables of NiAnimationKey, addressed relative to the module base.

extern "C" char __ImageBase;

// src: PDB 1.10.155
class NiAnimationKey
{
public:
    enum KeyType : int
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };
};

// src: PDB 1.10.155
struct NiPosKey;

// src: PDB 1.10.155
struct NiRefObject
{
    void* m_pkVTable;
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155
struct NiObject : NiRefObject
{
};

// src: PDB 1.10.155
struct NiPosData : NiObject
{
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned __int8 m_ucKeySize;

    void ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

typedef void (*KeyDeleteFunc)(NiPosKey*);

// NiAnimationKey::ms_deletes / ms_keysizes: one delete helper (stride 8) and one key size per key type
#define ms_deletes ((KeyDeleteFunc*)((char*)&__ImageBase + 0x5C0B390))
#define ms_keysizes ((const unsigned char*)&__ImageBase + 0x5C0B7E6)

void NiPosData::ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkKeys)
        ms_deletes[m_eType](m_pkKeys);

    if (pkKeys && uiNumKeys)
    {
        m_ucKeySize = ms_keysizes[eType];
        m_uiNumKeys = uiNumKeys;
        m_pkKeys = pkKeys;
        m_eType = eType;
    }
    else
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = NiAnimationKey::NOINTERP;
        m_ucKeySize = 0;
    }
}
}   // namespace f4m_141c2fef0
#pragma pop_macro("ms_deletes")
#pragma pop_macro("ms_keysizes")

// @f4 0x141c2ff70
// NiPosData::SetAnim   niposdata.cpp:51
namespace f4m_141c2ff80 {
// src: RTTI (NiPosData vtable in the neighbouring destructor); Gamebryo NiPosData::SetAnim
// Key size in bytes for each NiAnimationKey::KeyType.
extern const unsigned char DAT_145c0b7e6[];

class NiPosData : public NiRefObject
{
public:
    void SetAnim(void* pkKeys, unsigned int uiNumKeys, int eType);

    unsigned int m_uiNumKeys;    // 10
    void* m_pkKeys;              // 18
    int m_eType;                 // 20
    unsigned char m_ucKeySize;   // 24
};

void NiPosData::SetAnim(void* pkKeys, unsigned int uiNumKeys, int eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = 0;
        m_ucKeySize = 0;
        return;
    }

    m_ucKeySize = DAT_145c0b7e6[eType];
    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}
}   // namespace f4m_141c2ff80

// @f4 0x141c2ffb0
// NiPosData::GuaranteeKeysAtStartAndEnd   niposdata.cpp:69
namespace f4m_141c2ffc0 {
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void NiPosData_GuaranteeKeysAtStartAndEnd(uint64_t arg1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    outputValue1 = value2;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(1, value3, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10, arg2, arg3);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace f4m_141c2ffc0

// @f4 0x141c30000
// NiPosData::GetSequenceData   niposdata.cpp:80
namespace f4m_141c30010 {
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

void NiObject_CreateDeepCopy(Object2*, Object**, float, void*);
void NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*&, unsigned int&);
void NiPosData_ReplaceAnim(Object4*, void*, unsigned int, int);

void NiPosData_GetSequenceData(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    unsigned int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    NiObject_CreateDeepCopy(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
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
        NiAnimationKey_CopySequence(1, value4, value3, value2, apArg2, apArg3, tmp3, tmp2);
        NiPosData_ReplaceAnim(value8, tmp3, tmp2, apArg1->m20);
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
}   // namespace f4m_141c30010

// @f4 0x141c30130
// CreateNS_NiPosData::Create   niposdata.cpp:104
namespace f4m_141c30140 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPosData_CreateObject();

void CreateNS_NiPosData_Create(void)
{
    NiPosData_CreateObject();
    return;
}
}   // namespace f4m_141c30140

// @f4 0x141c30140
// NiPointer<NiPosData>::operator=   nismartpointer.h:143
namespace f4m_141c30150 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c30150

// @f4 0x142af1420
// `dynamic initializer for 'NiPosData::ms_RTTI''   niposdata.cpp:20
namespace f4m_142af1430 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPosData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPosData type by name.  src: STRING "NiPosData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPosData_ms_RTTI, "NiPosData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1430
