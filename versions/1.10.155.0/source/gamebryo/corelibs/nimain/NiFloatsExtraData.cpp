#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141bd16a0
// NiFloatsExtraData::CopyMembers   nifloatsextradata.cpp:91
namespace f4m_141bd16b0 {
// src: PC_PDB_2019 0x141bd16b0
// NiFloatsExtraData::CopyMembers (Gamebryo/CoreLibs/NiMain/NiFloatsExtraData.cpp): clones the float array.

void* NiMalloc(size_t stSizeInBytes);

class NiCloningProcess;

// src: PC_PDB_2019 (NiExtraData, reduced)
class NiExtraData
{
public:
    void CopyMembers(NiExtraData* pDest, NiCloningProcess& kCloning);

    virtual ~NiExtraData();

    volatile long m_uiRefCount;
    const char* m_kName;
};

// src: PC_PDB_2019 (NiFloatsExtraData)
class NiFloatsExtraData : public NiExtraData
{
public:
    void CopyMembers(NiFloatsExtraData* pDest, NiCloningProcess& kCloning);

    unsigned int m_uiSize;
    float* m_pfValue;
};

void NiFloatsExtraData::CopyMembers(NiFloatsExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_pfValue && m_uiSize)
    {
        pDest->m_uiSize = m_uiSize;
        pDest->m_pfValue = (float*)NiMalloc(m_uiSize * sizeof(float));
        for (unsigned int i = 0; i < m_uiSize; i++)
            pDest->m_pfValue[i] = m_pfValue[i];
    }
    else
    {
        pDest->m_pfValue = 0;
        pDest->m_uiSize = 0;
    }
}
}   // namespace f4m_141bd16b0

// @f4 0x141bd1730
// NiFloatsExtraData::LoadBinary   nifloatsextradata.cpp:121
namespace f4m_141bd1740 {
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

void* NiMalloc_f(size_t size);  // NiMalloc (engine heap)

// src: RTTI (.?AVNiFloatsExtraData@@); the array this function loads (count and data)
struct NiFloatsExtraDataLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    float* data;     // 20
};

void NiExtraData_LoadBinary(NiFloatsExtraDataLoadView* data, PairStream& stream);  // NiExtraData::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiFloatsExtraData) and RTTI. Loads the base part and
// the element count, then allocates and reads the elements (no block for an empty array).
void LoadBinary(NiFloatsExtraDataLoadView* data, PairStream& stream)
{
    NiExtraData_LoadBinary(data, stream);
    PairLoadBinary(stream, data->count);
    if (data->count) {
        data->data = static_cast<float*>(NiMalloc_f(data->count * sizeof(float)));
        PairBinaryStream* input = stream.input;
        input->bytesDone += input->Read(data->data, data->count * sizeof(float));
    } else {
        data->data = 0;
    }
}
}   // namespace f4m_141bd1740

// @f4 0x141bd17d0
// NiFloatsExtraData::LinkObject   nifloatsextradata.cpp:137
namespace f4m_141bd17e0 {
void NiExtraData_LinkObject();

void NiFloatsExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141bd17e0

// @f4 0x141bd17e0
// NiFloatsExtraData::RegisterStreamables   nifloatsextradata.cpp:142
namespace f4m_141bd17f0 {
void NiExtraData_RegisterStreamables();

void NiFloatsExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd17f0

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

// @f4 0x141bd18e0
// NiFloatsExtraData::CreateObject   nifloatsextradata.cpp:118
namespace f4m_141bd18f0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void NiExtraData_ctor(ExtraDataBase* base) throw();

// src: RTTI NiFloatsExtraData
extern void* DAT_142e1a008[];

// A count and an array of values.  src: RTTI NiFloatsExtraData
struct NiFloatsExtraData : ExtraDataBase {
    NiFloatsExtraData()
    {
        NiExtraData_ctor(this);
        vtable = DAT_142e1a008;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiFloatsExtraData with the thread context set to 0x3c.
NiFloatsExtraData* NiFloatsExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiFloatsExtraData), 0, false);
    if (memory)
        return new (memory) NiFloatsExtraData();
    return nullptr;
}
}   // namespace f4m_141bd18f0

// @f4 0x141bd19a0
// NiFloatsExtraData::NiFloatsExtraData   nifloatsextradata.cpp:25
namespace f4m_141bd19b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
};

extern void* DAT_142e1a008[];
void NiExtraData_ctor();
void NiFloatsExtraData_SetArray(Object*, unsigned int, unsigned __int64);

Object* NiFloatsExtraData_ctor(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	NiExtraData_ctor();
	apThis->u20 = 0;
	apThis->pVtable = DAT_142e1a008;
	NiFloatsExtraData_SetArray(apThis, (unsigned int)auiArg1, auiArg2);
	return apThis;
}
}   // namespace f4m_141bd19b0

// @f4 0x141bd1a00
// NiFloatsExtraData::SetArray   nifloatsextradata.cpp:32
namespace f4m_141bd1a10 {
// src: PC_PDB_2019 0x141bd1a10

void NiFree(void* pvMem);
void* NiMalloc(size_t stSizeInBytes);

class NiFloatsExtraData {
public:
    uint8_t unk00[0x18];
    uint32_t m_uiSize; // +0x18
    uint32_t unk1c;    // +0x1c
    float* m_pfValue;  // +0x20

    void SetArray(uint32_t uiSize, const float* pfValue);
};

void NiFloatsExtraData::SetArray(uint32_t uiSize, const float* pfValue) {
    NiFree(m_pfValue);
    if (pfValue && uiSize) {
        m_uiSize = uiSize;
        m_pfValue = static_cast<float*>(NiMalloc(static_cast<size_t>(uiSize) << 2));
        for (uint32_t i = 0; i < uiSize; ++i) {
            m_pfValue[i] = pfValue[i];
        }
    } else {
        m_uiSize = 0;
        m_pfValue = nullptr;
    }
}
}   // namespace f4m_141bd1a10

// @f4 0x141bd1b40
// NiFloatsExtraData::SetValue   nifloatsextradata.cpp:61
namespace f4m_141bd1b50 {
struct Array_141bd1b50 {
    char unk00[0x18];
    unsigned int count;  // 18
    unsigned int unk1c;  // 1c
    float* values;       // 20
};

// src: reasoned; stores value i when it is in range; true on success. Name unknown.
bool NiFloatsExtraData_SetValue(Array_141bd1b50* array, unsigned int i, float value)
{
    if (i < array->count) {
        array->values[i] = value;
        return true;
    }
    return false;
}
}   // namespace f4m_141bd1b50

// @f4 0x141bd1b60
// NiFloatsExtraData::GetValue   nifloatsextradata.cpp:72
namespace f4m_141bd1b70 {
struct Array_141bd1b70 {
    char unk00[0x18];
    unsigned int count;  // 18
    unsigned int unk1c;  // 1c
    float* values;       // 20
};

// src: reasoned; value i, or 0 out of range. Name unknown.
float NiFloatsExtraData_GetValue(const Array_141bd1b70* array, unsigned int i)
{
    if (i < array->count) {
        return array->values[i];
    }
    return 0.0f;
}
}   // namespace f4m_141bd1b70

// @f4 0x141bd1b80
// CreateNS_NiFloatsExtraData::Create   nifloatsextradata.cpp:118
namespace f4m_141bd1b90 {
void NiFloatsExtraData_CreateObject();

void CreateNS_NiFloatsExtraData_Create(void)
{
    NiFloatsExtraData_CreateObject();
    return;
}
}   // namespace f4m_141bd1b90

// @f4 0x141bd1b90
// NiFloatsExtraData::NiFloatsExtraData   nifloatsextradata.inl:18
namespace f4m_141bd1ba0 {
extern void* DAT_142e1a008[];struct Object{void* vtable;void* field8;void* field10;unsigned count;void* data;void NiExtraData_ctor();Object* NiFloatsExtraData_ctor_2();};Object* Object::NiFloatsExtraData_ctor_2(){NiExtraData_ctor();vtable=DAT_142e1a008;data=0;count=0;return this;}
}   // namespace f4m_141bd1ba0

// @f4 0x141bd1bc0
// NiFloatsExtraData::~NiFloatsExtraData   nifloatsextradata.inl:24
namespace f4m_141bd1bd0 {
uint64_t NiFree_f(uint64_t);
uint64_t NiExtraData_dtor(uint64_t);

extern unsigned char DAT_142e1a008[];

uint64_t NiFloatsExtraData_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1a008);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    NiFree_f(value2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    return NiExtraData_dtor(arg1);
}
}   // namespace f4m_141bd1bd0

// @f4 0x141bd1c00
// NiFloatsExtraData::`scalar deleting destructor'
namespace f4m_141bd1c10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e1a008[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_f(void*, int);
void* NiExtraData_dtor(void*);

void* NiFloatsExtraData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e1a008;
    NiFree_f(apArg1->m20, apArg2);
    apArg1->m20 = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace f4m_141bd1c10

// @f4 0x141bd1c80
// NiFloatsExtraData::GetRTTI   nifloatsextradata.h:24
namespace f4m_141bd1c90 {
struct NiRTTI;
extern const NiRTTI NiFloatsExtraData_ms_RTTI;

class NiFloatsExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatsExtraData::GetRTTI() const
{
    return &NiFloatsExtraData_ms_RTTI;
}
}   // namespace f4m_141bd1c90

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
