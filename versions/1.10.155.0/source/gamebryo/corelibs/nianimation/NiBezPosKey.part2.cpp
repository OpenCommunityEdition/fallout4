#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x141c4b6c0
// NiBezPosKey::CreateFromStream   nibezposkey.cpp:244
namespace f4m_141c4b6d0 {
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

class NiPoint3 {
public:
    NiPoint3() {}
    void LoadBinary(NiStream& stream);
    float x, y, z;
};

class NiPosKey : public NiAnimationKey {
protected:
    void LoadBinary(NiStream& stream);
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4b6d0
NiAnimationKey* NiBezPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezPosKey* pkBezKeys = new NiBezPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkBezKeys[ui].LoadBinary(stream);
        pkBezKeys[ui].m_InTan.LoadBinary(stream);
        pkBezKeys[ui].m_OutTan.LoadBinary(stream);
    }
    return pkBezKeys;
}
}   // namespace f4m_141c4b6d0

// @f4 0x141c4b920
// NiBezPosKey::CreateArray   nibezposkey.cpp:64
namespace f4m_141c4b930 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem_141c4b930 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[15];

    Elem_141c4b930() : value(0xbf800000U) {}
    ~Elem_141c4b930() {}
};

// Allocates an array of 64-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c4b930* AllocFloatElemArray_141c4b930(uint32_t count)
{
    return new Elem_141c4b930[count];
}
}   // namespace f4m_141c4b930

// @f4 0x141c4ba20
// NiBezPosKey::Insert   nibezposkey.cpp:151
namespace f4m_141c4ba30 {
// src: PC_PDB_2019 0x141c4ba30 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts)

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Allocate, Deallocate, UpdateInitState and their parameters); the main heap's instance
// buffer and init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global array new and delete over the memory manager, and their parameters)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, constructor, destructor, GetTime, KeyType and its enumerators, OkayToInsert and its parameters);
// a new key's time starts at -1, as the game's array construction stores it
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

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    float GetTime() const { return m_fTime; }

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
                             unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PDB 1.10.155 (members, constructors, assignment, ZERO)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (base, member, constructor, destructor, GetPos, GenInterpDefault and its parameters)
class NiPosKey : public NiAnimationKey
{
public:
    NiPosKey() {}
    ~NiPosKey() {}

    const NiPoint3& GetPos() const { return m_Pos; }

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                     unsigned char ucSize);
};

// src: PDB 1.10.155 (AdjustBezier and its parameters)
class NiInterpScalar
{
public:
    static void AdjustBezier(float fLastValue, float fLastTime, float& fLastOut, float fNextValue, float fNextTime,
                             float& fNextIn, float fNewTime, float fNewValue, float& fNewIn, float& fNewOut);
};

// src: PDB 1.10.155 (base, members, constructor, tangent accessors, Insert, FillDerivedVals and their parameters)
class NiBezPosKey : public NiPosKey
{
public:
    NiBezPosKey() {}

    const NiPoint3& GetInTan() const { return m_InTan; }
    const NiPoint3& GetOutTan() const { return m_OutTan; }
    void SetInTan(const NiPoint3& kInTan) { m_InTan = kInTan; }
    void SetOutTan(const NiPoint3& kOutTan) { m_OutTan = kOutTan; }

    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place at the path's position at that time. A key between two others gets tangents fitted to
// its neighbours (which have theirs adjusted too), one at either end gets zero tangents; the keys' derived values are
// computed again.
bool NiBezPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiBezPosKey* oldKeys = static_cast<NiBezPosKey*>(pkKeys);

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiBezPosKey)))
    {
        NiBezPosKey* newKeys = new NiBezPosKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiBezPosKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiBezPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiBezPosKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, oldKeys, BEZKEY, uiNumKeys, sizeof(NiBezPosKey));

        NiBezPosKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_Pos = kPt;
        newKey->m_InTan = NiPoint3_ZERO;
        newKey->m_OutTan = NiPoint3_ZERO;

        if (uiInsertAt != 0 && uiInsertAt != uiNumKeys)
        {
            // between two keys: fit the tangents, one coordinate at a time
            NiBezPosKey* lastKey = &newKeys[uiInsertAt - 1];
            NiPoint3 lastValue = lastKey->GetPos();
            float lastTime = lastKey->GetTime();
            NiPoint3 kLastOut = lastKey->GetOutTan();

            NiPoint3 currentValue = newKey->GetPos();
            float currentTime = newKey->GetTime();
            NiPoint3 kCurrentIn, kCurrentOut;

            NiBezPosKey* nextKey = &newKeys[uiInsertAt + 1];
            NiPoint3 nextValue = nextKey->GetPos();
            float nextTime = nextKey->GetTime();
            NiPoint3 kNextIn = nextKey->GetInTan();

            NiInterpScalar::AdjustBezier(lastValue.x, lastTime, kLastOut.x, nextValue.x, nextTime, kNextIn.x,
                                         currentTime, currentValue.x, kCurrentIn.x, kCurrentOut.x);
            NiInterpScalar::AdjustBezier(lastValue.y, lastTime, kLastOut.y, nextValue.y, nextTime, kNextIn.y,
                                         currentTime, currentValue.y, kCurrentIn.y, kCurrentOut.y);
            NiInterpScalar::AdjustBezier(lastValue.z, lastTime, kLastOut.z, nextValue.z, nextTime, kNextIn.z,
                                         currentTime, currentValue.z, kCurrentIn.z, kCurrentOut.z);

            lastKey->SetOutTan(kLastOut);
            newKey->SetInTan(kCurrentIn);
            newKey->SetOutTan(kCurrentOut);
            nextKey->SetInTan(kNextIn);
        }

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiBezPosKey));
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_141c4ba30
