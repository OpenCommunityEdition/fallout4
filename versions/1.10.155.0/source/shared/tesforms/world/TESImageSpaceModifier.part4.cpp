#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x14039b6e0
// LoadChunk   tesimagespacemodifier.cpp:242
namespace f4m_14039b6f0 {
// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140042ee0
inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x14039b6f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts of the stand-in types)

// src: PDB 1.10.155 (class, GetChunkData and its parameters, the size, 0x3c0)
class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiMaxSize);

    uint8_t unknown000[0x3c0];
};

// src: PDB 1.10.155 (class, the constructors, member, KeyType with its enumerators)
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

    NiAnimationKey(float afTime);
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    float m_fTime;
};

// src: PDB 1.10.155 (base, member)
class NiFloatKey : public NiAnimationKey
{
public:
    float GetValue() const { return m_fValue; }

    float m_fValue;
};

// src: PDB 1.10.155 (base, the constructor, the virtual destructor)
class NiObject : public NiRefObject
{
protected:
    NiObject();

public:
    virtual ~NiObject();
};

class NiFloatKey;

// src: PDB 1.10.155 (base, members, the constructor, the virtual destructor, ReplaceAnim and its parameters)
class NiFloatData : public NiObject
{
public:
    NiFloatData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}
    virtual ~NiFloatData();

    void ReplaceAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);

    unsigned int m_uiNumKeys;
    NiFloatKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// src: PDB 1.10.155 (base, members, the constructor and its parameter)
class NiFloatInterpolator : public NiObject
{
public:
    NiFloatInterpolator(NiFloatData* pkFloatData);

    uint8_t unknown010[0x8];
    float m_fFloatValue;
    uint8_t unknown01c[0x4];
    NiFloatData* m_spFloatData;
    unsigned int m_uiLastIdx;
};

NiFloatInterpolator* LoadChunk(TESFile* apFile, unsigned int& auiSize, bool banimatable, float afDefault)
{
    MemoryManager::AutoScrapBuffer scrap(auiSize * sizeof(NiFloatKey), 8);
    apFile->GetChunkData(scrap.pPtr, auiSize * sizeof(NiFloatKey));

    if (banimatable)
    {
        if (auiSize == 2)
        {
            NiFloatKey* pkKeys = static_cast<NiFloatKey*>(scrap.pPtr);
            if (pkKeys[0].GetValue() == afDefault && pkKeys[1].GetValue() == afDefault)
                auiSize = 0;
        }
    }
    else
    {
        auiSize = 1;
    }

    NiFloatInterpolator* pkInterpolator = 0; // Q14: holds the result, declared after the guard for the bytes (the PDB lists no such local); 496 B as written, 501 B declared before the guard, 504 B without the local

    if (auiSize)
    {
        NiFloatKey* pkKeys = new NiFloatKey[auiSize];
        memcpy_s(pkKeys, auiSize * sizeof(NiFloatKey), scrap.pPtr, auiSize * sizeof(NiFloatKey));

        NiFloatData* pkData = new NiFloatData;
        pkData->ReplaceAnim(pkKeys, auiSize, NiAnimationKey::LINKEY);

        pkInterpolator = new NiFloatInterpolator(pkData);
    }

    return pkInterpolator;
}
}   // namespace f4m_14039b6f0

// @f4 0x14039b8e0
// LoadChunkColor   tesimagespacemodifier.cpp:289
namespace f4m_14039b8f0 {
// src: PC_PDB_2019 0x14039b8f0
// Shared/TESForms/World/TESImageSpaceModifier.cpp

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}

    bool operator==(const NiColorA& akOther) const
    {
        return r == akOther.r && g == akOther.g && b == akOther.b && a == akOther.a;
    }

    float r;    // 0x00
    float g;    // 0x04
    float b;    // 0x08
    float a;    // 0x0c
};

class NiColorKey
{
public:
    NiColorKey() : m_fTime(-1.0f), m_kColor(0.0f, 0.0f, 0.0f, 0.0f) {}
    ~NiColorKey() {}

    float m_fTime;      // 0x00
    NiColorA m_kColor;  // 0x04
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        COLOR_KEY = 1
    };
};

class NiObject
{
public:
    virtual void _vf0();

    unsigned int m_uiRefCount;  // 0x08
    unsigned int m_uiUnk0C;     // 0x0c

protected:
    NiObject();
};

class NiColorData : public NiObject
{
public:
    NiColorData()
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_uiNumKeysAllocated = 0;
        m_bAnimatable = false;
    }

    void ReplaceAnim(NiColorKey* apKeys, unsigned int auiNumKeys, NiAnimationKey::KeyType aeType);

    unsigned int m_uiNumKeys;           // 0x10
    NiColorKey* m_pkKeys;               // 0x18
    unsigned int m_uiNumKeysAllocated;  // 0x20
    bool m_bAnimatable;                 // 0x24
};

class NiKeyBasedInterpolator
{
public:
    virtual void _vf0();

    unsigned long long m_unk08;     // 0x08
    unsigned long long m_unk10;     // 0x10
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    NiColorInterpolator(NiColorData* apData);

    NiColorA m_kColorValue;         // 0x18
    NiColorData* m_pColorData;      // 0x28
    unsigned int m_uiLastIdx;       // 0x30
};

class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    AutoScrapBuffer(unsigned long long auiSize, unsigned long long auiAlign);
    ~AutoScrapBuffer();

    void* pBuffer;      // 0x00
};
} // namespace MemoryManager

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

NiColorInterpolator* LoadChunkColor(TESFile* apFile, unsigned int& auiSize, bool banimatable, const NiColorA& aDefault)
{
    MemoryManager::AutoScrapBuffer scrap(auiSize * sizeof(NiColorKey), 8);
    apFile->GetChunkData(scrap.pBuffer, auiSize * sizeof(NiColorKey));

    if (banimatable)
    {
        if (auiSize == 2)
        {
            NiColorKey* pkLoaded = (NiColorKey*)scrap.pBuffer;
            if (aDefault == pkLoaded[0].m_kColor && aDefault == pkLoaded[1].m_kColor)
                auiSize = 0;
        }
    }
    else
    {
        auiSize = 1;
    }

    NiColorInterpolator* pkResult = 0;
    if (auiSize)
    {
        NiColorKey* pkKeys = new NiColorKey[auiSize];
        memcpy_s(pkKeys, auiSize * sizeof(NiColorKey), scrap.pBuffer, auiSize * sizeof(NiColorKey));

        NiColorData* pkData = new NiColorData();
        pkData->ReplaceAnim(pkKeys, auiSize, NiAnimationKey::COLOR_KEY);

        pkResult = new NiColorInterpolator(pkData);
    }

    return pkResult;
}
}   // namespace f4m_14039b8f0
