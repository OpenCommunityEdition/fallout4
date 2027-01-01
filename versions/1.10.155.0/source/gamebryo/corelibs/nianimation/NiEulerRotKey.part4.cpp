#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141c4d4c0
// NiEulerRotKey::RegisterLoader   nieulerrotkey.cpp:22
namespace f4m_141c4d4d0 {
// src: reasoned name - runtime subsystem initializer that registers callbacks once.
// Global slots bound by their image addresses; declarations only, no definitions here.
extern "C" {
extern uint8_t bRegistered;
extern uint8_t DAT_145c0b7f0;
typedef void (*InitFn)();
extern InitFn DAT_145c0aae0;
extern InitFn DAT_145c0b620;
extern InitFn DAT_145c0b1a0;
extern InitFn DAT_145c0b2c0;
extern InitFn DAT_145c0b3e0;
extern InitFn DAT_145c0ad20;
extern InitFn DAT_145c0b080;
extern InitFn DAT_145c0b740;
extern InitFn DAT_145c0b500;
extern InitFn DAT_145c0ac00;
extern InitFn DAT_145c0ae40;
extern InitFn DAT_145c0af60;
void NiEulerRotKey_CreateFromStream();
void NiEulerRotKey_SaveToStream();
void NiEulerRotKey_Copy();
void NiEulerRotKey_CreateArray();
void NiEulerRotKey_DeleteArray();
void NiEulerRotKey_Interpolate();
void NiEulerRotKey_Equal();
void NiEulerRotKey_FillDerivedVals();
void NiEulerRotKey_Insert();
}

// src: reasoned name - one-shot initializer that registers the module's callbacks.
int InitializeModuleCallbacks() {
    if (bRegistered)
        return 0;

    bRegistered = 1;
    DAT_145c0aae0 = NiEulerRotKey_CreateFromStream;
    DAT_145c0b7f0 = 0x58;
    DAT_145c0b620 = NiEulerRotKey_SaveToStream;
    DAT_145c0ac00 = 0;
    DAT_145c0b1a0 = NiEulerRotKey_Copy;
    DAT_145c0ae40 = 0;
    DAT_145c0b2c0 = NiEulerRotKey_CreateArray;
    DAT_145c0af60 = 0;
    DAT_145c0b3e0 = NiEulerRotKey_DeleteArray;
    DAT_145c0ad20 = NiEulerRotKey_Interpolate;
    DAT_145c0b080 = NiEulerRotKey_Equal;
    DAT_145c0b740 = NiEulerRotKey_FillDerivedVals;
    DAT_145c0b500 = NiEulerRotKey_Insert;
    return 1;
}
}   // namespace f4m_141c4d4d0

// @f4 0x141c4d580
// NiEulerRotKey::RegisterSupportedFunctions   nieulerrotkey.cpp:27
namespace f4m_141c4d590 {
// A callback slot in a dispatch table.
typedef void (*Handler)();

// Dispatch tables indexed by source type and target type (six target types per row).
extern Handler NiAnimationKey_ms_interps[][6];
extern Handler NiAnimationKey_ms_curves[][6];
extern Handler NiAnimationKey_ms_equals[][6];
extern Handler NiAnimationKey_ms_interpd1s[][6];
extern Handler NiAnimationKey_ms_fillderived[][6];
extern Handler NiAnimationKey_ms_interpd2s[][6];
extern Handler NiAnimationKey_ms_inserts[][6];

void NiEulerRotKey_Interpolate();
void NiEulerRotKey_Equal();
void NiEulerRotKey_FillDerivedVals();
void NiEulerRotKey_Insert();

// Registers the handlers for one pair of types.
void NiEulerRotKey_RegisterSupportedFunctions(int first, int second)
{
    NiAnimationKey_ms_interps[first][second] = NiEulerRotKey_Interpolate;
    NiAnimationKey_ms_curves[first][second] = 0;
    NiAnimationKey_ms_equals[first][second] = NiEulerRotKey_Equal;
    NiAnimationKey_ms_interpd1s[first][second] = 0;
    NiAnimationKey_ms_fillderived[first][second] = NiEulerRotKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[first][second] = 0;
    NiAnimationKey_ms_inserts[first][second] = NiEulerRotKey_Insert;
}
}   // namespace f4m_141c4d590

// @f4 0x141c4d740
// NiEulerRotKey::LoadBinary   nieulerrotkey.cpp:286
namespace f4m_141c4d750 {
class StreamReader_141c4d750 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;                     
};

class Stream_141c4d750 {
public:
    uint64_t unk000[115];               
    StreamReader_141c4d750* reader;     
};

typedef void* (*MakeFunc_141c4d750)(Stream_141c4d750*, uint32_t);

extern uint8_t DAT_140000000[];

struct Value_141c4d750 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint32_t unk10;                     
    uint32_t count[3];                  
    uint32_t type[3];                   
    uint8_t kind[3];                    
    uint8_t unk2f;                      
    void* data[3];                      
};

static inline void ReadBytes_141c4d750(Stream_141c4d750* stream, void* buffer, uint32_t size)
{
    StreamReader_141c4d750* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void NiEulerRotKey_LoadBinary(Value_141c4d750* self, Stream_141c4d750* stream)
{
    for (int i = 0; i < 3; ++i) {
        ReadBytes_141c4d750(stream, &self->count[i], 4);
        if (self->count[i] > 0) {
            int type;
            ReadBytes_141c4d750(stream, &type, 4);
            self->type[i] = type;
            self->kind[i] = DAT_140000000[0x5c0b7e0 + type];
            MakeFunc_141c4d750 make = reinterpret_cast<MakeFunc_141c4d750*>(&DAT_140000000[0x5c0aa60])[type];
            self->data[i] = make(stream, self->count[i]);
        }
    }
}
}   // namespace f4m_141c4d750

// @f4 0x141c4d830
// NiEulerRotKey::SaveToStream   nieulerrotkey.cpp:312
namespace f4m_141c4d840 {
class NiStream;
class NiAnimationKey;
typedef void (*SaveFunction)(NiStream&, NiAnimationKey*, unsigned int);
extern "C" SaveFunction NiAnimationKey_ms_saves[];

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual size_t DoRead(void* pvBuffer, size_t uiBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t uiBytes);

    size_t Write(const void* pvBuffer, size_t uiBytes)
    {
        size_t uiWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    size_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    char pad08[0x390];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

template <class T>
inline void NiStreamSaveBinary(NiStream& stream, const T& value)
{
    stream.m_pkOstr->Write(&value, sizeof(T));
}

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
    static SaveFunction GetSaveFunction(KeyType eType) { return NiAnimationKey_ms_saves[eType]; }
    float m_fValue;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey {
protected:
    static void SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
public:
    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c4d840
void NiEulerRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys)
{
    NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKeys;
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        NiEulerRotKey* pkKey = &pkEuler[ui];
        for (unsigned int uc = 0; uc < 3; uc++) {
            NiStreamSaveBinary(stream, pkKey->m_uiNumKeys[uc]);
            if (pkKey->m_uiNumKeys[uc] > 0) {
                NiStreamSaveBinary(stream, pkKey->m_eType[uc]);
                SaveFunction pfnSave = NiFloatKey::GetSaveFunction(pkKey->m_eType[uc]);
                pfnSave(stream, pkKey->m_apkKeys[uc], pkKey->m_uiNumKeys[uc]);
            }
        }
    }
}
}   // namespace f4m_141c4d840

// @f4 0x141c4d940
// NiEulerRotKey::SaveBinary   nieulerrotkey.cpp:322
namespace f4m_141c4d950 {
struct BinaryOutput {
    virtual ~BinaryOutput();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiFloatKey;
typedef void (*SaveFunc)(NiStream&, NiFloatKey*, unsigned int);
extern SaveFunc NiAnimationKey_ms_saves[];

class NiRotKey : public NiAnimationKey {
public:
    float quat[4];
};

class NiEulerRotKey : public NiRotKey {
public:
    unsigned int m_uiNumKeys[3];
    int m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

    static void SaveBinary(NiStream& stream, NiAnimationKey* pkKey);
};

// src: PC_PDB_2019 0x141c4d950
void NiEulerRotKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKey;
    for (unsigned int i = 0; i < 3; i++) {
        stream.output->Write(&pkEuler->m_uiNumKeys[i], 4);
        if (pkEuler->m_uiNumKeys[i] > 0) {
            stream.output->Write(&pkEuler->m_eType[i], 4);
            NiAnimationKey_ms_saves[pkEuler->m_eType[i]](stream, pkEuler->m_apkKeys[i], pkEuler->m_uiNumKeys[i]);
        }
    }
}
}   // namespace f4m_141c4d950

// @f4 0x141c4da10
// NiEulerRotKey::Copy   nieulerrotkey.cpp:154
namespace f4m_141c4da20 {
struct NiAnimationKey {
    float m_fTime;
};

struct NiFloatKey;

struct NiRotKey : NiAnimationKey {
    uint8_t pad04[16];
};

struct NiEulerRotKey : NiRotKey {
    unsigned int m_uiNumKeys[3];
    int m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

    static void Copy(NiAnimationKey* pkNewKey, NiAnimationKey const* pkOrigKey);
};

extern unsigned char DAT_140000000[];

// src: PC_PDB_2019 0x141c4da20
void NiEulerRotKey::Copy(NiAnimationKey* pkNewKey, NiAnimationKey const* pkOrigKey)
{
    NiEulerRotKey* pkNew = reinterpret_cast<NiEulerRotKey*>(pkNewKey);
    const NiEulerRotKey* pkOrig = reinterpret_cast<const NiEulerRotKey*>(pkOrigKey);

    for (int i = 0; i < 3; ++i) {
        pkNew->m_uiNumKeys[i] = pkOrig->m_uiNumKeys[i];
        pkNew->m_eType[i] = pkOrig->m_eType[i];

        unsigned int uiNumKeys = pkOrig->m_uiNumKeys[i];
        if (uiNumKeys != 0) {
            NiFloatKey* (*pfnCreate)(unsigned int) =
                reinterpret_cast<NiFloatKey* (*)(unsigned int)>(
                    *reinterpret_cast<uint64_t*>(DAT_140000000 + 0x5c0b240 + pkOrig->m_eType[i] * 8));
            pkNew->m_apkKeys[i] = pfnCreate(uiNumKeys);

            void (*pfnCopy)(NiFloatKey*, const NiFloatKey*) =
                reinterpret_cast<void (*)(NiFloatKey*, const NiFloatKey*)>(
                    *reinterpret_cast<uint64_t*>(DAT_140000000 + 0x5c0b120 + pkOrig->m_eType[i] * 8));

            for (unsigned int j = 0; j < uiNumKeys; ++j) {
                NiFloatKey* pkNewKeyPtr = reinterpret_cast<NiFloatKey*>(
                    reinterpret_cast<uint8_t*>(pkNew->m_apkKeys[i]) + j * pkNew->m_ucSizes[i]);
                const NiFloatKey* pkOrigKeyPtr = reinterpret_cast<const NiFloatKey*>(
                    reinterpret_cast<const uint8_t*>(pkOrig->m_apkKeys[i]) + j * pkOrig->m_ucSizes[i]);
                pfnCopy(pkNewKeyPtr, pkOrigKeyPtr);
            }
        }
    }
}
}   // namespace f4m_141c4da20

// @f4 0x141c4dc10
// NiEulerRotKey::DeleteArray   nieulerrotkey.cpp:194
namespace f4m_141c4dc20 {
// The animation key base (time only for the array element).  src: PC_PDB_2019
class NiAnimationKey {
public:
    float m_fTime;   // +0x00
};

// src: PC_PDB_2019 0x141c4dc20 (NiEulerRotKey)
class NiEulerRotKey {
public:
    static void DeleteArray(NiAnimationKey* pkKeyArray);
};

// Bethesda's memory-manager front end.  src: traced callees 0x141b0f2e0 /
// 0x141b0f450 (the Deallocate / UpdateInitState pair)
extern "C" void MemoryManager_UpdateInitState(char* apMemoryManager, int* apiState);
extern "C" void MemoryManager_Deallocate(char* apMemoryManager, void* apMemory, bool abFlag);
extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;

// Frees a Gamebryo array: the allocator header sits 8 bytes before the data.
//
// The header pointer is computed into a local *before* the init-state check.
// That is what makes cl keep it in rbx, spill rbx into the frame's home slot
// (the null path never saves it) and tail-call Deallocate — the game's
// `sub rsp,0x28` / `mov [rsp+0x20],rbx` / `lea rbx,[rcx-8]` / `jmp` shape.
// Computing `(char*)p - 8` inline at the call instead keeps the original
// pointer in rbx and ends in `call` + `pop rbx`.
inline void NiFree(void* apMemory)
{
    if (apMemory)
    {
        void* pHeader = (char*)apMemory - 8;

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(DAT_1438cc980, pHeader, false);
    }
}

void NiEulerRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiFree(pkKeyArray);
}
}   // namespace f4m_141c4dc20

// @f4 0x141c4dc70
// NiEulerRotKey::Insert   nieulerrotkey.cpp:220
namespace f4m_141c4dc80 {
struct NiFloatKey; // src: PDB 1.10.155

struct NiQuaternion // src: PDB 1.10.155
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiRotKey // src: PDB 1.10.155
{
    float m_fTime;        // +0x0
    NiQuaternion m_quat;  // +0x4
};

struct NiEulerRotKey : NiRotKey // src: PDB 1.10.155
{
    unsigned int m_uiNumKeys[3];  // +0x14
    int m_eType[3];               // +0x20
    unsigned char m_ucSizes[3];   // +0x2c
    char pad2F;                   // +0x2f
    NiFloatKey* m_apkKeys[3];     // +0x30
    unsigned int m_uiLastIdx[3];  // +0x48
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned char NiAnimationKey_ms_inserts[];

void MemoryManager_UpdateInitState(void* manager, unsigned* initFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void NiQuaternion_ctor(NiQuaternion* quaternion, float a, float b, float c, float d); // NiQuaternion::NiQuaternion  // src: PDB 1.10.155

typedef bool (__fastcall *InsertFn)(float fTime, NiFloatKey** keys, unsigned int* numKeys);

bool __fastcall NiEulerRotKey_Insert(float fTime, NiFloatKey** pkKeys, unsigned int* uiNumKeys)
{
    if (*uiNumKeys == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* block = ((MemoryManager*)DAT_1438cc980)->Allocate(0x60, 0, false);
        NiEulerRotKey* key;
        if (block != nullptr)
        {
            *(int*)block = 1;
            key = (NiEulerRotKey*)((char*)block + 8);
            key->m_fTime = -1.0f;
            NiQuaternion_ctor(&key->m_quat, 0.0f, 0.0f, 0.0f, 0.0f);
            key->m_uiNumKeys[0] = 0;
            key->m_uiNumKeys[1] = 0;
            key->m_uiNumKeys[2] = 0;
            key->m_apkKeys[0] = nullptr;
            key->m_apkKeys[1] = nullptr;
            key->m_apkKeys[2] = nullptr;
            key->m_eType[0] = 0;
            key->m_eType[1] = 0;
            key->m_eType[2] = 0;
            key->m_uiLastIdx[0] = 0;
            key->m_uiLastIdx[1] = 0;
            key->m_uiLastIdx[2] = 0;
            key->m_ucSizes[0] = 0;
            key->m_ucSizes[1] = 0;
            key->m_ucSizes[2] = 0;
        }
        else
            key = nullptr;
        *pkKeys = (NiFloatKey*)key;
        *uiNumKeys = 1;
    }

    NiEulerRotKey* key = (NiEulerRotKey*)*pkKeys;
    bool anyInserted = false;
    InsertFn* inserts = (InsertFn*)NiAnimationKey_ms_inserts;
    for (int channel = 3; channel != 0; --channel)
    {
        NiFloatKey* floatKeys = key->m_apkKeys[3 - channel];
        unsigned int numKeys = key->m_uiNumKeys[3 - channel];
        if (numKeys != 0)
        {
            InsertFn fn = inserts[key->m_eType[3 - channel]];
            if (fn(fTime, &floatKeys, &numKeys))
                anyInserted = true;
            key->m_uiNumKeys[3 - channel] = numKeys;
            key->m_apkKeys[3 - channel] = floatKeys;
            key->m_uiLastIdx[3 - channel] = 0;
        }
    }
    return anyInserted ? true : false;
}
}   // namespace f4m_141c4dc80

// @f4 0x141c4dde0
// NiEulerRotKey::Interpolate   nieulerrotkey.cpp:75
namespace f4m_141c4ddf0 {
// src: PC_PDB_2019 0x141c4ddf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts)

// src: PDB 1.10.155 (NiSinCos and its parameters; the game keeps an out-of-line copy at 0x14005f580)
inline void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = sinf(fRadians);
    fCos = cosf(fRadians);
}

// src: PDB 1.10.155 (members, SetValues)
class NiQuaternion
{
public:
    void SetValues(float w, float x, float y, float z)
    {
        m_fW = w;
        m_fX = x;
        m_fY = y;
        m_fZ = z;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (member, KeyType and its enumerators)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GenInterp and its parameters)
class NiFloatKey : public NiAnimationKey
{
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                           unsigned int& uiLastIdx, unsigned char ucSize);

    float m_fValue;
};

// src: PDB 1.10.155 (base, member)
class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;
};

// src: PDB 1.10.155 (base, members, Interpolate and its parameters)
class NiEulerRotKey : public NiRotKey
{
public:
    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

protected:
    static void Interpolate(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1, void* pkResult);
};

// The rotation at fTime of an Euler key, which holds one float curve per axis (an axis without keys stays at 0): the
// three angles become a quaternion, rotating about x, then y, then z.
void NiEulerRotKey::Interpolate(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1,
                                void* pkResult)
{
    NiEulerRotKey* euler = (NiEulerRotKey*)pkKey0;
    float angles[3];
    for (unsigned int dimension = 0; dimension < 3; dimension++)
    {
        if (euler->m_uiNumKeys[dimension] == 0)
        {
            angles[dimension] = 0.0f;
        }
        else
        {
            angles[dimension] = NiFloatKey::GenInterp(fTime, euler->m_apkKeys[dimension],
                                                      euler->m_eType[dimension], euler->m_uiNumKeys[dimension],
                                                      euler->m_uiLastIdx[dimension], euler->m_ucSizes[dimension]);
        }
    }

    // the product of the three half-angle rotations
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    NiSinCos(angles[0] * 0.5f, sinX, cosX);
    NiSinCos(angles[1] * 0.5f, sinY, cosY);
    NiSinCos(angles[2] * 0.5f, sinZ, cosZ);

    static_cast<NiQuaternion*>(pkResult)->SetValues(cosZ * cosY * cosX + sinZ * sinY * sinX,
                                                    cosZ * cosY * sinX - sinZ * sinY * cosX,
                                                    cosZ * sinY * cosX + sinZ * cosY * sinX,
                                                    -cosZ * sinY * sinX + sinZ * cosY * cosX);
}
}   // namespace f4m_141c4ddf0

// @f4 0x141c4dfc0
// NiEulerRotKey::Equal   nieulerrotkey.cpp:117
namespace f4m_141c4dfd0 {
class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS
    };

    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    typedef bool (*EqualFunction)(const NiAnimationKey& key0, const NiAnimationKey& key1);

    static EqualFunction GetEqualFunction(KeyContent eContent, KeyType eType);

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    float m_fTime;

};

// Equality functions indexed by content * NUMKEYTYPES + type.
extern NiAnimationKey::EqualFunction NiAnimationKey_ms_equals[];

inline NiAnimationKey::EqualFunction NiAnimationKey::GetEqualFunction(KeyContent eContent, KeyType eType)
{
    return NiAnimationKey_ms_equals[eContent * NUMKEYTYPES + eType];
}

class NiFloatKey : public NiAnimationKey
{
public:
    static EqualFunction GetEqualFunction(KeyType eType)
    {
        return NiAnimationKey::GetEqualFunction(FLOATKEY, eType);
    }

    NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiFloatKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey
{
public:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);

    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c4dfd0
bool NiEulerRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    const NiEulerRotKey& eul0 = (const NiEulerRotKey&)key0;
    const NiEulerRotKey& eul1 = (const NiEulerRotKey&)key1;

    for (unsigned int i = 0; i < 3; i++)
    {
        if (eul0.m_uiNumKeys[i] != eul1.m_uiNumKeys[i])
            return false;
        if (eul0.m_eType[i] != eul1.m_eType[i])
            return false;
        if (eul0.m_ucSizes[i] != eul1.m_ucSizes[i])
            return false;

        if (eul0.m_uiNumKeys[i])
        {
            NiAnimationKey::EqualFunction equal = NiFloatKey::GetEqualFunction(eul0.m_eType[i]);
            for (unsigned int ui = 0; ui < eul0.m_uiNumKeys[i]; ui++)
            {
                if (!equal(*eul0.m_apkKeys[i]->GetKeyAt(ui, eul0.m_ucSizes[i]),
                        *eul1.m_apkKeys[i]->GetKeyAt(ui, eul1.m_ucSizes[i])))
                {
                    return false;
                }
            }
        }
    }

    return true;
}
}   // namespace f4m_141c4dfd0

// @f4 0x141c4e0f0
// NiEulerRotKey::FillDerivedVals   nieulerrotkey.cpp:201
namespace f4m_141c4e100 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint8_t NiAnimationKey_ms_fillderived[];

void NiEulerRotKey_FillDerivedVals(int64_t argument1)



{

  int64_t *value1;

  int64_t value2;

  int64_t value3;

  uint32_t *value4;

  

  value3 = 0;

  value4 = (uint32_t *)(argument1 + 0x14);

  value1 = (int64_t *)(argument1 + 0x30);

  value2 = 3;

  do {

    if (*value1 != 0) {

      (*reinterpret_cast<const StoredCallback1*>(((int64_t)(int)value4[3] * 8 + reinterpret_cast<uintptr_t>(NiAnimationKey_ms_fillderived))))((uint64_t)(*value1), (uint64_t)(*value4), (uint64_t)(*(uint8_t *)(value3 + 0x2c + argument1)));

    }

    value3 = value3 + 1;

    value1 = value1 + 1;

    value4 = value4 + 1;

    value2 = value2 + -1;

  } while (value2 != 0);

  return;

}
}   // namespace f4m_141c4e100

// @f4 0x141c4e170
// NiEulerRotKey::CleanUp   nieulerrotkey.cpp:38
namespace f4m_141c4e180 {
extern void (*NiAnimationKey_ms_deletes[])(void*);

struct SlotTable_141c4e180
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t kinds[3];
    uint32_t unk2c;
    void* handles[3];
};

void NiEulerRotKey_CleanUp(SlotTable_141c4e180* table)
{
    uint32_t* countSlot = table->kinds;
    void** handleSlot = table->handles;
    uint64_t remaining = 3;
    while (remaining != 0)
    {
        void* handle = *handleSlot;
        if (handle != 0)
        {
            NiAnimationKey_ms_deletes[(int)*countSlot](handle);
        }
        *handleSlot = 0;
        *(countSlot - 3) = 0;
        *countSlot = 0;
        ++countSlot;
        ++handleSlot;
        --remaining;
    }
}
}   // namespace f4m_141c4e180

// @f4 0x141c4e1f0
// NiEulerRotKey::ReplaceKeys   nieulerrotkey.cpp:57
namespace f4m_141c4e200 {
struct NiFloatKey; // src: PDB 1.10.155
struct NiAnimationKey; // src: PDB 1.10.155

struct NiRotKey // src: PDB 1.10.155
{
    char pad0[0x14];
};

struct NiEulerRotKey : NiRotKey // src: PDB 1.10.155
{
    unsigned int m_uiNumKeys[3];     // +0x14
    int m_eType[3];                  // +0x20
    unsigned char m_ucSizes[3];      // +0x2C
    char pad2F;                      // +0x2F
    NiFloatKey* m_apkKeys[3];        // +0x30
    unsigned int m_uiLastIdx[3];     // +0x48
    void __fastcall ReplaceKeys(unsigned char ucIndex, unsigned int uiNumKeys, NiFloatKey* pkKeys);
};

extern void (*NiAnimationKey_ms_deletes[])(void*); // src: PDB 1.10.155

void __fastcall NiEulerRotKey::ReplaceKeys(
    unsigned char ucIndex,
    unsigned int uiNumKeys,
    NiFloatKey* pkKeys) // src: PDB 1.10.155
{
    if (this->m_apkKeys[ucIndex] != nullptr)
        NiAnimationKey_ms_deletes[this->m_eType[ucIndex]](this->m_apkKeys[ucIndex]);
    this->m_apkKeys[ucIndex] = pkKeys;
    this->m_uiNumKeys[ucIndex] = uiNumKeys;
    this->m_uiLastIdx[ucIndex] = 0;
}
}   // namespace f4m_141c4e200

// @f4 0x141c4e260
// NiEulerRotKey::GetActiveTimeRange   nieulerrotkey.cpp:345
namespace f4m_141c4e270 {
struct BoundsSource_141c4e270 {
    uint8_t unk00[0x14];      
    uint32_t counts[3];       
    uint8_t unk20[0xc];       
    uint8_t strides[3];       
    uint8_t unk2f;            
    uint8_t* arrays[3];       
};

void NiEulerRotKey_GetActiveTimeRange(BoundsSource_141c4e270* source, float* minOut, float* maxOut)
{
    *minOut = 3.4028234663852886e+38f;
    uint8_t* stridePtr = source->strides;
    *maxOut = -3.4028234663852886e+38f;
    uint8_t** arrayPtr = source->arrays;
    uint32_t* countPtr = source->counts;
    uint64_t remaining = 3;

    do
    {
        uint32_t count = *countPtr;
        if (count != 0)
        {
            uint8_t stride = *stridePtr;
            uint8_t* values = *arrayPtr;
            uint32_t offset = stride * (count - 1);
            uint8_t* last = values + offset;
            if (values != 0 && last != 0)
            {
                float firstValue = *(float*)values;
                float currentMin = *minOut;
                if (currentMin >= firstValue)
                    currentMin = firstValue;
                *minOut = currentMin;

                float lastValue = *(float*)last;
                *maxOut = (*maxOut > lastValue) ? *maxOut : lastValue;
            }
        }
        ++countPtr;
        ++arrayPtr;
        ++stridePtr;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141c4e270

// @f4 0x141c4e300
// NiEulerRotKeyautoloader::NiEulerRotKeyautoloader   nieulerrotkey.cpp:22
namespace f4m_141c4e310 {
extern int NiEulerRotKeyautoloaderresult;
int NiEulerRotKey_RegisterLoader(void*);

void* NiEulerRotKeyautoloader_ctor(void* apArg1)
{
    NiEulerRotKeyautoloaderresult = NiEulerRotKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4e310

// @f4 0x142af2030
// `dynamic initializer for 'theNiEulerRotKeyautoloader''   nieulerrotkey.cpp:22
namespace f4m_142af2040 {
extern uint32_t NiEulerRotKeyautoloaderresult;
uint32_t NiEulerRotKey_RegisterLoader();

void init_theNiEulerRotKeyautoloader()
{
    NiEulerRotKeyautoloaderresult = NiEulerRotKey_RegisterLoader();
}
}   // namespace f4m_142af2040
