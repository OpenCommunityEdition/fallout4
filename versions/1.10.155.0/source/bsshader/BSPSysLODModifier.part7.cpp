#include "f4_common.h"


// @f4 0x1428c7c40
// BSPSysLODModifier::LoadBinary   bspsyslodmodifier.cpp:114
namespace f4m_1428c7c50 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams
struct BSPSysLODModifierLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t unk1C;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
    uint32_t value38;  // 38
    uint32_t value3C;  // 3C
};

void NiPSysModifier_LoadBinary(BSPSysLODModifierLoadView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them, and sets the word at +0x18 to 1.
void LoadBinary(BSPSysLODModifierLoadView* object, PairStream& stream)
{
    NiPSysModifier_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value30);
    PairLoadBinary(stream, object->value34);
    PairLoadBinary(stream, object->value38);
    PairLoadBinary(stream, object->value3C);
    object->value18 = 1;
}
}   // namespace f4m_1428c7c50

// @f4 0x1428c7d10
// BSPSysLODModifier::SaveBinary   bspsyslodmodifier.cpp:136
namespace f4m_1428c7d20 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams
struct BSPSysLODModifierStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
    uint32_t value38;  // 38
    uint32_t value3C;  // 3C
};

void NiPSysModifier_SaveBinary(BSPSysLODModifierStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(BSPSysLODModifierStreamView* object, PairStream& stream)
{
    NiPSysModifier_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value30);
    PairSaveBinary(stream, object->value34);
    PairSaveBinary(stream, object->value38);
    PairSaveBinary(stream, object->value3C);
}
}   // namespace f4m_1428c7d20

// @f4 0x1428c7f80
// BSPSysLODModifier::Update   bspsyslodmodifier.cpp:57
namespace f4m_1428c7f90 {
// Target: BSPSysLODModifier_Update (170 bytes)
struct R { char pad[0x108]; unsigned __int64 flags; char pad2[0x1b8 - 0x110]; float value; };
struct Q { char pad[0x48]; R* r; };
struct P { char pad[0x138]; Q* q; char pad2[0x188 - 0x140]; float cur; float prev; float other; };
struct Obj { char pad[0x20]; P* p; char pad2[0x30 - 0x28]; float lo; float hi; float b; float a; };

bool BSPSysLODModifier_Update(Obj* self)
{
    P* p = self->p;
    Q* q = p->q;
    if (q) {
        R* r = q->r;
        float a = 1.0f;
        float b = 1.0f;
        if (!(bool)((r->flags >> 15) & 1) && r->value > self->lo) {
            float v = r->value;
            if (v > self->hi) {
                b = self->b;
                a = self->a;
            } else {
                float t = (v - self->lo) / (self->hi - self->lo);
                b = (self->b - 1.0f) * t + 1.0f;
                a = (self->a - 1.0f) * t + 1.0f;
            }
        }
        p->prev = p->cur;
        p->cur = b;
        self->p->other = a;
    }
    return true;
}
}   // namespace f4m_1428c7f90

// @f4 0x142b4fc50
// `dynamic initializer for 'BSPSysLODModifier::ms_RTTI''   bspsyslodmodifier.cpp:23
namespace f4m_142b4fc60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysLODModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysLODModifier type by name.  src: STRING "BSPSysLODModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysLODModifier_ms_RTTI, "BSPSysLODModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142b4fc60
