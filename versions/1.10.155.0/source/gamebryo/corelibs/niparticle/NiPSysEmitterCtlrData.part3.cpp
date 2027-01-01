#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141c6fab0
// NiPSysEmitterCtlrData::LoadBinary   nipsysemitterctlrdata.cpp:84
namespace f4m_141c6fac0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char header[0x200];
    unsigned fileVersion;
    char streamState[0x194];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiFloatKey;
struct NiAnimationKey {
    enum KeyType { NoInterp, Linear, Bezier, TCB, Euler, Step };
};
typedef NiAnimationKey::KeyType KeyType;
typedef NiFloatKey* (*CreateKeys)(NiStream&, unsigned);
typedef void (*FillKeys)(NiFloatKey*, unsigned, unsigned char);
extern unsigned char NiAnimationKey_ms_keysizes[];
extern CreateKeys NiAnimationKey_ms_loaders[];
extern FillKeys NiAnimationKey_ms_fillderived[];
class NiBoolKey;
typedef NiBoolKey* (*CreateBoolKeys)(NiStream&, unsigned);
typedef void (*FillBoolKeys)(NiBoolKey*, unsigned, unsigned char);
extern unsigned char DAT_145c0b7fe[];
extern CreateBoolKeys DAT_145c0ab50[];
extern FillBoolKeys DAT_145c0b7b0[];
class NiPSysEmitterCtlrData : public NiObject {
public:
    virtual void LoadBinary(NiStream& kStream);
};
extern void NiObject_LoadBinary(NiObject *self, class NiStream & __formal);
extern void NiPSysEmitterCtlrData_ReplaceBirthRateKeys(NiPSysEmitterCtlrData *self, class NiFloatKey * pkKeys, unsigned int uiNumKeys, int eType);
extern void NiPSysEmitterCtlrData_ReplaceEmitterActiveKeys(NiPSysEmitterCtlrData *self, class NiBoolKey * pkKeys, unsigned int uiNumKeys, int eType);

// src: PC_PDB_2019 0x141c6fac0
void NiPSysEmitterCtlrData::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);
    unsigned uiNumBirthRateKeys;
    kStream.Read(uiNumBirthRateKeys);
    if (uiNumBirthRateKeys > 0) {
        KeyType eBirthRateKeyType;
        kStream.Read(eBirthRateKeyType);
        unsigned char size = NiAnimationKey_ms_keysizes[eBirthRateKeyType];
        auto create = NiAnimationKey_ms_loaders[eBirthRateKeyType];
        NiFloatKey* keys = create(kStream, uiNumBirthRateKeys);
        NiAnimationKey_ms_fillderived[eBirthRateKeyType](keys, uiNumBirthRateKeys, size);
        NiPSysEmitterCtlrData_ReplaceBirthRateKeys(this, keys, uiNumBirthRateKeys, eBirthRateKeyType);
    }
    unsigned uiNumEmitterActiveKeys;
    kStream.Read(uiNumEmitterActiveKeys);
    if (uiNumEmitterActiveKeys > 0) {
        KeyType eEmitterActiveKeyType = NiAnimationKey::Step;
        if (kStream.fileVersion >= 0x0a010068)
            kStream.Read(eEmitterActiveKeyType);
        unsigned char size = DAT_145c0b7fe[eEmitterActiveKeyType];
        auto create = DAT_145c0ab50[eEmitterActiveKeyType];
        NiBoolKey* keys = create(kStream, uiNumEmitterActiveKeys);
        DAT_145c0b7b0[eEmitterActiveKeyType](keys, uiNumEmitterActiveKeys, size);
        NiPSysEmitterCtlrData_ReplaceEmitterActiveKeys(this, keys, uiNumEmitterActiveKeys, eEmitterActiveKeyType);
    }
}
}   // namespace f4m_141c6fac0

// @f4 0x141c6fc50
// NiPSysEmitterCtlrData::SaveBinary   nipsysemitterctlrdata.cpp:146
namespace f4m_141c6fc60 {
struct InputStream
{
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

struct Archive
{
    InputStream& Input() const
    {
        return **reinterpret_cast<InputStream* const*>(reinterpret_cast<const char*>(this) + 0x3a0);
    }

    void ReadUInt32(void* value) { Input().ReadUInt32(value); }
};

struct SerializedBuffer
{
    uint32_t count;
    void* entries;
    int32_t type;
};

struct SerializedRecord
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t recordFlags;
    SerializedBuffer primary;
    SerializedBuffer secondary;
};

typedef void (*BufferReader)(Archive*, void*, uint32_t);

struct BufferReaders
{
    BufferReader primary[30];
    BufferReader secondary[30];
};

extern BufferReaders NiAnimationKey_ms_saves;
void NiObject_SaveBinary(SerializedRecord* record, Archive* archive);

void NiPSysEmitterCtlrData_SaveBinary(SerializedRecord* record, Archive* archive)
{
    NiObject_SaveBinary(record, archive);

    archive->ReadUInt32(&record->primary.count);
    if (record->primary.count > 0)
    {
        archive->ReadUInt32(&record->primary.type);
        NiAnimationKey_ms_saves.primary[record->primary.type](archive, record->primary.entries, record->primary.count);
    }

    archive->ReadUInt32(&record->secondary.count);
    for (uint32_t index = 0; index < record->secondary.count; ++index)
    {
        if (record->secondary.count)
        {
            archive->ReadUInt32(&record->secondary.type);
            NiAnimationKey_ms_saves.secondary[record->secondary.type](archive, record->secondary.entries, record->secondary.count);
        }
    }
}
}   // namespace f4m_141c6fc60

// @f4 0x141c6fd70
// NiPSysEmitterCtlrData::IsEqual   nipsysemitterctlrdata.cpp:172
namespace f4m_141c6fd80 {
// NiPSysEmitterCtlrData::IsEqual (vtable slot 31): equal when the base object
// data matches, the key counts, key type and key size are the same, and every
// birth-rate and visibility key compares equal with the key type's equal function.

struct NiAnimationKey;

typedef bool (*KeyEqualFunction)(NiAnimationKey* key, NiAnimationKey* other);

extern KeyEqualFunction NiAnimationKey_ms_equals[];

struct NiPSysEmitterCtlrData
{
	char pad00[0x10];
	uint32_t numBirthRateKeys;      // +0x10
	char pad14[4];
	char* birthRateKeys;            // +0x18
	int32_t birthRateKeyType;       // +0x20
	uint8_t birthRateKeySize;       // +0x24
	char pad25[3];
	uint32_t numVisibilityKeys;     // +0x28
	char pad2C[4];
	char* visibilityKeys;           // +0x30
	char pad38[4];
	uint8_t visibilityKeySize;      // +0x3C
};

bool NiObject_IsEqual(NiPSysEmitterCtlrData* self, NiPSysEmitterCtlrData* other);

bool NiPSysEmitterCtlrData_IsEqual(NiPSysEmitterCtlrData* self, NiPSysEmitterCtlrData* other)
{
	if (!NiObject_IsEqual(self, other))
		return false;
	if (other->numBirthRateKeys != self->numBirthRateKeys)
		return false;
	if (other->birthRateKeyType != self->birthRateKeyType)
		return false;
	if (other->numVisibilityKeys != self->numVisibilityKeys)
		return false;
	if (other->birthRateKeySize != self->birthRateKeySize)
		return false;
	KeyEqualFunction equal = NiAnimationKey_ms_equals[self->birthRateKeyType];
	for (unsigned int i = 0; i < self->numBirthRateKeys; ++i) {
		unsigned int offset = self->birthRateKeySize * i;
		if (!equal((NiAnimationKey*)(other->birthRateKeys + offset), (NiAnimationKey*)(self->birthRateKeys + offset)))
			return false;
	}
	for (unsigned int i = 0; i < self->numVisibilityKeys; ++i) {
		unsigned int offset = self->visibilityKeySize * i;
		if (!equal((NiAnimationKey*)(other->visibilityKeys + offset), (NiAnimationKey*)(self->visibilityKeys + offset)))
			return false;
	}
	return true;
}
}   // namespace f4m_141c6fd80

// @f4 0x141c700a0
// NiPSysEmitterCtlrData::`scalar deleting destructor'
namespace f4m_141c700b0 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_142e294b8[];extern void* DAT_142c4cc38[];extern long NiRefObject_ms_uiObjects;typedef void(*DeleteKeys)(void*);extern DeleteKeys NiAnimationKey_ms_deletes[];struct Object{void* vtable;void* field08;void* field10;void* first;int firstType;unsigned field24;void* field28;void* second;int secondType;unsigned field3c;Object* NiPSysEmitterCtlrData_scalar_deleting_destructor(unsigned);};Object* Object::NiPSysEmitterCtlrData_scalar_deleting_destructor(unsigned flags){vtable=DAT_142e294b8;if(first)NiAnimationKey_ms_deletes[firstType](first);if(second)(NiAnimationKey_ms_deletes+30)[secondType](second);vtable=DAT_142c4cc38;_InterlockedDecrement(&NiRefObject_ms_uiObjects);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace f4m_141c700b0

// @f4 0x141c70160
// NiPSysEmitterCtlrData::ReplaceBirthRateKeys   nipsysemitterctlrdata.inl:32
namespace f4m_141c70170 {
// src: PC_PDB_2019 0x141c70170

extern "C" char __ImageBase;

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOKEY = 0,
        LINEAR,
        BEZIER,
        HERMITE,
        SPLINE,
        CONSTANT
    };
};

class NiFloatKey
{
public:
    float m_fTime;
    float m_fValue;
};

typedef void (*DeleteKeysFn)(NiFloatKey*);

class NiPSysEmitterCtlrData
{
public:
    uint64_t m_akPad[2];
    unsigned int m_uiNumBirthRateKeys;
    NiFloatKey* m_pkBirthRateKeys;
    NiAnimationKey::KeyType m_eBirthRateKeyType;
    unsigned char m_ucBirthRateSize;

    void ReplaceBirthRateKeys(NiFloatKey* pkKeys, unsigned int uiNumKeys,
                              NiAnimationKey::KeyType eType);
};

void NiPSysEmitterCtlrData::ReplaceBirthRateKeys(NiFloatKey* pkKeys, unsigned int uiNumKeys,
                                                NiAnimationKey::KeyType eType)
{
    uint8_t* base = (uint8_t*)&__ImageBase;

    if (m_pkBirthRateKeys)
    {
        ((DeleteKeysFn*)(base + 0x5c0b360))[m_eBirthRateKeyType](m_pkBirthRateKeys);
    }

    if (pkKeys && uiNumKeys)
    {
        m_ucBirthRateSize = base[0x5c0b7e0 + eType];
        m_uiNumBirthRateKeys = uiNumKeys;
        m_pkBirthRateKeys = pkKeys;
        m_eBirthRateKeyType = eType;
    }
    else
    {
        m_uiNumBirthRateKeys = 0;
        m_pkBirthRateKeys = 0;
        m_eBirthRateKeyType = NiAnimationKey::NOKEY;
        m_ucBirthRateSize = 0;
    }
}
}   // namespace f4m_141c70170

// @f4 0x141c701f0
// NiPSysEmitterCtlrData::ReplaceEmitterActiveKeys   nipsysemitterctlrdata.inl:60
namespace f4m_141c70200 {
class NiBoolKey;
class NiPSysEmitterCtlrData;
namespace NiAnimationKey {
enum KeyType {};
}
class NiPSysEmitterCtlrData {
public:
    void ReplaceEmitterActiveKeys(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t NiAnimationKey_ms_deletes;
extern uint8_t DAT_145c0b7fe;

// src: PC_PDB_2019 0x141c70200
void NiPSysEmitterCtlrData::ReplaceEmitterActiveKeys(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x30) != 0) {
        (*(void (**)(int64_t))(&NiAnimationKey_ms_deletes + (int64_t)*(int *)(self + 0x38) * 8))(*(int64_t *)(self + 0x30));
    }
    if (!((a1 == (uint8_t *)0x0) || (uiNumKeys == 0))) {
        w_NVar1.v = *(uint8_t *)(&DAT_145c0b7fe + (int)a3);
        *(uint32_t *)(self + 0x28) = uiNumKeys;
        *(uint8_t **)(self + 0x30) = a1;
        *(uint32_t *)(self + 0x38) = a3;
    }
    else {
        w_NVar1.v = (uint8_t)0x0;
        *(uint32_t *)(self + 0x28) = 0;
        *(uint64_t *)(self + 0x30) = 0;
    }
    self[0x3c] = w_NVar1.v;
    return;
}
}   // namespace f4m_141c70200

// @f4 0x142af3280
// `dynamic initializer for 'NiPSysEmitterCtlrData::ms_RTTI''   nipsysemitterctlrdata.cpp:20
namespace f4m_142af3290 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterCtlrData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterCtlrData type by name.  src: STRING "NiPSysEmitterCtlrData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterCtlrData_ms_RTTI, "NiPSysEmitterCtlrData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af3290
