#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c4f140
// NiLinPosKey::CreateFromStream   nilinposkey.cpp:139
namespace f4m_141c4f150 {
// src: PC_PDB_2019 0x141c4f150
// NiLinPosKey::CreateFromStream: stream factory for linear position keys; allocates the key array and lets each key
// load itself from the stream.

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

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiStream;

// src: PC_PDB_2019
class NiAnimationKey {
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void*) {}

    float m_fTime;
};

// src: PC_PDB_2019
class NiPosKey : public NiAnimationKey {
public:
    float m_Pos[3];

protected:
    void LoadBinary(NiStream& stream);
};

// src: PC_PDB_2019
class NiLinPosKey : public NiPosKey {
public:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinPosKey* pkLinPosKeys = new NiLinPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkLinPosKeys[ui].LoadBinary(stream);
    return pkLinPosKeys;
}
}   // namespace f4m_141c4f150

// @f4 0x141c4f2c0
// NiLinPosKey::CreateArray   nilinposkey.cpp:52
namespace f4m_141c4f2d0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem_141c4f2d0 {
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

    Elem_141c4f2d0() : value(0xbf800000U) {}
    ~Elem_141c4f2d0() {}
};

// Allocates an array of 16-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c4f2d0* AllocFloatElemArray_141c4f2d0(uint32_t count)
{
    return new Elem_141c4f2d0[count];
}
}   // namespace f4m_141c4f2d0

// @f4 0x141c4f3c0
// NiLinPosKey::Insert   nilinposkey.cpp:95
namespace f4m_141c4f3d0 {
// src: PC_PDB_2019 0x141c4f3d0
// NiLinPosKey::Insert: inserts a linear position key at fTime, growing the key array by one and filling the new key
// with the default interpolated position.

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
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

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
class NiPosKey : public NiAnimationKey {
public:
    NiPosKey() {}

    void SetPos(const NiPoint3& kPos) { m_Pos = kPos; }

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiLinPosKey : public NiPosKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiLinPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinPosKey* pkOldKeys = (NiLinPosKey*)pkKeys;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiLinPosKey)))
    {
        NiLinPosKey* pkNewKeys = new NiLinPosKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinPosKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiLinPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, pkOldKeys, LINKEY, uiNumKeys, sizeof(NiLinPosKey));

        NiLinPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetPos(kPt);

        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace f4m_141c4f3d0
