#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiRefObject.h"
#include <new>
#include <emmintrin.h>

// @f4 0x140ca6790
// ActorUtils::ApplyActorRotation   actorutils.cpp:736
namespace f4m_140ca67a0 {
// src: PC_PDB_2019 0x140ca67a0

class NiMatrix3 {
public:
    float m[3][4];
};

class Actor {
public:
    static NiMatrix3& GetActorOrientation(NiPoint3 const& arRotation, NiMatrix3& arMatrix);
};

class BSUtilities {
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int uiAxis);
};

namespace ActorUtils {

void ApplyActorRotation(NiPoint3 const& arActorRotation, NiPoint3& arVector)
{
    if (arActorRotation.x == 0.0f && arActorRotation.y == 0.0f)
    {
        return BSUtilities::RotateVector(arVector, -arActorRotation.z, 2u);
    }
    else
    {
        NiMatrix3 actorOrientation;
        NiMatrix3& mat = Actor::GetActorOrientation(arActorRotation, actorOrientation);
        // Declaration order y,x,z reproduces the original's xmm register assignment.
        float y = arVector.y, x = arVector.x, z = arVector.z;
        float xr = x * mat.m[0][0] + y * mat.m[1][0] + z * mat.m[2][0];
        float yr = x * mat.m[0][1] + y * mat.m[1][1] + z * mat.m[2][1];
        float zr = x * mat.m[0][2] + y * mat.m[1][2] + z * mat.m[2][2];
        arVector.z = zr; arVector.x = xr; arVector.y = yr;
    }
}

} // namespace ActorUtils
}   // namespace f4m_140ca67a0

// @f4 0x140ca6860
// ActorUtils::ApplyActorRotationInverse   actorutils.cpp:751
namespace f4m_140ca6870 {
// src: FNV inverse matrix vector-transform reference; target zero-X/Y shortcut, matrix conversion/inversion helpers, padded rows and failure-zero behavior recovered from FO4.
struct Point;struct Row{float x,y,z,w;};struct Matrix{union{Row rows[3];__m128 simd[3];};bool NiMatrix3_Inverse(Matrix*);};struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}Point operator*(const Matrix& m)const{return Point(x*m.rows[0].x+y*m.rows[1].x+z*m.rows[2].x,x*m.rows[0].y+y*m.rows[1].y+z*m.rows[2].y,x*m.rows[0].z+y*m.rows[1].z+z*m.rows[2].z);}Matrix* Actor_GetActorOrientation(Matrix*);void BSUtilities_RotateVector(float,unsigned);};
void ActorUtils_ApplyActorRotationInverse(Point* axis,Point* vector){if(axis->x==0.f&&axis->y==0.f){vector->BSUtilities_RotateVector(axis->z,2);return;}else{Matrix matrix,inverse;if(!axis->Actor_GetActorOrientation(&matrix)->NiMatrix3_Inverse(&inverse)){inverse.simd[0]=_mm_setzero_ps();inverse.simd[1]=_mm_setzero_ps();inverse.simd[2]=_mm_setzero_ps();}*vector=*vector*inverse;}}
}   // namespace f4m_140ca6870

// @f4 0x140ca6960
// ActorUtils::GetActorAimHeading   actorutils.cpp:767
namespace f4m_140ca6970 {
extern "C" void CombatUtilities_CalculateHeadingVector(float a, float b, void* out, void* self);
extern "C" float NiPoint3_GetZAngleFromVector(void* self);
extern "C" float NiPoint2_ZERO;
extern "C" float DAT_145c08fdc;

struct Cls_140ca6970 {
    float x;
    float y;
    float z;
};

extern "C" float ActorUtils_GetActorAimHeading(Cls_140ca6970* self, Cls_140ca6970* other)
{
    if (self->x == 0.0f && self->y == 0.0f) {
        return self->z + other->x;
    }
    if (other->x == NiPoint2_ZERO && DAT_145c08fdc == other->y) {
        return self->z;
    }
    float tmp[4];
    CombatUtilities_CalculateHeadingVector(other->x, other->y, self, tmp);
    return NiPoint3_GetZAngleFromVector(tmp);
}
}   // namespace f4m_140ca6970

// @f4 0x140ca69d0
// ActorUtils::GetActorAimLooking   actorutils.cpp:791
namespace f4m_140ca69e0 {
struct Vec2 {
    float x;
    float y;
};

struct AngleScratch {
    float a;
    float b;
    float c;
};

extern float NiPoint2_ZERO;
extern float DAT_145c08fdc;
extern float DAT_142c4b1f0;
extern float DAT_142c48d60;
extern float NI_HALF_PI;
extern void CombatUtilities_CalculateHeadingVector(float x, float y, Vec2* v, AngleScratch* out);

float ActorUtils_GetActorAimLooking(Vec2* a, Vec2* b)
{
    if (a->x == 0.0f && a->y == 0.0f)
        return a->x + b->y;

    if (b->x == NiPoint2_ZERO && DAT_145c08fdc == b->y)
        return a->x;

    AngleScratch scratch;
    CombatUtilities_CalculateHeadingVector(b->x, b->y, a, &scratch);
    float t = scratch.c;

    float result;
    if (t > DAT_142c4b1f0) {
        if (t < DAT_142c48d60)
            result = asinf(t);
        else
            result = NI_HALF_PI;
    } else {
        result = -NI_HALF_PI;
    }
    return -result;
}
}   // namespace f4m_140ca69e0

// @f4 0x140ca6f80
// ActorUtils::ShouldFrenziedAttack   actorutils.cpp:955
namespace f4m_140ca6f90 {
struct Handler_140ca6f90
{
    virtual void vf0();
    virtual float vf1(void* p);
};

struct Aggressor_140ca6f90
{
    char pad[0x58];
    Handler_140ca6f90 handler;
};

struct Target_140ca6f90
{
    uint8_t pad0[0x2d0];
    uint32_t flags;
};

struct Holder_140ca6f90
{
    uint8_t pad0[0x418];
    void* value;
};

extern Target_140ca6f90* TESObjectREFR_pPlayerRefr;
int Actor_GetActorAggression();
void* BSTSingletonImplicit_QInstance();

bool ActorUtils_ShouldFrenziedAttack(Aggressor_140ca6f90& arAggressor, Target_140ca6f90 const& arTarget, bool& arAttack)
{
    bool result = Actor_GetActorAggression() == 3;
    arAttack = result;
    if (result)
    {
        if (&arTarget == TESObjectREFR_pPlayerRefr || ((uint8_t)(arTarget.flags >> 0x1a) & 1))
        {
            void* holder = BSTSingletonImplicit_QInstance();
            void* vtable = *(void**)((char*)&arAggressor + 0x58);
            void* self = (char*)&arAggressor + 0x58;
            void* value = ((Holder_140ca6f90*)holder)->value;
            float f = ((float(__fastcall*)(void*, void*))(*(void**)((char*)vtable + 8)))(self, value);
            if (f != 0.0f)
                arAttack = false;
        }
    }
    return result;
}
}   // namespace f4m_140ca6f90

// @f4 0x140ca70b0
// ActorUtils::ArmorRatingVisitorBase::ArmorRatingVisitorBase   actorutils.cpp:975
namespace f4m_140ca70c0 {
// addr: 0x140ca70c0
// src: reasoned

class Base140ca70c0
{
};

class ActorValue : public Base140ca70c0
{
public:
    char pad[0x38];
    void* unk38;
};

template <class T>
class BSTSingletonImplicit : public Base140ca70c0
{
public:
    static T& QInstance();
};

class SubObj : public Base140ca70c0
{
public:
    const void* const* vtable;
};

class Actor : public Base140ca70c0
{
public:
    char pad[0x58];
    SubObj b58;
};

typedef float (*FloatFn)(SubObj*, void*);

namespace ActorUtils
{
class ArmorRatingVisitorBase : public Base140ca70c0
{
public:
    ArmorRatingVisitorBase(Actor* a, bool c);
    virtual ~ArmorRatingVisitorBase();
    Actor* actor;
    int count;
    float rating;
    bool check;
};
}

ActorUtils::ArmorRatingVisitorBase::ArmorRatingVisitorBase(Actor* a, bool c)
{
    actor = a;
    count = 0;
    rating = 0.0f;
    check = c;
    ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
    float r = ((FloatFn)a->b58.vtable[1])(&a->b58, av.unk38);
    rating = r;
    if (r == 0.0f)
        rating = 1.0f;
}
}   // namespace f4m_140ca70c0

// @f4 0x140ca7440
// <lambda_3150f22aff2b49731c07ebebfc7ea952>::operator()   actorutils.cpp:474
namespace f4m_140ca7450 {
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class ActorValueInfo;
class MagicItem;
class TESActorBase;
class TESClass;
class TESForm;
class TESRace;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PC_PDB_2019 0x140054d70 (GetPropertyValue); src: PDB 1.10.155 (class; the size, 0x10)
class BGSPropertySheet
{
public:
    float GetPropertyValue(const ActorValueInfo& arInfo) const;

    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (the intermediate bases of TESRace, by their PDB sizes)
class TESFullName
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class TESDescription)
class TESDescription
{
public:
    uint8_t unknown000[0x18];
};
// src: PDB 1.10.155 (class TESSpellList)
class TESSpellList
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSSkinForm)
class BGSSkinForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSBipedObjectForm)
class BGSBipedObjectForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSKeywordForm)
class BGSKeywordForm
{
public:
    uint8_t unknown000[0x20];
};
// src: PDB 1.10.155 (class BGSAttackDataForm)
class BGSAttackDataForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class TESTexture)
class TESTexture
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (class and bases, the property sheet base at 0xa8; the size, 0x6d8)
class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList, public BGSSkinForm,
    public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPropertySheet
{
public:
    uint8_t unknown0b8[0x620];
};

// src: PDB 1.10.155 (class and bases, the property sheet base at 0x58; the size, 0x70)
class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet
{
public:
    uint8_t unknown068[0x8];
};

// src: PDB 1.10.155 (the intermediate bases of TESActorBase, by their PDB sizes)
class TESBoundAnimObject
{
public:
    uint8_t unknown000[0x68];
};
// src: PDB 1.10.155 (class TESActorBaseData)
class TESActorBaseData
{
public:
    uint8_t unknown000[0x68];
};
// src: PDB 1.10.155 (class TESContainer)
class TESContainer
{
public:
    uint8_t unknown000[0x18];
};
// src: PDB 1.10.155 (class TESAIForm)
class TESAIForm
{
public:
    uint8_t unknown000[0x28];
};
// src: PDB 1.10.155 (class BGSDestructibleObjectForm)
class BGSDestructibleObjectForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSPerkRankArray)
class BGSPerkRankArray
{
public:
    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (class ActorValueOwner, its virtual functions in the PDB's order; the size, 0x8)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float aValue);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual void SetActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual bool GetIsPlayerOwner() const;
};

// src: PDB 1.10.155 (class and bases, the property sheet base at 0x1a0; the size, 0x1b0)
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
    public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm, public BGSSkinForm,
    public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray, public BGSPropertySheet
{
};

// src: PDB 1.10.155 (class, the first base and the damage data member; the size, 0x30)
class BGSDamageType : public TESForm
{
public:
    struct Data
    {
        ActorValueInfo* pResistance; // 00
        MagicItem* pSpell;           // 08
    };

    const ActorValueInfo* QResistance() const { return kData.pResistance; }

    Data kData; // 20
};

// src: PDB 1.10.155 (struct template and its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& aSecond) : First(arFirst), Second(aSecond) {}

    TFirst First;   // 00
    TSecond Second; // 08
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    uint8_t unknown000[0x8];
};

// src: PC_PDB_2019 0x140caa6e0 (Reserve); src: PDB 1.10.155 (class template and bases; the size, 0x40)
template <class TElement, class TAllocator, int BufferSize>
class BSTObjectArena : protected TAllocator
{
public:
    TElement* Allocate() { return static_cast<TElement*>(Reserve()); }

    uint8_t unknown008[0x38];

private:
    void* Reserve();
};

// src: PDB 1.10.155 (class; the size, 0x10)
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();
};

// src: PDB 1.10.155 (class template; the size, 0x8)
template <class TEvent>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
// src: PDB 1.10.155 (class IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};
// src: PDB 1.10.155 (class IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PDB 1.10.155 (class and the first bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    uint8_t unknown060[0xb0];
};

// src: PDB 1.10.155 (class and the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is ActorUtils::CalculateDamageTypeResistances.
// src: PDB 1.10.155 (the lambda type of ActorUtils::CalculateDamageTypeResistances and its captures)
class lambda_3150f22aff2b49731c07ebebfc7ea952
{
public:
    TESRace*& pactorRace;     // 00
    TESClass*& pactorClass;   // 08
    TESActorBase*& pactorBase; // 10
    BSTObjectArena<BSTTuple<const ActorValueInfo&, float>, BSTObjectArenaScrapAlloc, 32>& saveValuesA; // 18
    Actor& arActor;           // 20

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PDB 1.10.155 (<lambda_3150f22aff2b49731c07ebebfc7ea952>::operator())
BSContainer::ForEachResult lambda_3150f22aff2b49731c07ebebfc7ea952::operator()(TESForm* apForm) const
{
    const ActorValueInfo* pInfo = apForm ? static_cast<BGSDamageType*>(apForm)->QResistance() : 0;
    if (!pInfo) return BSContainer::Continue;

    float fTotalValue = (pactorRace ? static_cast<BGSPropertySheet*>(pactorRace)->GetPropertyValue(*pInfo) : 0)
        + (pactorClass ? static_cast<BGSPropertySheet*>(pactorClass)->GetPropertyValue(*pInfo) : 0)
        + (pactorBase ? static_cast<BGSPropertySheet*>(pactorBase)->GetPropertyValue(*pInfo) : 0);

    if (fTotalValue != 0)
    {
        new (saveValuesA.Allocate()) BSTTuple<const ActorValueInfo&, float>(*pInfo, fTotalValue);
    }

    arActor.SetActorValue(*pInfo, 0);
    return BSContainer::Continue;
}
}   // namespace f4m_140ca7450

// @f4 0x140caa460
// NiASin   nimath.inl:40
namespace f4m_140caa470 {
extern "C" float DAT_142c4b1f0;
extern "C" float DAT_142c48d60;
extern "C" float NI_HALF_PI;
extern "C" __m128 DAT_142c49190;
extern "C" float asinf_f(float x);

extern "C" float NiASin_f(float x)
{
    if (x > DAT_142c4b1f0)
    {
        if (x < DAT_142c48d60)
        {
            return asinf_f(x);
        }
        return NI_HALF_PI;
    }

    float val = NI_HALF_PI;
    __m128 mask = DAT_142c49190;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    return -NI_HALF_PI; 
}
}   // namespace f4m_140caa470
