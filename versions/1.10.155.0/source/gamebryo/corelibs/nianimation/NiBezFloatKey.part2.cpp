#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c4acf0
// NiBezFloatKey::CreateFromStream   nibezfloatkey.cpp:176
namespace f4m_141c4ad00 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t stSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char* pInstance, unsigned int* puiState);
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual size_t DoRead(void* pvBuffer, size_t uiBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t uiBytes);

    size_t Read(void* pvBuffer, size_t uiBytes)
    {
        size_t uiRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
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
inline void NiStreamLoadBinary(NiStream& stream, T& value)
{
    stream.m_pkIstr->Read(&value, sizeof(T));
}

class NiAnimationKey {
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
    static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem);
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
protected:
    void LoadBinary(NiStream& stream);
public:
    float m_fValue;
};

class NiBezFloatKey : public NiFloatKey {
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    float m_fInTan;
    float m_fOutTan;
};

// src: PC_PDB_2019 0x141c4ad00
NiAnimationKey* NiBezFloatKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezFloatKey* pkBezKeys = new NiBezFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkBezKeys[ui].LoadBinary(stream);
        NiStreamLoadBinary(stream, pkBezKeys[ui].m_fInTan);
        NiStreamLoadBinary(stream, pkBezKeys[ui].m_fOutTan);
    }
    return pkBezKeys;
}
}   // namespace f4m_141c4ad00

// @f4 0x141c4afc0
// NiBezFloatKey::CreateArray   nibezfloatkey.cpp:80
namespace f4m_141c4afd0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem_141c4afd0 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[3];

    Elem_141c4afd0() : value(0xbf800000U) {}
    ~Elem_141c4afd0() {}
};

// Allocates an array of 16-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c4afd0* AllocFloatElemArray_141c4afd0(uint32_t count)
{
    return new Elem_141c4afd0[count];
}
}   // namespace f4m_141c4afd0

// @f4 0x141c4b0c0
// NiBezFloatKey::Insert   nibezfloatkey.cpp:92
namespace f4m_141c4b0d0 {
// src: Gamebryo 2.6 NiMemObject (array allocation through the engine memory manager)
class NiMemObject
{
public:
    static void* operator new[](size_t stSize)
    {
        return MemoryManager::Instance().Allocate(stSize, 0, false);
    }
    static void operator delete[](void* pvMem, size_t)
    {
        MemoryManager::Instance().Deallocate(pvMem, false);
    }
};

// src: Gamebryo 2.6 NiAnimationKey.h
class NiAnimationKey : public NiMemObject
{
public:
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

    NiAnimationKey() : m_fTime(-1.0f) {}
    // src: Gamebryo 2.6 NiAnimationKey.h:51 / NiAnimationKey.inl:19 (declared, empty inline); it is why new[] keeps a count cookie
    ~NiAnimationKey() {}

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucKeySize);

    float m_fTime;
};

// src: Gamebryo 2.6 NiFloatKey.h
class NiFloatKey : public NiAnimationKey
{
protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType,
        unsigned int uiNumKeys, unsigned char ucKeySize);
};

class NiInterpScalar
{
public:
    static void AdjustBezier(float fLastValue, float fLastTime, float& fLastOut,
        float fNextValue, float fNextTime, float& fNextIn, float fCurrentTime,
        float fCurrentValue, float& fCurrentIn, float& fCurrentOut);
};

// src: PC_PDB_2019 0x141c4b0d0 (layout); Gamebryo 2.6 NiBezFloatKey.cpp
class NiBezFloatKey : public NiFloatKey
{
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);

    float m_fValue;
    float m_fInTan;
    float m_fOutTan;
};

bool NiBezFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiBezFloatKey* pkBezFloatKeys = static_cast<NiBezFloatKey*>(pkKeys);

    unsigned int uiByteSize;
    unsigned int uiInsertAt = 0; // the game zeroes it before OkayToInsert
    if (OkayToInsert(fTime, pkBezFloatKeys, uiNumKeys, uiInsertAt, sizeof(NiBezFloatKey)))
    {
        NiBezFloatKey* pkNewKeys = new NiBezFloatKey[uiNumKeys + 1];
        uiByteSize = (uiNumKeys + 1) * sizeof(NiBezFloatKey);
        memcpy_s(pkNewKeys, uiByteSize, pkBezFloatKeys, uiInsertAt * sizeof(NiBezFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiByteSize = (uiNumKeys - uiInsertAt) * sizeof(NiBezFloatKey);
            memcpy_s(&pkNewKeys[uiInsertAt + 1], uiByteSize, &pkBezFloatKeys[uiInsertAt], uiByteSize);
        }

        float f = GenInterpDefault(fTime, pkBezFloatKeys, BEZKEY, uiNumKeys, sizeof(NiBezFloatKey));

        NiBezFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;
        pkNewKey->m_fInTan = 0.0f;
        pkNewKey->m_fOutTan = 0.0f;

        if ((uiInsertAt != 0) && (uiInsertAt != uiNumKeys))
        {
            NiBezFloatKey* pkLastKey = &pkNewKeys[uiInsertAt - 1];
            float fLastValue = pkLastKey->m_fValue;
            float fLastTime = pkLastKey->m_fTime;
            float fLastOut = pkLastKey->m_fOutTan;

            float fCurrentValue = pkNewKey->m_fValue;
            float fCurrentTime = pkNewKey->m_fTime;
            float fCurrentIn = 0.0f; // the game zeroes both outputs before AdjustBezier
            float fCurrentOut = 0.0f;

            NiBezFloatKey* pkNextKey = &pkNewKeys[uiInsertAt + 1];
            float fNextValue = pkNextKey->m_fValue;
            float fNextTime = pkNextKey->m_fTime;
            float fNextIn = pkNextKey->m_fInTan;

            NiInterpScalar::AdjustBezier(fLastValue, fLastTime, fLastOut,
                fNextValue, fNextTime, fNextIn, fCurrentTime, fCurrentValue,
                fCurrentIn, fCurrentOut);

            pkLastKey->m_fOutTan = fLastOut;

            pkNewKey->m_fInTan = fCurrentIn;
            pkNewKey->m_fOutTan = fCurrentOut;

            pkNextKey->m_fInTan = fNextIn;
        }

        uiNumKeys++;
        delete[] pkBezFloatKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_141c4b0d0
