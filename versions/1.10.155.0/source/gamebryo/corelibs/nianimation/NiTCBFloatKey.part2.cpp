#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <new>
#include "NiPoint3.h"
#include <string.h>

// @f4 0x141c52330
// NiTCBFloatKey::CreateFromStream   nitcbfloatkey.cpp:206
namespace f4m_141c52340 {
extern MemoryManager DAT_1438cc980;
extern long DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, long* state);

// src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Seek(int32_t offset);
    virtual uint32_t GetPosition() const;
    virtual bool IsValid() const;
    virtual void Flush();
    virtual size_t DoRead(void* buffer, uint32_t size);
    
    void Read(void* buffer, uint32_t size)
    {
        position += DoRead(buffer, size);
    }

    size_t position;
};

// src: RTTI
class NiStream {
public:
    std::aligned_storage<0x398, 8>::type streamState;
    NiBinaryStream* input;

    void ReadFloat(float& value)
    {
        input->Read(&value, sizeof(value));
    }
};

// src: reasoned from the streamed value and the three interpolation parameters
struct TCBFloatKey {
    TCBFloatKey() throw() : time(-1.0f) {}
    ~TCBFloatKey() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete[](void* memory, size_t size);

    float time;
    float value;
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

void NiFloatKey_LoadBinary(TCBFloatKey* key, NiStream* stream);

// src: reasoned as loading an array of interpolation keys
TCBFloatKey* NiTCBFloatKey_CreateFromStream(NiStream* stream, uint32_t count)
{
    TCBFloatKey* keys = new TCBFloatKey[count];
    for (uint32_t index = 0; index < count; ++index) {
        TCBFloatKey& key = keys[index];
        NiFloatKey_LoadBinary(&key, stream);
        stream->ReadFloat(key.tension);
        stream->ReadFloat(key.continuity);
        stream->ReadFloat(key.bias);
    }
    return keys;
}
}   // namespace f4m_141c52340

// @f4 0x141c52690
// NiTCBFloatKey::CreateArray   nitcbfloatkey.cpp:81
namespace f4m_141c526a0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem_141c526a0 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[6];

    Elem_141c526a0() : value(0xbf800000U) {}
    ~Elem_141c526a0() {}
};

// Allocates an array of 28-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c526a0* AllocFloatElemArray_141c526a0(uint32_t count)
{
    return new Elem_141c526a0[count];
}
}   // namespace f4m_141c526a0

// @f4 0x141c52790
// NiTCBFloatKey::Insert   nitcbfloatkey.cpp:158
namespace f4m_141c527a0 {
// src: PC_PDB_2019 0x141c527a0 (function name)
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

// src: PDB 1.10.155 (base, member, constructor, destructor, GenInterpDefault and its parameters)
class NiFloatKey : public NiAnimationKey
{
public:
    NiFloatKey() {}
    ~NiFloatKey() {}

    float m_fValue;

protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                  unsigned char ucSize);
};

// src: PDB 1.10.155 (base, members, constructor, Insert, FillDerivedVals and their parameters)
class NiTCBFloatKey : public NiFloatKey
{
public:
    NiTCBFloatKey() {}

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place, its value the curve's value at that time and its tension, continuity and bias 0, and the
// keys' derived values are computed again.
bool NiTCBFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiTCBFloatKey* oldKeys = static_cast<NiTCBFloatKey*>(pkKeys);

    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiTCBFloatKey)))
    {
        NiTCBFloatKey* newKeys = new NiTCBFloatKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiTCBFloatKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiTCBFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiTCBFloatKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        float value = GenInterpDefault(fTime, oldKeys, TCBKEY, uiNumKeys, sizeof(NiTCBFloatKey));

        NiTCBFloatKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_fValue = value;
        newKey->m_fTension = 0.0f;
        newKey->m_fContinuity = 0.0f;
        newKey->m_fBias = 0.0f;

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiTCBFloatKey));
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_141c527a0
