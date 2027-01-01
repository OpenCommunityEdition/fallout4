#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c4e470
// NiLinColorKey::CreateFromStream   nilincolorkey.cpp:111
namespace f4m_141c4e480 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// The engine's heap.  src: modding community (MemoryManager)
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct Owner;

#pragma pack(push, 4)
struct WeightSlot {
    WeightSlot() : weight(-1.0f), first(0), second(0) {}
    ~WeightSlot();

    float weight;
    void* first;
    void* second;
};
#pragma pack(pop)

void NiColorKey_LoadBinary(WeightSlot* slot, Owner* owner);

// Allocates count slots and binds each to the owner.
WeightSlot* NiLinColorKey_CreateFromStream(Owner* owner, uint32_t count) {
    WeightSlot* slots = new WeightSlot[count];
    for (uint32_t i = 0; i < count; ++i) {
        NiColorKey_LoadBinary(&slots[i], owner);
    }
    return slots;
}
}   // namespace f4m_141c4e480

// @f4 0x141c4e610
// NiLinColorKey::CreateArray   nilincolorkey.cpp:46
namespace f4m_141c4e620 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    static void UpdateInitState(char* cbuffer, unsigned int* uiinitFence) throw();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*) throw();

struct NiColorA_141c4e620
{
    float r, g, b, a;
    NiColorA_141c4e620() throw() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};

struct NiAnimationKey { float m_fTime; NiAnimationKey() throw() : m_fTime(-1.0f) {} };

class NiLinColorKey : public NiAnimationKey
{
public:
    NiColorA_141c4e620 m_kColor;
    NiLinColorKey() throw() {}
    ~NiLinColorKey() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    static NiAnimationKey* CreateArray(unsigned int uiNumKeys) throw();
};

// src: PC_PDB_2019 0x141c4e620
NiAnimationKey* NiLinColorKey::CreateArray(unsigned int uiNumKeys) throw()
{
    return new NiLinColorKey[uiNumKeys];
}
}   // namespace f4m_141c4e620

// @f4 0x141c4e730
// NiLinColorKey::Insert   nilincolorkey.cpp:68
namespace f4m_141c4e740 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool aAligned);
    void Deallocate(void* apMemory, bool aAligned);

protected:
    static void __cdecl UpdateInitState(char* apBuffer, unsigned int* apFence);
};

inline void* operator new[](size_t aSize)
{
    return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
}

inline void operator delete[](void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

class NiColorA
{
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    float r;
    float g;
    float b;
    float a;
};

class NiAnimationKey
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
    ~NiAnimationKey() {}

    void SetTime(float fTime) { m_fTime = fTime; }

    static bool __cdecl OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned int& uiInsertAt,
                                     unsigned char ucKeySize);

    float m_fTime;
};

class NiColorKey : public NiAnimationKey
{
public:
    void SetColor(const NiColorA& kColor) { m_Color = kColor; }

protected:
    static NiColorA __cdecl GenInterpDefault(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                             unsigned char ucKeySize);

    NiColorA m_Color;
};

class NiLinColorKey : public NiColorKey
{
protected:
    static bool __cdecl Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// src: PC_PDB_2019 0x141c4e740
bool NiLinColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinColorKey* pkOldKeys = static_cast<NiLinColorKey*>(pkKeys);
    unsigned int uiInsertAt;
    if (NiAnimationKey::OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiLinColorKey)))
    {
        NiLinColorKey* pkNewKeys = new NiLinColorKey[uiNumKeys + 1];

        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinColorKey);
        memcpy_s(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiLinColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinColorKey);
            memcpy_s(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkOldKeys, LINKEY, uiNumKeys, sizeof(NiLinColorKey));
        NiLinColorKey& kNewKey = pkNewKeys[uiInsertAt];
        kNewKey.SetTime(fTime);
        kNewKey.SetColor(kColor);
        uiNumKeys++;

        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace f4m_141c4e740
