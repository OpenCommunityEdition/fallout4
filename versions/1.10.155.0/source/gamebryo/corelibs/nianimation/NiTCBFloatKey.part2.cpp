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
