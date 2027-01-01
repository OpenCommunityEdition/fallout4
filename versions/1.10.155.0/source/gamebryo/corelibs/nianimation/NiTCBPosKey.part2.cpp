#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <new>
#include "NiPoint3.h"
#include <string.h>

// @f4 0x141c52ea0
// NiTCBPosKey::CreateFromStream   nitcbposkey.cpp:273
namespace f4m_141c52eb0 {
class MemoryManager
{
    friend MemoryManager& GetMemoryManager();

protected:
    static void UpdateInitState(char* manager, uint32_t* state);

public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    void Read(void* buffer, uint64_t bytes)
    {
        m_uiAbsoluteCurrentPos += DoRead(buffer, bytes);
    }
};

class NiSearchPath;

class NiStream
{
public:
    virtual ~NiStream();

    uint8_t m_BSStreamHeader[0x1c8];
    uint8_t m_kGroups[0x30];
    uint32_t m_uiNifFileVersion;
    uint32_t m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    uint8_t m_kObjects[0x20];
    uint8_t m_kObjectSizes[0x20];
    uint8_t m_kTopObjects[0x20];
    uint8_t m_kFixedStrings[0x20];
    NiBinaryStream* m_pkIstr;
};

inline void NiStreamLoadBinary(NiStream& stream, float& value)
{
    stream.m_pkIstr->Read(&value, 4);
}

class NiAnimationKey
{
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    void* operator new[](size_t size)
    {
        return GetMemoryManager().Allocate(size, 0, false);
    }
    void operator delete[](void* memory);

    float m_fTime;
};

class NiPosKey : public NiAnimationKey
{
protected:
    void LoadBinary(NiStream& stream);

public:
    NiPoint3 m_Pos;
};

class NiTCBPosKey : public NiPosKey
{
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);

    void LoadBinary(NiStream& stream)
    {
        NiPosKey::LoadBinary(stream);
        NiStreamLoadBinary(stream, m_fTension);
        NiStreamLoadBinary(stream, m_fContinuity);
        NiStreamLoadBinary(stream, m_fBias);
    }

public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c52eb0
NiAnimationKey* NiTCBPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiTCBPosKey* pkKeys = new NiTCBPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkKeys[ui].LoadBinary(stream);
    return pkKeys;
}
}   // namespace f4m_141c52eb0

// @f4 0x141c53250
// NiTCBPosKey::CreateArray   nitcbposkey.cpp:71
namespace f4m_141c53260 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem_141c53260 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[18];

    Elem_141c53260() : value(0xbf800000U) {}
    ~Elem_141c53260() {}
};

// Allocates an array of 76-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c53260* AllocFloatElemArray_141c53260(uint32_t count)
{
    return new Elem_141c53260[count];
}
}   // namespace f4m_141c53260

// @f4 0x141c53350
// NiTCBPosKey::Insert   nitcbposkey.cpp:225
namespace f4m_141c53360 {
// src: PC_PDB_2019 0x141c53360 (function name)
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

// src: PDB 1.10.155 (member, constructor, destructor, KeyType and its enumerators, OkayToInsert and its parameters);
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

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
                             unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PDB 1.10.155 (members, constructors, assignment)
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

// src: PDB 1.10.155 (base, member, constructor, destructor, GenInterpDefault and its parameters)
class NiPosKey : public NiAnimationKey
{
public:
    NiPosKey() {}
    ~NiPosKey() {}

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                     unsigned char ucSize);
};

// src: PDB 1.10.155 (base, members, constructor, Insert, FillDerivedVals and their parameters)
class NiTCBPosKey : public NiPosKey
{
public:
    NiTCBPosKey() {}

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place, its position the path's position at that time and its tension, continuity and bias 0,
// and the keys' derived values are computed again.
bool NiTCBPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiTCBPosKey* oldKeys = static_cast<NiTCBPosKey*>(pkKeys);

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiTCBPosKey)))
    {
        NiTCBPosKey* newKeys = new NiTCBPosKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiTCBPosKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiTCBPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiTCBPosKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, oldKeys, TCBKEY, uiNumKeys, sizeof(NiTCBPosKey));

        NiTCBPosKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_Pos = kPt;
        newKey->m_fTension = 0.0f;
        newKey->m_fContinuity = 0.0f;
        newKey->m_fBias = 0.0f;

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiTCBPosKey));
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_141c53360
