#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c334f0
// NiBoolData::LoadBinary   nibooldata.cpp:103
namespace f4m_141c33500 {
class NiBinaryStream
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual uint64_t DoRead(void* pvBuffer, uint32_t uiBytes);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    uint8_t m_aucData[0x398];
    NiBinaryStream* m_pkIstr;
};

struct NiAnimationKey
{
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiBoolKey;
typedef NiBoolKey* (*NiBoolKeyCreateFunction)(NiStream& kStream, unsigned int uiNumKeys);
typedef void (*NiBoolKeyFillDerivedFunction)(NiBoolKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);

extern NiBoolKeyCreateFunction DAT_145c0ab50[NiAnimationKey::NUMKEYTYPES];
extern NiBoolKeyFillDerivedFunction DAT_145c0b7b0[NiAnimationKey::NUMKEYTYPES];
extern unsigned char DAT_145c0b7fe[NiAnimationKey::NUMKEYTYPES];

void NiObject_LoadBinary(void* pkObject, NiStream& kStream);

class NiBoolData
{
public:
    virtual void Slot00();
    void ReplaceAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void LoadBinary(NiStream& kStream);

    uint32_t m_uiRefCount;
    uint64_t m_pkUnused10;
    NiBoolKey* m_pkKeys;
    uint32_t m_uiNumKeys;
    uint8_t m_ucKeySize;
};

static inline void LoadBinaryBytes(NiStream& kStream, void* pvBuffer, uint32_t uiBytes)
{
    NiBinaryStream* pkStream = kStream.m_pkIstr;
    pkStream->m_uiAbsoluteCurrentPos += pkStream->DoRead(pvBuffer, uiBytes);
}

// src: PC_PDB_2019 0x141c33500
void NiBoolData::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eBoolType = NiAnimationKey::STEPKEY;
    LoadBinaryBytes(kStream, &uiNumKeys, 4);
    if (uiNumKeys > 0)
    {
        LoadBinaryBytes(kStream, &eBoolType, 4);
        m_ucKeySize = DAT_145c0b7fe[eBoolType];
        NiBoolKeyCreateFunction pfnCreate = DAT_145c0ab50[eBoolType];
        NiBoolKey* pkKeys = pfnCreate(kStream, uiNumKeys);
        NiBoolKeyFillDerivedFunction pfnFill = DAT_145c0b7b0[eBoolType];
        pfnFill(pkKeys, uiNumKeys, m_ucKeySize);
        ReplaceAnim(pkKeys, uiNumKeys, eBoolType);
    }
}
}   // namespace f4m_141c33500

// @f4 0x141c335d0
// NiBoolData::LinkObject   nibooldata.cpp:132
namespace f4m_141c335e0 {
void NiObject_LinkObject();

void NiBoolData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141c335e0

// @f4 0x141c335e0
// NiBoolData::RegisterStreamables   nibooldata.cpp:137
namespace f4m_141c335f0 {
// src: PC_PDB_2019 0x141c335f0
class NiStream;

class NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream);
};

class NiBoolData : public NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream) override;
};

// src: PC_PDB_2019 0x141c335f0
bool NiBoolData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}
}   // namespace f4m_141c335f0

// @f4 0x141c335f0
// NiBoolData::SaveBinary   nibooldata.cpp:142
namespace f4m_141c33600 {
struct InputStream {
    virtual void Close();
    virtual bool IsOpen() const;
    virtual bool AtEnd() const;
    virtual size_t Length() const;
    virtual bool Seek(size_t position);
    virtual void Flush();
    virtual size_t Read(void* data, size_t bytes);

    size_t position;

    void ReadUInt32(void* value)
    {
        position += Read(value, sizeof(uint32_t));
    }
};

struct Archive {
    unsigned char archiveState[0x3a0];
    InputStream* input;

    void ReadUInt32(void* value) { input->ReadUInt32(value); }
};

struct SerializedBuffer {
    uint32_t count;
    void* entries;
    int32_t type;
};

struct SerializedRecord {
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t recordFlags;
    SerializedBuffer buffer;
};

typedef void (*BufferReader)(Archive*, void*, uint32_t);

extern "C" {
    extern BufferReader DAT_145c0b690[];
    void NiObject_SaveBinary(SerializedRecord*, Archive*);
}

void NiBoolData_SaveBinary(SerializedRecord* record, Archive* archive)
{
    NiObject_SaveBinary(record, archive);
    archive->ReadUInt32(&record->buffer.count);
    if (record->buffer.count > 0) {
        archive->ReadUInt32(&record->buffer.type);
        DAT_145c0b690[record->buffer.type](archive, record->buffer.entries, record->buffer.count);
    }
}
}   // namespace f4m_141c33600

// @f4 0x141c336a0
// NiBoolData::IsEqual   nibooldata.cpp:158
namespace f4m_141c336b0 {
typedef bool (__cdecl* KeyCompare)(void*, void*);
extern KeyCompare DAT_145c0b0f0[];
struct NiFloatData {
    uintptr_t unk00, unk08;
    unsigned int m_uiNumKeys;
    void* m_pKeyArray;
    int m_eRequestType;
    unsigned char m_ucKeyDataSize;
    bool NiObject_IsEqual(NiFloatData* other);
    bool Equals(NiFloatData* other);
};
// src: New Vegas NiFloatData equality twin.
bool NiFloatData::Equals(NiFloatData* other)
{
    if (!NiObject_IsEqual(other))
    {
        return false;
    }
    if (m_uiNumKeys != other->m_uiNumKeys)
    {
        return false;
    }
    if (m_eRequestType != other->m_eRequestType)
    {
        return false;
    }
    if (m_ucKeyDataSize != other->m_ucKeyDataSize)
    {
        return false;
    }
    KeyCompare cmp = DAT_145c0b0f0[m_eRequestType];
    unsigned int iKeyIndex = 0;
    if (m_uiNumKeys > 0)
    {
        do
        {
            void* a = (char*)other->m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            void* n = (char*)m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            if (!cmp(n, a))
            {
                return false;
            }
            ++iKeyIndex;
        } while (iKeyIndex < m_uiNumKeys);
    }
    return true;
}
}   // namespace f4m_141c336b0

// @f4 0x141c33740
// NiBoolData::CreateObject   nibooldata.cpp:99
namespace f4m_141c33750 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141c33750
{
    explicit ScopedMemoryContext_141c33750(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141c33750() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiObject_FUN_141b94ee0
{
public:
    NiObject_FUN_141b94ee0() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class NiBoolData : public NiObject_FUN_141b94ee0
{
public:
    NiBoolData() throw() : count(0), keys(0), keyType(0), flag(0) {}
    virtual void Slot0();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint32_t count;
    uint32_t pad14;
    void* keys;
    uint32_t keyType;
    uint8_t flag;
};

NiBoolData* NiBoolData_CreateObject()
{
    ScopedMemoryContext_141c33750 context(0x74);
    return new NiBoolData;
}
}   // namespace f4m_141c33750

// @f4 0x141c33880
// NiBoolData::ReplaceAnim   nibooldata.cpp:30
namespace f4m_141c33890 {
typedef void(*DeleteKeys)(void*);extern DeleteKeys DAT_145c0b450[];extern unsigned char DAT_145c0b7fe[];struct Track{void* field00;void* field08;unsigned count,field14;void* keys;int type;unsigned char stride;void NiBoolData_ReplaceAnim(void*,unsigned,int);};void Track::NiBoolData_ReplaceAnim(void* input,unsigned n,int t){if(keys)DAT_145c0b450[type](keys);if(input&&n){unsigned char s=DAT_145c0b7fe[t];stride=s;count=n;keys=input;type=t;}else{count=0;keys=0;type=0;stride=0;}}
}   // namespace f4m_141c33890

// @f4 0x141c33950
// NiBoolData::GuaranteeKeysAtStartAndEnd   nibooldata.cpp:63
namespace f4m_141c33960 {
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void NiBoolData_GuaranteeKeysAtStartAndEnd(uint64_t arg1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    outputValue1 = value2;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(5, value3, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10, arg2, arg3);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace f4m_141c33960

// @f4 0x141c339a0
// NiBoolData::GetSequenceData   nibooldata.cpp:74
namespace f4m_141c339b0 {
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

extern "C" void* NiObject_CreateDeepCopy(void*, void*, float, void*);
extern "C" void* NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);
extern "C" void* NiBoolData_ReplaceAnim(void*, void*, int, int);

void NiBoolData_GetSequenceData(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    NiObject_CreateDeepCopy(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
    if (tmp != 0)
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
        NiAnimationKey_CopySequence(5, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        NiBoolData_ReplaceAnim(value8, tmp3, tmp2, apArg1->m20);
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
}   // namespace f4m_141c339b0

// @f4 0x141c33ad0
// CreateNS_NiBoolData::Create   nibooldata.cpp:99
namespace f4m_141c33ae0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolData_CreateObject();

void CreateNS_NiBoolData_Create(void)
{
    NiBoolData_CreateObject();
    return;
}
}   // namespace f4m_141c33ae0

// @f4 0x141c33b00
// NiBoolData::NiBoolData   nibooldata.inl:18
namespace f4m_141c33b10 {
struct Base_FUN_141b94ee0
{
    virtual void slot0();
    virtual void slot1();
    long referenceCount;
    Base_FUN_141b94ee0() throw();
};
struct NiBoolData : Base_FUN_141b94ee0
{
    unsigned int count;
    void* keys;
    int type;
    unsigned char typeByte;
    NiBoolData() throw();
};
// src: RTTI vtable.
NiBoolData::NiBoolData() throw()
{
    count = 0;
    keys = 0;
    type = 0;
    typeByte = 0;
}
}   // namespace f4m_141c33b10

// @f4 0x141c33b60
// NiPointer<NiBoolData>::operator=   nismartpointer.h:143
namespace f4m_141c33b70 {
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
}   // namespace f4m_141c33b70

// @f4 0x141c33bb0
// NiBoolKey::`vector deleting destructor'
namespace f4m_141c33bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBoolKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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
}   // namespace f4m_141c33bc0

// @f4 0x141c33c40
// NiBoolData::`scalar deleting destructor'
namespace f4m_141c33c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBoolData_dtor(void*, int);

void* NiBoolData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBoolData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c33c50

// @f4 0x141c33d10
// NiBoolData::GetRTTI   nibooldata.h:35
namespace f4m_141c33d20 {
struct NiRTTI;
extern const NiRTTI NiBoolData_ms_RTTI;

class NiBoolData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolData::GetRTTI() const
{
    return &NiBoolData_ms_RTTI;
}
}   // namespace f4m_141c33d20

// @f4 0x141c33d20
// NiBoolKey::GetSaveFunction   niboolkey.inl:139
namespace f4m_141c33d30 {
extern void* DAT_145c0b690[];

void* NiBoolKey_GetSaveFunction(int32_t index)
{
    return DAT_145c0b690[index];
}
}   // namespace f4m_141c33d30

// @f4 0x141c33d30
// NiPointer<NiBoolData>::Release   nismartpointer.h:82
namespace f4m_141c33d40 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c33d40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c33d40 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_141c33d40* a_object);
};

void Object_141c33d40::NiPointer_Release(Inner_141c33d40* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c33d40

// @f4 0x142af1560
// `dynamic initializer for 'NiBoolData::ms_RTTI''   nibooldata.cpp:20
namespace f4m_142af1570 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolData type by name.  src: STRING "NiBoolData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolData_ms_RTTI, "NiBoolData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1570
