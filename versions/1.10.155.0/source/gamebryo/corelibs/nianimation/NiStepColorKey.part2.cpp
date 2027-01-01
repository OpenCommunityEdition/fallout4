#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c50690
// NiStepColorKey::CreateFromStream   nistepcolorkey.cpp:112
namespace f4m_141c506a0 {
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
WeightSlot* NiStepColorKey_CreateFromStream(Owner* owner, uint32_t count) {
    WeightSlot* slots = new WeightSlot[count];
    for (uint32_t i = 0; i < count; ++i) {
        NiColorKey_LoadBinary(&slots[i], owner);
    }
    return slots;
}
}   // namespace f4m_141c506a0

// @f4 0x141c50830
// NiStepColorKey::CreateArray   nistepcolorkey.cpp:46
namespace f4m_141c50840 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
}

class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() throw() {}
};

class NiColorA
{
public:
    float m_fR; float m_fG; float m_fB; float m_fAlpha;
    NiColorA() : m_fR(0.0f), m_fG(0.0f), m_fB(0.0f), m_fAlpha(0.0f) {}
};

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_Color;
    NiColorKey() : NiAnimationKey(), m_Color() {}
};

class NiStepColorKey : public NiColorKey
{
public:
    // no user-provided ctor: implicit default ctor calls base
    static void* operator new[](size_t uiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(uiSize, 0, false);
    }

protected:
    // src: PC_PDB_2019 0x141c50840
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);
};

NiAnimationKey* NiStepColorKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiStepColorKey[uiNumKeys];
}
}   // namespace f4m_141c50840

// @f4 0x141c50950
// NiStepColorKey::Insert   nistepcolorkey.cpp:69
namespace f4m_141c50960 {
// src: PC_PDB_2019 0x141c50960 (function name)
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

// src: PDB 1.10.155 (members, constructor); a colour starts as zero
class NiColorA
{
public:
    NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f, float alpha = 0.0f)
        : r(red), g(green), b(blue), a(alpha)
    {
    }

    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (base, member, constructor, destructor, GenInterpDefault and its parameters)
class NiColorKey : public NiAnimationKey
{
public:
    NiColorKey() {}
    ~NiColorKey() {}

    NiColorA m_Color;

protected:
    static NiColorA GenInterpDefault(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                     unsigned char ucSize);
};

// src: PDB 1.10.155 (base, constructor, Insert and its parameters)
class NiStepColorKey : public NiColorKey
{
public:
    NiStepColorKey() {}

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place, its colour the curve's colour at that time.
bool NiStepColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiStepColorKey* oldKeys = static_cast<NiStepColorKey*>(pkKeys);

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepColorKey)))
    {
        NiStepColorKey* newKeys = new NiStepColorKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiStepColorKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiStepColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiStepColorKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        NiColorA kColor = GenInterpDefault(fTime, oldKeys, STEPKEY, uiNumKeys, sizeof(NiStepColorKey));

        NiStepColorKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_Color = kColor;

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_141c50960
