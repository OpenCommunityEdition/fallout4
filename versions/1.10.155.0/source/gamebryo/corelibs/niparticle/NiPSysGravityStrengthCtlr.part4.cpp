#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c73740
// NiPSysGravityStrengthCtlr::InterpTargetIsCorrectType   nipsysgravitystrengthctlr.cpp:34
namespace f4m_141c73750 {
extern "C" extern const void* NiPSysGravityModifier_ms_RTTI[];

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

bool NiPSysGravityStrengthCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysGravityModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c73750

// @f4 0x142af3770
// `dynamic initializer for 'NiPSysGravityStrengthCtlr::ms_RTTI''   nipsysgravitystrengthctlr.cpp:20
namespace f4m_142af3780 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityStrengthCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityStrengthCtlr type by name.  src: STRING "NiPSysGravityStrengthCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityStrengthCtlr_ms_RTTI, "NiPSysGravityStrengthCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3780
