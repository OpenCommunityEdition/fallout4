#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x140c5c0b0
// DispelEffect::Instantiate   dispeleffect.cpp:101
namespace f4m_140c5c0c0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2ee18[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5c0c0_Tls {
    uint32_t prev;
    _140c5c0c0_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5c0c0_Tls() { etMemContextS = prev; }
};

struct _140c5c0c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5c0c0(void* a, void* b, void* c) {
    _140c5c0c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5c0c0_Obj* obj = (_140c5c0c0_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2ee18;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5c0c0

// @f4 0x140c5c310
// `anonymous namespace'::CheckDispelEffectTarget   dispeleffect.cpp:37
namespace f4m_140c5c320 {
char* RTDynamicCast(char*, uint32_t, char*, char*, uint32_t);
extern char DAT_1436cc750[];
extern char DAT_143786c08[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CheckDispelEffectTarget_f(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = RTDynamicCast(value1, 0, DAT_143786c08, DAT_1436cc750, 0);
    bool value3 = result2 != 0;
    return value3;
}
}   // namespace f4m_140c5c320

// @f4 0x140c5c460
// <lambda_c7ca29967c42b936fbedcfe8ab852431>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5c470 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c7ca2996_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c470

// @f4 0x140c5c610
// <lambda_d8870181dddfb21f06f58bf74ffda2a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5c620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d8870181_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5c620

// @f4 0x140c5c800
// `anonymous namespace'::DispelAppropriateEffectsVisitor::operator()   dispeleffect.cpp:61
namespace f4m_140c5c810 {
struct Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual int v103();
};

struct Obj {
};

struct Holder {
    Obj* obj;
};

extern float DAT_14372dac0;

float MagicItem_GetCost(Sub* sub, void* target);
float ActiveEffect_GetMagnitude(Obj* obj);
void ActiveEffect_Dispel(Obj* obj, int flag);

struct Ctx {
    Obj* obj;
    void* target;

    int DispelAppropriateEffectsVisitor_op_call(Holder* holder);
};

int Ctx::DispelAppropriateEffectsVisitor_op_call(Holder* holder)
{
    Obj* obj = holder->obj;
    if (obj && obj != this->obj)
    {
        Sub* sub = *(Sub**)((uint8_t*)obj + 0x48);
        if (sub->v103() == 0 || sub->v103() == 0xd)
        {
            Obj* selfObj = this->obj;
            float scale = DAT_14372dac0;
            float dist = MagicItem_GetCost(sub, this->target);
            if (dist > ActiveEffect_GetMagnitude(selfObj) * scale)
                return 1;
            ActiveEffect_Dispel(holder->obj, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140c5c810

// @f4 0x142a95ab0
// `anonymous namespace'::`dynamic initializer for 'dispelRegistrar''   dispeleffect.cpp:42
namespace f4m_142a95ac0 {
extern unsigned char DAT_145a6a280[];

void DispelEffect_Instantiate();
void CheckDispelEffectTarget_f();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_dispelRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a280, 2, DispelEffect_Instantiate, 0, CheckDispelEffectTarget_f);
}
}   // namespace f4m_142a95ac0
