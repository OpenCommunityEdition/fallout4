#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c50020
// NiStepBoolKey::CreateFromStream   nistepboolkey.cpp:116
namespace f4m_141c50030 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
}

class NiStream {};

class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() throw() {}
};

class NiBoolKey : public NiAnimationKey
{
public:
    float m_fValue;
    NiBoolKey() : NiAnimationKey() {}
protected:
    void LoadBinary(NiStream& stream);
};

class NiLinBoolKey : public NiBoolKey
{
public:
    static void* operator new[](size_t uiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(uiSize, 0, false);
    }

protected:
    // src: PC_PDB_2019 0x141c4eb60
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinBoolKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinBoolKey* keys = new NiLinBoolKey[uiNumKeys];
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        keys[i].LoadBinary(stream);
    return keys;
}
}   // namespace f4m_141c50030

// @f4 0x141c501a0
// NiStepBoolKey::CreateArray   nistepboolkey.cpp:60
namespace f4m_141c501b0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem_141c501b0 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[1];

    Elem_141c501b0() : value(0xbf800000U) {}
    ~Elem_141c501b0() {}
};

// Allocates an array of 8-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c501b0* AllocFloatElemArray_141c501b0(uint32_t count)
{
    return new Elem_141c501b0[count];
}
}   // namespace f4m_141c501b0

// @f4 0x141c502a0
// NiStepBoolKey::Insert   nistepboolkey.cpp:72
namespace f4m_141c502b0 {
// src: PC_PDB_2019 0x141c502b0
// NiStepBoolKey::Insert: inserts a step bool key at fTime, growing the key array by one and filling the new key
// with the default interpolated value.

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // its init state

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Gamebryo's checked memcpy.  src: PC_PDB_2019
inline void NiMemcpy(void* pvDest, size_t uiDestSize, const void* pvSrc, size_t uiCount)
{
    memcpy_s(pvDest, uiDestSize, pvSrc, uiCount);
}

// src: PC_PDB_2019
class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void* pvMem)
    {
        MemoryManager::GetSingleton().Deallocate(pvMem, false);
    }

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PC_PDB_2019
class NiBoolKey : public NiAnimationKey {
public:
    NiBoolKey() {}

    void SetBool(bool bValue) { m_bBool = bValue; }

    bool m_bBool;

protected:
    static bool GenInterpDefault(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiStepBoolKey : public NiBoolKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiStepBoolKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiStepBoolKey* pkOldKeys = (NiStepBoolKey*)pkKeys;
    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepBoolKey)))
    {
        NiStepBoolKey* pkNewKeys = new NiStepBoolKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiStepBoolKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiStepBoolKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepBoolKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        bool bValue = GenInterpDefault(fTime, pkOldKeys, STEPKEY, uiNumKeys, sizeof(NiStepBoolKey));

        NiStepBoolKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetBool(bValue);

        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace f4m_141c502b0
