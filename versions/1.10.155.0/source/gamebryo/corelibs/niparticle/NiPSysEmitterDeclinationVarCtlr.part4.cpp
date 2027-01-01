#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c70870
// NiPSysEmitterDeclinationVarCtlr::InterpTargetIsCorrectType   nipsysemitterdeclinationvarctlr.cpp:34
namespace f4m_141c70880 {
extern "C" extern const void* NiPSysEmitter_ms_RTTI[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool NiPSysModifierCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2);

bool NiPSysEmitterDeclinationVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysEmitter_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c70880

// @f4 0x142af3310
// `dynamic initializer for 'NiPSysEmitterDeclinationVarCtlr::ms_RTTI''   nipsysemitterdeclinationvarctlr.cpp:20
namespace f4m_142af3320 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterDeclinationVarCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterDeclinationVarCtlr type by name.  src: STRING "NiPSysEmitterDeclinationVarCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterDeclinationVarCtlr_ms_RTTI, "NiPSysEmitterDeclinationVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3320
