#include "f4_common.h"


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
