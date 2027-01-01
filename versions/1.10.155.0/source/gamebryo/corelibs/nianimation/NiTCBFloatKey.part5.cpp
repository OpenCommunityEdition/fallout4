#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c52510
// NiTCBFloatKey::SaveToStream   nitcbfloatkey.cpp:226
namespace f4m_141c52520 {
// Helper that serializes the first two words of one record.
void NiFloatKey_SaveBinary(void* owner, void* record);

struct Record {
    uint32_t word00;
    uint32_t word04;
    uint32_t word08;
    uint32_t word0C;
    uint32_t word10;
    uint32_t word14;
    uint32_t word18;
};

// A sink with a fixed vtable; slot 6 appends a block of bytes.
struct Stream {
    virtual void unused0() {}
    virtual void unused1() {}
    virtual void unused2() {}
    virtual void unused3() {}
    virtual void unused4() {}
    virtual void unused5() {}
    virtual uint64_t append(const void* data, uint64_t size) { return size; }
    uint64_t written;
};

struct Owner {
    uint8_t precedingFields[0x3a0];
    Stream* stream;
};

void NiTCBFloatKey_SaveToStream(Owner* owner, Record* records, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Record* record = records;
    do {
        NiFloatKey_SaveBinary(owner, record);

        Stream* stream = owner->stream;
        stream->written += stream->append(&record->word08, 4);

        stream = owner->stream;
        stream->written += stream->append(&record->word0C, 4);

        stream = owner->stream;
        stream->written += stream->append(&record->word10, 4);

        ++record;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141c52520

// @f4 0x141c52a20
// NiTCBFloatKey::FillDerivedVals   nitcbfloatkey.cpp:124
namespace f4m_141c52a30 {
class NiAnimationKey {
protected:
    float time;
};

class NiFloatKey : public NiAnimationKey {
protected:
    float value;
};

class NiTCBFloatKey : public NiFloatKey {
protected:
    static void FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char keySize);
    static void CalculateDVals(NiTCBFloatKey& key, float previousValue, float nextValue, float previousInterval,
                               float nextInterval);

private:
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

// src: PC_PDB_2019 0x141c52a30
void NiTCBFloatKey::FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char)
{
    if (keyCount < 2)
        return;

    NiTCBFloatKey* keys = static_cast<NiTCBFloatKey*>(animationKeys);
    CalculateDVals(keys[0], 2.0f * keys[0].value - keys[1].value, keys[1].value, 1.0f, 1.0f);

    const unsigned int last = keyCount - 1;
    for (unsigned int index = 1; index < last; ++index) {
        CalculateDVals(keys[index], keys[index - 1].value, keys[index + 1].value,
                       keys[index].time - keys[index - 1].time, keys[index + 1].time - keys[index].time);
    }

    const unsigned int previous = keyCount - 2;
    CalculateDVals(keys[last], keys[previous].value, keys[last].value * 2.0f - keys[previous].value, 1.0f, 1.0f);
}
}   // namespace f4m_141c52a30
