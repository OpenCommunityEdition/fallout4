#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>
#include <math.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include <malloc.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x1410ae0d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410ae0e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410ae0e0

// @f4 0x1410ae120
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410ae130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410ae130

// @f4 0x1410ae170
// CombatUtilities::Init   combatutilities.cpp:130
namespace f4m_1410ae180 {
extern void* DAT_1458d0a90;
extern float fHk2BSScaleSC;
extern float CombatUtilities_fWorldGravity;

struct ScalarSource_180_1410ae180 {
    uint32_t unk00;
    float value;
    float scale;
};

ScalarSource_180_1410ae180* bhkWorld_GetGravity(void* owner);

void CombatUtilities_Init()
{
    void* owner = *(void**)DAT_1458d0a90;
    ScalarSource_180_1410ae180* source = bhkWorld_GetGravity(owner);
    CombatUtilities_fWorldGravity = -(fHk2BSScaleSC * source->scale);
}
}   // namespace f4m_1410ae180

// @f4 0x1410ae820
// CombatUtilities::GetForwardExtent   combatutilities.cpp:247
namespace f4m_1410ae830 {
struct Pair_1410ae830
{
    float a;
    float b;
};

class Object_1410ae830;
float Actor_GetForwardLength(Object_1410ae830* self);

class Object_1410ae830
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual Pair_1410ae830* GetPair(void* out);

    float CombatUtilities_GetForwardExtent();
    float TESObjectREFR_GetScale();

    char pad08[0x1a - 8];
    uint8_t type;       // 0x1a
};

float Object_1410ae830::CombatUtilities_GetForwardExtent()
{
    Object_1410ae830* cast = type == 0x41 ? this : 0;
    if (cast)
        return Actor_GetForwardLength(cast);
    char buffer[16];
    Pair_1410ae830* pair = GetPair(buffer);
    return TESObjectREFR_GetScale() * pair->b;
}
}   // namespace f4m_1410ae830

// @f4 0x1410ae880
// CombatUtilities::GetForwardCollisionExtent   combatutilities.cpp:256
namespace f4m_1410ae890 {
struct Vec_1410ae890 { float x, y, z, w; };
struct Vec2_1410ae890 { float pad; float value; };

struct Data_1410ae890
{
    char pad[0x1c];
    float a;
    char pad2[8];
    float b;
};

struct Inner_1410ae890
{
    char pad[0x220];
    char pad2[0x220];
};

struct Mover_1410ae890
{
    char pad[0x440];
    uint8_t flag;
};

class Form_1410ae890
{
public:
    virtual ~Form_1410ae890() {}
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void v109() {}
    virtual void v110() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void v114() {}
    virtual void v115() {}
    virtual void v116() {}
    virtual void v117() {}
    virtual void v118() {}
    virtual void v119() {}
    virtual void v120() {}
    virtual void v121() {}
    virtual void v122() {}
    virtual void v123() {}
    virtual void v124() {}
    virtual void v125() {}
    virtual void v126() {}
    virtual void v127() {}
    virtual void v128() {}
    virtual void v129() {}
    virtual void v130() {}
    virtual void v131() {}
    virtual void v132() {}
    virtual void v133() {}
    virtual void v134() {}
    virtual void v135() {}
    virtual void v136() {}
    virtual void v137() {}
    virtual void v138() {}
    virtual void v139() {}
    virtual void v140() {}
    virtual void v141() {}
    virtual void v142() {}
    virtual void v143() {}
    virtual void v144() {}
    virtual void v145() {}
    virtual void v146() {}
    virtual Vec2_1410ae890* GetVec(Vec_1410ae890* out);

    char pad[0x18 - 8];
    char pad3[2];
    uint8_t formType;

    float CombatUtilities_GetForwardCollisionExtent();
};

char* Actor_GetCharController(void* actor);
float Actor_GetForwardLength(void* actor);
float TESObjectREFR_GetScale(void* form);

float Form_1410ae890::CombatUtilities_GetForwardCollisionExtent()
{
    Form_1410ae890* actor = formType == 0x41 ? this : 0;
    if (actor) {
        char* mover = Actor_GetCharController(actor);
        if (mover) {
            Data_1410ae890* d;
            if (*(uint8_t*)(mover + 0x440))
                d = (Data_1410ae890*)(mover + 0x220);
            else
                d = (Data_1410ae890*)(mover + 0x1f0);
            return d->b + d->a;
        }
        return Actor_GetForwardLength(actor);
    }
    Vec_1410ae890 tmp;
    Vec2_1410ae890* r = GetVec(&tmp);
    return TESObjectREFR_GetScale(this) * r->value;
}
}   // namespace f4m_1410ae890

// @f4 0x1410ae930
// CombatUtilities::GetAttackerTargetExtents   combatutilities.cpp:278
namespace f4m_1410ae940 {
class Actor;

float Actor_GetForwardLength(const Actor* apActor);

class TESObjectREFR {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual NiPoint3 GetBoundHalfExtents() const;

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t unk1B;

    float GetScale() const;
};

class Actor : public TESObjectREFR {
};

class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

static inline float GetRefExtent(const TESObjectREFR* apRef) {
    if (apRef) {
        const Actor* pActor = (apRef->cFormType == 0x41) ? static_cast<const Actor*>(apRef) : 0;
        if (pActor) {
            return Actor_GetForwardLength(pActor);
        }
        return apRef->GetBoundHalfExtents().y * apRef->GetScale();
    }
    return 0.0f;
}

// src: PC_PDB_2019 0x1410ae940
float CombatUtilities::GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget) {
    float fAttacker = GetRefExtent(apAttacker);
    float fTarget = GetRefExtent(apTarget);
    return fTarget + fAttacker;
}
}   // namespace f4m_1410ae940

// @f4 0x1410aea10
// CombatUtilities::GetAttackerTargetExtents   combatutilities.cpp:289
namespace f4m_1410aea20 {
// src: reasoned
struct Object_1410aea20
{
    float CombatUtilities_GetAttackerTargetExtents(Object_1410aea20* other);
    float Actor_GetForwardLength();
};

// The object's value plus the other's (0 when there is no other).
float Object_1410aea20::CombatUtilities_GetAttackerTargetExtents(Object_1410aea20* other)
{
    float extra = other ? other->Actor_GetForwardLength() : 0.0f;
    return Actor_GetForwardLength() + extra;
}
}   // namespace f4m_1410aea20

// @f4 0x1410aea50
// CombatUtilities::GetAttackerTargetCollisionExtents   combatutilities.cpp:298
namespace f4m_1410aea60 {
extern "C" float CombatUtilities_GetForwardCollisionExtent(void* self);

extern "C" float CombatUtilities_GetAttackerTargetCollisionExtents(void* a, void* b)
{
    float xmm7;
    if (a != nullptr) {
        xmm7 = CombatUtilities_GetForwardCollisionExtent(a);
    } else {
        xmm7 = 0.0f;
    }
    float xmm6 = 0.0f;
    if (b != nullptr) {
        xmm6 = CombatUtilities_GetForwardCollisionExtent(b);
    }
    return xmm6 + xmm7;
}
}   // namespace f4m_1410aea60

// @f4 0x1410aed10
// CombatUtilities::GetTargetAttackOffset   combatutilities.cpp:1129
namespace f4m_1410aed20 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float x;
    float y;
    float z;

    __forceinline NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

class TESObjectREFR {
public:
    uint8_t pad00[0xd0];
    NiPoint3 pos;
};

enum ACTOR_LOS_LOCATION { kDefault = 0 };

class CombatUtilities {
public:
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* target, ACTOR_LOS_LOCATION loc);
};

extern "C" NiPoint3* CombatUtilities_GetTargetAttackOffset(NiPoint3* out, TESObjectREFR* target, ACTOR_LOS_LOCATION loc) {
    *out = CombatUtilities::GetTargetAttackLocation(target, loc) - target->pos;
    return out;
}
}   // namespace f4m_1410aed20

// @f4 0x1410aed80
// CombatUtilities::GetTargetAttackLocation   combatutilities.cpp:1138
namespace f4m_1410aed90 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

// Four-lane point kept in an SSE register.
struct NiPoint3A {
    union {
        __m128 v;
        struct {
            float x, y, z;
        };
    };

    NiPoint3A() {}

    NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }

    NiPoint3A operator+(const NiPoint3A& other) const
    {
        NiPoint3A result;
        result.v = _mm_add_ps(v, other.v);
        return result;
    }
};

struct PositionedForm;

// Virtual table of the form: bounds corners at slots 147/148, own position lookup at slot 275.
struct PositionedFormVtbl {
    void* slots0[147];
    const NiPoint3* (*GetBoundLow)(PositionedForm* self, NiPoint3* out);   // 498
    const NiPoint3* (*GetBoundHigh)(PositionedForm* self, NiPoint3* out);   // 4a0
    void* slots149[126];
    const NiPoint3* (*GetLookupPosition)(PositionedForm* self, NiPoint3* out, int mode);   // 898
};

// Reference whose form type 0x41 carries its own position lookup.
struct PositionedForm {
    PositionedFormVtbl* vtbl;
    char pad08[0x12];
    unsigned char formType;
    char pad1B[0xb5];
    NiPoint3A position;
};

// Returns the centre of a form: type 0x41 asks the form itself (mode 3 when none is given),
// others take the middle of their bounds plus their position.
// src: reasoned name (FUN_ placeholder until the owning class is known)
NiPoint3 CombatUtilities_GetTargetAttackLocation(PositionedForm* form, int mode)
{
    PositionedForm* typed = form->formType == 0x41 ? form : 0;
    if (typed) {
        NiPoint3 scratch;
        const NiPoint3& found = *typed->vtbl->GetLookupPosition(typed, &scratch, mode ? mode : 3);
        return NiPoint3(found.x, found.y, found.z);
    }
    NiPoint3A centre;
    {
        NiPoint3 lowScratch;
        NiPoint3 highScratch;
        centre = (*form->vtbl->GetBoundHigh(form, &highScratch) + *form->vtbl->GetBoundLow(form, &lowScratch)) * 0.5f;
    }
    NiPoint3A sum = form->position + centre;
    return NiPoint3(sum.x, sum.y, sum.z);
}
}   // namespace f4m_1410aed90

// @f4 0x1410aeec0
// CombatUtilities::GetAngleToProjectedTarget   combatutilities.cpp:1177
namespace f4m_1410aeed0 {
// src: Coordinates of the zero vector returned when there is no target.
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

enum ACTOR_LOS_LOCATION : int; // src: PC_PDB_2019 0x1410aeed0

// src: PC_PDB_2019 0x14040c4f0
// The preceding virtual declarations preserve the position of GetLinearVelocity.
class TESObjectREFR {
public:
    virtual void UnmappedVirtual000();
    virtual void UnmappedVirtual001();
    virtual void UnmappedVirtual002();
    virtual void UnmappedVirtual003();
    virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006();
    virtual void UnmappedVirtual007();
    virtual void UnmappedVirtual008();
    virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011();
    virtual void UnmappedVirtual012();
    virtual void UnmappedVirtual013();
    virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016();
    virtual void UnmappedVirtual017();
    virtual void UnmappedVirtual018();
    virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021();
    virtual void UnmappedVirtual022();
    virtual void UnmappedVirtual023();
    virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026();
    virtual void UnmappedVirtual027();
    virtual void UnmappedVirtual028();
    virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031();
    virtual void UnmappedVirtual032();
    virtual void UnmappedVirtual033();
    virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036();
    virtual void UnmappedVirtual037();
    virtual void UnmappedVirtual038();
    virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041();
    virtual void UnmappedVirtual042();
    virtual void UnmappedVirtual043();
    virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046();
    virtual void UnmappedVirtual047();
    virtual void UnmappedVirtual048();
    virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051();
    virtual void UnmappedVirtual052();
    virtual void UnmappedVirtual053();
    virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056();
    virtual void UnmappedVirtual057();
    virtual void UnmappedVirtual058();
    virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061();
    virtual void UnmappedVirtual062();
    virtual void UnmappedVirtual063();
    virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066();
    virtual void UnmappedVirtual067();
    virtual void UnmappedVirtual068();
    virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071();
    virtual void UnmappedVirtual072();
    virtual void UnmappedVirtual073();
    virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076();
    virtual void UnmappedVirtual077();
    virtual void UnmappedVirtual078();
    virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081();
    virtual void UnmappedVirtual082();
    virtual void UnmappedVirtual083();
    virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086();
    virtual void UnmappedVirtual087();
    virtual void UnmappedVirtual088();
    virtual void UnmappedVirtual089();
    virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091();
    virtual void UnmappedVirtual092();
    virtual void UnmappedVirtual093();
    virtual void UnmappedVirtual094();
    virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096();
    virtual void UnmappedVirtual097();
    virtual void UnmappedVirtual098();
    virtual void UnmappedVirtual099();
    virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101();
    virtual void UnmappedVirtual102();
    virtual void UnmappedVirtual103();
    virtual void UnmappedVirtual104();
    virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106();
    virtual void UnmappedVirtual107();
    virtual void UnmappedVirtual108();
    virtual void UnmappedVirtual109();
    virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111();
    virtual void UnmappedVirtual112();
    virtual void UnmappedVirtual113();
    virtual void UnmappedVirtual114();
    virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116();
    virtual void UnmappedVirtual117();
    virtual void UnmappedVirtual118();
    virtual void UnmappedVirtual119();
    virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121();
    virtual void UnmappedVirtual122();
    virtual void UnmappedVirtual123();
    virtual void UnmappedVirtual124();
    virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126();
    virtual void UnmappedVirtual127();
    virtual void UnmappedVirtual128();
    virtual void UnmappedVirtual129();
    virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131();
    virtual void UnmappedVirtual132();
    virtual void UnmappedVirtual133();
    virtual void UnmappedVirtual134();
    virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136();
    virtual void UnmappedVirtual137();
    virtual void UnmappedVirtual138();
    virtual void UnmappedVirtual139();
    virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141();
    virtual void UnmappedVirtual142();
    virtual void UnmappedVirtual143();
    virtual void UnmappedVirtual144();
    virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146();
    virtual void UnmappedVirtual147();
    virtual void UnmappedVirtual148();
    virtual void UnmappedVirtual149();
    virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151();
    virtual void UnmappedVirtual152();
    virtual void UnmappedVirtual153();
    virtual void UnmappedVirtual154();
    virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156();
    virtual void UnmappedVirtual157();
    virtual void UnmappedVirtual158();
    virtual void UnmappedVirtual159();
    virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161();
    virtual void UnmappedVirtual162();
    virtual void UnmappedVirtual163();
    virtual void UnmappedVirtual164();
    virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166();
    virtual void UnmappedVirtual167();
    virtual void UnmappedVirtual168();
    virtual void UnmappedVirtual169();
    virtual void UnmappedVirtual170();
    virtual void UnmappedVirtual171();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
};

// The vector return storage and argument copies are passed indirectly.
void CombatUtilities_GetTargetAttackLocation(NiPoint3& result, TESObjectREFR* target, ACTOR_LOS_LOCATION location);
void CombatUtilities_GetProjectedPointForTarget(NiPoint3& result, NiPoint3& startCopy, NiPoint3& targetCopy, NiPoint3& velocityCopy,
    float speed, float gravity, bool useHighArc);
void CombatUtilities_GetAngleToProjectedPoint(NiPoint3& result, NiPoint3& startCopy, NiPoint3& projectedCopy);

// src: PC_PDB_2019 0x1410aeed0
// Q14: Reuse the attack-location and projection storage after copying their coordinates.
NiPoint3* CombatUtilities_GetAngleToProjectedTarget(NiPoint3* result, const NiPoint3& startLocation, TESObjectREFR* target,
    float speed, float gravity, ACTOR_LOS_LOCATION location)
{
    if (!target) {
        result->x = NiPoint3_ZERO;
        result->y = DAT_145c08da4;
        result->z = DAT_145c08da8;
        return result;
    }

    // The caller-owned argument copies are aligned for indirect passing.
    struct ProjectionScratch {
        __declspec(align(16)) NiPoint3 velocity;
        __declspec(align(16)) NiPoint3 startCopy;
        __declspec(align(16)) NiPoint3 velocityCopy;
        __declspec(align(16)) NiPoint3 targetCopy;
        __declspec(align(16)) NiPoint3 projected;
    } scratch;

    target->GetLinearVelocity(scratch.velocity);
    CombatUtilities_GetTargetAttackLocation(scratch.startCopy, target, location);
    scratch.velocityCopy.x = scratch.velocity.x;
    scratch.velocityCopy.y = scratch.velocity.y;
    scratch.velocityCopy.z = scratch.velocity.z;

    scratch.targetCopy.x = scratch.startCopy.x;
    scratch.targetCopy.y = scratch.startCopy.y;
    scratch.targetCopy.z = scratch.startCopy.z;

    scratch.startCopy.x = startLocation.x;
    scratch.startCopy.y = startLocation.y;
    scratch.startCopy.z = startLocation.z;

    const float startZ = startLocation.z;
    const float startY = startLocation.y;
    const float startX = startLocation.x;
    CombatUtilities_GetProjectedPointForTarget(scratch.projected, scratch.startCopy, scratch.targetCopy, scratch.velocityCopy, speed, gravity, false);

    scratch.targetCopy.x = scratch.projected.x;
    scratch.targetCopy.y = scratch.projected.y;
    scratch.targetCopy.z = scratch.projected.z;
    scratch.projected.x = startX;
    scratch.projected.y = startY;
    scratch.projected.z = startZ;
    CombatUtilities_GetAngleToProjectedPoint(*result, scratch.projected, scratch.targetCopy);
    return result;
}
}   // namespace f4m_1410aeed0

// @f4 0x1410af200
// CombatUtilities::GetProjectedPointForTarget   combatutilities.cpp:1234
namespace f4m_1410af210 {
struct Object;
struct TESObjectREFR;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172(void*);
};

struct TESObjectREFR
{
    float m0;
    float m4;
    float m8;
};

struct StackObj60
{
    float m0;
    float m4;
    float m8;
};

struct StackObj40
{
    float m0;
    float m4;
    float m8;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
};

extern "C" void CombatUtilities_GetTargetAttackLocation(void*, void*, int, float);
extern "C" void CombatUtilities_GetProjectedPointForTarget(void*, void*, void*, void*, float, float, unsigned char);

void* CombatUtilities_GetProjectedPointForTarget_2(void* aStartLocation, TESObjectREFR* apTarget, Object* afProjectileSpeed, float afProjectileGravity, float aeLOSLocation, int abHighArc, unsigned char apArg7)
{
    StackObj50 targetLoc;
    StackObj40 targetVelocity;
    StackObj60 tmp3;
    CombatUtilities_GetTargetAttackLocation(&targetLoc, afProjectileSpeed, abHighArc, afProjectileGravity);
    afProjectileSpeed->vf172(&targetVelocity);
    (&tmp3.m0)[0] = targetVelocity.m0;
    (&tmp3.m4)[0] = targetVelocity.m4;
    (&tmp3.m8)[0] = targetVelocity.m8;
    (&targetVelocity.m0)[0] = targetLoc.m0;
    (&targetVelocity.m4)[0] = targetLoc.m4;
    (&targetVelocity.m8)[0] = targetLoc.m8;
    (&targetLoc.m0)[0] = apTarget->m0;
    (&targetLoc.m4)[0] = apTarget->m4;
    (&targetLoc.m8)[0] = apTarget->m8;
    CombatUtilities_GetProjectedPointForTarget(aStartLocation, &targetLoc, &targetVelocity, &tmp3, afProjectileGravity, aeLOSLocation, apArg7);
    return aStartLocation;
}
}   // namespace f4m_1410af210

// @f4 0x1410afb50
// CombatUtilities::ComputeProjectileTime   combatutilities.cpp:973
namespace f4m_1410afb60 {
extern "C" float cosf_f(float x);

extern "C" float CombatUtilities_ComputeProjectileTime(float a, float b, float c)
{
    float denom = cosf_f(b) * c;
    return a / denom;
}
}   // namespace f4m_1410afb60

// @f4 0x1410afb90
// CombatUtilities::ComputeProjectileTime   combatutilities.cpp:983
namespace f4m_1410afba0 {
// A 3D point.  src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

struct MovementController;

struct MovingActor {
    void CombatUtilities_ComputeProjectileTime_2(const NiPoint3& target, bool immediate);

    uint8_t unk00[0xd0];
    NiPoint3 position;
};

MovementController* Projectile_GetProjectileBase(MovingActor* actor);
float Projectile_GetSpeed(MovingActor* actor);
void CombatUtilities_ComputeProjectileTime_3(MovementController* controller, const NiPoint3& from, const NiPoint3& to, bool immediate, float speed);

// Moves the actor from its position toward target at its current speed.
void MovingActor::CombatUtilities_ComputeProjectileTime_2(const NiPoint3& target, bool immediate) {
    MovementController* controller = Projectile_GetProjectileBase(this);
    NiPoint3 to = target;
    NiPoint3 from = position;
    CombatUtilities_ComputeProjectileTime_3(controller, from, to, immediate, Projectile_GetSpeed(this));
}
}   // namespace f4m_1410afba0

// @f4 0x1410afe50
// CombatUtilities::CalculateProjectileTrajectory   combatutilities.cpp:1044
namespace f4m_1410afe60 {
struct NiPoint3_1410afe60 {
	float x, y, z;
};

class Projectile_1410afe60 {
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void Unk5D();
	virtual void Unk5E();
	virtual void Unk5F();
	virtual void Unk60();
	virtual void Unk61();
	virtual void Unk62();
	virtual void Unk63();
	virtual void Unk64();
	virtual void Unk65();
	virtual void Unk66();
	virtual void Unk67();
	virtual void Unk68();
	virtual void Unk69();
	virtual void Unk6A();
	virtual void Unk6B();
	virtual void Unk6C();
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void Unk71();
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void Unk75();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual void Unk7B();
	virtual void Unk7C();
	virtual void Unk7D();
	virtual void Unk7E();
	virtual void Unk7F();
	virtual void Unk80();
	virtual void Unk81();
	virtual void Unk82();
	virtual void Unk83();
	virtual void Unk84();
	virtual void Unk85();
	virtual void Unk86();
	virtual void Unk87();
	virtual void Unk88();
	virtual void Unk89();
	virtual void Unk8A();
	virtual void Unk8B();
	virtual void Unk8C();
	virtual void Unk8D();
	virtual void Unk8E();
	virtual void Unk8F();
	virtual void Unk90();
	virtual void Unk91();
	virtual void Unk92();
	virtual void Unk93();
	virtual void Unk94();
	virtual void Unk95();
	virtual void Unk96();
	virtual void Unk97();
	virtual void Unk98();
	virtual void Unk99();
	virtual void Unk9A();
	virtual void Unk9B();
	virtual void Unk9C();
	virtual void Unk9D();
	virtual void Unk9E();
	virtual void Unk9F();
	virtual void UnkA0();
	virtual void UnkA1();
	virtual void UnkA2();
	virtual void UnkA3();
	virtual void UnkA4();
	virtual void UnkA5();
	virtual void UnkA6();
	virtual void UnkA7();
	virtual void UnkA8();
	virtual void UnkA9();
	virtual void UnkAA();
	virtual void UnkAB();
	virtual NiPoint3_1410afe60 GetVelocity() const;
	virtual void UnkAD();
	virtual void UnkAE();
	virtual void UnkAF();
	virtual void UnkB0();
	virtual void UnkB1();
	virtual void UnkB2();
	virtual void UnkB3();
	virtual void UnkB4();
	virtual void UnkB5();
	virtual void UnkB6();
	virtual void UnkB7();
	virtual void UnkB8();
	virtual void UnkB9();
	virtual void UnkBA();
	virtual void UnkBB();
	virtual void UnkBC();
	virtual void UnkBD();
	virtual void UnkBE();
	virtual void UnkBF();
	virtual void UnkC0();
	virtual void UnkC1();
	virtual void UnkC2();
	virtual void UnkC3();
	virtual void UnkC4();
	virtual void UnkC5();
	virtual void UnkC6();
	virtual void UnkC7();
	virtual void UnkC8();
	virtual void UnkC9();
	virtual void UnkCA();
	virtual void UnkCB();
	virtual void UnkCC();
	virtual void UnkCD();
	virtual void UnkCE();
	virtual void UnkCF();
	virtual void UnkD0();
	virtual void UnkD1();
	virtual void UnkD2();
	virtual void UnkD3();
	virtual void UnkD4();
	virtual void UnkD5();
	virtual void UnkD6();
	virtual void UnkD7();
	virtual void UnkD8();
	virtual float GetGravity() const;
	char pad0[0xd0 - sizeof(void*)];
	NiPoint3_1410afe60 position;
};

extern float CombatUtilities_fWorldGravity;

// addr: 0x1410afe60
// src: reasoned from PC_PDB_2019 0x1410afe60, CombatUtilities CalculateProjectileTrajectory
void CombatUtilities_CalculateProjectileTrajectory(const Projectile_1410afe60& arProjectile, float afTime, NiPoint3_1410afe60& arTrajectoryLocation)
{
	NiPoint3_1410afe60 projectileVelocity = arProjectile.GetVelocity();
	float fGravity = arProjectile.GetGravity();

	float fZ = projectileVelocity.z * afTime + arProjectile.position.z;
	float fY = projectileVelocity.y * afTime + arProjectile.position.y;
	float fX = projectileVelocity.x * afTime + arProjectile.position.x;
	NiPoint3_1410afe60 location;
	location.x = fX;
	location.y = fY;
	location.z = fZ;
	arTrajectoryLocation = location;

	float fDrop = 0.0f;
	if (fGravity > 0.0f) {
		fGravity = fGravity * 0.5f * CombatUtilities_fWorldGravity;
		float fDeltaX = arProjectile.position.x - location.x;
		float fDeltaY = arProjectile.position.y - location.y;
		fDrop = (fDeltaX * fDeltaX + fDeltaY * fDeltaY) * fGravity / (projectileVelocity.x * projectileVelocity.x + projectileVelocity.y * projectileVelocity.y);
	}
	arTrajectoryLocation.z = location.z - fDrop;
}
}   // namespace f4m_1410afe60

// @f4 0x1410b0000
// CombatUtilities::CalculateProjectileTrajectory   combatutilities.cpp:1069
namespace f4m_1410b0010 {
// Stand-in vector used by the movement code.
struct Vec3 { float x, y, z; };

// The host class has a large vtable; the two calls used here live at vtable slots 172 and 217.
class Host {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void slot172(Vec3* out);   // 0x560
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual void slot190();
    virtual void slot191();
    virtual void slot192();
    virtual void slot193();
    virtual void slot194();
    virtual void slot195();
    virtual void slot196();
    virtual void slot197();
    virtual void slot198();
    virtual void slot199();
    virtual void slot200();
    virtual void slot201();
    virtual void slot202();
    virtual void slot203();
    virtual void slot204();
    virtual void slot205();
    virtual void slot206();
    virtual void slot207();
    virtual void slot208();
    virtual void slot209();
    virtual void slot210();
    virtual void slot211();
    virtual void slot212();
    virtual void slot213();
    virtual void slot214();
    virtual void slot215();
    virtual void slot216();
    virtual float slot217();           // 0x6c8
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    Vec3 position;  // 0xd0

    void CombatUtilities_CalculateProjectileTrajectory_2(Vec3* dir, float factor, Vec3* out);
};

bool CombatUtilities_CalculateProjectileTrajectory_3(const Vec3* from, const Vec3* to, float scale, const Vec3* dir, float angle, Vec3* result);

void Host::CombatUtilities_CalculateProjectileTrajectory_2(Vec3* dir, float factor, Vec3* out) {
    Vec3 local;
    slot172(&local);
    float scale = slot217();
    CombatUtilities_CalculateProjectileTrajectory_3(&position, &local, scale, dir, factor, out);
}
}   // namespace f4m_1410b0010

// @f4 0x1410b0080
// CombatUtilities::CalculateProjectileTrajectory   combatutilities.cpp:1084
namespace f4m_1410b0090 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  Point &operator=(const Point &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  Point operator+(const Point &v) const {
    return Point(x + v.x, y + v.y, z + v.z);
  }
  Point operator-(const Point &v) const {
    return Point(x - v.x, y - v.y, z - v.z);
  }
  Point operator*(float scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  float squaredLength() const {
    Point squared(x * x, y * y, z * z);
    return squared.x + squared.y + squared.z;
  }
  float dot(const Point &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct Segment {
  Point origin, direction;
  float lengthSquared;
  Segment(const Point &start, const Point &end)
      : origin(start), direction(end - start),
        lengthSquared(direction.squaredLength()) {}
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
extern float DAT_145c08da8;
extern float CombatUtilities_fWorldGravity;

struct Plane {
  unsigned short flags;
  unsigned char group, options;
  Point normal;
  float constant;
  Point origin;
  Plane() : flags(0), group(CombatMathUtilities_ShapeT_uiShapeType), options(0) {}
};

extern bool CombatMathUtilities_CalculateIntersection(const Segment &, const Plane &, float &, float &);

bool CombatUtilities_CalculateProjectileTrajectory_3(const Point &start, const Point &velocity,
                   float gravityScale, const Point &planeOrigin, float heading,
                   Point &result) {
  Segment segment(start, start + velocity);
  Plane plane;
  plane.normal.z = DAT_145c08da8;
  plane.normal.x = sinf(heading);
  plane.normal.y = cosf(heading);
  plane.constant = planeOrigin.dot(plane.normal);
  plane.origin = planeOrigin;
  float enter = 0.0f, leave = 0.0f;
  if (CombatMathUtilities_CalculateIntersection(segment, plane, enter, leave)) {
    float t = leave >= FLT_MAX ? enter : leave;
    Point hit = segment.origin + segment.direction * t;
    result = hit;
    float drop = 0.0f;
    if (gravityScale > 0) {
      float dx = start.x - hit.x, dy = start.y - hit.y;
      float distanceSquared = dx * dx + dy * dy;
      float speedSquared = velocity.x * velocity.x + velocity.y * velocity.y;
      drop = (0.5f * gravityScale * CombatUtilities_fWorldGravity) * distanceSquared /
             speedSquared;

    }
    result.z -= (gravityScale > 0.0f ? drop : 0.0f);
    return true;
  }
  return false;
}
}   // namespace f4m_1410b0090

// @f4 0x1410b04c0
// CombatUtilities::IsTargetWithinStrikeAngle   combatutilities.cpp:409
namespace f4m_1410b04d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object2
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* Actor_GetActorRotation(void*, void*, void*);
void* CombatUtilities_IsTargetWithinStrikeAngle(void*, void*, void*, void*, void*, void*, float, void*, unsigned char);

void CombatUtilities_IsTargetWithinStrikeAngle_2(Object2* apArg1, Object* apArg2, void* apArg3, float apArg4, void* apArg5, unsigned char apArg6)
{
    unsigned char tmp[16];
    CombatUtilities_IsTargetWithinStrikeAngle(apArg1, apArg2, &apArg1->md0, (Actor_GetActorRotation(apArg1, tmp, apArg3)), &apArg2->md0, apArg3, apArg4, apArg5, apArg6);
}
}   // namespace f4m_1410b04d0

// @f4 0x1410b1670
// CombatUtilities::GetMovementCollisionLayers   combatutilities.cpp:734
namespace f4m_1410b1680 {
struct Type_1458e0ad8;

struct Type_1458e0ad8
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type_1458e0ad8* DAT_1458e0ad8;

unsigned __int64 CombatUtilities_GetMovementCollisionLayers()
{

	return DAT_1458e0ad8->u290 & 0xfffffffffe2faecf;
}
}   // namespace f4m_1410b1680

// @f4 0x1410b1690
// CombatUtilities::CalculateMovementLOS   combatutilities.cpp:747
namespace f4m_1410b16a0 {
struct Type_1458e0ad8;

struct Type_1458e0ad8
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type_1458e0ad8* DAT_1458e0ad8;
void CalculateLOSInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void CombatUtilities_CalculateMovementLOS(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	CalculateLOSInternal(auiArg0, auiArg1, auiArg2, DAT_1458e0ad8->u290 & 0xfffffffffe2faecf, auiArg3, auiArg4, auiArg5);
}
}   // namespace f4m_1410b16a0

// @f4 0x1410b16e0
// CombatUtilities::CalculateMovementLOS   combatutilities.cpp:761
namespace f4m_1410b16f0 {
// Line-of-sight style query: runs the pick CalculateLOSInternal with the global collision filter (minus a fixed set of
// layers) and reports success when it hits nothing in the way or when what it hit is the target itself.

struct CollisionSettings
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t filterMask;  // 290
};

extern CollisionSettings* DAT_1458e0ad8;

struct PickQuery
{
	bool CalculateLOSInternal(void* a_from, void* a_to, uint64_t a_filter, void* a_extra, void** a_hit, void* a_options);
	bool CombatUtilities_CalculateMovementLOS_2(void* a_target, void* a_from, void* a_to, void* a_extra, void** a_hit, void* a_options);
};

bool PickQuery::CombatUtilities_CalculateMovementLOS_2(void* a_target, void* a_from, void* a_to, void* a_extra, void** a_hit, void* a_options)
{
	void* hit = 0;
	return CalculateLOSInternal(a_from, a_to, DAT_1458e0ad8->filterMask & ~0x1D05130ull, a_extra, a_hit ? a_hit : &hit,
	                     a_options) ||
	       (a_hit ? *a_hit == a_target : hit == a_target);
}
}   // namespace f4m_1410b16f0

// @f4 0x1410b17a0
// CombatUtilities::CalculateObstacleLOS   combatutilities.cpp:778
namespace f4m_1410b17b0 {
struct Type_1458e0ad8;

struct Type_1458e0ad8
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type_1458e0ad8* DAT_1458e0ad8;
void CalculateLOSInternal(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void CombatUtilities_CalculateObstacleLOS(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	CalculateLOSInternal(0, auiArg0, auiArg1, DAT_1458e0ad8->u290 & 0xffffffffbe2faecf, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1410b17b0

// @f4 0x1410b1ce0
// CombatUtilities::CheckLOS   combatutilities.cpp:850
namespace f4m_1410b1cf0 {
// src: PC_PDB_2019 0x1410b1cf0
extern float AITimer_fTimer; // current AI time

struct AITimeStamp_1410b1cf0
{
    float fTime;
};

static inline float GetElapsed_1410b1cf0(AITimeStamp_1410b1cf0 aTime) { return AITimer_fTimer - aTime.fTime; }

class DetectionState
{
public:
    virtual ~DetectionState();
    virtual void DeleteThis();
    long m_uiRefCount;
    char pad0c[0x3c];
    AITimeStamp_1410b1cf0 kLOSTime; // +0x48
    char pad4c[4];
    unsigned int uiFlags;           // +0x50
    bool GetLOS() const { return (uiFlags >> 3) & 1; }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class Actor : public TESObjectREFR
{
public:
    DetectionState* GetDetectionState(Actor* apTarget);
};

class CombatUtilities
{
public:
    static bool CalculateLOS(Actor* apActor, TESObjectREFR* apTarget, const NiPoint3& arFrom, const NiPoint3& arTo, int aiLOSFlags) throw();
    static bool CheckLOS(Actor& arActor, Actor& arTarget);
};

bool CombatUtilities::CheckLOS(Actor& arActor, Actor& arTarget)
{
    bool bLOS;
    DetectionState* pState = arActor.GetDetectionState(&arTarget);
    NiPointer<DetectionState> spState = pState;
    if (!pState || GetElapsed_1410b1cf0(pState->kLOSTime) >= 2.0f)
        bLOS = CalculateLOS(&arActor, &arTarget, arActor.data.Location, arTarget.data.Location, -1);
    else
        bLOS = pState->GetLOS();
    return bLOS;
}
}   // namespace f4m_1410b1cf0

// @f4 0x1410b1e60
// CombatUtilities::IsActorUsingMelee   combatutilities.cpp:1338
namespace f4m_1410b1e70 {
struct FoundFlag {
    bool* found;
};

struct FoundVisitor {
    FoundFlag* flag;
};

struct FormList;
void AIProcess_ForEachEquippedItem(FormList* list, uint8_t formType, FoundVisitor* visitor);

struct Owner {
    bool CombatUtilities_IsActorUsingUnarmed();
    bool CombatUtilities_IsActorUsingMelee();

    uint8_t unk000[0x300];
    FormList* list;
};

// Returns whether a matching entry exists.
bool Owner::CombatUtilities_IsActorUsingMelee() {
    bool found = false;
    if (list) {
    FoundFlag flag;
    flag.found = &found;
    FoundVisitor visitor;
    visitor.flag = &flag;
    AIProcess_ForEachEquippedItem(list, 0x2b, &visitor);
    if (found) {
        return found;
    }
    return CombatUtilities_IsActorUsingUnarmed() ? true : found;
    }
    return false;
}
}   // namespace f4m_1410b1e70

// @f4 0x1410b2070
// CombatUtilities::IsActorUsingRanged   combatutilities.cpp:1407
namespace f4m_1410b2080 {
extern "C" void AIProcess_ForEachEquippedItem_2(void* self, uint8_t flag, void* out);

extern "C" uint8_t CombatUtilities_IsActorUsingRanged(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    uint8_t result = 0;
    if (obj != nullptr) {
        void* inner = &result;
        void* outer = &inner;
        AIProcess_ForEachEquippedItem_2(obj, 0x2B, &outer);
        return result;
    }
    return 0;
}
}   // namespace f4m_1410b2080

// @f4 0x1410b20c0
// CombatUtilities::IsActorFightingTarget   combatutilities.cpp:1423
namespace f4m_1410b20d0 {
struct Actor;
struct DetectionProcess;
struct Reference;
struct PlayerTargeting;

struct Position
{
    float x;
    float y;
    float z;
};

struct ReferenceHandle
{
    uint32_t value;

    explicit ReferenceHandle(uint32_t id) : value(id) {}
};

struct Reference
{
    uint8_t referenceHeader[0xd0];
    Position position;

    ReferenceHandle Actor_GetActorHandle();
};

struct ActorDispatch
{
    void* actorOperations[0x790 / sizeof(void*)];
    PlayerTargeting* (*GetTargeting)(Actor* actor);
};

struct Actor
{
    const ActorDispatch* dispatch;
    uint8_t actorHeader[0x320];
    DetectionProcess* process;
    uint8_t processState[0x50];
    uint32_t targetHandle;

    bool CombatUtilities_IsActorFightingTarget(Reference* target);
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern float DEG_60_f;
bool CombatGroup_IsTarget(PlayerTargeting* targeting, Reference* target);
bool Actor_IsPointInAimCone(Actor* actor, const Position* position, float range);
bool CombatController_IsFighting(DetectionProcess* process);

bool Actor::CombatUtilities_IsActorFightingTarget(Reference* target)
{
    bool found = false;
    if (this == TESObjectREFR_pPlayerRefr)
    {
        PlayerTargeting* targeting = dispatch->GetTargeting(this);
        if (targeting && CombatGroup_IsTarget(targeting, target) &&
            Actor_IsPointInAimCone(this, &target->position, DEG_60_f))
        {
            found = true;
        }
    }
    else if (process && CombatController_IsFighting(process))
    {
        uint32_t selectedHandle = targetHandle;
        if (selectedHandle == target->Actor_GetActorHandle().value)
            found = true;
    }
    return found;
}
}   // namespace f4m_1410b20d0

// @f4 0x1410b21a0
// CombatUtilities::IsActorEngagingTarget   combatutilities.cpp:1449
namespace f4m_1410b21b0 {
struct Inner_1410b21b0
{
    char pad00[0x48];
    void* handle;           // 0x48
};

struct Object_1410b21b0
{
    char pad00[0x328];
    Inner_1410b21b0* inner; // 0x328
};

bool CombatUtilities_IsActorFightingTarget(Object_1410b21b0* self, void* arg);
bool Actor_Request360LOS(Object_1410b21b0* self, void* arg, int mode);
bool CombatState_CheckTargetEngaged(void* handle);
extern Object_1410b21b0* TESObjectREFR_pPlayerRefr;

bool CombatUtilities_IsActorEngagingTarget(Object_1410b21b0* self, void* arg)
{
    bool result = false;
    if (CombatUtilities_IsActorFightingTarget(self, arg))
    {
        if (self != TESObjectREFR_pPlayerRefr || !Actor_Request360LOS(self, arg, 2))
        {
            if (self->inner)
            {
                if (CombatState_CheckTargetEngaged(self->inner->handle))
                    result = true;
            }
        }
        else
            result = true;
    }
    return result;
}
}   // namespace f4m_1410b21b0

// @f4 0x1410b2250
// CombatUtilities::IsActorThreateningTarget   combatutilities.cpp:1470
namespace f4m_1410b2260 {
extern const float DEG_180_f;
extern float DAT_14371ce68;
extern float AITimer_fTimer;
extern float DAT_14371ce38;

struct AITimeStamp {
    float fTimeStamp;

    float GetTimeSince() const {
        return AITimer_fTimer - fTimeStamp;
    }
};

class DetectionState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    AITimeStamp lastSeenTime;

    AITimeStamp GetLastSeenTime() const {
        return lastSeenTime;
    }
};

class Actor;

class CombatGroup {
public:
    bool IsTarget(Actor* apActor) const;
};

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_VERY_LOW = 1
};

class TESObjectREFR {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual CombatGroup* GetCombatGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 position;
};

class Actor : public TESObjectREFR {
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afAngle) const;
    DetectionState* RequestDetectionState(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

class CombatUtilities {
public:
    static bool IsInAttackRange(Actor* apActor, TESObjectREFR* apTarget, float afRangeMultiplier);
    static bool IsActorThreateningTarget(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x1410b2260
bool CombatUtilities::IsActorThreateningTarget(Actor* apActor, Actor* apTarget) {
    bool result = false;
    CombatGroup* group = apActor->GetCombatGroup();
    if (group && group->IsTarget(apTarget)) {
        if (apActor->IsPointInAimCone(apTarget->position, DEG_180_f)) {
            if (IsInAttackRange(apActor, apTarget, DAT_14371ce68)) {
                DetectionState* state = apActor->RequestDetectionState(apTarget, DETECTION_PRIORITY_VERY_LOW);
                if (state && state->GetLastSeenTime().GetTimeSince() < DAT_14371ce38) {
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1410b2260

// @f4 0x1410b2340
// CombatUtilities::CanActorExistInTargetSpace   combatutilities.cpp:1495
namespace f4m_1410b2350 {
extern "C" void* TESObjectREFR_GetWorldLocation(void* self, void* out);
extern "C" bool TESObjectREFR_GetRefPersists(void* self);
extern "C" bool BGSWorldLocation_IsLocationLoaded(void* self);

extern "C" bool CombatUtilities_CanActorExistInTargetSpace(void* self, void* arg)
{
    uint8_t buf[0x20];
    void* result = TESObjectREFR_GetWorldLocation(arg, buf);
    if (TESObjectREFR_GetRefPersists(self)) {
        return true;
    }
    return BGSWorldLocation_IsLocationLoaded(result) != 0;
}
}   // namespace f4m_1410b2350

// @f4 0x1410b23a0
// CombatUtilities::CanActorExistInSpace   combatutilities.cpp:1504
namespace f4m_1410b23b0 {
uint8_t BGSWorldLocation_IsLocationLoaded(void*);
uint8_t TESObjectREFR_GetRefPersists();

bool CombatUtilities_CanActorExistInSpace(void*, void* object)
{
    if (TESObjectREFR_GetRefPersists() != 0) {
        return true;
    }
    return BGSWorldLocation_IsLocationLoaded(object) != 0;
}
}   // namespace f4m_1410b23b0

// @f4 0x1410b23e0
// CombatUtilities::IsDangerousExplosion   combatutilities.cpp:1519
namespace f4m_1410b23f0 {
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage;
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius;

class BGSExplosion
{
public:
    char beforeDamage[0x120];
    float damage;
    float innerRadius;
    float outerRadius;
};

class CombatFormulas
{
public:
    static float CalcExplosionDamageDistance(float innerRadius, float outerRadius,
                                             float damage, float minimumDamage);
};

class CombatUtilities
{
public:
    static bool IsDangerousExplosion(BGSExplosion* explosion);
};

// src: PC_PDB_2019 0x1410b23f0
bool CombatUtilities::IsDangerousExplosion(BGSExplosion* explosion)
{
    if (!explosion)
        return false;

    const float damage = explosion->damage;
    const float minimumDamage = fDangerousProjectileExplosionDamage.uValue.f;
    if (!(damage >= minimumDamage))
        return false;

    const float distance = CombatFormulas::CalcExplosionDamageDistance(
        explosion->innerRadius, explosion->outerRadius, damage, minimumDamage);
    if (distance < fDangerousProjectileExplosionRadius.uValue.f)
        return false;
    return true;
}
}   // namespace f4m_1410b23f0

// @f4 0x1410b2d70
// CombatUtilities::GetMatchingEdge   combatutilities.cpp:1960
#pragma push_macro("BSFastNavmeshEdgeHandle_1410b2d80")
#pragma push_macro("BSNavmesh_1410b2d80")
#pragma push_macro("EDGE_EXTRA_INFO_TYPE_1410b2d80")
namespace f4m_1410b2d80 {
// addr: 0x1410b2d80
// src: public symbol name, PC_PDB_2019 0x1410b2d80

struct BSNavmeshTriangle_1410b2d80
{
    char pad[0x14];
    uint8_t ucTraversalFlags;
    char pad2[3];
};

struct NavmeshData_1410b2d80
{
    char pad[0x28];
    BSNavmeshTriangle_1410b2d80* pTriangles;
};

struct BSFastNavmeshTriHandle_1410b2d80
{
    NavmeshData_1410b2d80* pNavmesh;
    uint16_t usTriangle;
};

#define BSFastNavmeshEdgeHandle_1410b2d80 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle_1410b2d80 : BSFastNavmeshTriHandle_1410b2d80
{
    int iEdgeIndex;
};

#define EDGE_EXTRA_INFO_TYPE_1410b2d80 EDGE_EXTRA_INFO_TYPE
enum EDGE_EXTRA_INFO_TYPE_1410b2d80 { E0 };
#define BSNavmesh_1410b2d80 BSNavmesh
class BSNavmesh_1410b2d80
{
public:
    static EDGE_EXTRA_INFO_TYPE_1410b2d80 GetEdgeType(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge, BSFastNavmeshEdgeHandle_1410b2d80& arMatching);
};
bool TraversalFlagsAreCompatible(unsigned char a, unsigned char b);

bool CombatUtilities_GetMatchingEdge(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge, unsigned char aucTraversalFlags, BSFastNavmeshEdgeHandle_1410b2d80& arMatchingEdge)
{
    unsigned int type = BSNavmesh_1410b2d80::GetEdgeType(arEdge);
    BSFastNavmeshEdgeHandle_1410b2d80 matchingEdge;
    if (type - 1 > 1 && BSNavmesh_1410b2d80::GetMatchingEdge(arEdge, matchingEdge))
    {
        uint16_t tri = matchingEdge.usTriangle;
        NavmeshData_1410b2d80* navmesh = matchingEdge.pNavmesh;
        if (TraversalFlagsAreCompatible(aucTraversalFlags, navmesh->pTriangles[tri].ucTraversalFlags))
        {
            arMatchingEdge.pNavmesh = navmesh;
            arMatchingEdge.usTriangle = tri;
            arMatchingEdge.iEdgeIndex = matchingEdge.iEdgeIndex;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1410b2d80
#pragma pop_macro("BSFastNavmeshEdgeHandle_1410b2d80")
#pragma pop_macro("BSNavmesh_1410b2d80")
#pragma pop_macro("EDGE_EXTRA_INFO_TYPE_1410b2d80")

// @f4 0x1410b2e10
// CombatUtilities::CanTraverseEdge   combatutilities.cpp:1980
namespace f4m_1410b2e20 {
// src: PC_PDB_2019 0x1410b2e20
extern "C" int BSNavmesh_GetEdgeType(const void* edge);
extern "C" bool BSNavmesh_GetMatchingEdge(const void* edge, void* out);
extern "C" bool TraversalFlagsAreCompatible_f(unsigned char a, unsigned char b);
struct MatchOut { void* nav; unsigned short idx; char pad2[0x10]; };
namespace CombatUtilities {
bool CanTraverseEdge(const void* edge, unsigned char flags) {
    bool result = false;
    int type = BSNavmesh_GetEdgeType(edge);
    if ((unsigned int)(type - 1) > 1) {
        MatchOut out;
        if (BSNavmesh_GetMatchingEdge(edge, &out)) {
            void* edges = *(void**)((char*)out.nav + 0x28);
            unsigned __int64 n = out.idx;
            unsigned char ef = *(unsigned char*)((char*)edges + n * 24 + 0x14);
            if (TraversalFlagsAreCompatible_f(flags, ef)) result = true;
        }
    }
    return result;
}
}
}   // namespace f4m_1410b2e20

// @f4 0x1410b47e0
// CombatUtilities::CheckNavmeshLineOfSight   combatutilities.cpp:2246
namespace f4m_1410b47f0 {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool BSPathingLocation_ResolveNavMeshInfo(void* object);
extern bool BSPathingLocation_HasNavMeshData(void* object);
extern bool CombatNavmeshUtilities_CheckNavmeshLineOfSight(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* BSNavmesh_QNavmeshInfo(void* value);
extern Constructed* BSPathingLocation_ctor(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void BSPathingLocation_op_assign(void* target, void* value);
extern void BSPathingLocation_dtor(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return CombatNavmeshUtilities_CheckNavmeshLineOfSight(object, key, result, &tag);
}

bool CombatUtilities_CheckNavmeshLineOfSight(void* object, void* key, void* target)
{
    if (!BSPathingLocation_ResolveNavMeshInfo(object) || !BSPathingLocation_HasNavMeshData(object))
    {
        BSPathingLocation_op_assign(target, object);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(object, key, &frame.result);

    Constructed result;
    Constructed* created = BSPathingLocation_ctor(&result, &frame.arg, BSNavmesh_QNavmeshInfo(frame.result.value), frame.result.count);
    BSPathingLocation_op_assign(target, created);
    BSPathingLocation_dtor(&result);
    return found;
}
}   // namespace f4m_1410b47f0

// @f4 0x1410b4890
// CombatUtilities::CheckPathingLineOfSight   combatutilities.cpp:2257
namespace f4m_1410b48a0 {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool BSPathingLocation_ResolveNavMeshInfo(void* object);
extern bool BSPathingLocation_HasNavMeshData(void* object);
extern bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_2(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* BSNavmesh_QNavmeshInfo(void* value);
extern Constructed* BSPathingLocation_ctor(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void BSPathingLocation_op_assign(void* target, void* value);
extern void BSPathingLocation_dtor(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return CombatNavmeshUtilities_CheckNavmeshLineOfSight_2(object, key, result, &tag);
}

bool CombatUtilities_CheckPathingLineOfSight(void* object, void* key, void* target)
{
    if (!BSPathingLocation_ResolveNavMeshInfo(object) || !BSPathingLocation_HasNavMeshData(object))
    {
        BSPathingLocation_op_assign(target, object);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(object, key, &frame.result);

    Constructed result;
    Constructed* created = BSPathingLocation_ctor(&result, &frame.arg, BSNavmesh_QNavmeshInfo(frame.result.value), frame.result.count);
    BSPathingLocation_op_assign(target, created);
    BSPathingLocation_dtor(&result);
    return found;
}
}   // namespace f4m_1410b48a0

// @f4 0x1410b4940
// CombatUtilities::CheckStraightPath   combatutilities.cpp:2499
namespace f4m_1410b4950 {
class TESObjectREFR;
class CombatUtilities {
public:
    static bool CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
    static bool CheckStraightPathNavmesh(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afMinDistance);
    static bool CheckStraightPathObstacles(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
};

// src: PC_PDB_2019 0x1410b4950
bool CombatUtilities::CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance)
{
    bool bResult = false;
    if (CheckStraightPathNavmesh(apRef, arStartLocation, arEndLocation, afMinDistance)) {
        if (CheckStraightPathObstacles(apRef, arStartLocation, arEndLocation, afSpeed, afMinDistance))
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1410b4950

// @f4 0x1410b49e0
// CombatUtilities::CheckStraightPathFast   combatutilities.cpp:2521
namespace f4m_1410b49f0 {
extern "C" bool CombatUtilities_CheckStraightPathNavmeshFast(void* self, void* a, void* b, float f);
extern "C" bool CombatUtilities_CheckStraightPathObstacles(void* self, void* a, void* b, float f, float g);

extern "C" bool CombatUtilities_CheckStraightPathFast(void* self, void* a, void* b, float f, float g)
{
    bool result = false;
    if (CombatUtilities_CheckStraightPathNavmeshFast(self, a, b, g)) {
        if (CombatUtilities_CheckStraightPathObstacles(self, a, b, f, g)) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1410b49f0

// @f4 0x1410b6670
// CombatUtilities::CalculatePathingHeightOffset   combatutilities.cpp:2542
namespace f4m_1410b6680 {
extern const float DAT_143724308;

// Vertical gap between two spans.
float CombatUtilities_CalculatePathingHeightOffset(const NiPoint3& a, const NiPoint3& b, float heightA, float heightB) {
    float aZ = a.z;
    float bZ = b.z;
    float gap;
    if (!(aZ + heightA >= bZ)) {
        gap = bZ - aZ - heightA;
    } else if (!(bZ + heightB >= aZ)) {
        gap = aZ - bZ - heightB;
    } else {
        gap = 0.0f;
    }
    return DAT_143724308 * gap;
}
}   // namespace f4m_1410b6680

// @f4 0x1410b66e0
// CombatUtilities::CalculatePathingDistanceSquared   combatutilities.cpp:2553
namespace f4m_1410b66f0 {
struct Object;

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

float Actor_GetHeight();
void CombatUtilities_CalculatePathingDistanceSquared(void*, unsigned __int64, float, float);

void CombatUtilities_CalculatePathingDistanceSquared_2(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	float r0 = Actor_GetHeight();
	CombatUtilities_CalculatePathingDistanceSquared(&apThis->kd0, auiArg1, r0, afArg2);
}
}   // namespace f4m_1410b66f0

// @f4 0x1410b6730
// CombatUtilities::CalculatePathingDistanceSquared   combatutilities.cpp:2564
namespace f4m_1410b6740 {
// A three-float point.  src: reasoned name
struct Vec3
{
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
};

// Scales the vertical separation before it is squared.  src: reasoned name
extern "C" float DAT_143724308;

// Squared distance between two vertical spans.  src: reasoned name
float CombatUtilities_CalculatePathingDistanceSquared(const Vec3* a, const Vec3* b, float heightA, float heightB)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;

    float dz;
    if (!(a->z + heightA >= b->z))
        dz = b->z - a->z - heightA;
    else if (!(b->z + heightB >= a->z))
        dz = a->z - b->z - heightB;
    else
        dz = 0.0f;

    float scaled = DAT_143724308 * dz;
    return dx * dx + dy * dy + scaled * scaled;
}
}   // namespace f4m_1410b6740

// @f4 0x1410b6940
// CombatUtilities::CalculateAnticipatedMeleeDistanceSquared   combatutilities.cpp:2608
namespace f4m_1410b6950 {
// src: PC_PDB_2019 0x1410b6950 (declaration types; members are read and written at byte offsets)

extern float DAT_14371cec8;
float CombatUtilities_CalculateMeleeDistanceSquared(uint8_t*, uint8_t*, uint8_t*, uint8_t*);
uint64_t CalculateAnticipatedPathLocation(uint64_t, float, uint8_t*);
void CombatUtilities_CalculateAnticipatedLocationSimple(uint8_t*, float, uint8_t*);

float CombatUtilities_CalculateAnticipatedMeleeDistanceSquared(uint8_t* a0, uint8_t* a1, float a2)
{
    uint64_t l38[2];
    uint64_t l28[2];
    uint64_t v0;
    float t0;
    float t1;
    uint8_t t2;
    uint64_t r3;
    float t4;
    float t5;
    uint8_t t6;
    uint64_t r7;
    float r8;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if (((uint64_t)a1 != (uint64_t)0)) {
            if (!(a2 >= DAT_14371cec8)) {
                t0 = *(float*)(a0 + 0xd4);
                *(float*)((uint8_t*)l28) = *(float*)(a0 + 0xd0);
                t1 = *(float*)(a0 + 0xd8);
                *(float*)((uint8_t*)l28 + 0x4) = t0;
                *(float*)((uint8_t*)l28 + 0x8) = t1;
            } else {
                t2 = *(uint8_t*)(a0 + 0x1a);
                r3 = CalculateAnticipatedPathLocation(((t2 == (uint8_t)0x41) ? (uint64_t)a0 : (uint64_t)0), a2, ((uint8_t*)l28));
                if (((uint8_t)r3 == (uint8_t)0x0)) {
                    CombatUtilities_CalculateAnticipatedLocationSimple(a0, a2, ((uint8_t*)l28));
                }
            }
            if (!(a2 >= DAT_14371cec8)) {
                t4 = *(float*)(a1 + 0xd4);
                *(float*)((uint8_t*)l38) = *(float*)(a1 + 0xd0);
                t5 = *(float*)(a1 + 0xd8);
                *(float*)((uint8_t*)l38 + 0x4) = t4;
                *(float*)((uint8_t*)l38 + 0x8) = t5;
                v0 = 0;
            } else {
                t6 = *(uint8_t*)(a1 + 0x1a);
                r7 = CalculateAnticipatedPathLocation(((t6 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0), a2, ((uint8_t*)l38));
                if (((uint8_t)r7 == (uint8_t)0x0)) {
                    CombatUtilities_CalculateAnticipatedLocationSimple(a1, a2, ((uint8_t*)l38));
                }
                v0 = ((t6 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0);
            }
            r8 = CombatUtilities_CalculateMeleeDistanceSquared(a0, ((uint8_t*)l28), a1, ((uint8_t*)l38));
            return r8;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}
}   // namespace f4m_1410b6950

// @f4 0x1410b6a80
// CombatUtilities::CalculateDistanceSquared   combatutilities.cpp:2628
namespace f4m_1410b6a90 {
extern "C" void TESObjectREFR_GetWorldLocation(void* self, void* out);
extern "C" void BGSWorldLocation_GetDistanceSquared(void* a, void* b);

extern "C" void CombatUtilities_CalculateDistanceSquared(void* self, void* arg)
{
    uint8_t buf38[0x18];
    uint8_t buf20[0x18];
    TESObjectREFR_GetWorldLocation(self, buf38);
    TESObjectREFR_GetWorldLocation(arg, buf20);
    BGSWorldLocation_GetDistanceSquared(buf38, buf20);
}
}   // namespace f4m_1410b6a90

// @f4 0x1410b6ac0
// CombatUtilities::CalculateDistanceSquared   combatutilities.cpp:2646
namespace f4m_1410b6ad0 {
struct Localm28;

struct Localm28
{
	char pad00[0x20];
};

void TESObjectREFR_GetWorldLocation(unsigned __int64, void*);
void BGSWorldLocation_GetDistanceSquared(void*, unsigned __int64);

void CombatUtilities_CalculateDistanceSquared_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	TESObjectREFR_GetWorldLocation(auiArg0, &kLocalm28);
	BGSWorldLocation_GetDistanceSquared(&kLocalm28, auiArg1);
}
}   // namespace f4m_1410b6ad0

// @f4 0x1410b6af0
// CombatUtilities::CalculateDistanceSquared   combatutilities.cpp:2656
namespace f4m_1410b6b00 {
void BGSWorldLocation_GetDistanceSquared();

void CombatUtilities_CalculateDistanceSquared_3(void)
{
    BGSWorldLocation_GetDistanceSquared();
    return;
}
}   // namespace f4m_1410b6b00

// @f4 0x1410b6b00
// CombatUtilities::CalculateDistanceSquared   combatutilities.cpp:2636
namespace f4m_1410b6b10 {
struct FUN_1410b6b10_Owner {
    char pad[0xd0];
    float position[4];
};

float CombatUtilities_CalculateDistanceSquared_4(FUN_1410b6b10_Owner* self, const float* other)
{
    __m128 a = _mm_load_ps(self->position);
    __m128 delta;
    delta.m128_f32[0] = other[0];
    delta.m128_f32[1] = other[1];
    delta.m128_f32[2] = other[2];
    __m128 d = _mm_sub_ps(a, delta);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}
}   // namespace f4m_1410b6b10

// @f4 0x1410b6b60
// CombatUtilities::CalculateMeleeDistanceSquared   combatutilities.cpp:2679
namespace f4m_1410b6b70 {
struct Arg1;
struct Object;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xd0];
	Memberd0_Arg1 kd0;
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

void CombatUtilities_CalculateMeleeDistanceSquared(Object*, void*, Arg1*, void*);

void CombatUtilities_CalculateMeleeDistanceSquared_2(Object* apThis, Arg1* apArg1)
{
	CombatUtilities_CalculateMeleeDistanceSquared(apThis, &apThis->kd0, apArg1, &apArg1->kd0);
}
}   // namespace f4m_1410b6b70

// @f4 0x1410b6e10
// CombatUtilities::CalculateBoundDistanceSquared   combatutilities.cpp:2688
namespace f4m_1410b6e20 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
};
struct NiMatrix3 {
  __m128 axis[3];
};
struct ReferenceMethods;
struct Reference {
  const ReferenceMethods *methods;
  char formAndReferenceData[0xc8];
  NiPoint3 position;
  NiMatrix3 TESObjectREFR_GetOrientation() const;
};

typedef NiPoint3 (Reference::*BoundGetter)() const;
struct ReferenceMethods {
  void *formAndReferenceMethods[147];
  BoundGetter minimum;
  BoundGetter maximum;
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
struct OrientedBox {
  unsigned short flags;
  unsigned char group, options;
  NiMatrix3 rotation;
  NiPoint3 center, extent;
  OrientedBox(const NiMatrix3 &basis, const NiPoint3 &low, const NiPoint3 &high)
      : flags(0), group(CombatMathUtilities_ShapeT_uiShapeType_2), options(0), rotation(basis) {
    center = (low + high) * 0.5f;
    extent = (high - low) * 0.5f;
  }
};
typedef float (*BoxDistance)(const OrientedBox &, const OrientedBox &);
extern BoxDistance **CombatMathUtilities_pCalculateDistanceFunctionArray;

float CombatUtilities_CalculateBoundDistanceSquared(const Reference &first, const Reference &second) {
  OrientedBox left(first.TESObjectREFR_GetOrientation(),
                   first.position + (first.*first.methods->minimum)(),
                   first.position + (first.*first.methods->maximum)());
  OrientedBox right(second.TESObjectREFR_GetOrientation(),
                    second.position + (second.*second.methods->minimum)(),
                    second.position + (second.*second.methods->maximum)());
  const float distance = CombatMathUtilities_pCalculateDistanceFunctionArray[left.group][right.group](left, right);
  return distance * distance;
}
}   // namespace f4m_1410b6e20

// @f4 0x1410b7290
// CombatUtilities::IsActorMovingAway   combatutilities.cpp:2738
namespace f4m_1410b72a0 {
void CombatUtilities_IsActorMovingAway(unsigned __int64, unsigned __int64);

void CombatUtilities_IsActorMovingAway_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	CombatUtilities_IsActorMovingAway(auiArg0, auiArg1 + 0xd0);
}
}   // namespace f4m_1410b72a0

// @f4 0x1410b72b0
// CombatUtilities::IsActorMovingAway   combatutilities.cpp:2712
namespace f4m_1410b72c0 {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                                // +00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;                   // +08
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;        // +20
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;      // +38
    unsigned char cNotifying;                                                        // +50
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void MoveHavok(bool forceRec);
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};

class CombatUtilities
{
public:
    static bool IsActorMovingAway(Actor* apActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b72c0
bool CombatUtilities::IsActorMovingAway(Actor* apActor, const NiPoint3& arLocation)
{
    using namespace DirectX;
    bool movingAway = false;
    if (apActor)
    {
        NiPoint3A velocity;
        apActor->GetLinearVelocity(velocity);
        float speedSquared = velocity.x * velocity.x;
        speedSquared += velocity.y * velocity.y;
        if (speedSquared > 0.0001f * 0.0001f)
        {
            NiPoint3A locationVec;
            locationVec.x = arLocation.x - apActor->data.Location.x;
            locationVec.y = arLocation.y - apActor->data.Location.y;
            locationVec.z = 0.0f;
            velocity.z = 0.0f;
            const float dot = XMVectorGetX(XMVector3Dot(locationVec, velocity));
            if (!(dot >= 0.0f))
                movingAway = true;
        }
    }
    return movingAway;
}
}   // namespace f4m_1410b72c0

// @f4 0x1410b7390
// CombatUtilities::IsActorMovingToward   combatutilities.cpp:2775
namespace f4m_1410b73a0 {
void CombatUtilities_IsActorMovingToward(unsigned __int64, unsigned __int64);

void CombatUtilities_IsActorMovingToward_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	CombatUtilities_IsActorMovingToward(auiArg0, auiArg1 + 0xd0);
}
}   // namespace f4m_1410b73a0

// @f4 0x1410b73b0
// CombatUtilities::IsActorMovingToward   combatutilities.cpp:2748
namespace f4m_1410b73c0 {
// src: modding community (NiPoint3A: 16-byte aligned point, SSE operations)
struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float Dot(const NiPoint3A& arPt) const
    {
        __m128 kProduct = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x));
        __m128 kShuffled = _mm_shuffle_ps(kProduct, kProduct, 0x99);
        kProduct = _mm_add_ss(kProduct, kShuffled);
        kShuffled = _mm_shuffle_ps(kShuffled, kShuffled, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(kProduct, kShuffled));
    }

    float x, y, z, w;
};

// The squared horizontal speed below which an actor counts as standing still.
extern const float DAT_142d65ba0;

// src: PC_PDB_2019 (Actor; only the parts used here)
class Actor
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void GetLinearVelocity(NiPoint3A& arVelocity);   // slot 172, reasoned name

    char unk08[0xd0 - 0x08];
    NiPoint3 kLocation;   // d0 (TESObjectREFR data.location)
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static bool IsActorMovingToward(Actor* apActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b73c0
bool CombatUtilities::IsActorMovingToward(Actor* apActor, const NiPoint3& arLocation)
{
    bool bResult = false;
    if (apActor) {
        NiPoint3A velocity;
        apActor->GetLinearVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > DAT_142d65ba0) {
            NiPoint3A locationVec(arLocation.x - apActor->kLocation.x, arLocation.y - apActor->kLocation.y, 0.0f);
            velocity.z = 0.0f;
            if (velocity.Dot(locationVec) > 0.0f)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1410b73c0

// @f4 0x1410b7490
// CombatUtilities::IsTargetIncapacitated   combatutilities.cpp:2783
namespace f4m_1410b74a0 {
struct Obj134 {
    char pad0000[0x134];
    uint32_t flags134;
};

bool Actor_IsMovementAnimationDriven(Obj134* self);
bool Actor_IsMobile(Obj134* self);
extern Obj134* TESObjectREFR_pPlayerRefr;

bool CombatUtilities_IsTargetIncapacitated(Obj134* self)
{
    uint8_t b = (uint8_t)(self->flags134 >> 9);
    if (!(b & 1) || (self != TESObjectREFR_pPlayerRefr && !Actor_IsMovementAnimationDriven(self))) {
        if (!(self->flags134 & 0xc0)) { if (Actor_IsMobile(self)) return false; }
    }
    return true;
}
}   // namespace f4m_1410b74a0

// @f4 0x1410b74f0
// CombatUtilities::CalculateRelativeVelocity   combatutilities.cpp:2798
namespace f4m_1410b7500 {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                                // +00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;                   // +08
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;        // +20
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;      // +38
    unsigned char cNotifying;                                                        // +50
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void UnknownVirtual558();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

extern const DirectX::XMVECTORI32 DirectX_g_XMInfinity; // DirectX::g_XMInfinity

class CombatUtilities
{
public:
    static float CalculateRelativeVelocity(TESObjectREFR* apRef, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b7500
float CombatUtilities::CalculateRelativeVelocity(TESObjectREFR* apRef, const NiPoint3& arLocation)
{
    using namespace DirectX;
    float relativeVelocity = 0.0f;
    if (apRef)
    {
        NiPoint3A velocity;
        apRef->GetLinearVelocity(velocity);
        float speedSquared = velocity.x * velocity.x;
        speedSquared += velocity.y * velocity.y;
        if (speedSquared > 0.0001f * 0.0001f)
        {
            NiPoint3A locationVec;
            locationVec.x = arLocation.x - apRef->data.Location.x;
            locationVec.y = arLocation.y - apRef->data.Location.y;
            velocity.z = 0.0f;
            locationVec.z = 0.0f;
            const XMVECTOR dot = XMVector3Dot(velocity, locationVec);
            const XMVECTOR length = XMVector3Length(locationVec);
            const XMVECTOR divisor = XMVectorAndInt(length, XMVectorNotEqual(DirectX_g_XMInfinity, length));
            relativeVelocity = XMVectorGetX(dot) / XMVectorGetX(divisor);
        }
    }
    return relativeVelocity;
}
}   // namespace f4m_1410b7500

// @f4 0x1410b7820
// CombatUtilities::CalculateHeadingVector   combatutilities.cpp:2869
namespace f4m_1410b7830 {
extern "C" float sinf_f(float x);
extern "C" float cosf_f(float x);

struct Vec3_1410b7830 {
    float x;
    float y;
    float z;
};

extern "C" Vec3_1410b7830* CombatUtilities_CalculateHeadingVector(float angle, Vec3_1410b7830* out)
{
    float s = sinf_f(angle);
    out->x = s;
    float c = cosf_f(angle);
    out->z = 0.0f;
    out->y = c;
    return out;
}
}   // namespace f4m_1410b7830

// @f4 0x1410b7870
// CombatUtilities::CalculateHeadingVector   combatutilities.cpp:2881
namespace f4m_1410b7880 {
// Stand-in (Q5 flagged until include/ has the class).
class Obj1410b7880 {
public:
    uint32_t f0;        // +0x00
    float f4;           // +0x04
    float f8;           // +0x08
};

extern void BSUtilities_RotateVector(Obj1410b7880*, float, int);

Obj1410b7880* CombatUtilities_CalculateHeadingVector_2(float a, float b, Obj1410b7880* obj)
{
    obj->f4 = 1.0f;
    obj->f8 = 0.0f;
    obj->f0 = 0;
    BSUtilities_RotateVector(obj, -b, 0);
    BSUtilities_RotateVector(obj, -a, 2);
    return obj;
}
}   // namespace f4m_1410b7880

// @f4 0x1410b78d0
// CombatUtilities::CalculateHeadingVector   combatutilities.cpp:2895
namespace f4m_1410b78e0 {
extern unsigned char DAT_142c49190[];

struct Point
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

void BSUtilities_RotateVector(Point*, float, unsigned int);
void ActorUtils_ApplyActorRotation(const Point*, Point*);

Point* CombatUtilities_CalculateHeadingVector_3(float a0, float a1, const Point* actorRotation, Point* headingVector)
{
    headingVector->x = 0.0f;
    headingVector->y = 1.0f;
    headingVector->z = 0.0f;
    BSUtilities_RotateVector(headingVector, -a1, 0);
    BSUtilities_RotateVector(headingVector, -a0, 2);
    ActorUtils_ApplyActorRotation(actorRotation, headingVector);
    return headingVector;
}
}   // namespace f4m_1410b78e0

// @f4 0x1410b7950
// CombatUtilities::CheckEncounterZoneBoundary   combatutilities.cpp:2907
namespace f4m_1410b7960 {
// Zone object reached from a reference; only its flags byte at +0x32 is read here.
struct Zone
{
    bool HasFlagBit2() const { return (static_cast<uint32_t>(*(reinterpret_cast<const int8_t*>(this) + 0x32)) >> 2) & 1; }
};

extern Zone* BGSEncounterZone_pNoZone;  // shared default zone used in place of a missing one

static inline Zone* OrDefault(Zone* zone)
{
    return zone == 0 ? BGSEncounterZone_pNoZone : zone;
}

struct Reference
{
    Zone* TESObjectREFR_GetLocationEncounterZone();
    Zone* TESObjectREFR_GetEncounterZone();
    bool CombatUtilities_CheckEncounterZoneBoundary(Zone* zone);
};

// True when either zone of this reference is the given zone (missing ones count as the default) or has flag bit 2 set.
bool Reference::CombatUtilities_CheckEncounterZoneBoundary(Zone* zone)
{
    bool result = false;
    Zone* current = OrDefault(TESObjectREFR_GetLocationEncounterZone());
    if (current == OrDefault(zone) || current->HasFlagBit2())
        result = true;
    else
    {
        Zone* other = OrDefault(TESObjectREFR_GetEncounterZone());
        if (other == OrDefault(zone) || other->HasFlagBit2())
            result = true;
    }
    return result;
}
}   // namespace f4m_1410b7960

// @f4 0x1410b7ea0
// CombatUtilities::CalculateItemMaxRange   combatutilities.cpp:3048
namespace f4m_1410b7eb0 {
struct FUN_1410b7eb0_Pair
{
    float first;
    float second;
};

void CombatUtilities_CalculateItemRanges(void* a, void* b, FUN_1410b7eb0_Pair* result, void* c);

// Reasoned: the second value of the computed pair.
float CombatUtilities_CalculateItemMaxRange(void* a, void* b, void* c)
{
    FUN_1410b7eb0_Pair result = { 0.0f, 0.0f };
    CombatUtilities_CalculateItemRanges(a, b, &result, c);
    return result.second;
}
}   // namespace f4m_1410b7eb0

// @f4 0x1410b8160
// CombatUtilities::IsOffensiveItem   combatutilities.cpp:3141
namespace f4m_1410b8170 {
// src: modding community
enum ENUM_FORM_ID : int {
    kEnchantment = 0x18,
    kSpell = 0x19,
    kScroll = 0x1A,
    kWeapon = 0x2B,
    kAmmo = 0x2C,
    kShout = 0x7B
};

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    ENUM_FORM_ID GetFormType() const
    {
        return static_cast<ENUM_FORM_ID>(formType);
    }
};

// src: modding community
class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

// src: modding community
class TESBoundObject : public TESForm {
    int16_t boundMinX, boundMinY, boundMinZ;
    int16_t boundMaxX, boundMaxY, boundMaxZ;
    uint32_t : 32;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class BGSKeywordForm {
protected:
    virtual ~BGSKeywordForm();

    const void* keywordInterface;
    const void* keywords;
    uint32_t keywordCount;
};

// src: modding community
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
    struct EffectList {
        BSTArrayHeapAllocator storage;
        BSTArrayBase entries;
    };

    EffectList effects;

public:
    int32_t hostileCount;
};

class TESWordOfPower;
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

// src: modding community
class BGSMenuDisplayObject {
protected:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject;
};

// src: modding community
class BGSEquipType {
protected:
    virtual ~BGSEquipType();

    const void* equipSlot;
};

// src: modding community
class TESDescription {
protected:
    virtual ~TESDescription();

    uint32_t fileOffset;
    uint32_t descriptionLength;
    void* descriptionText;
};

// src: RTTI
class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    enum VariationID : int {};

    struct Variation {
        TESWordOfPower* word;
        SpellItem* spell;
        float recoveryTime;
    };

    VariationID GetHighestVariation() const;

    Variation variations[3];
};

// src: modding community
class BGSModelMaterialSwap {
protected:
    virtual ~BGSModelMaterialSwap();

    const char* modelName;
    const void* textures;
    const void* materials;
    const void* addons;
    const void* materialSwap;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class TESIcon {
protected:
    virtual ~TESIcon();

    const char* textureName;
};

// src: modding community
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();

    EnchantmentItem* formEnchanting;
    uint16_t amount;
};

// src: RTTI
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
                      public TESEnchantableForm {
public:
    enum WeaponType : uint8_t { kStaff = 8 };

    struct InstanceData {
        const void* attackSound;
        const void* attackSound2D;
        const void* attackLoopSound;
        const void* attackFailSound;
        const void* idleSound;
        const void* equipSound;
        const void* unequipSound;
        const void* blockBashImpactData;
        const void* impactDataSet;
        const void* npcAmmoList;
        const void* ammo;
        const void* equipSlot;
        const void* effect;
        const void* aimModel;
        const void* zoomData;
        const void* rangedData;
        const void* damageTypes;
        const void* keywords;
        const void* materialSwaps;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint32_t : 32;
        uint16_t : 16;
        uint8_t : 8;
        WeaponType weaponType;
    };

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    InstanceData weaponData;
};

class TBO_InstanceData;

// src: PC_PDB_2019 0x1410b8170
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
};

// src: PC_PDB_2019 0x1410b8170
bool CombatUtilities::IsOffensiveItem(const BGSObjectInstance& arItem)
{
    const TESForm* item = arItem.pObject;
    bool isOffensive = false;
    switch (item->GetFormType()) {
    case kEnchantment:
    case kSpell:
    case kScroll:
        isOffensive = static_cast<const MagicItem*>(item)->hostileCount > 0;
        break;
    case kWeapon: {
        const TESObjectWEAP* weapon = static_cast<const TESObjectWEAP*>(item);
        isOffensive = true;
        if (weapon->weaponData.weaponType == TESObjectWEAP::kStaff) {
            const EnchantmentItem* enchantment = weapon->formEnchanting;
            if (!enchantment || enchantment->hostileCount <= 0) {
                isOffensive = false;
            }
        }
        break;
    }
    case kAmmo:
        isOffensive = true;
        break;
    case kShout: {
        const TESShout* shout = static_cast<const TESShout*>(item);
        const SpellItem* spell = shout->variations[shout->GetHighestVariation()].spell;
        if (!spell) {
            isOffensive = false;
        } else {
            isOffensive = spell->hostileCount > 0;
        }
        break;
    }
    }
    return isOffensive;
}
}   // namespace f4m_1410b8170

// @f4 0x1410b8250
// CombatUtilities::IsSecondaryItem   combatutilities.cpp:3193
namespace f4m_1410b8260 {
uint8_t CombatUtilities_IsSecondaryItem(uint64_t arg1)
{
    uint8_t result;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value31 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value31 != 0x2b)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value91 == 0)) {
            const uint32_t value181 = *reinterpret_cast<const uint32_t*>(value91 + 0x110);
            result = (static_cast<uint8_t>((value181 >> 0x17)) & 1);
        } else {
            const uint32_t value301 = *reinterpret_cast<const uint32_t*>(value1 + 0x2a8);
            result = (static_cast<uint8_t>((value301 >> 0x17)) & 1);
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1410b8260

// @f4 0x1410b8290
// CombatUtilities::CalculateAttackRange   combatutilities.cpp:3244
namespace f4m_1410b82a0 {
// addr: 0x1410b82a0
// src: reasoned name -- wrapper passing a zeroed byte and a pointer to arg1 to CalculateActorRange_f

void CalculateActorRange_f(void*, void*, void*, void*);

struct Flag_1410b82a0 { char c; };

void CombatUtilities_CalculateAttackRange(void* a, void* b)
{
    Flag_1410b82a0 flag = {};
    void* ctx = &a;
    CalculateActorRange_f(a, b, &flag, &ctx);
}
}   // namespace f4m_1410b82a0

// @f4 0x1410b82d0
// CombatUtilities::CalculateAccurateAttackRange   combatutilities.cpp:3254
namespace f4m_1410b82e0 {
struct Value
{
    void*  m_pSelf;    // 0x00
    void** m_ppArg2;   // 0x08
};

struct Flag
{
    unsigned char m_uValue;  // 0x00
};

extern "C" float CalculateActorRange_2(void* self, void* arg2, Flag* flag, Value* value);

float CombatUtilities_CalculateAccurateAttackRange(void* self, void* arg2)
{
    Flag flag = Flag();
    Value value;
    value.m_pSelf = self;
    value.m_ppArg2 = &arg2;
    return CalculateActorRange_2(self, arg2, &flag, &value);
}
}   // namespace f4m_1410b82e0

// @f4 0x1410b8310
// CombatUtilities::CalculateMeleeAttackRange   combatutilities.cpp:3264
namespace f4m_1410b8320 {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float CalculateActorRange_3(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float CombatUtilities_CalculateMeleeAttackRange(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    return CalculateActorRange_3(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace f4m_1410b8320

// @f4 0x1410b8350
// CombatUtilities::CalculatePhysicalAttackRange   combatutilities.cpp:3274
namespace f4m_1410b8360 {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float CalculateActorRange_4(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float CombatUtilities_CalculatePhysicalAttackRange(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    return CalculateActorRange_4(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace f4m_1410b8360

// @f4 0x1410b8390
// CombatUtilities::CalculatePrimaryAttackRange   combatutilities.cpp:3284
namespace f4m_1410b83a0 {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" void CalculateActorRange_5(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
void CombatUtilities_CalculatePrimaryAttackRange(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    CalculateActorRange_5(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace f4m_1410b83a0

// @f4 0x1410b83d0
// CombatUtilities::CalculateItemAttackRange   combatutilities.cpp:3294
namespace f4m_1410b83e0 {
float CalculateActorRange_6(void* apAttacker, void* apTarget, char* arItemFunctor, void*** arRangeFunctor);  // CalculateActorRange<...>  // src: PDB 1.10.155

// CombatUtilities::CalculateItemAttackRange  // src: PDB 1.10.155
float CombatUtilities_CalculateItemAttackRange(void* apAttacker, void* apTarget)
{
    char itemFunctor[1] = {};
    void** rangeFunctor;
    rangeFunctor = &apAttacker;
    return CalculateActorRange_6(apAttacker, apTarget, itemFunctor, &rangeFunctor);
}
}   // namespace f4m_1410b83e0

// @f4 0x1410b8410
// CombatUtilities::IsInAttackRange   combatutilities.cpp:3305
namespace f4m_1410b8420 {
class TESWorldSpace;

class BGSWorldLocation
{
public:
    float GetDistanceSquared(const BGSWorldLocation& akOther) const;

    float fX;
    float fY;
    float fZ;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR : public TESForm
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR
{
};

struct AttackRangeLambda1
{
    bool bFlag;
};

struct AttackRangeLambda2
{
    explicit AttackRangeLambda2(Actor*& arpAttacker) : rpAttacker(arpAttacker) {}

    Actor*& rpAttacker;
};

float CalculateActorRange_f(Actor* apActor, TESObjectREFR* apTarget, const AttackRangeLambda1& akFirst, const AttackRangeLambda2& akSecond);

struct CheckDistanceProxy
{
    float fDistSq;
    float fRadius;

    CheckDistanceProxy operator+(float afExtra) const
    {
        CheckDistanceProxy res = { fDistSq, fRadius + afExtra };
        return res;
    }

    bool IsWithin() const
    {
        return fDistSq < (fRadius * fRadius);
    }
};

class CombatUtilities
{
public:
    static bool IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange);
};

// src: PC_PDB_2019 0x1410b8420
bool CombatUtilities::IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange)
{
    bool bResult = false;
    if (apAttacker && apTarget)
    {
        Actor* pAttacker;
        AttackRangeLambda1 firstLambda = {};
        AttackRangeLambda2 secondLambda(pAttacker);
        pAttacker = apAttacker;

        float fRange = CalculateActorRange_f(apAttacker, apTarget, firstLambda, secondLambda);
        if (fRange > 0.0f)
        {
            BGSWorldLocation kAttackerLocation = apAttacker->GetWorldLocation();
            BGSWorldLocation kTargetLocation = apTarget->GetWorldLocation();
            CheckDistanceProxy proxy = { kAttackerLocation.GetDistanceSquared(kTargetLocation), fRange };
            bResult = (proxy + afAdditionalRange).IsWithin();
        }
    }
    return bResult;
}
}   // namespace f4m_1410b8420

// @f4 0x1410b84d0
// CombatUtilities::CalculateDesiredAttackRange   combatutilities.cpp:3323
namespace f4m_1410b84e0 {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class Actor;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Closure of the lambda CalculateDesiredAttackRange passes to the equipped item array's ForEach
// (<lambda_e3ac6f6d84d26a216dd9b9a412f0bc76>): the attacker and the range, by reference.
struct FindMinimumItemRange
{
    Actor*& rpAttacker;
    float& rfRange;
};

class EquippedItemArray
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although objects with destructors
    // are alive across these calls, which under /EHsc means they could not throw.
    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& akFunctor) const throw();
};

class AIProcess
{
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;                // AIProcess::GetEquippedItemArray (not in the map): the array's lock
    EquippedItemArray* AIProcess_GetEquippedItemArray() const throw(); // AIProcess::GetEquippedItemArray (not in the map). Q14: throw() as above
};

class CombatInventory
{
public:
    // fOptimalMaxRange (+0x1b8).
    float QOptimalMaxRange() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x1b8); }
};

class CombatController
{
public:
    // The inventory (+0x50).
    CombatInventory* QInventory() const { return *reinterpret_cast<CombatInventory* const*>(reinterpret_cast<const char*>(this) + 0x50); }
};

class Actor : public TESObjectREFR
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

extern float DAT_14371cc40;       // the longest desired attack range
extern const float DAT_142c48d68; // the largest float (FLT_MAX)

class CombatUtilities
{
public:
    static float CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget);
    // Q14: declared throw() for the bytes, as EquippedItemArray::ForEach above.
    static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x1410b84e0
float CombatUtilities::CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget)
{
    float frange = 0.0f;
    frange = DAT_142c48d68;
    if (apAttacker->QCombatController())
        return apAttacker->QCombatController()->QInventory()->QOptimalMaxRange();
    {
        AIProcess* pProcess = apAttacker->QCurrentProcess();
        FindMinimumItemRange kFunctor = { apAttacker, frange };
        BSAutoLock<BSSpinLock> kLock(pProcess->AIProcess_GetEquippedItemArrayLock());
        if (EquippedItemArray* pArray = pProcess->AIProcess_GetEquippedItemArray())
            pArray->ForEach(kFunctor);
    }
    frange = frange >= DAT_142c48d68 ? GetWeaponReach(apAttacker, BGSObjectInstanceT<TESObjectWEAP>(0, 0)) : frange;
    if (frange >= DAT_14371cc40)
        frange = DAT_14371cc40;
    frange += GetAttackerTargetExtents(apAttacker, apTarget);
    return frange;
}
}   // namespace f4m_1410b84e0

// @f4 0x1410b8710
// CombatUtilities::CheckMovementAngle   combatutilities.cpp:3376
namespace f4m_1410b8720 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};
extern const float DEG_90_f;

class CombatUtilities {
public:
    static float CalculateMovementAngle(const NiPoint3& origin, const NiPoint3& from, const NiPoint3& to);
    static bool CheckMovementAngle(float angle, float maxAngle);
    static bool CheckMovementAngle(const NiPoint3& origin, const NiPoint3& from,
                                   const NiPoint3& to, float maxAngle);
};

// src: PC_PDB_2019 0x1410b8720
bool CombatUtilities::CheckMovementAngle(const NiPoint3& origin, const NiPoint3& from,
                                        const NiPoint3& to, float maxAngle) {
    return CheckMovementAngle(CalculateMovementAngle(origin, from, to), maxAngle);
}

inline bool CombatUtilities::CheckMovementAngle(float angle, float maxAngle) {
    bool isWithinAngle;
    if (!(angle > DEG_90_f))
        isWithinAngle = maxAngle > angle;
    else
        isWithinAngle = angle > 3.14159265358979323846f - maxAngle;
    return isWithinAngle;
}
}   // namespace f4m_1410b8720

// @f4 0x1410b8790
// CombatUtilities::CheckLocationBetween   combatutilities.cpp:3397
namespace f4m_1410b87a0 {
// Returns whether the directions from this point to a_first and to a_second are at least 90 degrees apart
// (their dot product is not positive).

struct NiPoint3;

struct __declspec(align(16)) AlignedPoint
{
	AlignedPoint(const NiPoint3& a_point);

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

struct NiPoint3;

struct NiPoint3
{
	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}

	NiPoint3 operator-(const NiPoint3& a_rhs) const { return NiPoint3(x - a_rhs.x, y - a_rhs.y, z - a_rhs.z); }
	bool CombatUtilities_CheckLocationBetween(const NiPoint3& a_first, const NiPoint3& a_second) const;

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

inline AlignedPoint::AlignedPoint(const NiPoint3& a_point) : x(a_point.x), y(a_point.y), z(a_point.z) {}

inline float Dot3(const AlignedPoint& a_lhs, const AlignedPoint& a_rhs)
{
	__m128 product = _mm_mul_ps(_mm_load_ps(&a_lhs.x), _mm_load_ps(&a_rhs.x));
	__m128 shuffled = _mm_shuffle_ps(product, product, 0x99);
	product = _mm_add_ss(product, shuffled);
	shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
	product = _mm_add_ss(product, shuffled);
	return _mm_cvtss_f32(product);
}

bool NiPoint3::CombatUtilities_CheckLocationBetween(const NiPoint3& a_first, const NiPoint3& a_second) const
{
	AlignedPoint first(a_first - *this);
	AlignedPoint second(a_second - *this);
	return !(Dot3(first, second) > 0.0f);
}
}   // namespace f4m_1410b87a0

// @f4 0x1410b8910
// CombatUtilities::GetCombatDirection   combatutilities.cpp:3418
namespace f4m_1410b8920 {
float fmodf_f(float x, float y);   // fmodf

extern float DEG_45_f;     // bucket width
extern float DEG_360_f;     // period
extern float DAT_142c4b1a0;     // half
extern float DAT_142c48d60;     // one

int CombatUtilities_GetCombatDirection(float angle)
{
    float a = fmodf_f(angle + DAT_142c4b1a0 * DEG_45_f, DEG_360_f);
    if (!(a >= 0.0f))
        a += DEG_360_f;
    float scaled = a / DEG_45_f;
    float whole = (float)(int)scaled;
    if (!(scaled - whole >= 0.0f))
        whole -= DAT_142c48d60;
    return (int)whole;
}
}   // namespace f4m_1410b8920

// @f4 0x1410b8a90
// CombatUtilities::GetAimAnglesFromVector   combatutilities.cpp:3440
namespace f4m_1410b8aa0 {
struct Point_1410b8aa0
{
    float x, y, z;
};

struct Space_1410b8aa0;

void  ActorUtils_ApplyActorRotationInverse(Space_1410b8aa0* space, Point_1410b8aa0* point); // converts the point in place
void* CombatUtilities_GetAimAnglesFromVector(const Point_1410b8aa0* point, void* first, void* second);

// Converts a copy of the point into the given space and passes it on.
void* CombatUtilities_GetAimAnglesFromVector_2(const Point_1410b8aa0* point, Space_1410b8aa0* space, void* first, void* second)
{
    Point_1410b8aa0 local;
    local.x = point->x;
    local.y = point->y;
    local.z = point->z;
    ActorUtils_ApplyActorRotationInverse(space, &local);
    return CombatUtilities_GetAimAnglesFromVector(&local, first, second);
}
}   // namespace f4m_1410b8aa0

// @f4 0x1410b8c60
// <lambda_8ed33b0645512e73db5f69b7cd18bcba>::operator()   combatpathingrequest.h:70
namespace f4m_1410b8c70 {
struct Condition_1410b8c70
{
    uint8_t unk00[2];
    uint8_t kind;  // 0x02
    uint8_t flags; // 0x03, bit 0: expected result, bit 7: disabled
};

struct Subject_1410b8c70
{
    uint8_t unk00[2];
    uint8_t kind; // 0x02
};

typedef bool (*Check_1410b8c70)(Condition_1410b8c70* condition, Subject_1410b8c70* subject);

// Check functions, by condition kind and then subject kind.
extern Check_1410b8c70** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct Holder_1410b8c70
{
    uint32_t lambda_8ed33b06_op_call(Condition_1410b8c70* condition);

    Subject_1410b8c70* subject; // 0x00
};

// Returns 0 when the condition is enabled and its check gives the expected result, otherwise 1.
uint32_t Holder_1410b8c70::lambda_8ed33b06_op_call(Condition_1410b8c70* condition)
{
    if (!(condition->flags & 0x80))
    {
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->kind][subject->kind](condition, subject);
        if (result == static_cast<bool>(condition->flags & 1))
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1410b8c70

// @f4 0x1410b8cd0
// <lambda_99179ca0c469fd503c29315cac7ecfe1>::operator()   combatpathingrequest.h:71
namespace f4m_1410b8ce0 {
struct Node_1410b8ce0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410b8ce0* a_node, Node_1410b8ce0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410b8ce0
{
    Node_1410b8ce0* node;
};

uint32_t lambda_99179ca0_op_call(NodeRef_1410b8ce0* a_this, Node_1410b8ce0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410b8ce0

// @f4 0x1410b8d40
// <lambda_386d6b7f2aecf2cef97742e546a9afc4>::operator()   combatpathingrequest.h:72
namespace f4m_1410b8d50 {
struct Node_1410b8d50 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1410b8d50)(Node_1410b8d50*, Node_1410b8d50*);
extern PredFn_1410b8d50** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_386d6b7f_op_call(Node_1410b8d50** a, Node_1410b8d50* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1410b8d50* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410b8d50

// @f4 0x1410b8db0
// <lambda_6d357fe9178686e4427db4a50aaa93ce>::operator()   aiprocess.h:1380
namespace f4m_1410b8dc0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6d357fe9_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1410b8dc0

// @f4 0x1410b8de0
// <lambda_04ae16d1d268f0d1fe9015633e02a083>::operator()   aiprocess.h:1395
namespace f4m_1410b8df0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_04ae16d1_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1410b8df0

// @f4 0x1410b9190
// GetControllingActor   combatutilities.cpp:1596
namespace f4m_1410b91a0 {
// src: PC_PDB_2019 0x1410b91a0
// GetControllingActor (Game/AI/Combat/CombatUtilities.cpp): the mount an actor rides controls it,
// otherwise the actor controls itself.

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arMount) const throw();
};

Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? (Actor*)spmount : apActor;
}
}   // namespace f4m_1410b91a0

// @f4 0x1410b9580
// CombatNavmeshUtilities::CalculateStraightPathDistanceSquared   combatutilities.cpp:1942
namespace f4m_1410b9590 {
uint64_t CombatNavmeshUtilities_CheckNavmeshLineOfSight_3();

extern float DAT_142c48d68;

float CombatNavmeshUtilities_CalculateStraightPathDistanceSquared(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = CombatNavmeshUtilities_CheckNavmeshLineOfSight_3();
    if (!(static_cast<uint8_t>(callResult1) != 0)) {
        const float value2 = *reinterpret_cast<const float*>(arg1);
        const float value3 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value4 = *reinterpret_cast<const float*>(arg3 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg3);
        return (((value3 - value4) * (value3 - value4)) + ((value2 - value5) * (value2 - value5)));
    }
    const float value2 = DAT_142c48d68;
    return value2;
}
}   // namespace f4m_1410b9590

// @f4 0x1410b9700
// <lambda_5d91e673d4412315e166372c5120cd5b>::operator()   combatutilities.cpp:2470
namespace f4m_1410b9710 {
extern float DAT_142c4b1f0;
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_3;
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_4;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct AvoidNode {
    float x, y, z, radius;
    unsigned char flags;
};

namespace CombatMathUtilities {
class Sphere {
public:
    float x, y, z, radius;
    Sphere(float px, float py, float pz, float pr) : x(px), y(py), z(pz), radius(pr) {}
};
struct ShapeFlags {
    unsigned short a;
    unsigned char b;
    unsigned char c;
};
struct ShapeSetup {
    ShapeFlags flags;
    float bounds[3];
};
template <class T> class SweptShape {
public:
    unsigned short kind;
    unsigned char flagB;
    unsigned char mode;
    ShapeFlags flags;
    T shape;
    float dirX, dirY, dirZ;
    SweptShape(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : kind(0), flagB(mb), mode(2), flags(fl), shape(sh), dirX(dx), dirY(dy), dirZ(dz) {}
};
template <class T> struct ShapeHolder {
    unsigned id;
    SweptShape<T> shape;
    ShapeHolder(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : shape(mb, fl, sh, dx, dy, dz) {}
};
bool CalculateIntersection(const SweptShape<Sphere>& a, const SweptShape<Sphere>& b, float& t);
} // namespace CombatMathUtilities

using CombatMathUtilities::SweptShape;
using CombatMathUtilities::Sphere;
using CombatMathUtilities::ShapeFlags;
using CombatMathUtilities::ShapeSetup;

// src: PC_PDB_2019 0x1410b9710
struct AvoidLambda {
    const SweptShape<Sphere>* self;
    float* nearest;
    unsigned char* result;
    float* minDist;
    float* mult;

    int lambda_5d91e673_op_call(const AvoidNode& arAvoidNode) const;
};

int AvoidLambda::lambda_5d91e673_op_call(const AvoidNode& arAvoidNode) const
    {
        float fintersectionMult = DAT_142c4b1f0;
        if (arAvoidNode.flags & 1) {
            ShapeSetup f;
            f.flags.a = 0;
            f.flags.b = CombatMathUtilities_ShapeT_uiShapeType_3;
            f.flags.c = 0;
            CombatMathUtilities::ShapeHolder<Sphere> s(CombatMathUtilities_ShapeT_uiShapeType_4, f.flags, Sphere(arAvoidNode.x, arAvoidNode.y, arAvoidNode.z, arAvoidNode.radius),
                                 NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
            if (CombatMathUtilities::CalculateIntersection(*self, s.shape, fintersectionMult)) {
                
float cur = *nearest; if (fintersectionMult <= cur) cur = fintersectionMult; *nearest = cur;
                *result = (*minDist >= 0.0f && fintersectionMult * *mult >= *minDist) ? 1 : 0;
            }
        }
        return *result != 0;
    }
}   // namespace f4m_1410b9710

// @f4 0x1410b9870
// <lambda_5917634f4961025a63e03f4ff2e93e17>::operator()   combatutilities.cpp:3245
namespace f4m_1410b9880 {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410b9880
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_5917634f_op_call(ValueHolder_1410b9880** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410b9880

// @f4 0x1410b9da0
// <lambda_cb0c6d3a260a8fb387d6e56145add289>::operator()   combatutilities.cpp:3265
namespace f4m_1410b9db0 {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410b9db0
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_cb0c6d3a_op_call(ValueHolder_1410b9db0** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410b9db0

// @f4 0x1410ba030
// <lambda_ba5e84526369c3625ffcd28306980436>::operator()   combatutilities.cpp:3275
namespace f4m_1410ba040 {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410ba040
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_ba5e8452_op_call(ValueHolder_1410ba040** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410ba040

// @f4 0x1410ba250
// <lambda_855d791cd9faa814fb06c1f0a38b5e5b>::operator()   combatutilities.cpp:3285
namespace f4m_1410ba260 {
class TBO_InstanceData;

class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        bool IsFlag23Set() const { return (flags >> 23) & 1; }

        char pad000[0x110];
        uint32_t flags;  // 110
        char pad114[0x137 - 0x114];
        uint8_t type;  // 137
    };

    char pad01B[0x198 - 0x1B];
    InstanceData weaponData;  // 198
};

class BGSObjectInstance
{
public:
    TESForm* object;                 // 00
    TBO_InstanceData* instanceData;  // 08
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& instance);
};

bool lambda_855d791c_op_call(void* owner, const BGSObjectInstance& instance)
{
    if (CombatUtilities::IsOffensiveItem(instance)) {
        TESForm* object = instance.object;
        if (object->formType == 0x2B) {
            TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(object);
            uint8_t type = weapon->weaponData.type;
            if (type == 10 || type == 11) {
                return false;
            }
            bool flagSet =
                instance.instanceData
                    ? reinterpret_cast<const TESObjectWEAP::InstanceData*>(instance.instanceData)->IsFlag23Set()
                    : weapon->weaponData.IsFlag23Set();
            if (flagSet) {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1410ba260

// @f4 0x1410ba2c0
// <lambda_855d791cd9faa814fb06c1f0a38b5e5b>::<helper_func_cdecl>   combatutilities.cpp:3285
namespace f4m_1410ba2d0 {
struct Flags_1410ba2d0
{
	uint32_t low : 23;
	uint32_t bit23 : 1;
	uint32_t high : 8;
};

struct Base_1410ba2d0
{
	char pad00[0x1a];
	uint8_t type;			// 0x1a
};

struct Form_1410ba2d0 : Base_1410ba2d0
{
	char pad1b[0x2a8 - 0x1b];
	uint32_t flags;			// 0x2a8
	char pad2ac[0x2cf - 0x2ac];
	uint8_t kind;			// 0x2cf
};

struct Other_1410ba2d0
{
	char pad00[0x110];
	uint32_t flags;			// 0x110
};

struct Ref_1410ba2d0
{
	Form_1410ba2d0* form;	// 0x00
	Other_1410ba2d0* other;	// 0x08

	bool CombatUtilities_IsOffensiveItem();
	bool lambda_855d791c();
};

static inline bool Flag_1410ba2d0(uint32_t flags)
{
	return (flags >> 23) & 1;
}

bool Ref_1410ba2d0::lambda_855d791c()
{
	if (CombatUtilities_IsOffensiveItem())
	{
		Form_1410ba2d0* f = form;
		if (f->type != 0x2b || ((uint8_t)(f->kind - 10) > 1 && !(other ? Flag_1410ba2d0(other->flags) : Flag_1410ba2d0(f->flags))))
			return true;
	}
	return false;
}
}   // namespace f4m_1410ba2d0

// @f4 0x1410ba340
// <lambda_e8bcdb623ca9ad1d9aedf937bceb6ed4>::operator()   combatutilities.cpp:3285
namespace f4m_1410ba350 {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410ba350
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_e8bcdb62_op_call(ValueHolder_1410ba350** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410ba350

// @f4 0x1410ba600
// <lambda_275958fae783b4d2c087f71f114661bd>::operator()   combatutilities.cpp:3295
namespace f4m_1410ba610 {
struct ItemForm;

struct ItemFormDispatch
{
    void* formMethods[46];
    bool (*isUsable)(ItemForm* form);
};

struct ItemForm
{
    ItemFormDispatch* dispatch;
    uint64_t formFlags;
    uint32_t formId;
    uint32_t fileIndex;
    uint16_t revision;
    uint8_t type;
};

struct ValuedItem : ItemForm
{
    uint8_t itemData[0x90];
    int32_t value;
};

struct LinkedItem : ItemForm
{
    uint8_t itemData[0xb0];
    ValuedItem* item;
    uint8_t itemProperties[0x1f7];
    uint8_t itemClass;
};

struct ItemVariant
{
    ValuedItem* item;
    void* conditions;
    uint64_t flags;
};

struct VariantItem : ItemForm
{
    uint8_t itemData[0x50];
    ItemVariant variants[3];
};

int32_t TESShout_GetHighestVariation(VariantItem* form);

struct ItemFilter
{
    bool lambda_275958fa_op_call(ItemForm* const& candidate);
};

__forceinline bool HasValue(ItemForm* form)
{
    int type = form->type;
    switch (type)
    {
    case 0x18:
    case 0x19:
    case 0x1a:
        return static_cast<ValuedItem*>(form)->value > 0;

    case 0x2b:
    {
        LinkedItem* linked = static_cast<LinkedItem*>(form);
        if (linked->itemClass != 8)
            return true;
        if (!linked->item)
            return false;
        if (linked->item->value > 0)
            return true;
        return false;
    }

    case 0x2c:
        return true;

    case 0x7b:
    {
        VariantItem* variant = static_cast<VariantItem*>(form);
        ValuedItem* item = variant->variants[TESShout_GetHighestVariation(variant)].item;
        if (!item)
            return false;
        return item->value > 0;
    }
    }
    return false;
}

bool ItemFilter::lambda_275958fa_op_call(ItemForm* const& candidate)
{
    if (!candidate->dispatch->isUsable(candidate))
        return false;
    if (!HasValue(candidate))
        return false;
    return true;
}
}   // namespace f4m_1410ba610

// @f4 0x1410ba6d0
// <lambda_d3c7e9727c2a1d8c20a05f919382b544>::operator()   combatutilities.cpp:3295
namespace f4m_1410ba6e0 {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410ba6e0
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_d3c7e972_op_call(ValueHolder_1410ba6e0** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410ba6e0

// @f4 0x1410ba980
// <lambda_e3ac6f6d84d26a216dd9b9a412f0bc76>::operator()   combatutilities.cpp:3333
namespace f4m_1410ba990 {
// addr: 0x1410ba990
// src: public symbol name, PC_PDB_2019 0x1410ba990
// CombatUtilities.cpp, lambda over the equipped items: operator()(arEquippedItem)

class Actor;
class TESForm;
class BGSObjectInstance;

// CombatRange
struct CombatRange_1410ba990
{
    float fMin;
    float fMax;
};

// CombatUtilities::IsOffensiveItem
bool CombatUtilities_IsOffensiveItem(const BGSObjectInstance& arItem);
// CombatUtilities::CalculateItemRanges
void CombatUtilities_CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange_1410ba990& arRange, TESForm* apAmmo);

extern float DAT_142c48d68;

// Captures of the lambda, both by reference.
struct Lambda_1410ba990
{
    Actor** ppActor;
    float* pfMinRange;

    static float GetMaxItemRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        CombatRange_1410ba990 range = { 0.0f, 0.0f };
        CombatUtilities_CalculateItemRanges(apActor, arItem, range, 0);
        return range.fMax;
    }

    int lambda_e3ac6f6d_op_call(const BGSObjectInstance& arEquippedItem);
};

int Lambda_1410ba990::lambda_e3ac6f6d_op_call(const BGSObjectInstance& arEquippedItem)
{
    float fRange;
    if (CombatUtilities_IsOffensiveItem(arEquippedItem)) {
        fRange = GetMaxItemRange(*ppActor, arEquippedItem);
    } else {
        fRange = DAT_142c48d68;
    }
    float* pfMin = pfMinRange;
    *pfMin = !(*pfMin >= fRange) ? *pfMin : fRange;
    return 1;
}
}   // namespace f4m_1410ba990

// @f4 0x1410baa20
// <lambda_bb16ea952f954e02ce5f3468a5f5787b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410baa30 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_bb16ea95_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410baa30

// @f4 0x1410baaa0
// <lambda_2d362a1efbfb93fb4b34b9d9be26ce26>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410baab0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2d362a1e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410baab0

// @f4 0x1410bab20
// <lambda_0be706ab0b392b2942149049ce0b49e0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410bab30 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0be706ab_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bab30

// @f4 0x1410babb0
// <lambda_e283d8436139d032bd41d3b64318cdf2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410babc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e283d843_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410babc0

// @f4 0x1410bac00
// <lambda_e283d8436139d032bd41d3b64318cdf2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410bac10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e283d843(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410bac10

// @f4 0x1410bac80
// <lambda_91229bb5c8dd944c046c77668bcf95fb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410bac90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_91229bb5_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410bac90

// @f4 0x1410baca0
// <lambda_91229bb5c8dd944c046c77668bcf95fb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410bacb0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_91229bb5(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410bacb0

// @f4 0x1410bacf0
// <lambda_a0d8056ca87120cdbc7e3f629a2e6239>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410bad00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0d8056c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410bad00

// @f4 0x1410bad40
// <lambda_a0d8056ca87120cdbc7e3f629a2e6239>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410bad50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0d8056c(ManagedObject* const& object)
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
}   // namespace f4m_1410bad50

// @f4 0x1410bae00
// <lambda_03cb738501fa2b5f751ea82f33a08ff8>::operator()   aiprocess.h:1441
namespace f4m_1410bae10 {
struct EntryFilter1410bae10 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_03cb7385_op_call(const EntryFilter1410bae10* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1410bae10

// @f4 0x1410bae40
// <lambda_29aff8509afe6cce3a2ec602eb069bf1>::operator()   aiprocess.h:1453
namespace f4m_1410bae50 {
void BSTArray_Add_2(void* apArg1);

int lambda_29aff850_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1410bae50

// @f4 0x1410baf60
// <lambda_89419d5786a1edd332e79ab979e6da1c>::operator()   staticavoidnodemanager.h:143
namespace f4m_1410baf70 {
// addr: 0x1410baf70
// src: PC_PDB_2019 0x1410baf70
// src: public symbol name, PC_PDB_2019 0x1410baf70
// src: reasoned from the code, the element stride and the capture layout

// One element of the avoid node array (20 bytes).
struct AvoidNode_1410baf70 { char data[0x14]; };

// The array iterates through a small iterator that wraps the element pointer.
struct AvoidNodeArray_1410baf70 {
    AvoidNode_1410baf70* pData;
    unsigned long long uiCapacity;
    unsigned int uiSize;

    struct Iterator_1410baf70 {
        const AvoidNode_1410baf70* p;
        Iterator_1410baf70(const AvoidNode_1410baf70* a) : p(a) {}
        const AvoidNode_1410baf70& operator*() const { return *p; }
        Iterator_1410baf70& operator++() { ++p; return *this; }
        bool operator!=(const Iterator_1410baf70& o) const { return p != o.p; }
    };

    Iterator_1410baf70 begin() const
    {
        const AvoidNode_1410baf70* p = 0;
        if (uiSize) p = pData;
        return Iterator_1410baf70(p);
    }
    Iterator_1410baf70 end() const
    {
        const AvoidNode_1410baf70* p = 0;
        if (uiSize) p = pData + uiSize;
        return Iterator_1410baf70(p);
    }
};

// The captured context, an 8-byte value passed by value.
struct Context_1410baf70 { void* p; };

int lambda_5d91e673_op_call(Context_1410baf70 aContext, const AvoidNode_1410baf70* apNode);

// <lambda_89419d5786a1edd332e79ab979e6da1c>: captures the result by pointer and the context by value.
struct Lambda_1410baf70 {
    int* pResult;
    Context_1410baf70 context;
    int lambda_89419d57_op_call(void* __formal, const AvoidNodeArray_1410baf70* apAvoidNodeArray) const;
};

int Lambda_1410baf70::lambda_89419d57_op_call(void* __formal, const AvoidNodeArray_1410baf70* apAvoidNodeArray) const
{
    Context_1410baf70 c = context;
    int result = 1;
    for (const AvoidNode_1410baf70& node : *apAvoidNodeArray) {
        result = lambda_5d91e673_op_call(c, &node);
        if (result != 1) break;
    }
    *pResult = result;
    return *pResult;
}
}   // namespace f4m_1410baf70

// @f4 0x1410bb0a0
// <lambda_584bb344bd306e0634d9fe79d95a03a5>::operator()   combatutilities.cpp:3218
namespace f4m_1410bb0b0 {
class Actor;
class TESObjectREFR;
class TESForm;
class BGSObjectInstance;

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static float CalculateItemAccurateRange(Actor& arActor, TESObjectREFR* apTarget, const BGSObjectInstance& arItem, TESForm* apAmmo);
};

struct RangeContext
{
    Actor* pActor;
    TESObjectREFR** ppTarget;
};

struct MaxRangeFunctor
{
    void* unused;
    RangeContext* pContext;
    float* pMaxRange;

    int operator()(const BGSObjectInstance& arEquippedItem) const;
};

// src: PC_PDB_2019 0x1410bb0b0
int MaxRangeFunctor::operator()(const BGSObjectInstance& arEquippedItem) const
{
    if (CombatUtilities::IsOffensiveItem(arEquippedItem))
    {
        float range = CombatUtilities::CalculateItemAccurateRange(*pContext->pActor, *pContext->ppTarget, arEquippedItem, 0);
        float cur = *pMaxRange;
        *pMaxRange = cur > range ? cur : range;
    }
    return 1;
}
}   // namespace f4m_1410bb0b0

// @f4 0x1410bb120
// <lambda_287b762c5922e02e9a820989ac8f86ab>::operator()   combatutilities.cpp:3218
namespace f4m_1410bb130 {
struct Form_1410bb130
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x2cf - 0x1b];
    signed char kind;       // 0x2cf
};

struct Range_1410bb130
{
    float lo;
    float hi;
};

struct Inner_1410bb130 { void* first; };
struct Middle_1410bb130 { Inner_1410bb130* inner; };

void CombatUtilities_CalculateItemRanges(void* a, Form_1410bb130** form, Range_1410bb130* out, int flags);

class Visitor_1410bb130
{
public:
    char pad00[8];
    Inner_1410bb130** source;      // 0x08
    float* maxValue;                // 0x10

    int lambda_287b762c_op_call(Form_1410bb130** form);
};

int Visitor_1410bb130::lambda_287b762c_op_call(Form_1410bb130** form)
{
    Form_1410bb130* f = *form;
    if (f->type == 0x2b && (unsigned)(f->kind + 1) <= 7)
    {
        Inner_1410bb130* in = *source;
        Range_1410bb130 r; r.lo = 0.0f; r.hi = 0.0f;
        CombatUtilities_CalculateItemRanges(in->first, form, &r, 0);
        float v = r.hi;
        float cur = *maxValue;
        if (!(cur > v))
            cur = v;
        *maxValue = cur;
    }
    return 1;
}
}   // namespace f4m_1410bb130

// @f4 0x1410bb1b0
// <lambda_a25b16e56295beacef63de50d6f28608>::operator()   combatutilities.cpp:3218
namespace f4m_1410bb1c0 {
extern "C" void CombatUtilities_CalculateItemRanges(void* a, void* b, void* out, uint32_t flags);

struct Cls_1410bb1c0 {
    uint8_t unk00[8];
    void** unk08;
    float* unk10;
};

extern "C" int lambda_a25b16e5_op_call(Cls_1410bb1c0* self, void** param)
{
    uint8_t* rax = static_cast<uint8_t*>(*param);
    if (rax[0x1a] == 0x2b && rax[0x2cf] != 8) {
        void** p = self->unk08;
        void* rcx = *p;
        uint64_t local = 0;
        rcx = *static_cast<void**>(rcx);
        CombatUtilities_CalculateItemRanges(rcx, param, &local, 0);
        float* out = self->unk10;
        float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
        float xmm0 = *out;
        if (!(xmm0 > xmm1)) {
            xmm0 = xmm1;
        }
        *out = xmm0;
    }
    return 1;
}
}   // namespace f4m_1410bb1c0

// @f4 0x1410bb240
// <lambda_3a5c52fbee94af996709c5742eba377f>::operator()   combatutilities.cpp:3218
namespace f4m_1410bb250 {
class Actor;

class TBO_InstanceData
{
	public:
		uint8_t unk000[0x110];   // 000
};

class TESObjectWEAP : public TESForm
{
	public:
		class InstanceData : public TBO_InstanceData
		{
			public:
				uint32_t uiFlags;           // 110
				uint8_t unk114[0x23];       // 114
				uint8_t eType;              // 137
		};

		uint8_t unk020[0x178];   // 020
		InstanceData weaponData; // 198
};

class BGSObjectInstance
{
	public:
		TESForm* pObject;                 // 00
		TBO_InstanceData* pInstanceData;  // 08
};

class BGSEquippedItem
{
	public:
		BGSObjectInstance item;   // 00
};

class CombatRange
{
	public:
		CombatRange() : fMinRange( 0.0f ), fMaxRange( 0.0f ) {}

		float fMinRange;   // 0
		float fMaxRange;   // 4
};

class CombatUtilities
{
	public:
		static bool IsOffensiveItem( const BGSObjectInstance& arInstance );
		static void CalculateItemRanges( Actor* apActor, const BGSObjectInstance& arInstance, CombatRange& arRange, TESForm* apAmmo );
};

// What the lambda's captured reference points at: its first member is the actor.
struct CombatActorRef
{
	Actor* pActor;   // 00
};

// The closure of <lambda_3a5c52fbee94af996709c5742eba377f> (CombatUtilities.cpp).
struct ItemRangeClosure
{
	void* unk00;                 // 00
	CombatActorRef** ppOwner;    // 08
	float* pfMaxRange;           // 10

	int lambda_3a5c52fb_op_call( const BGSEquippedItem& arEquippedItem ) const;
};

inline bool IsWeaponExcluded( const TESObjectWEAP* apWeapon, const BGSObjectInstance& arInstance )
{
	if ( (uint8_t)( apWeapon->weaponData.eType - 10 ) <= 1 )
	{
		return true;
	}
	return arInstance.pInstanceData ? ( ( static_cast<const TESObjectWEAP::InstanceData*>( arInstance.pInstanceData )->uiFlags >> 23 ) & 1 ) != 0
	                                : ( ( apWeapon->weaponData.uiFlags >> 23 ) & 1 ) != 0;
}

// src: PC_PDB_2019 0x1410bb250
// <lambda_3a5c52fbee94af996709c5742eba377f>::operator()( arEquippedItem ): a lambda has no nameable type, so the
// body is written as a function taking its closure.
// The longest range the actor reaches with the item.
static __forceinline float GetItemMaxRange( Actor* apActor, const BGSObjectInstance& arInstance )
{
	CombatRange range;
	CombatUtilities::CalculateItemRanges( apActor, arInstance, range, 0 );
	return range.fMaxRange;
}

int ItemRangeClosure::lambda_3a5c52fb_op_call( const BGSEquippedItem& arEquippedItem ) const
{
	const ItemRangeClosure* pSelf = this;
	const BGSEquippedItem* const& rpItem = &arEquippedItem;
	if ( CombatUtilities::IsOffensiveItem( rpItem->item ) )
	{
		TESForm* pObject = rpItem->item.pObject;
		if ( pObject->cFormType == 0x2b )
		{
			TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>( pObject );
			if ( IsWeaponExcluded( pWeapon, rpItem->item ) )
			{
				return 1;
			}
		}
		CombatActorRef* pOwner = *pSelf->ppOwner;
		float fRange = GetItemMaxRange( pOwner->pActor, rpItem->item );
		float& rfMax = *pSelf->pfMaxRange;
		rfMax = rfMax > fRange ? rfMax : fRange;
	}
	return 1;
}
}   // namespace f4m_1410bb250

// @f4 0x1410bb3c0
// <lambda_b2c66f691e7c386bedd5efd9f789c2f0>::operator()   aiprocess.h:1441
namespace f4m_1410bb3d0 {
struct Form_1410bb3d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410bb3d0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1410bb3d0** form);

struct Functor_1410bb3d0
{
    const uint8_t* formType;
    Collector_1410bb3d0** collector;

    uint32_t operator()(Form_1410bb3d0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_b2c66f69_op_call(Functor_1410bb3d0* self, Form_1410bb3d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410bb3d0

// @f4 0x1410bb560
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,float>   bstarray.inl:641
namespace f4m_1410bb570 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
 ScrapHeap* pScrapHeap;
 void* pBuffer;
 unsigned int uiAllocSize;
};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
 BSNavmesh* pNavMesh;
 unsigned short usTriangle;
 BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& h):pNavMesh(h.pNavMesh),usTriangle(h.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
 int iEdgeIndex;
 BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& h):BSFastNavmeshTriHandle(h),iEdgeIndex(h.iEdgeIndex) {}
};
template<class A,class B> struct BSTTuple {
 A first; B second;
 BSTTuple(A a,B b):first(a),second(b) {}
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
 template<class A,class B> unsigned int Add(A aP0,B aP1);
};
typedef BSTTuple<BSFastNavmeshEdgeHandle,float> EdgeCost;
// src: PC_PDB_2019 0x1410bb570
template<> template<>
unsigned int BSTArray<EdgeCost,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,float>(BSFastNavmeshEdgeHandle aP0,float aP1) {
 BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
 unsigned int index=AddUninitialized(allocator,uiAllocSize,sizeof(EdgeCost));
 if(index!=~0u) {
  BSFastNavmeshEdgeHandle handle(aP0);
  new (static_cast<EdgeCost*>(pBuffer)+index) EdgeCost(handle,aP1);
 }
 return index;
}
}   // namespace f4m_1410bb570

// @f4 0x1410bb5e0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::Add<CombatMathUtilities::LineSegment,float>   bstarray.inl:641
namespace f4m_1410bb5f0 {
// src: PC_PDB_2019 0x1410bb5f0

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class LineSegment
{
public:
    LineSegment(const LineSegment& aSrc)
        : Start(aSrc.Start), Vector(aSrc.Vector), fSquaredLength(aSrc.fSquaredLength) {}

    NiPoint3 Start;         // 0x00
    NiPoint3 Vector;        // 0x0c
    float fSquaredLength;   // 0x18
};

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

class BSScrapArrayAllocator
{
public:
    void* unk00;        // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return data; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aFirst, aSecond);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x18
};

typedef BSTTuple<LineSegment, float> SegmentFloatPair;
typedef BSTArray<SegmentFloatPair, BSScrapArrayAllocator> SegmentFloatArray;

template unsigned int SegmentFloatArray::Add<LineSegment, float>(LineSegment aFirst, float aSecond);
}   // namespace f4m_1410bb5f0

// @f4 0x1410bb6a0
// AddUnique<BSFastNavmeshEdgeHandle,<lambda_733afe3c40835616cb419c31e67e8564>,BSScrapArrayAllocator>   bstarrayalg.h:381
namespace f4m_1410bb6b0 {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle_1410bb720
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator_1410bb720
{
    void* allocator;
    BSFastNavmeshEdgeHandle_1410bb720* data;
    unsigned int cap;
    unsigned int pad;
};

struct BSTArray_1410bb720 : public BSScrapArrayAllocator_1410bb720
{
    unsigned int size;
    unsigned int BSTArray_Add_3(const BSFastNavmeshEdgeHandle_1410bb720& v);
};

unsigned int AddUnique_f(BSTArray_1410bb720& arArray, const BSFastNavmeshEdgeHandle_1410bb720& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.BSTArray_Add_3(arValue);
    return r;
}
}   // namespace f4m_1410bb6b0

// @f4 0x1410bb710
// AddUnique<BSFastNavmeshEdgeHandle,<lambda_8437e6a0f87687313ce1686671d9fba6>,BSScrapArrayAllocator>   bstarrayalg.h:381
namespace f4m_1410bb720 {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle_1410bb720
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator_1410bb720
{
    void* allocator;
    BSFastNavmeshEdgeHandle_1410bb720* data;
    unsigned int cap;
    unsigned int pad;
};

struct BSTArray_1410bb720 : public BSScrapArrayAllocator_1410bb720
{
    unsigned int size;
    unsigned int BSTArray_Add_3(const BSFastNavmeshEdgeHandle_1410bb720& v);
};

unsigned int AddUnique_2(BSTArray_1410bb720& arArray, const BSFastNavmeshEdgeHandle_1410bb720& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.BSTArray_Add_3(arValue);
    return r;
}
}   // namespace f4m_1410bb720

// @f4 0x1410bb780
// AddUnique<BSFastNavmeshEdgeHandle,<lambda_a324ea0d93b611860d8958e04d07a230>,BSScrapArrayAllocator>   bstarrayalg.h:381
namespace f4m_1410bb790 {
struct BSFastNavmeshTriHandle {
    uint64_t handle;
    uint16_t index;

    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return handle == rhs.handle && index == rhs.index;
    }
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;
    int pad14;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& a_value);

    const T& operator[](uint32_t a_index) const {
        return reinterpret_cast<const T*>(this->data)[a_index];
    }
};

typedef struct {
    bool operator()(const BSFastNavmeshEdgeHandle& a, const BSFastNavmeshEdgeHandle& b) const {
        return static_cast<const BSFastNavmeshTriHandle&>(a) == static_cast<const BSFastNavmeshTriHandle&>(b);
    }
} Functor;

template <class T, class Allocator, class Predicate>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && index == (unsigned int)-1; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            index = i;
        }
    }
    return index;
}

// src: PC_PDB_2019 0x1410bb790
template <class T, class Predicate, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = Find(arArray, arValue, arFunctor);
    if (index == (unsigned int)-1) {
        index = arArray.Add(arValue);
    }
    return index;
}

template unsigned int AddUnique<BSFastNavmeshEdgeHandle, Functor, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
    const BSFastNavmeshEdgeHandle& arValue,
    const Functor& arFunctor
);
}   // namespace f4m_1410bb790

// @f4 0x1410bb7f0
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter const >   bsnavmeshraycast.h:78
namespace f4m_1410bb800 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight across the navmesh: blocked by edges of extra-info type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckNavmeshLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1 && edgeType != 2;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_1410bb800

// @f4 0x1410bbc50
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,CombatNavmeshUtilities::CheckPathingLineOfSightFilter const >   bsnavmeshraycast.h:78
namespace f4m_1410bbc60 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight for combat pathing: blocked by edges of extra-info type 1.  src: modding community (Buffout 4 PDB)
struct CheckPathingLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckPathingLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckPathingLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_1410bbc60

// @f4 0x1410bc0b0
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter const >   bsnavmeshraycast.h:78
namespace f4m_1410bc0c0 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

// The standard rules of combat pathing for crossing navmesh edges.  src: modding community (Buffout 4 PDB)
class CombatPathingSearchPolicyStandard {
public:
    // CombatPathingSearchPolicyStandard::CanCrossEdge  // src: modding community (Buffout 4 PDB)
    bool CombatPathingSearchPolicyStandard_CanCrossEdge(BSFastNavmeshEdgeHandle& from, BSFastNavmeshEdgeHandle& to);
};

namespace CombatNavmeshUtilities {
// Line of sight along a straight path: the edge must be crossable by the standard pathing rules, and not of extra-info
// type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckStraightPathLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return searchPolicy.CombatPathingSearchPolicyStandard_CanCrossEdge(from, to) && edgeType != 1 && edgeType != 2;
    }

    CombatPathingSearchPolicyStandard searchPolicy;
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_1410bc0c0

// @f4 0x1410bc540
// CombatUtilities::CheckDistance<Actor *,TESObjectREFR *>   combatutilities.h:209
namespace f4m_1410bc550 {
void  TESObjectREFR_GetWorldLocation(void* reference, NiPoint3* position); // fills the reference's position (callers give it 24 bytes)
float BGSWorldLocation_GetDistanceSquared(const NiPoint3* a, const NiPoint3* b); // distance

// src: reasoned (a float result with a type word)
struct FloatResult_1410bc550
{
    FloatResult_1410bc550(float v)
    {
        type = 0;
        value = v;
    }

    float    value; // 0x00
    uint32_t type;  // 0x04
};

// The distance between the two references.
FloatResult_1410bc550 CombatUtilities_CheckDistance(void* const* a, void* const* b)
{
    void* second = *b;
    NiPoint3 pa[2];
    TESObjectREFR_GetWorldLocation(*a, pa);
    NiPoint3 pb[2];
    TESObjectREFR_GetWorldLocation(second, pb);
    return FloatResult_1410bc550(BGSWorldLocation_GetDistanceSquared(pa, pb));
}
}   // namespace f4m_1410bc550

// @f4 0x1410bc650
// CombatNavmeshUtilities::CheckNavmeshLineOfSight<CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter>   combatutilities.cpp:1894
namespace f4m_1410bc660 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_f;

namespace CombatNavmeshUtilities {
    struct CheckNavmeshLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc660
    template<>
    bool CheckNavmeshLineOfSight<CheckNavmeshLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckNavmeshLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_f->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace f4m_1410bc660

// @f4 0x1410bc800
// CombatNavmeshUtilities::CheckNavmeshLineOfSight<CombatNavmeshUtilities::CheckPathingLineOfSightFilter>   combatutilities.cpp:1894
namespace f4m_1410bc810 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_f;

namespace CombatNavmeshUtilities {
    struct CheckPathingLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc810
    template<>
    bool CheckNavmeshLineOfSight<CheckPathingLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckPathingLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_f->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace f4m_1410bc810

// @f4 0x1410bc900
// CombatNavmeshUtilities::CheckNavmeshLineOfSight<CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter>   combatutilities.cpp:1917
namespace f4m_1410bc910 {
struct PathPosition;
struct NavmeshInfo;
struct Navmesh;
struct NavmeshReference;
struct NavmeshQueryFilter;

struct Point3
{
    float x;
    float y;
    float z;
};

struct NavmeshQueryResult
{
    NavmeshInfo* meshInfo;
    uint16_t triangle;
    NavmeshReference* meshReference;
    Point3 point;
};

struct PathPosition
{
    Point3 point;
    Navmesh* mesh;
    NavmeshReference* reference;
    NavmeshReference* owner;
    uint16_t triangle;
    bool valid;
};

bool BSPathingLocation_ResolveNavMeshInfo(const PathPosition* start);
bool BSPathingLocation_HasNavMeshData(const PathPosition* start);
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_4(const PathPosition* start, const Point3* target, NavmeshQueryResult* result, const NavmeshQueryFilter* filter);
Navmesh* BSNavmesh_QNavmeshInfo(NavmeshInfo* meshInfo);
PathPosition* BSPathingLocation_ctor(PathPosition* position, const Point3* point, Navmesh* mesh, uint16_t triangle);
void BSPathingLocation_op_assign(PathPosition* output, const PathPosition* position);
void BSPathingLocation_dtor(PathPosition* position);

bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_3(const PathPosition* start, const Point3* target, PathPosition* output, const NavmeshQueryFilter* filter)
{
    if (BSPathingLocation_ResolveNavMeshInfo(start) && BSPathingLocation_HasNavMeshData(start))
    {
        NavmeshQueryResult result;
        const bool reachedTarget = CombatNavmeshUtilities_CheckNavmeshLineOfSight_4(start, target, &result, filter);
        Navmesh* mesh = BSNavmesh_QNavmeshInfo(result.meshInfo);
        PathPosition position;
        BSPathingLocation_op_assign(output, BSPathingLocation_ctor(&position, &result.point, mesh, result.triangle));
        BSPathingLocation_dtor(&position);
        return reachedTarget;
    }

    BSPathingLocation_op_assign(output, start);
    return false;
}
}   // namespace f4m_1410bc910

// @f4 0x1410bc9b0
// CombatNavmeshUtilities::CheckNavmeshLineOfSight<CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter>   combatutilities.cpp:1894
namespace f4m_1410bc9c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_f;

namespace CombatNavmeshUtilities {
    class CheckStraightPathLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc9c0
    template<>
    bool CheckNavmeshLineOfSight<CheckStraightPathLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckStraightPathLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_f->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace f4m_1410bc9c0

// @f4 0x1410bcab0
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle,float>   bstarray.inl:1366
namespace f4m_1410bcac0 {
class ScrapHeap;
struct NavMeshInfo;
struct BSFastNavmeshTriangleHandle {
    const NavMeshInfo* mesh;
    unsigned short triangle;
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& other)
        : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
    BSFastNavmeshTriangleHandle surface;
    unsigned edge;
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x1410bcac0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, BSFastNavmeshEdgeHandle, float);
}   // namespace f4m_1410bcac0

// @f4 0x1410bcbd0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment,float>   bstarray.inl:1366
namespace f4m_1410bcbe0 {
class ScrapHeap;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 origin, direction;
    float length;
};
}
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& left, const B& right) : first(left), second(right) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410bcbe0
void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment, float>(
    unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::LineSegment aP0, float aP1)
{
    BSTTuple<CombatMathUtilities::LineSegment, float>* next = static_cast<BSTTuple<CombatMathUtilities::LineSegment, float>*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSTTuple<CombatMathUtilities::LineSegment, float>(aP0, aP1);
}
}   // namespace f4m_1410bcbe0

// @f4 0x1410bcdc0
// Find<BSFastNavmeshEdgeHandle,<lambda_733afe3c40835616cb419c31e67e8564>,BSScrapArrayAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:197
namespace f4m_1410bcdd0 {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct BSFastNavmeshTriHandle
{
    void* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgePredicateB
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgePredicateB, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgePredicateB&);
}   // namespace f4m_1410bcdd0

// @f4 0x1410bce20
// Find<BSFastNavmeshEdgeHandle,<lambda_8437e6a0f87687313ce1686671d9fba6>,BSScrapArrayAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:197
namespace f4m_1410bce30 {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct BSFastNavmeshTriHandle
{
    void* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgeFunctor
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgeFunctor, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgeFunctor&);
}   // namespace f4m_1410bce30

// @f4 0x1410bce80
// Find<BSFastNavmeshEdgeHandle,<lambda_a324ea0d93b611860d8958e04d07a230>,BSScrapArrayAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:197
namespace f4m_1410bce90 {
// A scratched array allocator base.  src: PC_PDB_2019 type
struct BSScrapArrayAllocator {
    uint8_t m_pad000[8];
};

// src: PC_PDB_2019 (BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    T* m_pData;                  // +0x08
    uint32_t m_uiField10;        // +0x10
    uint32_t m_uiField14;        // +0x14
    BSTArrayBase m_Base;         // +0x18

    unsigned int GetSize() const { return m_Base.size; }
    const T& operator[](unsigned int auiIndex) const { return m_pData[auiIndex]; }
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    uint64_t m_uData0;   // +0x00
    uint16_t m_uData1;   // +0x08
    uint8_t m_pad00a[6];
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;      // +0x10
    uint8_t m_pad014[4];
};

// The comparator the template is instantiated with.  src: reasoned name
struct EdgeEqual {
    bool operator()(const BSFastNavmeshEdgeHandle& arLeft,
                    const BSFastNavmeshEdgeHandle& arRight) const
    {
        return arLeft.m_uData0 == arRight.m_uData0 && arLeft.m_uData1 == arRight.m_uData1;
    }
};

// Finds the first element at or after aiStartIndex that satisfies arFunctor,
// returning -1 when there is none.
unsigned int Find_f(const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           const BSFastNavmeshEdgeHandle& arValue,
                           unsigned int aiStartIndex,
                           const EdgeEqual& arFunctor)
{
    unsigned int result = (unsigned int)-1;

    for (unsigned int i = aiStartIndex;
         i < arArray.GetSize() && result == (unsigned int)-1; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            result = i;
    }

    return result;
}
}   // namespace f4m_1410bce90

// @f4 0x1410bcee0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_287b762c5922e02e9a820989ac8f86ab> >   bstarray.h:712
namespace f4m_1410bcef0 {
class Actor;
class TESForm;

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    void* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form_1410bcef0 {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry_1410bcef0 {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter_1410bcef0 {
public:
    explicit Iter_1410bcef0(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_1410bcef0& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_1410bcef0& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_1410bcef0 {
    Iter_1410bcef0<Entry_1410bcef0> begin()
    {
        Entry_1410bcef0* first = 0;
        if (size) {
            first = data;
        }
        return Iter_1410bcef0<Entry_1410bcef0>(first);
    }
    Iter_1410bcef0<Entry_1410bcef0> end()
    {
        Entry_1410bcef0* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_1410bcef0<Entry_1410bcef0>(last);
    }

    Entry_1410bcef0* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_1410bcef0 {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is -1 to 6.
uint32_t BSTArray_ForEach(EntryArray_1410bcef0& a_array, const Functor_1410bcef0& a_functor)
{
    for (Entry_1410bcef0& entry : a_array) {
        Form_1410bcef0* form = reinterpret_cast<Form_1410bcef0*>(entry.item.object);
        if (form->formType == 0x2b) {
            switch (form->GetLevel()) {
            case -1:
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6: {
                Actor** const actor = *a_functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *a_functor.best;
                best = best > range.maxRange ? best : range.maxRange;
                break;
            }
            default:
                break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1410bcef0

// @f4 0x1410bcf90
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_2f4071ce1e7aa93fe795c979d4586da5> >   bstarray.h:712
namespace f4m_1410bcfa0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct EquippedItemObject
{
    uint8_t unk00[0x1A];
    uint8_t cFormType;
    uint8_t unk1B[0x2B4];
    int8_t cAnimType;
};

struct EquippedItem
{
    EquippedItemObject* pObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct OuterCapture
{
    bool* pbFound;
};

struct lambda_2f4071ce1e7aa93fe795c979d4586da5
{
    const uint8_t* pcFormType;
    OuterCapture* const* ppOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pcFormType)
        {
            OuterCapture* pOuter = *ppOuter;
            bool bMatch = false;
            int32_t iType = arItem.pObject->cAnimType;
            if (iType >= -1 && iType <= 6)
            {
                bMatch = true;
            }
            *pOuter->pbFound = bMatch;
            return *pOuter->pbFound ? BSContainer::kStop : BSContainer::kContinue;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data) + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

// src: PC_PDB_2019 0x1410bcfa0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<lambda_2f4071ce1e7aa93fe795c979d4586da5>(
    const lambda_2f4071ce1e7aa93fe795c979d4586da5& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const EquippedItem* pIter = begin();
    const EquippedItem* pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = functor(*pIter);
        if (eResult != BSContainer::kContinue)
        {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1410bcfa0

// @f4 0x1410bd030
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_3a5c52fbee94af996709c5742eba377f> >   bstarray.h:712
namespace f4m_1410bd040 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t lambda_3a5c52fb_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_2(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_3a5c52fb_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd040

// @f4 0x1410bd140
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_584bb344bd306e0634d9fe79d95a03a5> >   bstarray.h:712
namespace f4m_1410bd150 {
class Actor;
class TESObjectREFR;
class TESFile;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;

// src: modding community (form header and weapon form identifier)
class TESForm {
public:
    virtual ~TESForm();

    enum FormType : uint8_t {
        Weapon = 0x2B
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: reasoned name (partial layout through the base weapon's animation type)
class TESObjectWEAP : public TESForm {
public:
    // Unmapped weapon form components and default instance data.
    uint32_t : 32;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t : 32;
    uint16_t : 16;
    uint8_t : 8;
    // src: reasoned name (weapon types accepted by the gun range calculation)
    enum WeaponType : uint8_t {
        Gun = 7,
        AlternateGun = 9
    };
    WeaponType weaponType;

    bool IsRangedGun() const
    {
        return weaponType == Gun || weaponType == AlternateGun;
    }
};

// src: modding community (object and instance-data pair)
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 0x1412403e0
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

// src: reasoned name (an object instance stored with its equipment metadata)
class EquippedItem {
public:
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    EquippedItemData* equipData;
};

// src: reasoned name (minimum and maximum distances calculated together)
class CombatRange {
public:
    float minRange;
    float maxRange;

    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

// src: PC_PDB_2019 0x1410b8170
// src: PC_PDB_2019 0x1410b7a30
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range,
        TESForm* ammunition);
};

// src: PC_PDB_2019 0x1412403e0
class CombatAIFormulas {
public:
    static float CalcRangedGunAccurateRange(Actor& actor, TESObjectREFR* target,
        const BGSObjectInstanceT<TESObjectWEAP>& weapon);
};

extern const float DAT_142c48d68;

namespace BSContainer {
    // src: reasoned name (completion result of a full traversal)
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: reasoned name (captured actor, target and accumulated range)
struct AttackRangeContext {
    Actor& actor;
    TESObjectREFR*& target;
};

// src: reasoned name (tracks the longest accurate range across equipped items)
struct AccurateAttackRangeVisitor {
    const void* visitContext;
    const AttackRangeContext& context;
    float& maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& item = equipped.item;
        if (CombatUtilities::IsOffensiveItem(item)) {
            const AttackRangeContext& attack = context;
            TESObjectREFR* target = attack.target;
            Actor& actor = attack.actor;
            CombatRange range;
            CombatUtilities::CalculateItemRanges(&actor, item, range, nullptr);

            float itemRange = range.maxRange;
            const TESForm* object = item.object;
            float accurateRange = object && object->formType == TESForm::Weapon &&
                    static_cast<const TESObjectWEAP*>(object)->IsRangedGun()
                ? CombatAIFormulas::CalcRangedGunAccurateRange(actor, target,
                      static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(item))
                : DAT_142c48d68;
            if (itemRange >= accurateRange)
                itemRange = accurateRange;
            maxRange = maxRange > itemRange ? maxRange : itemRange;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1410bd150
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

template <>
template <>
BSContainer::ForEachResult
BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach(const AccurateAttackRangeVisitor& functor) const
{
    // Q14: Initialize both iterators before the independent begin and end checks.
    const EquippedItem* last = nullptr;
    const EquippedItem* first = nullptr;
    if (size != 0)
        first = static_cast<const EquippedItem*>(data);
    if (size != 0)
        last = static_cast<const EquippedItem*>(data) + size;
    for (; first != last; ++first) {
        if (functor(*first) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1410bd150

// @f4 0x1410bd250
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_9985ecde17fc25a6f425484f48e7dcc4> >   bstarray.h:712
namespace f4m_1410bd260 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_3(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd260

// @f4 0x1410bd2d0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_a25b16e56295beacef63de50d6f28608> >   bstarray.h:712
namespace f4m_1410bd2e0 {
class Actor;
class TESForm;

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    void* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form_1410bd2e0 {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry_1410bd2e0 {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter_1410bd2e0 {
public:
    explicit Iter_1410bd2e0(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_1410bd2e0& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_1410bd2e0& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_1410bd2e0 {
    Iter_1410bd2e0<Entry_1410bd2e0> begin()
    {
        Entry_1410bd2e0* first = 0;
        if (size) {
            first = data;
        }
        return Iter_1410bd2e0<Entry_1410bd2e0>(first);
    }
    Iter_1410bd2e0<Entry_1410bd2e0> end()
    {
        Entry_1410bd2e0* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_1410bd2e0<Entry_1410bd2e0>(last);
    }

    Entry_1410bd2e0* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_1410bd2e0 {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is not 8.
uint32_t BSTArray_ForEach_4(EntryArray_1410bd2e0& a_array, const Functor_1410bd2e0& a_functor)
{
    for (Entry_1410bd2e0& entry : a_array) {
        Form_1410bd2e0* form = reinterpret_cast<Form_1410bd2e0*>(entry.item.object);
        if (form->formType == 0x2b) {
            if (form->level != 8) {
                Actor** const actor = *a_functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *a_functor.best;
                best = best > range.maxRange ? best : range.maxRange;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1410bd2e0

// @f4 0x1410bd370
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_a33a0595dbba880eced599134eed3525> >   bstarray.h:712
namespace f4m_1410bd380 {
class BGSObjectInstance;

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

class CombatUtilities {
public:
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};

struct EquippedItem {
    uint64_t item0;
    uint64_t item8;
    uint64_t item10;
    uint64_t item18;
    uint64_t item20;
};

struct ActorHolder {
    Actor* actor;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern bool lambda_275958fa_op_call(void* ctx, const EquippedItem& item);

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

struct CalcRangeFunctor {
    void* filterCtx;
    ActorHolder** holder;
    float* maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        if (lambda_275958fa_op_call(filterCtx, equipped)) {
            const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1410bd380
BSContainer::ForEachResult BSTArray_ForEach_5(const BSTArray<EquippedItem, BSTArrayHeapAllocator>& arr, const CalcRangeFunctor& functor)
{
    const EquippedItem* last = 0;
    const EquippedItem* it = 0;
    if (arr.size != 0) {
        it = static_cast<const EquippedItem*>(arr.data);
    }
    if (arr.size != 0) {
        last = static_cast<const EquippedItem*>(arr.data) + arr.size;
    }
    for (; it != last; ++it) {
        functor(*it);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bd380

// @f4 0x1410bd410
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::ForEach<<lambda_ca9f379ed344cea9bae3f0aab47ec706> >   bstarray.h:700
namespace f4m_1410bd420 {
struct Element
{
    uint8_t unknown000[0x14];
};

struct Visitor
{
    uint64_t unknown000;
};

uint32_t lambda_5d91e673_op_call(uint64_t context, Element* element);

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_6(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_6(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = lambda_5d91e673_op_call(visitor->unknown000, element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd420

// @f4 0x1410bd490
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_dc037346d000907cf53285b08436038d> >   bstarray.h:712
namespace f4m_1410bd4a0 {
class Actor;
class TESForm;
class BGSObjectInstance;

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0), maxRange(0) {}
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);  // src: PC_PDB_2019 0x1410b8170
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};

struct EquippedItem {
    char item[0x28];
};

struct ActorHolder {
    Actor* actor;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

// Captures of the lambda in the combat utilities' range scan.
struct RangeScanLambda {
    void* unusedCapture;
    ActorHolder** holder;
    float* maxRange;

    ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
        if (CombatUtilities::IsOffensiveItem(inst)) {
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return kContinue;
    }
};

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<EquippedItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* first = 0;
        if (size)
            first = static_cast<const EquippedItem*>(data);
        return first;
    }
    const EquippedItem* end() const
    {
        const EquippedItem* last = 0;
        if (size)
            last = static_cast<const EquippedItem*>(data) + size;
        return last;
    }
};

// src: PC_PDB_2019 0x1410bd4a0
ForEachResult BSTArray_ForEach_7(const BSTArray<EquippedItem, BSTArrayHeapAllocator>* array, const RangeScanLambda& functor)
{
    const EquippedItem* it = array->begin();
    const EquippedItem* end = array->end();
    for (; it != end; ++it)
        functor(*it);
    return kContinue;
}
}   // namespace f4m_1410bd4a0

// @f4 0x1410bd530
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_e3ac6f6d84d26a216dd9b9a412f0bc76> >   bstarray.h:712
namespace f4m_1410bd540 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class Actor;
class TESForm;

class BGSObjectInstance
{
public:
    void* pObject;
    void* pInstanceData;
};

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;
    float fMaxRange;
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static void CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange& arRange, TESForm* apAmmo);

    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        CombatRange range;
        CalculateItemRanges(apActor, arItem, range, 0);
        return range.fMaxRange;
    }
};

extern float DAT_142c48d68;

struct EquippedItem
{
    BGSObjectInstance kItem;
    void* pSlot;
    void* pItemData;
    uint32_t uiStackID;
};

struct FindMinimumItemRange
{
    Actor*& pActor;
    float& fMinimumRange;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        float fRange;
        if (CombatUtilities::IsOffensiveItem(arItem.kItem))
        {
            fRange = CombatUtilities::CalculateItemMaxRange(pActor, arItem.kItem);
        }
        else
        {
            fRange = DAT_142c48d68;
        }
        float fMin = fMinimumRange;
        if (fMin >= fRange)
        {
            fMin = fRange;
        }
        fMinimumRange = fMin;
        return BSContainer::kContinue;
    }
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data);
        }
        return p;
    }

    const EquippedItem* end() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data) + this->size;
        }
        return p;
    }

    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& aFunctor) const;
};

// src: PC_PDB_2019 0x1410bd540
BSContainer::ForEachResult EquippedItemArray::ForEach(const FindMinimumItemRange& aFunctor) const
{
    const EquippedItem* it = begin();
    const EquippedItem* last = end();
    for (; it != last; ++it)
    {
        if (aFunctor(*it) != BSContainer::kContinue)
        {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bd540

// @f4 0x1410bd5d0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<CheckMagicFunctor>   bstarray.h:688
namespace f4m_1410bd5e0 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t CheckMagicFunctor_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_8(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_8(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->CheckMagicFunctor_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd5e0

// @f4 0x1410bd700
// BGSEquipSlot::ForEachBaseSlot<<lambda_8c31f8fff3f6eecf07c98a1653aa4e25>,<lambda_e860b016f30f768fd1d19b2118676c9b> >   bgsequipslot.h:126
namespace f4m_1410bd710 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1410bd710

// @f4 0x1410bdb10
// AIProcess::ForEachEquippedItem<<lambda_a33a0595dbba880eced599134eed3525> >   aiprocess.h:1423
namespace f4m_1410bdb20 {
// Acquires the lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct EventHandler {
    int BSTArray_ForEach_5(void* event);
};

struct LockedHandlerOwner {
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();
    EventHandler* AIProcess_GetEquippedItemArray();
    int AIProcess_ForEachEquippedItem_3(void* event);
};

int LockedHandlerOwner::AIProcess_ForEachEquippedItem_3(void* event) {
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock();
    if (lock)
        BSSpinLock_Lock(lock, 0);
    int result;
    EventHandler* handler = AIProcess_GetEquippedItemArray();
    if (handler)
        result = handler->BSTArray_ForEach_5(event);
    else
        result = 1;
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1410bdb20

// @f4 0x1410bdd30
// AIProcess::ForEachEquippedItem<<lambda_e3ac6f6d84d26a216dd9b9a412f0bc76> >   aiprocess.h:1423
namespace f4m_1410bdd40 {
// Lock-protected helper: acquires a guard, runs two callbacks and releases the guard.
// src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t reserved);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* arg);
void* AIProcess_GetEquippedItemArray(void* arg);
int BSTArray_ForEach_9(void* object, void* value);

int AIProcess_ForEachEquippedItem_4(void* arg1, void* arg2)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(arg1);
    if (lock)
        BSSpinLock_Lock(lock, 0);

    void* object = AIProcess_GetEquippedItemArray(arg1);
    int result;
    if (object)
        result = BSTArray_ForEach_9(object, arg2);
    else
        result = 1;

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1410bdd40

// @f4 0x1410bde50
// AIProcess::ForEachEquippedWeapon<<lambda_030d3816b443b0c4098a2f04d7b000d3> >   aiprocess.h:1452
namespace f4m_1410bde60 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_1410bde60

// @f4 0x1410bde70
// AIProcess::ForEachEquippedWeapon<<lambda_c6b2b5f481ebabeeafd251b9c68b0189> >   aiprocess.h:1452
namespace f4m_1410bde80 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_2(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_2(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_2(process, 0x2b, &slot);
}
}   // namespace f4m_1410bde80

// @f4 0x1410bde90
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1505
namespace f4m_1410bdea0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

struct StaticAvoidNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* a_cur) : m_cur(a_cur) {}
    const T& operator*() const { return *m_cur; }
    const T* operator->() const { return m_cur; }
    BSTArrayConstIterator& operator++() { ++m_cur; return *this; }
    bool operator!=(const BSTArrayConstIterator& a_rhs) const { return m_cur != a_rhs.m_cur; }
private:
    const T* m_cur;
};

struct StaticAvoidNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    typedef BSTArrayConstIterator<StaticAvoidNode> const_iterator;

    const_iterator begin() const
    {
        // Q14: ternary avoids early return altering inner-loop register priorities
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data) + size);
    }

    template <class Fn>
    BSContainer::ForEachResult ForEach(const Fn& a_fn) const
    {
        BSContainer::ForEachResult res = BSContainer::Continue;
        for (const_iterator node = begin(), nodeEnd = end(); node != nodeEnd; ++node)
        {
            res = a_fn(*node);
            if (res != BSContainer::Continue)
            {
                break;
            }
        }
        return res;
    }
};

struct AvoidTableEntry
{
    const void* key;
    StaticAvoidNodeArray* value;
    uint64_t next;
};

struct AvoidTable
{
    uint32_t unk00;
    uint32_t m_size;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    AvoidTableEntry* m_entries;

    struct ConstIterator
    {
        const AvoidTableEntry* m_cur;
        const AvoidTableEntry* m_end;

        ConstIterator(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
            : m_cur(a_cur), m_end(a_end)
        {
        }

        const AvoidTableEntry& operator*() const { return *m_cur; }
        const AvoidTableEntry* operator->() const { return m_cur; }

        static bool IsUnoccupied(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
        {
            return a_cur < a_end && !a_cur->next;
        }

        ConstIterator& operator++()
        {
            do
            {
                ++m_cur;
            } while (m_cur < m_end && !m_cur->next);
            return *this;
        }

        bool operator!=(const ConstIterator& a_rhs) const { return m_cur != a_rhs.m_cur; }
    };

    ConstIterator begin() const
    {
        const AvoidTableEntry* cur = 0;
        const AvoidTableEntry* endPtr = 0;
        if (m_entries)
        {
            cur = m_entries;
            endPtr = m_entries + m_size;
            while (ConstIterator::IsUnoccupied(cur, endPtr))
            {
                ++cur;
            }
        }
        return ConstIterator(cur, endPtr);
    }

    ConstIterator end() const
    {
        const AvoidTableEntry* endPtr = m_entries ? m_entries + m_size : 0;
        return ConstIterator(endPtr, endPtr);
    }

    template <class Fn>
    void ForEachImpl(const Fn& a_functor) const;
};

struct AvoidInnerFunctor;
extern "C" BSContainer::ForEachResult lambda_5d91e673_op_call(AvoidInnerFunctor* self, const StaticAvoidNode* node);

struct AvoidInnerWrapper
{
    AvoidInnerFunctor* fn;

    BSContainer::ForEachResult operator()(const StaticAvoidNode& node) const
    {
        return lambda_5d91e673_op_call(fn, &node);
    }
};

struct AvoidForEachFunctor
{
    BSContainer::ForEachResult* result;
    AvoidInnerFunctor* inner;

    BSContainer::ForEachResult operator()(const AvoidTableEntry& entry) const
    {
        AvoidInnerWrapper w = { inner };
        *result = entry.value->ForEach(w);
        return *result;
    }
};

// src: PC_PDB_2019 0x1410bdea0
template <>
void AvoidTable::ForEachImpl<AvoidForEachFunctor>(const AvoidForEachFunctor& a_functor) const
{
    ConstIterator it = begin();
    ConstIterator endIt = end();
    BSContainer::ForEachResult res = BSContainer::Continue;
    while (it != endIt && res == BSContainer::Continue)
    {
        res = a_functor(*it);
        ++it;
    }
}
}   // namespace f4m_1410bdea0

// @f4 0x1410bdfa0
// BSScrapArray<BSTTuple<BSFastNavmeshEdgeHandle,float> >::BSScrapArray<BSTTuple<BSFastNavmeshEdgeHandle,float> >   bsscraparray.inl:35
namespace f4m_1410bdfb0 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_ctor(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace f4m_1410bdfb0

// @f4 0x1410be010
// BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment,float> >::BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment,float> >   bsscraparray.inl:35
namespace f4m_1410be020 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment,float>>: a BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>, BSScrapArrayAllocator>.
class BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray* BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSTTuple<CombatMathUtilities::LineSegment,float>) */);
    return this;
}
}   // namespace f4m_1410be020

// @f4 0x1410be080
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1410be090 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
class BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
    return this;
}
}   // namespace f4m_1410be090

// @f4 0x1410be0f0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1410be100 {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

void BSTArrayBase_ctor(BSTArrayBase* base); // constructor
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// A scrap-heap array of 32-byte items.
struct Array_1410be100 : BSScrapArrayAllocator, BSTArrayBase
{
    Array_1410be100* BSTArray_ctor(uint32_t count);
};

// Constructor: an empty array, then room for count items.
Array_1410be100* Array_1410be100::BSTArray_ctor(uint32_t count)
{
    allocator = NULL;
    data = NULL;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 0x20);
    return this;
}
}   // namespace f4m_1410be100

// @f4 0x1410be2e0
// CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter::CheckStraightPathLineOfSightFilter   combatutilities.cpp:1877
namespace f4m_1410be2f0 {
extern "C" void CombatPathingSearchPolicyStandard_Setup(void* self, void* arg);

struct FUN_1410be2f0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

extern "C" FUN_1410be2f0_Struct* CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor(FUN_1410be2f0_Struct* self, uint8_t* arg)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0x10000;
    self->unk14 = 0;
    void* pass = (arg[0x1A] == 0x41) ? arg : nullptr;
    CombatPathingSearchPolicyStandard_Setup(self, pass);
    return self;
}
}   // namespace f4m_1410be2f0

// @f4 0x1410be320
// CombatMathUtilities::HalfSpace::HalfSpace   combatmathutilities.h:303
namespace f4m_1410be330 {
extern const NiPoint3 NiPoint3_ZERO;
extern unsigned int CombatMathUtilities_ShapeT_uiShapeType;

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT() : value(0) {}
    T value;
};

namespace CombatMathUtilities {
class Shape {
public:
    Shape(unsigned int type) : usID(0), ucType(static_cast<unsigned char>(type)) {}
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

template <class T>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(CombatMathUtilities_ShapeT_uiShapeType) {}
};

class Plane {
public:
    Plane() {
        Normal.x = NiPoint3_ZERO.x;
        Normal.y = NiPoint3_ZERO.y;
        Normal.z = NiPoint3_ZERO.z;
    }
    NiPoint3 Normal;
    float fPosition;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    HalfSpace(const NiPoint3& arPoint, float afAngle);
    Plane m_Plane;
    NiPoint3 Point;
};

// src: PC_PDB_2019 0x1410be330
HalfSpace::HalfSpace(const NiPoint3& arPoint, float afAngle) {
    const float x = m_Plane.Normal.x = sinf(afAngle);
    const float y = cosf(afAngle);
    m_Plane.Normal.y = y;
    // Q14: Accumulate the distance and copy the point component by component.
    float distance = x * arPoint.x;
    distance += y * arPoint.y;
    distance += m_Plane.Normal.z * arPoint.z;
    m_Plane.fPosition = distance;
    Point.x = arPoint.x;
    Point.y = arPoint.y;
    Point.z = arPoint.z;
}
}
}   // namespace f4m_1410be330

// @f4 0x1410be440
// CombatMathUtilities::Plane::Plane   combatmathutilities.h:83
namespace f4m_1410be450 {
// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: Gamebryo (NiPlane: normal and constant, normal . p = constant)
class NiPlane
{
public:
    NiPlane() : normal(NiPoint3_ZERO) {}

    NiPoint3 normal;  // 00
    float constant;   // 0c
};

// Builds the vertical plane through a point whose horizontal normal points along a heading angle.
NiPlane CombatMathUtilities_Plane_ctor(const NiPoint3& point, float heading)
{
    NiPlane plane;
    plane.normal.x = sinf(heading);
    plane.normal.y = cosf(heading);
    plane.constant = plane.normal.y * point.y + plane.normal.x * point.x + point.z * plane.normal.z;
    return plane;
}
}   // namespace f4m_1410be450

// @f4 0x1410be4e0
// ProjectileLOSCollector::ProjectileLOSCollector   combatutilities.cpp:466
namespace f4m_1410be4f0 {
class hknpBSWorld;

struct hknpBodyIdDiscriminant;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<unsigned int,0x7fffffff,hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short,0xffff,hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;
    uint32_t m_hitResult;

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_fraction = 3.40282e+38f;
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpClosestHitCollector() { hknpClosestHitCollector::reset(); }
    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_closestHit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_closestHit;
    hkBool m_hasHit;
};

class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    ProjectileLOSCollector(const hknpBSWorld* apWorld, float afProjectileForce);
    virtual ~ProjectileLOSCollector();
    virtual void addHit(const hknpCollisionResult& hit);

    const hknpBSWorld* pWorld;
    float fProjectileForce;
};

// src: PC_PDB_2019 0x1410be4f0
ProjectileLOSCollector::ProjectileLOSCollector(const hknpBSWorld* apWorld, float afProjectileForce)
    : fProjectileForce(afProjectileForce)
{
    pWorld=apWorld;
}
}   // namespace f4m_1410be4f0

// @f4 0x1410be5d0
// hknpBSCustomCollisionFilter::hknpBSCustomCollisionFilter   bhkcollisionfilter.h:326
namespace f4m_1410be5e0 {
// src: RTTI (vtable ??_7hknpBSCustomCollisionFilter@@6B@)
class hknpBSCustomCollisionFilter
{
public:
    hknpBSCustomCollisionFilter() throw();
    virtual ~hknpBSCustomCollisionFilter() throw();

    uint32_t memSizeAndRefCount;    // 0x08
    uint32_t pad0c;
    uint8_t type;                   // 0x10
    uint8_t pad11[7];
    void* c;                        // 0x18
    uint32_t d;                     // 0x20
    uint8_t e;                      // 0x24
};

hknpBSCustomCollisionFilter::hknpBSCustomCollisionFilter() throw()
{
    memSizeAndRefCount = 0xffff0001;
    type = 4;
    c = 0;
    d = 0;
    e = 0;
}
}   // namespace f4m_1410be5e0

// @f4 0x1410be600
// BSScrapArray<BSTTuple<BSFastNavmeshEdgeHandle,float> >::~BSScrapArray<BSTTuple<BSFastNavmeshEdgeHandle,float> >
namespace f4m_1410be610 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1410be610

// @f4 0x1410be630
// BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment,float> >::~BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment,float> >
namespace f4m_1410be640 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1410be640

// @f4 0x1410be660
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1410be670 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1410be670

// @f4 0x1410be690
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1410be6a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1410be6a0

// @f4 0x1410be7d0
// CheckMagicFunctor::operator()   combatutilities.cpp:1366
namespace f4m_1410be7e0 {
// src: PC_PDB_2019 0x1410be7e0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;   // +0x1a
};

class TESObjectWEAP : public TESForm
{
public:
    char pad1b[0x2cf - 0x1b];
    unsigned char ucWeaponType;   // +0x2cf
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    void* pInstanceData;
};

class EquippedItem
{
public:
    BGSObjectInstance Item;        // +0x00
    const void* pEquipSlot;        // +0x10
    unsigned int EquipIndex;       // +0x18
    void* spData;                  // +0x20
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arInstance);
};

template <class T>
class CombatFlagsT
{
public:
    bool IsSet(int aiBit) const { return (Flags & (1 << aiBit)) != 0; }
    void Set(int aiBit, bool abValue)
    {
        if (abValue)
            Flags |= 1 << aiBit;
        else
            Flags &= ~(1 << aiBit);
    }
    T Flags;
};

class CheckMagicFunctor
{
public:
    enum
    {
        kCheckSpell = 0,
        kCheckStaff = 1,
        kCheckGrenade = 2,
        kCheckScroll = 3,
        kFound = 31
    };

    BSContainer::ForEachResult operator()(const EquippedItem& arItem);

    CombatFlagsT<int> Flags;
};

BSContainer::ForEachResult CheckMagicFunctor::operator()(const EquippedItem& arItem)
{
    if (CombatUtilities::IsOffensiveItem(arItem.Item)) {
        TESForm* pObject = arItem.Item.pObject;
        switch (pObject->ucFormType) {
        case 0x19:
            Flags.Set(kFound, Flags.IsSet(kCheckSpell));
            break;
        case 0x7b:
            Flags.Set(kFound, Flags.IsSet(kCheckStaff));
            break;
        case 0x1a:
            Flags.Set(kFound, Flags.IsSet(kCheckScroll));
            break;
        case 0x2b:
            Flags.Set(kFound, Flags.IsSet(kCheckGrenade) && static_cast<TESObjectWEAP*>(pObject)->ucWeaponType == 8);
            break;
        }
    }
    return Flags.IsSet(kFound) ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1410be7e0

// @f4 0x1410be8a0
// CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter::operator()   combatutilities.cpp:1880
namespace f4m_1410be8b0 {
// Checks the arguments.  src: reasoned name
extern "C" bool CombatPathingSearchPolicyStandard_CanCrossEdge(void* a1, void* a2, void* a3);

// Reports whether the check passes and the mode is not 1 or 2.
// src: reasoned name
bool CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_op_call(void* a1, void* a2, void* a3, int a4)
{
    if (CombatPathingSearchPolicyStandard_CanCrossEdge(a1, a2, a3) && (unsigned int)(a4 - 1) > 1)
        return true;
    return false;
}
}   // namespace f4m_1410be8b0

// @f4 0x1410be8d0
// ProjectileLOSCollector::`scalar deleting destructor'
namespace f4m_1410be8e0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI ProjectileLOSCollector; REASONED destroys the object and conditionally releases its storage.
void* DeleteProjectileLOSCollector(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        const uint32_t size = 144;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1410be8e0

// @f4 0x1410be910
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1410be920 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
};



unsigned int BSTArray_Add_4(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x18);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u8 = (unsigned short)apArg1->u8;
	v1->u10 = apArg1->u10;
	}
	return r0;
}
}   // namespace f4m_1410be920

// @f4 0x1410be980
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410be990 {
struct BSTTupleBSFastNavmeshEdgeHandleFloat;  // BSTTuple<BSFastNavmeshEdgeHandle,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
struct BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
}
}   // namespace f4m_1410be990

// @f4 0x1410be9c0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410be9d0 {
struct BSTTupleCombatMathUtilities_LineSegmentFloat;  // BSTTuple<CombatMathUtilities::LineSegment,float>
class ScrapHeap;

// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>, BSScrapArrayAllocator>
struct BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<CombatMathUtilities::LineSegment,float>) */);
}
}   // namespace f4m_1410be9d0

// @f4 0x1410bea00
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1410bea10 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1410bea10

// @f4 0x1410bea30
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1410bea40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1410bea40

// @f4 0x1410beac0
// TESShout::GetHighestVariationSpell   tesshout.h:131
namespace f4m_1410bead0 {
extern "C" {
    int32_t TESShout_GetHighestVariation(void* self);
}

struct FUN_1410bead0_Struct {
    uint8_t unk00[0x70];
    void* data[0x10];
};

extern "C" void* TESShout_GetHighestVariationSpell(FUN_1410bead0_Struct* self)
{
    int32_t count = TESShout_GetHighestVariation(self);
    uint64_t index = (uint64_t)count * 3;
    return self->data[index];
}
}   // namespace f4m_1410bead0

// @f4 0x1410beaf0
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1410beb00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1410beb00

// @f4 0x1410beb30
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1410beb40 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1410beb40

// @f4 0x1410beb70
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1410beb80 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void BSTArray_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rdx_dest = *(void**)((uint8_t*)param_rcx + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)param_rcx + 0x18);

    BSTArrayBase_MoveItems(param_rcx_adj, param_rdx_dest, param_rdx, param_r8, param_r9, 0x20);
}
}   // namespace f4m_1410beb80

// @f4 0x1410bec70
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1410bec80 {
void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x20);
    base->size -= count;
}
}   // namespace f4m_1410bec80

// @f4 0x1410becf0
// ProjectileLOSCollector::addHit   combatutilities.cpp:471
namespace f4m_1410bed00 {
// src: PC_PDB_2019, world getter signatures and 32-bit body and motion indices
struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpMotionId
{
    uint32_t m_value;
};

// src: PC_PDB_2019, collision result layout and collector symbols
struct hknpCollisionQueryType
{
    enum Enum { Unknown };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint32_t m_shapeKey;
        uint16_t m_materialId;
        uint32_t m_collisionFilterInfo;
        uint64_t m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual void addHit(const hknpCollisionResult& hit);
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

protected:
    uint32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);

protected:
    hknpCollisionResult m_hit;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpShape;

// src: reasoned from the body stride, motion index and Havok body symbols
class hknpBody
{
public:
    enum Flags { STATIC = 1, KEYFRAMED = 4 };

    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint16_t m_aabbMin[4];
    uint16_t m_aabbMax[4];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    uint32_t m_broadPhaseId;
    uint16_t m_materialId;
    uint8_t m_qualityId;
    uint8_t m_shapeSizeDiv16;
    uint32_t m_motionToBodyRotation;
    uint64_t m_userData;
    hkVector4f m_motionToBodyTranslation;
};

// src: reasoned from the inertia and mass load, motion stride and velocity symbols
class hknpMotion
{
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    float m_massFactor;
    float m_maxLinearAcceleration;
    uint32_t m_firstAttachedBodyId;
    uint16_t m_motionPropertiesId;
    uint16_t m_solverId;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    __forceinline float getMass() const
    {
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(inverseInertiaAndMass.getComponent<3>());
        return mass.getReal();
    }
};

// src: PC_PDB_2019, threaded read and world access symbols
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned from the scoped read checks around world lookups
    class ScopedReadAccess
    {
    public:
        __forceinline explicit ScopedReadAccess(hknpThreadSafetyCheck* check) : m_check(check)
        {
            m_check->acquireReadAccess();
        }

        __forceinline ~ScopedReadAccess()
        {
            m_check->releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck* m_check;
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(&m_threadSafetyCheck);
        return m_bodies[static_cast<int>(bodyId.m_value)];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(&m_threadSafetyCheck);
        return m_motions[static_cast<int>(motionId.m_value)];
    }

private:
    std::aligned_storage<0x20 - sizeof(hkReferencedObject), 8>::type m_worldSettings;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0xe0 - 0x20 - sizeof(hkArray<hknpBody>), 8>::type m_bodyManagerState;
    hkArray<hknpMotion> m_motions;
    std::aligned_storage<0x690 - 0xe0 - sizeof(hkArray<hknpMotion>), 8>::type m_simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: RTTI, game-specific Havok world
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019, ScaleGameplayImpulseForce symbol
class TESHavokUtilities
{
public:
    static float ScaleGameplayImpulseForce(float force, uint32_t filterInfo, float mass, bool applyLimit);
};

extern const float DAT_143725ef8;

// src: PC_PDB_2019 0x1410bed00
class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    const hknpBSWorld* pWorld;
    float fProjectileForce;
};

// src: PC_PDB_2019 0x1410bed00
void ProjectileLOSCollector::addHit(const hknpCollisionResult& arHit)
{
    if (m_hit.m_fraction > arHit.m_fraction)
    {
        // src: reasoned from the collision filter layer tests
        enum CollisionLayer
        {
            LayerMask = 0x7f,
            Clutter = 4,
            Debris = 29,
            IgnoredLayer = 64
        };

        const uint32_t layer = arHit.m_hitBodyInfo.m_collisionFilterInfo & LayerMask;
        if ((layer == Clutter || layer == Debris) && !(0.0f >= fProjectileForce))
        {
            const hknpBody& body = pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);
            if (!(body.m_flags & (hknpBody::STATIC | hknpBody::KEYFRAMED)))
            {
                const float mass = pWorld->getMotion(body.m_motionId).getMass();
                const float scaledForce = TESHavokUtilities::ScaleGameplayImpulseForce(
                    fProjectileForce, arHit.m_hitBodyInfo.m_collisionFilterInfo, mass, true);
                if (!(mass >= DAT_143725ef8 * scaledForce))
                    return;
            }
        }

        if (layer != IgnoredLayer)
            hknpClosestHitCollector::addHit(arHit);
    }
}
}   // namespace f4m_1410bed00

// @f4 0x142abb290
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abb2a0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142abb2a0

// @f4 0x142abb2c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abb2d0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abb2d0

// @f4 0x142abb2d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abb2e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abb2e0

// @f4 0x142abb2e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142abb2f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abb2f0

// @f4 0x142abb2f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abb300 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abb300

// @f4 0x142abb300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abb310 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abb310

// @f4 0x142abb310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142abb320 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142abb320

// @f4 0x142abb320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abb330 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142abb330

// @f4 0x142abb330
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abb340 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abb340

// @f4 0x142abb350
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142abb360 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142abb360

// @f4 0x142abb370
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abb380 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abb380

// @f4 0x142abb390
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142abb3a0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142abb3a0

// @f4 0x142abb3b0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142abb3c0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142abb3c0

// @f4 0x142abb3d0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142abb3e0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142abb3e0

// @f4 0x142abb3f0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142abb400 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142abb400

// @f4 0x142abb410
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abb420 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abb420

// @f4 0x142abb540
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abb550 {
extern const float DAT_142c48d60;
extern const float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Static initializer: stores the ratio of two constants in a global float.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142abb550

// @f4 0x142abb6b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abb6c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abb6c0

// @f4 0x142abb6d0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142abb6e0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142abb6e0

// @f4 0x142abb760
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abb770 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abb770

// @f4 0x142abb780
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abb790 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abb790

// @f4 0x142abb7a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abb7b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8814;
extern float DAT_145ad8818;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8814 = fBS2HkScaleSC_f;
	DAT_145ad8818 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abb7b0

// @f4 0x142abb7d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abb7e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8804;
extern float DAT_145ad8808;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8804 = fHk2BSScaleSC;
	DAT_145ad8808 = fHk2BSScaleSC;
}
}   // namespace f4m_142abb7e0

// @f4 0x142beb020
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb030 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142beb030() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142beb030

// @f4 0x142beb080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb090

// @f4 0x142beb090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142beb0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb0a0

// @f4 0x142beb0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb0b0

// @f4 0x142beb0b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142beb0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142beb0c0

// @f4 0x142beb0c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142beb0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142beb0d0

// @f4 0x142beb0d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142beb0e0
