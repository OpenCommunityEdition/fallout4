#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c74170
// NiPSysInitialRotAngleCtlr::InterpTargetIsCorrectType   nipsysinitialrotanglectlr.cpp:34
namespace f4m_141c74180 {
extern "C" extern const void* NiPSysRotationModifier_ms_RTTI[];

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

bool NiPSysInitialRotAngleCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysRotationModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c74180

// @f4 0x142af3850
// `dynamic initializer for 'NiPSysInitialRotAngleCtlr::ms_RTTI''   nipsysinitialrotanglectlr.cpp:20
namespace f4m_142af3860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotAngleCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotAngleCtlr type by name.  src: STRING "NiPSysInitialRotAngleCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotAngleCtlr_ms_RTTI, "NiPSysInitialRotAngleCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3860
