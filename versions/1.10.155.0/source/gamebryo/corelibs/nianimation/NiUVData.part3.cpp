#include "f4_common.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c46ff0
// NiUVData::LoadBinary   niuvdata.cpp:263
namespace f4m_141c47000 {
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
    char streamState[0x398];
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
class NiObject {
public:
    virtual void LoadBinary(NiStream&);
    unsigned refCount;
};
class NiUVData : public NiObject {
public:
    virtual void LoadBinary(NiStream& kStream);
    unsigned m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    KeyType m_eUOffsetType;
    unsigned m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    KeyType m_eVOffsetType;
    unsigned m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    KeyType m_eUTilingType;
    unsigned m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};
void NiObject_LoadBinary(NiObject*, NiStream&);
void NiUVData_ReplaceUOffsetAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);
void NiUVData_ReplaceVOffsetAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);
void NiUVData_ReplaceUTilingAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);
void NiUVData_ReplaceVTilingAnim(NiUVData*, NiFloatKey*, unsigned, KeyType);

// src: PC_PDB_2019 0x141c47000
void NiUVData::LoadBinary(NiStream& kStream) {
    NiObject_LoadBinary(this, kStream);
    unsigned uiNumKeys;
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eUOffsetType;
        kStream.Read(eUOffsetType);
        m_ucUOffsetSize = NiAnimationKey_ms_keysizes[eUOffsetType];
        CreateKeys create = NiAnimationKey_ms_loaders[eUOffsetType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eUOffsetType](keys, uiNumKeys, m_ucUOffsetSize);
        NiUVData_ReplaceUOffsetAnim(this, keys, uiNumKeys, eUOffsetType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eVOffsetType;
        kStream.Read(eVOffsetType);
        m_ucVOffsetSize = NiAnimationKey_ms_keysizes[eVOffsetType];
        CreateKeys create = NiAnimationKey_ms_loaders[eVOffsetType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eVOffsetType](keys, uiNumKeys, m_ucVOffsetSize);
        NiUVData_ReplaceVOffsetAnim(this, keys, uiNumKeys, eVOffsetType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eUTilingType;
        kStream.Read(eUTilingType);
        m_ucUTilingSize = NiAnimationKey_ms_keysizes[eUTilingType];
        CreateKeys create = NiAnimationKey_ms_loaders[eUTilingType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eUTilingType](keys, uiNumKeys, m_ucUTilingSize);
        NiUVData_ReplaceUTilingAnim(this, keys, uiNumKeys, eUTilingType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eVTilingType;
        kStream.Read(eVTilingType);
        m_ucVTilingSize = NiAnimationKey_ms_keysizes[eVTilingType];
        CreateKeys create = NiAnimationKey_ms_loaders[eVTilingType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eVTilingType](keys, uiNumKeys, m_ucVTilingSize);
        NiUVData_ReplaceVTilingAnim(this, keys, uiNumKeys, eVTilingType);
    }
}
}   // namespace f4m_141c47000

// @f4 0x141c47430
// NiUVData::IsEqual   niuvdata.cpp:437
namespace f4m_141c47440 {
// src: PC_PDB_2019 0x141c47440

class NiObject : public NiRefObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        CONSTKEY,
        NUMKEYTYPES
    };
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fTime;
};

// Tests two keys of the same type for equality; NiAnimationKey_ms_equals is the table of those tests per KeyType.
typedef bool (*NiKeyEqualFunc)(const NiFloatKey* pkKey0, const NiFloatKey* pkKey1);
extern NiKeyEqualFunc NiAnimationKey_ms_equals[];

class NiUVData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

bool NiUVData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiUVData* pkOther = (NiUVData*)pkObject;

    if (m_uiNumUOffsetKeys != pkOther->m_uiNumUOffsetKeys ||
        m_eUOffsetType != pkOther->m_eUOffsetType ||
        m_uiNumVOffsetKeys != pkOther->m_uiNumVOffsetKeys ||
        m_eVOffsetType != pkOther->m_eVOffsetType ||
        m_uiNumUTilingKeys != pkOther->m_uiNumUTilingKeys ||
        m_eUTilingType != pkOther->m_eUTilingType ||
        m_uiNumVTilingKeys != pkOther->m_uiNumVTilingKeys ||
        m_eVTilingType != pkOther->m_eVTilingType ||
        m_ucUOffsetSize != pkOther->m_ucUOffsetSize ||
        m_ucVOffsetSize != pkOther->m_ucVOffsetSize ||
        m_ucUTilingSize != pkOther->m_ucUTilingSize ||
        m_ucVTilingSize != pkOther->m_ucVTilingSize)
    {
        return false;
    }

    NiKeyEqualFunc pfnUOffset = NiAnimationKey_ms_equals[m_eUOffsetType];
    for (unsigned int i = 0; i < m_uiNumUOffsetKeys; i++)
    {
        if (!pfnUOffset(
                (const NiFloatKey*)((const char*)m_pkUOffsetKeys + i * m_ucUOffsetSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkUOffsetKeys + i * m_ucUOffsetSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnVOffset = NiAnimationKey_ms_equals[m_eVOffsetType];
    for (unsigned int i = 0; i < m_uiNumVOffsetKeys; i++)
    {
        if (!pfnVOffset(
                (const NiFloatKey*)((const char*)m_pkVOffsetKeys + i * m_ucVOffsetSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkVOffsetKeys + i * m_ucVOffsetSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnUTiling = NiAnimationKey_ms_equals[m_eUTilingType];
    for (unsigned int i = 0; i < m_uiNumUTilingKeys; i++)
    {
        if (!pfnUTiling(
                (const NiFloatKey*)((const char*)m_pkUTilingKeys + i * m_ucUTilingSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkUTilingKeys + i * m_ucUTilingSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnVTiling = NiAnimationKey_ms_equals[m_eVTilingType];
    for (unsigned int i = 0; i < m_uiNumVTilingKeys; i++)
    {
        if (!pfnVTiling(
                (const NiFloatKey*)((const char*)m_pkVTilingKeys + i * m_ucVTilingSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkVTilingKeys + i * m_ucVTilingSize)))
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_141c47440

// @f4 0x141c47720
// NiUVData::~NiUVData   niuvdata.cpp:51
namespace f4m_141c47730 {
// How many reference-counted scene objects exist.
extern volatile long NiRefObject_ms_uiObjects;

// The base of intrusively reference-counted scene objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    uint32_t refCount;
};

// The base of the scene objects.  src: modding community
class NiObject : public NiRefObject {
};

// The routines that free a key array, by key type.
extern void (*NiAnimationKey_ms_deletes[])(void* keys) throw();

// One animated channel: its keys and their type.
struct UVChannel {
    // Frees the keys with the routine for their type.
    void Free() throw()
    {
        if (keys) {
            NiAnimationKey_ms_deletes[keyType](keys);
        }
    }

    void* keys;
    int32_t keyType;
};

// Texture coordinate animation data: four key channels.  src: RTTI
class NiUVData : public NiObject {
public:
    virtual ~NiUVData() throw();

    uint64_t unk10;
    UVChannel channel0;
    UVChannel channel1;
    UVChannel channel2;
    UVChannel channel3;
};

// Frees the keys of the four channels.
// src: RTTI (the vtable this destructor installs)
NiUVData::~NiUVData() throw()
{
    channel0.Free();
    channel1.Free();
    channel2.Free();
    channel3.Free();
}
}   // namespace f4m_141c47730

// @f4 0x141c477a0
// NiUVData::ReplaceUOffsetAnim   niuvdata.cpp:85
namespace f4m_141c477b0 {
class NiAnimationKey {
public:
    enum KeyType : unsigned int {
        NOINTERP = 0,
        LINEAR = 1,
        BEZIER = 2,
        TV_CUBIC = 3,
        TV_EASE = 4
    };

    unsigned char pad00[4];
};

class NiFloatKey : public NiAnimationKey {
public:
    float m_fValue;
};

class NiObject {
public:
    virtual ~NiObject();
};

class NiUVData : public NiObject {
public:
    unsigned char pad08[8];
    unsigned int m_uiNumUOffsetKeys;
    unsigned char pad14[4];
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned char pad24[0x40];
    unsigned char m_ucUOffsetSize;

    void ReplaceUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern unsigned char DAT_140000000[];

// src: PC_PDB_2019 0x141c477b0
void NiUVData::ReplaceUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkUOffsetKeys)
    {
        void** table = (void**)(DAT_140000000 + 0x5c0b360);
        void (__stdcall* release)(NiFloatKey*) = (void (__stdcall*)(NiFloatKey*))table[(int)m_eUOffsetType];
        release(m_pkUOffsetKeys);
    }

    unsigned char size;
    if (pkKeys && uiNumKeys)
    {
        m_uiNumUOffsetKeys = uiNumKeys;
        m_pkUOffsetKeys = pkKeys;
        m_eUOffsetType = eType;
        size = DAT_140000000[0x5c0b7e0 + (uint64_t)(int)eType];
    }
    else
    {
        m_uiNumUOffsetKeys = 0;
        m_pkUOffsetKeys = nullptr;
        m_eUOffsetType = NiAnimationKey::NOINTERP;
        size = 0;
    }
    m_ucUOffsetSize = size;
}
}   // namespace f4m_141c477b0

// @f4 0x141c47830
// NiUVData::ReplaceVOffsetAnim   niuvdata.cpp:100
namespace f4m_141c47840 {
// src: PC_PDB_2019 0x141c47840

class NiAnimationKey {
public:
    enum KeyType {
        NOINTERP = 0,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES,
    };
    typedef void (*DeleteFunction)(NiAnimationKey* pkKeys);

    float m_fTime;
};

// The per-key-type delete functions and key sizes of NiFloatKey (runtime-initialized tables).
extern NiAnimationKey::DeleteFunction NiAnimationKey_ms_deletes[];
extern unsigned char NiAnimationKey_ms_keysizes[];

class NiFloatKey : public NiAnimationKey {
public:
    static DeleteFunction GetDeleteFunction(KeyType eType) { return NiAnimationKey_ms_deletes[eType]; }
    static unsigned char GetKeySize(KeyType eType) { return NiAnimationKey_ms_keysizes[eType]; }

    float m_fValue;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int m_uiRefCount;
};

class NiUVData : public NiObject {
public:
    void ReplaceVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
        if (!pkKeys || !uiNumKeys) {
            m_uiNumVOffsetKeys = 0;
            m_pkVOffsetKeys = 0;
            m_eVOffsetType = NiAnimationKey::NOINTERP;
            m_ucVOffsetSize = 0;
            return;
        }
        m_uiNumVOffsetKeys = uiNumKeys;
        m_pkVOffsetKeys = pkKeys;
        m_eVOffsetType = eType;
        m_ucVOffsetSize = NiFloatKey::GetKeySize(eType);
    }

    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

void NiUVData::ReplaceVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkVOffsetKeys) {
        NiAnimationKey::DeleteFunction pfnDeleteFunc = NiFloatKey::GetDeleteFunction(m_eVOffsetType);
        pfnDeleteFunc(m_pkVOffsetKeys);
    }
    SetVOffsetAnim(pkKeys, uiNumKeys, eType);
}
}   // namespace f4m_141c47840

// @f4 0x141c47940
// NiUVData::ReplaceUTilingAnim   niuvdata.cpp:115
namespace f4m_141c47950 {
class NiAnimationKey { public: enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES }; };
class NiFloatKey : public NiAnimationKey {};
typedef void (*DeleteFunction)(NiAnimationKey* pkKeys);
extern DeleteFunction NiAnimationKey_ms_deletes[];    // NiFloatKey::ms_delete
extern unsigned char NiAnimationKey_ms_keysizes[];     // NiFloatKey key sizes
class NiUVData {
public:
    void ReplaceUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    unsigned int m_uiNumUTilingKeys;          // 34
    NiFloatKey* m_pkUTilingKeys;              // 38
    NiAnimationKey::KeyType m_eUTilingType;   // 40
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    uint16_t unk64;
    unsigned char m_ucUTilingSize;            // 66
};

// src: PC_PDB_2019 0x141c47950
void NiUVData::ReplaceUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (m_pkUTilingKeys)
        NiAnimationKey_ms_deletes[m_eUTilingType](m_pkUTilingKeys);
    if (pkKeys && uiNumKeys) {
        m_uiNumUTilingKeys = uiNumKeys;
        m_pkUTilingKeys = pkKeys;
        m_eUTilingType = eType;
        m_ucUTilingSize = NiAnimationKey_ms_keysizes[eType];
    } else {
        m_uiNumUTilingKeys = 0;
        m_pkUTilingKeys = 0;
        m_eUTilingType = NiAnimationKey::NOINTERP;
        m_ucUTilingSize = 0;
    }
}
}   // namespace f4m_141c47950

// @f4 0x141c479d0
// NiUVData::ReplaceVTilingAnim   niuvdata.cpp:130
namespace f4m_141c479e0 {
/* NiFloatKey forward — src: PDB 1.10.155 */
struct NiFloatKey;

/* NiAnimationKey::KeyType — src: PDB 1.10.155 */
enum NiAnimationKeyType {
    NOINTERP = 0,
};

/* NiUVData partial layout (fields used by this function) — src: PDB 1.10.155 */
struct NiUVData {
    char        pad_0[0x44];
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey  *m_pkVTilingKeys;
    int         m_eVTilingType;
    char        pad_54[0x13];
    unsigned __int8 m_ucVTilingSize;
};

/* Image base data block — the original loads address of DAT_140000000 into r14,
   then indexes ms_deletes at +0x5c0b360 and ms_keysizes at +0x5c0b7e0 — src: reasoned */
struct ImageDataBlock {
    char pad_5c0b360[0x5c0b360];
    void (*ms_deletes[16])(NiFloatKey *);
    char pad_5c0b7e0[0x400];
    unsigned __int8 ms_keysizes[16];
};

extern "C" ImageDataBlock DAT_140000000;

/* NiUVData::ReplaceVTilingAnim — src: PDB 1.10.155 */
void NiUVData_ReplaceVTilingAnim(
    NiUVData *thisPtr,
    NiFloatKey *pkKeys,
    unsigned int uiNumKeys,
    int eType)
{
    NiFloatKey *pkVTilingKeys = thisPtr->m_pkVTilingKeys;
    if (pkVTilingKeys != nullptr) {
        DAT_140000000.ms_deletes[thisPtr->m_eVTilingType](pkVTilingKeys);
    }
    if (pkKeys != nullptr && uiNumKeys != 0) {
        thisPtr->m_uiNumVTilingKeys = uiNumKeys;
        thisPtr->m_pkVTilingKeys = pkKeys;
        thisPtr->m_eVTilingType = eType;
        unsigned __int8 size = DAT_140000000.ms_keysizes[eType];
        thisPtr->m_ucVTilingSize = size;
    } else {
        thisPtr->m_uiNumVTilingKeys = 0;
        thisPtr->m_pkVTilingKeys = nullptr;
        thisPtr->m_eVTilingType = NOINTERP;
        thisPtr->m_ucVTilingSize = 0;
    }
}
}   // namespace f4m_141c479e0

// @f4 0x142af1d20
// `dynamic initializer for 'NiUVData::ms_RTTI''   niuvdata.cpp:20
namespace f4m_142af1d30 {
extern unsigned char NiObject_ms_RTTI[];  // NiObject::ms_RTTI  // src: PDB 1.10.155
extern const char DAT_142e1e040[];     // "NiUVData"
extern unsigned char NiUVData_ms_RTTI[];  // NiUVData::ms_RTTI  // src: PDB 1.10.155

// NiRTTI::NiRTTI: builds a class RTTI record in rtti from its name and base class RTTI.
extern void NiRTTI_ctor(unsigned char* rtti, const char* name, const unsigned char* baseRTTI);

// Dynamic initializer for 'NiUVData::ms_RTTI': constructs the class's RTTI record.
// src: PDB 1.10.155
void init_ms_RTTI()
{
    NiRTTI_ctor(NiUVData_ms_RTTI, DAT_142e1e040, NiObject_ms_RTTI);
}
}   // namespace f4m_142af1d30
