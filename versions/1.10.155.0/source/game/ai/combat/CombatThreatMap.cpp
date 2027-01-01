#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1410a6250
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410a6260 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a6260

// @f4 0x1410a62a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410a62b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410a62b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410a62b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410a62b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1410a62b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1410a62b0** item)
{
    EntryManager1410a62b0* manager = DAT_1458cd0a0;
    Entry1410a62b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410a62b0

// @f4 0x1410a63f0
// CombatThreat::CheckCollision   combatthreatmap.cpp:165
namespace f4m_1410a6400 {
namespace CombatMathUtilities {
class GenericShape
{
public:
    GenericShape() : eType(0xFF) {}
    uint8_t pad0[2];
    uint8_t eType;
    uint8_t data[0xa0 - 3];
};
}

typedef bool (*ShapeCollideFn)(const CombatMathUtilities::GenericShape&, const CombatMathUtilities::GenericShape&);
extern ShapeCollideFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

class CombatThreat
{
public:
    bool CheckCollision(const CombatMathUtilities::GenericShape& arShape, float afStartTime, float afEndTime) const;
protected:
    bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape& arShape) const;
};

// src: PC_PDB_2019 0x1410a6400
bool CombatThreat::CheckCollision(const CombatMathUtilities::GenericShape& arShape, float afStartTime, float afEndTime) const
{
    CombatMathUtilities::GenericShape shape;
    if (CreateCollisionShape(afStartTime, afEndTime, shape))
        return CombatMathUtilities_pCheckIntersectionFunctionArray[shape.eType][arShape.eType](shape, arShape);
    return false;
}
}   // namespace f4m_1410a6400

// @f4 0x1410a6450
// CombatThreat::CheckCollision   combatthreatmap.cpp:182
namespace f4m_1410a6460 {
class Actor;

extern NiPoint3 NiPoint3_ZERO;
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t flags;
        uint8_t shapeType;
        uint8_t pad03;
    };

    class Capsule : public Shape
    {
    public:
        NiPoint3 pointA;
        NiPoint3 pointB;
        float radius;
        float height;

        Capsule()
        {
            flags = 0;
            shapeType = CombatMathUtilities_ShapeT_uiShapeType;
            pad03 = 0;
            pointA = NiPoint3_ZERO;
            pointB = NiPoint3_ZERO;
            radius = 0.0f;
            height = 0.0f;
        }
    };

    class GenericShape : public Shape
    {
    public:
        uint8_t storage[0x9C];

        GenericShape()
        {
            shapeType = 0xFF;
        }
    };

    void CreateCapsule(Actor* apActor, NiPoint3 const& arLocation, Capsule& arCapsule, float afRadius);
}

typedef bool (*CollisionTestFn)(CombatMathUtilities::Shape const*, CombatMathUtilities::Shape const*);
extern CollisionTestFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

class CombatThreat
{
protected:
    bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape& arShape) const;

public:
    bool CheckCollision(Actor* apActor, NiPoint3 const& arLocation, float afStartTime, float afEndTime) const;
};

// src: PC_PDB_2019 0x1410a6460
bool CombatThreat::CheckCollision(Actor* apActor, NiPoint3 const& arLocation, float afStartTime, float afEndTime) const
{
    CombatMathUtilities::GenericShape threatShape;
    if (CreateCollisionShape(afStartTime, afEndTime, threatShape))
    {
        CombatMathUtilities::Capsule actorCapsule;
        CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
        return CombatMathUtilities_pCheckIntersectionFunctionArray[threatShape.shapeType][actorCapsule.shapeType](&threatShape, &actorCapsule);
    }

    return false;
}
}   // namespace f4m_1410a6460

// @f4 0x1410a6940
// CombatThreat::LoadGame   combatthreatmap.cpp:353
namespace f4m_1410a6950 {
// src: checked FO4 Buffer serialization reference; target member offsets and typed member readers recovered from assembly.
struct Buffer{void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadFormID_2(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};struct Point{float x,y,z;};struct Scalar{unsigned value;void AITimeStamp_LoadGame(Buffer*);};struct Flags{unsigned value;void CombatFlagsT_LoadGame(Buffer*);};
struct Object{void* unk0;void* unk8;unsigned field10,field14;Point field18,field24;unsigned field30,field34,field38,field3c,field40,field44;Scalar field48,field4c;Flags field50;unsigned field54,field58;Point field5c;void CombatThreat_LoadGame(Buffer*);};
void Object::CombatThreat_LoadGame(Buffer* b){b->BGSLoadGameBuffer_LoadFormID(&field10);b->BGSLoadGameBuffer_LoadFormID_2(&field14);b->BGSLoadGameBuffer_LoadDataEndian(&field30,4,4);field48.AITimeStamp_LoadGame(b);field4c.AITimeStamp_LoadGame(b);b->BGSLoadGameBuffer_LoadDataEndian(&field34,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field18,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field24,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field38,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field3c,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field40,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field44,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field5c,12,4);b->BGSLoadGameBuffer_LoadFormID_2(&field54);b->BGSLoadGameBuffer_LoadFormID_2(&field58);field50.CombatFlagsT_LoadGame(b);}
}   // namespace f4m_1410a6950

// @f4 0x1410a73d0
// CombatThreat::UpdateCachedLinearVelocity   combatthreatmap.cpp:232
namespace f4m_1410a73e0 {
extern float AITimer_fTimer;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_143723300;
extern float DAT_1437232e8;

struct Target {
    void** vtable;
};

struct Obj {
    void** vtable;
    uint8_t pad8[0x54];
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
};

void CombatThreat_UpdateCachedLinearVelocity(Obj* self, Target* target)
{
    if (AITimer_fTimer - self->f68 >= self->f6c) {
        self->f5c = NiPoint3_ZERO;
        self->f60 = DAT_145c08da4;
        self->f64 = DAT_145c08da8;
        ((void (*)(Obj*))self->vtable[10])(self);
        void* r = ((void* (*)(Target*))target->vtable[0xb6])(target);
        float v = (r != 0) ? DAT_143723300 : DAT_1437232e8;
        float now = AITimer_fTimer;
        self->f6c = v;
        self->f68 = now;
    }
}
}   // namespace f4m_1410a73e0

// @f4 0x1410a7470
// CombatThreat::Initialize   combatthreatmap.cpp:107
namespace f4m_1410a7480 {
// src: PC_PDB_2019 0x1410a7480

template <unsigned int N, unsigned int B>
class BSUntypedPointerHandle {
public:
    char pad[4];
};

template <class T, class H>
class BSPointerHandle {
public:
    unsigned int m_value;
};

class TESObjectREFR {
public:
    char pad00[0x14];
    unsigned int m_formID;
    BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class CombatThreatData {
public:
    unsigned int uiThreatType;
    char pad04[4];
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

class CombatThreat {
protected:
    virtual void Initialize(const CombatThreatData& arThreatData);
    void UpdateCachedLinearVelocity(TESObjectREFR* pThreat) const;

    char pad08[8];
    unsigned int iThreatID;
    unsigned int hThreatRef;
    float ThreatLocation[3];
    float ThreatAngle[3];
    float fRadius;
    float fDamage;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int fStartTimeStamp;
    unsigned int fEndTimeStamp;
    unsigned int Flags;
    unsigned int hOwner;
    unsigned int hTarget;
    float CachedLinearVelocity[3];
    unsigned int CachedLinearVelocityTimer[2];
};

extern "C" float AITimer_fTimer;
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void CombatThreat::Initialize(const CombatThreatData& arThreatData)
{
    iThreatID = arThreatData.pThreat->m_formID;
    hThreatRef = arThreatData.pThreat->GetHandle().m_value;
    hOwner = hThreatRef;
    fRadius = arThreatData.fRadius;
    fDamage = arThreatData.fDamage;
    fLength = arThreatData.fLength;
    fHeight = arThreatData.fHeight;
    fAngle = arThreatData.fAngle;
    fGravity = arThreatData.fGravity;
    float t0 = AITimer_fTimer + arThreatData.fStartTime;
    fStartTimeStamp = *(unsigned int*)&t0;
    float t1 = AITimer_fTimer + arThreatData.fEndTime;
    fEndTimeStamp = *(unsigned int*)&t1;
    Flags = arThreatData.uiFlags & ~2u;
    CachedLinearVelocity[0] = NiPoint3_ZERO;
    CachedLinearVelocity[1] = DAT_145c08da4;
    float* p64 = &CachedLinearVelocity[2];
    *p64 = DAT_145c08da8;
    CachedLinearVelocityTimer[0] = 0xff7fffffu;
    CachedLinearVelocityTimer[1] = 0xff7fffffu;

    typedef void (*UpdateFn)(CombatThreat*, TESObjectREFR*);
    ((UpdateFn)(*(void***)this)[9])(this, arThreatData.pThreat);
    UpdateCachedLinearVelocity(arThreatData.pThreat);
}
}   // namespace f4m_1410a7480

// @f4 0x1410a75b0
// CombatThreat::CheckExpired   combatthreatmap.cpp:255
namespace f4m_1410a75c0 {
class CombatThreat;

bool CombatThreat_CheckExpired(const CombatThreat*)
{
    return true;
}
}   // namespace f4m_1410a75c0

// @f4 0x1410a7660
// CombatThreat::CalculateLocationData   combatthreatmap.cpp:274
namespace f4m_1410a7670 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0xc0];
	unsigned int uc0;
	unsigned int uc4;
	unsigned int uc8;
	char padcc[0x4];
	unsigned int ud0;
	unsigned int ud4;
	unsigned int ud8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};



void CombatThreat_CalculateLocationData(Object* apThis, Arg1* apArg1)
{
	apThis->u18 = apArg1->ud0;
	apThis->u1c = apArg1->ud4;
	apThis->u20 = apArg1->ud8;
	apThis->u24 = apArg1->uc0;
	apThis->u28 = apArg1->uc4;
	unsigned int v0 = apArg1->uc8;
	apThis->u2c = v0;
}
}   // namespace f4m_1410a7670

// @f4 0x1410a76a0
// CombatThreat::CalculateCachedLinearVelocity   combatthreatmap.cpp:282
namespace f4m_1410a76b0 {
class FUN_1410a76b0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();    virtual void Handle(void* data); // 0x560
};

// Reasoned: hands this object's data (0x5c) to the target.
struct FUN_1410a76b0_Owner
{
    void CombatThreat_CalculateCachedLinearVelocity(FUN_1410a76b0_Target* target);

    uint8_t unk00[0x5c];
    uint8_t data[4]; // 0x5c
};

void FUN_1410a76b0_Owner::CombatThreat_CalculateCachedLinearVelocity(FUN_1410a76b0_Target* target)
{
    target->Handle(data);
}
}   // namespace f4m_1410a76b0

// @f4 0x1410a76c0
// CombatThreatExplosion::CheckExpired   combatthreatmap.cpp:381
namespace f4m_1410a76d0 {
struct Object
{
    char pad0[76];
    int m4c; // +0x4c
    int m50; // +0x50
    char pad54[0x8];
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
};

extern float DAT_1437234c8;
extern float AITimer_fTimer;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

static inline void Help_1(Object* apArg1)
{
    apArg1->m60 = DAT_145c08da4;
    (&apArg1->m64)[0] = DAT_145c08da8;
}

char CombatThreatExplosion_CheckExpired(Object* apArg1)
{
    float tmp;
    if (((uint8_t)((uint32_t)apArg1->m50 >> 1) & 1) == 0)
    {
        tmp = AITimer_fTimer + DAT_1437234c8;
        (&apArg1->m4c)[0] = (*(int*)&tmp);
        apArg1->m5c = NiPoint3_ZERO;
        Help_1(apArg1);
        apArg1->m50 |= 2;
    }
    return (char)((AITimer_fTimer > (*(float*)&apArg1->m4c)));
}
}   // namespace f4m_1410a76d0

// @f4 0x1410a7730
// CombatThreatExplosion::CheckDetection   combatthreatmap.cpp:399
namespace f4m_1410a7740 {
extern float AITimer_fTimer;
extern float DAT_143723510;

class NiPoint3_1410a7740 {
public:
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct CombatThreatExplosion_1410a7740 {
    uint8_t pad0[0x18]; // +0x0
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    uint8_t pad24[0x24]; // +0x24
    float m48; // +0x48
};

bool CombatThreat_CheckDetection(CombatThreatExplosion_1410a7740* self, const NiPoint3_1410a7740& actorLoc, float heading);

static inline NiPoint3_1410a7740 SubPoints(const NiPoint3_1410a7740& a, const NiPoint3_1410a7740& b)
{
    NiPoint3_1410a7740 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

bool CombatThreatExplosion_CheckDetection(CombatThreatExplosion_1410a7740* self, const NiPoint3_1410a7740& arActorLocation, float afActorHeading)
{
    if (AITimer_fTimer - self->m48 >= 0.0f) {
        NiPoint3_1410a7740 center = { self->m18, self->m1c, self->m20 };
        NiPoint3_1410a7740 d = SubPoints(center, arActorLocation);
        float sum = d.x * d.x + d.y * d.y;
        float threshold = DAT_143723510 * DAT_143723510;
        sum += d.z * d.z;
        if (sum > threshold)
            return CombatThreat_CheckDetection(self, arActorLocation, afActorHeading);
        return true;
    }
    return false;
}
}   // namespace f4m_1410a7740

// @f4 0x1410a77a0
// CombatThreatProjectile::Initialize   combatthreatmap.cpp:421
namespace f4m_1410a77b0 {
struct PathingSubject;
struct PathingAgent;

struct PathingSubjectDispatch
{
    void (*otherMethods[182])();
    PathingAgent* (*getAgent)(PathingSubject* subject);
};

struct PathingSubject
{
    const PathingSubjectDispatch* dispatch;
};

struct PathingAgentDispatch
{
    void (*otherMethods[200])();
    bool (*usesSpecialTraversal)(PathingAgent* agent);
};

struct PathingAgent
{
    const PathingAgentDispatch* dispatch;
    uint8_t agentState[0x1a0];
    uint32_t navigationId;
};

struct PathingRequest
{
    void* owner;
    PathingSubject* subject;
};

struct PathingRequestState
{
    uint8_t requestData[0x50];
    uint32_t flags;
    uint32_t navigationId;

    void CombatThreatProjectile_Initialize(const PathingRequest& request);
};

void CombatThreat_Initialize(PathingRequestState* state, const PathingRequest& request);

void PathingRequestState::CombatThreatProjectile_Initialize(const PathingRequest& request)
{
    CombatThreat_Initialize(this, request);
    PathingSubject* subject = request.subject;
    PathingAgent* agent = subject->dispatch->getAgent(subject);
    navigationId = agent->navigationId;
    if (agent->dispatch->usesSpecialTraversal(agent))
    {
        flags |= 1;
    }
    else
    {
        flags &= ~1u;
    }
}
}   // namespace f4m_1410a77b0

// @f4 0x1410a7800
// CombatThreatProjectile::CalculateCachedLinearVelocity   combatthreatmap.cpp:435
namespace f4m_1410a7810 {
typedef uint64_t code_t(...);


extern "C" __declspec(noalias) void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

static inline void Help_1(int64_t *& a3, int64_t a1)
{
    (**(code_t **)(*(&a3)[0] + 0x560))((&a3)[0],a1 + 0x5c);
}

static __forceinline void Help_2(int64_t *& pl4, int64_t *& a2, uint8_t& c3)
{
    pl4 = (int64_t *)(**(code_t **)(*a2 + 0x5b0))(a2);
    c3 = ((**(char (**)(...))(*pl4 + 0x640))(pl4));
}

static __forceinline bool Cond_1(int32_t l2)
{
    return ((int)l2 - 1U & 0x3ff) == 0;
}

static __forceinline void Help_3(int32_t& l2, int64_t * sub90)
{
    l2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
}

bool Cond_2(uint8_t c3)
{
    return !('\0' == c3);
}

void CombatThreatProjectile_CalculateCachedLinearVelocity(int64_t a1, int64_t *a2)
{
    {
      __declspec(align(16)) int64_t * a3;

    int32_t l2;
    {
      uint8_t c3;
      unsigned int h10 [2];
      int64_t *pl4;
  
      Help_2(pl4, a2, c3);
      if (!(c3 == '\0')) {
        h10[0] = (unsigned int)pl4[0x35];
        (&a3)[0] = (int64_t *)0x0;
        BSPointerHandleManagerInterface_GetSmartPointer(h10,(&a3));
        pl4 = (int64_t*)((&a3)[0]);
        if ((&a3)[0] != (int64_t *)0x0) {
          Help_1(a3, a1);
          int64_t *sub90 = (int64_t *)(4 + pl4);
          l2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
          if (((int)l2 - 1U & 0x3ff) == 0) {
                    
                    
            (**(code_t **)(*sub90 + 8u))(sub90);
            return;
          }
        }
      } else {
        (**(code_t **)(*pl4 + 0x560))(pl4,a1 + 0x5c);
      }
    }
    }
  return;
}
}   // namespace f4m_1410a7810

// @f4 0x1410a78b0
// CombatThreatLOF::Initialize   combatthreatmap.cpp:457
namespace f4m_1410a78c0 {
// src: PC_PDB_2019 0x1410a78c0
extern "C" void CombatThreat_Initialize(void* self, const void* data);
extern const float DAT_143723540;
extern const float DAT_143723558;
extern const float AITimer_fTimer;

struct Threat
{
    char pad0[0x38];
    float field38;      // 0x38
    char pad3c[0x10];
    uint32_t field4c;   // 0x4c
    uint32_t field50;   // 0x50
};

void CombatThreatLOF_Initialize(Threat* self, const void* data)
{
    uint32_t* tail = &self->field50;
    CombatThreat_Initialize(self, data);
    float v = self->field38;
    if (v >= DAT_143723540)
        v = DAT_143723540;
    self->field38 = v;
    union { float f; uint32_t u; } pun;
    pun.f = AITimer_fTimer + DAT_143723558;
    self->field4c = pun.u;
    *tail |= 1;
}
}   // namespace f4m_1410a78c0

// @f4 0x1410a7910
// CombatThreatLOF::CalculateLocationData   combatthreatmap.cpp:470
namespace f4m_1410a7920 {
struct Ref_1410a7920 {
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0xd0 - 0x1b];
    float px, py, pz;       // 0xd0
};

struct Out_1410a7920 { char data[8]; };

uint32_t* Actor_GetRangedWeaponEquipIndex(Ref_1410a7920* a, Out_1410a7920* out);
bool Actor_GetCurrentFireLocation(Ref_1410a7920* a, uint32_t id, float* out);
float Actor_GetAimHeading(Ref_1410a7920* a);
float Actor_GetAimLooking(Ref_1410a7920* a);

class CombatThreatLOF {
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
    virtual void CombatThreatLOF_CalculateLocationData(Ref_1410a7920* obj);

    char pad08[0x10];
    float pos[3];           // 0x18
    float height;           // 0x24
    float zero;             // 0x28
    float radius;           // 0x2c
};

void CombatThreatLOF::CombatThreatLOF_CalculateLocationData(Ref_1410a7920* obj)
{
    Ref_1410a7920* ref = obj->type == 0x41 ? obj : 0;
    Out_1410a7920 tmp;
    float* p = pos;
    if (!Actor_GetCurrentFireLocation(ref, *Actor_GetRangedWeaponEquipIndex(ref, &tmp), p))
    {
        p[0] = ref->px;
        p[1] = ref->py;
        p[2] = ref->pz;
    }
    float r = Actor_GetAimHeading(ref);
    float h = Actor_GetAimLooking(ref);
    radius = r;
    zero = 0.0f;
    height = h;
}
}   // namespace f4m_1410a7920

// @f4 0x1410a79b0
// CombatThreatMelee::Initialize   combatthreatmap.cpp:486
namespace f4m_1410a79c0 {
class Actor;
extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" const unsigned int BSUntypedPointerHandle_hNull;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

typedef BSPointerHandle<Actor> ActorHandle;

class TESObjectREFR {
public:
    Actor* AsActor();

private:
    char beforeFormType[0x1a];
    unsigned char formType;
    char remainingReferenceData[0x110 - 0x1b];
};

class Actor : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };

    ActorHandle GetCachedCombatTarget() const { return combatTarget; }

private:
    char beforeCombatTarget[0x380 - 0x110];
    ActorHandle combatTarget;
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == Actor::kFormType ? static_cast<Actor*>(this) : 0;
}

class CombatThreatData {
public:
    unsigned int uiThreatType;
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

class CombatThreat {
public:
    virtual ~CombatThreat();
    virtual unsigned int GetObjectType() const;
    virtual unsigned int GetThreatType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

protected:
    virtual void Initialize(const CombatThreatData& arThreatData);

    char beforeTarget[0x58 - sizeof(void*)];
    ActorHandle target;
    float velocity[3];
    float lastUpdateTime;
    float lastVelocityUpdateTime;
};

class CombatThreatMelee : public CombatThreat {
public:
    virtual void Initialize(const CombatThreatData& arThreatData);
};

// src: PC_PDB_2019 0x1410a79c0
void CombatThreatMelee::Initialize(const CombatThreatData& arThreatData)
{
    CombatThreat::Initialize(arThreatData);
    Actor* actor = arThreatData.pThreat->AsActor();
    target = actor && actor != TESObjectREFR_pPlayerRefr ? actor->GetCachedCombatTarget() : ActorHandle();
}
}   // namespace f4m_1410a79c0

// @f4 0x1410a7a50
// CombatThreatMap::CombatThreatMap   combatthreatmap.cpp:517
namespace f4m_1410a7a60 {
extern void* DAT_1458d3478;
extern char DAT_1437cc8d8[];

// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};

#pragma pack(push, 1)
struct Obj_1410a7a60
{
    Obj_1410a7a60* CombatThreatMap_ctor();

    char pad00[0x14];
    uint64_t a14;           // 0x14
    uint32_t a1c;           // 0x1c
    const void* table;      // 0x20
    char pad28[8];
    uint64_t a30;           // 0x30
    BSSpinLock_FUN_141b10910 lock;  // 0x38
    float limit;            // 0x40
};
#pragma pack(pop)

Obj_1410a7a60* Obj_1410a7a60::CombatThreatMap_ctor()
{
    DAT_1458d3478 = this;
    a14 = 0;
    a1c = 0;
    table = DAT_1437cc8d8;
    a30 = 0;
    lock.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
    limit = -FLT_MAX;
    return this;
}
}   // namespace f4m_1410a7a60

// @f4 0x1410a7aa0
// CombatThreatMap::~CombatThreatMap   combatthreatmap.cpp:521
namespace f4m_1410a7ab0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_1458d3478;
unsigned __int64 CombatThreatMap_RemoveAllThreats();
unsigned __int64 BSTScatterTableBase_dtor(void*);

void CombatThreatMap_dtor(Object* apThis)
{
	unsigned __int64 r0 = CombatThreatMap_RemoveAllThreats();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTScatterTableBase_dtor(&apThis->k10);
	unsigned __int64 v1 = r1;
	DAT_1458d3478 = 0;
}
}   // namespace f4m_1410a7ab0

// @f4 0x1410a7df0
// CombatThreatMap::RemoveAllThreats   combatthreatmap.cpp:562
namespace f4m_1410a7e00 {
class CombatThreatMap;
class CombatThreatMap {
public:
    void RemoveAllThreats();
};

void BSTScatterTableKernel_NoOpFunctor(uint32_t *, uint8_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

// src: PC_PDB_2019 0x1410a7e00
void CombatThreatMap::RemoveAllThreats()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    int64_t *v2;
    uint32_t *v3;
    int v4;

    v3 = *(uint32_t **)(self + 0x30);
    if (v3 != (uint32_t *)0x0) {
        v4 = *(int *)(self + 0x14);
        while (v4 != 0) {
            v4 = v4 + -1;
            if (*(int64_t *)(v3 + 4) != 0) {
                BSTScatterTableKernel_NoOpFunctor(v3,(uint8_t *)(v3 + 2));
                v2 = *(int64_t **)(v3 + 2);
                v3[4] = 0;
                v3[5] = 0;
                if (v2 != (int64_t *)0x0) {
                    v1 = v2 + 1;
                    decref_17(v1, v2);
                }
            }
            v3 = v3 + 6;
        }
    }
    else {
        *(uint32_t *)(self + 0x14) = 0;
    }
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(self + 0x14);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(self + 0x14);
    return;
}
}   // namespace f4m_1410a7e00

// @f4 0x1410a8290
// CombatThreatMap::AddThreat   combatthreatmap.cpp:652
namespace f4m_1410a82a0 {
class TESObjectREFR;
struct BGSExplosion {
  char formState[0x120];
  float damage;
  float innerRadius;
  float outerRadius;
};
class CombatThreatData {
public:
  unsigned id;
  TESObjectREFR *threatRef;
  float damage, radius, startTime, duration, length, angle, height, gravity;
  unsigned flags;
};
extern float CombatFormulas_CalcExplosionDamageDistance(float afExplosionInnerRadius,
                           float afExplosionOuterRadius,
                           float afBaseExplosionDamage, float afActualDamage);
extern unsigned CombatObjectBase_GenerateClassType(const char *apClassName);
extern unsigned DAT_145ad87a0, DAT_145ad87a4;
extern float DAT_1437234e0, DAT_1437234f8, DAT_142c48d60;
class CombatThreatMap {
public:
  void AddThreat(TESObjectREFR *apRef, BGSExplosion *apExplosion, float afTime);
  void AddThreat(const CombatThreatData &arThreatData);
};
extern void CombatThreatMap_AddThreat(CombatThreatMap *, const CombatThreatData &);

// src: PC_PDB_2019 0x1410a82a0
void CombatThreatMap::AddThreat(TESObjectREFR *apRef, BGSExplosion *apExplosion,
                                float afTime) {
  if (apExplosion->damage > DAT_1437234e0) {
    float radius = CombatFormulas_CalcExplosionDamageDistance(apExplosion->innerRadius,
                                 apExplosion->outerRadius, apExplosion->damage,
                                 DAT_1437234e0);
    if (radius > DAT_1437234f8 && radius >= 0.0f) {
      float damage = apExplosion->damage;
      if (!(DAT_145ad87a4 & 1)) {
        DAT_145ad87a4 |= 1;
        DAT_145ad87a0 = CombatObjectBase_GenerateClassType("CombatThreatExplosion");
      }
      CombatThreatData threatData = {DAT_145ad87a0, apRef, damage, radius,
                                     0.0f, afTime, 0.0f, 0.0f,
                                     0.0f, DAT_142c48d60, 0};
      CombatThreatMap_AddThreat(this, threatData);
    }
  }
}
}   // namespace f4m_1410a82a0

// @f4 0x1410a83d0
// CombatThreatMap::AddThreat   combatthreatmap.cpp:670
namespace f4m_1410a83e0 {
class TESObjectREFR;

// src: PDB 1.10.155
class CombatThreatData
{
public:
    unsigned int uiThreatType;
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

// src: PDB 1.10.155
class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

// src: PDB 1.10.155
class CombatThreatMap
{
public:
    void AddThreat(TESObjectREFR* apRef, float afRadius, float afDamage, float afTime);

protected:
    void AddThreat(const CombatThreatData& arData);
};

extern float DAT_143723390;
extern unsigned int DAT_145ad87a0;
extern unsigned int DAT_145ad87a4;
extern const char DAT_142d65570[];
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x1410a83e0
void CombatThreatMap::AddThreat(TESObjectREFR* apRef, float afRadius, float afDamage, float afTime)
{
    float fBufferRadius = DAT_143723390;
    unsigned int uiThreatClassType;
    CombatThreatData threatData;

    if ((DAT_145ad87a4 & 1) == 0)
    {
        DAT_145ad87a4 |= 1;
        uiThreatClassType = CombatObjectBase::GenerateClassType(DAT_142d65570);
        DAT_145ad87a0 = uiThreatClassType;
    }
    else
    {
        uiThreatClassType = DAT_145ad87a0;
    }

    threatData.uiThreatType = uiThreatClassType;
    threatData.pThreat = apRef;
    threatData.fDamage = afDamage;
    threatData.fRadius = fBufferRadius + afRadius;
    threatData.fStartTime = 0.0f;
    threatData.fEndTime = afTime;
    threatData.fLength = 0.0f;
    threatData.fHeight = 0.0f;
    threatData.fAngle = 0.0f;
    threatData.fGravity = DAT_142c48d60;
    threatData.uiFlags = 0;

    AddThreat(threatData);
}
}   // namespace f4m_1410a83e0

// @f4 0x1410a84c0
// CombatThreatMap::AddThreat   combatthreatmap.cpp:682
namespace f4m_1410a84d0 {
// src: PC_PDB_2019 0x1410a84d0

extern float DAT_142c48d60;
extern float DAT_143723570;
extern uint32_t DAT_145ad87bc;
extern uint32_t DAT_145ad87b8;
extern const char DAT_142d656e0[];

struct ThreatInfo_1410a84d0
{
    uint32_t type;      
    void* actor;        
    float value10;      
    float value14;      
    float value18;      
    float value1c;      
    float value20;      
    float value24;      
    float value28;      
    float value2c;      
    float value30;      
};

struct VirtualObject_1410a84d0
{
    virtual void v00(), v01(), v02(), v03(), v04(), v05(), v06(), v07(), v08(), v09();
    virtual void v0a(), v0b(), v0c(), v0d(), v0e(), v0f(), v10(), v11(), v12(), v13();
    virtual void v14(), v15(), v16(), v17(), v18(), v19(), v1a(), v1b(), v1c(), v1d();
    virtual void v1e(), v1f(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27();
    virtual void v28(), v29(), v2a(), v2b(), v2c(), v2d(), v2e(), v2f(), v30(), v31();
    virtual void v32(), v33(), v34(), v35(), v36(), v37(), v38(), v39(), v3a(), v3b();
    virtual void v3c(), v3d(), v3e(), v3f(), v40(), v41(), v42(), v43(), v44(), v45();
    virtual void v46(), v47(), v48(), v49(), v4a(), v4b(), v4c(), v4d(), v4e(), v4f();
    virtual void v50(), v51(), v52(), v53(), v54(), v55(), v56();
    virtual void* getTarget();
};

struct Controller_1410a84d0
{
    VirtualObject_1410a84d0* unk00; 
    void* unk08;                    
};

struct ContextData_1410a84d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    float unk18;    
    uint32_t unk1c; 
    uint64_t unk20; 
    uint64_t unk28; 
    float unk30;    
};

struct Context_1410a84d0
{
    ContextData_1410a84d0* unk00; 
};

float CombatFormulas_CalcWeaponDamage(void* actor, void* target, float arg2, float arg3);
float Actor_GetAttackReach(void* actor, Controller_1410a84d0* controller);
float Actor_GetForwardLength(void* actor);
float Actor_GetHeight(void* actor);
uint32_t CombatObjectBase_GenerateClassType(const char* name);
void CombatThreatMap_AddThreat(void* manager, const ThreatInfo_1410a84d0* info);

void CombatThreatMap_AddThreat_2(void* manager, void* actor, Controller_1410a84d0* controller,
                   Context_1410a84d0* context)
{
    float radius = context->unk00->unk18;

    void* target = controller->unk08;
    if (!target)
    {
        if (controller->unk00)
            target = controller->unk00->getTarget();
        else
            target = 0;
    }

    float value10 = CombatFormulas_CalcWeaponDamage(actor, target, DAT_142c48d60, radius);
    float value20 = Actor_GetAttackReach(actor, controller) + Actor_GetForwardLength(actor);
    float half = DAT_143723570;
    float value28 = context->unk00->unk30;

    uint32_t flags = DAT_145ad87bc;
    uint32_t typeId;
    if ((flags & 1) == 0)
    {
        DAT_145ad87bc = flags | 1;
        typeId = CombatObjectBase_GenerateClassType(DAT_142d656e0);
        DAT_145ad87b8 = typeId;
    }
    else
    {
        typeId = DAT_145ad87b8;
    }

    float value24 = Actor_GetHeight(actor);

    ThreatInfo_1410a84d0 info;
    float zero = 0.0f;
    info.value10 = value10;
    info.value18 = half;
    info.value1c = half;
    info.value20 = value20;
    info.value28 = value28;
    info.type = typeId;
    info.actor = actor;
    reinterpret_cast<uint64_t&>(info.value2c) = 0x3f800000;
    info.value14 = zero;
    info.value24 = value24;

    CombatThreatMap_AddThreat(manager, &info);
}
}   // namespace f4m_1410a84d0

// @f4 0x1410a8620
// CombatThreatMap::GetThreat   combatthreatmap.cpp:721
namespace f4m_1410a8630 {
// Game/AI/Combat/CombatThreatMap.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed) throw();
}


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const throw()
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

    entry_type* FindImpl(const key_type& kKey) const throw();
    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const throw();

public:
    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const throw() { return GetValueImpl(kKey, rValue); }

protected:

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
inline typename BSTScatterTableBase<Traits>::entry_type* BSTScatterTableBase<Traits>::FindImpl(const key_type& kKey) const throw()
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound;
}


template <class Traits>
template <class V>
inline bool BSTScatterTableBase<Traits>::GetValueImpl(const key_type& kKey, V& rValue) const throw()
{
    entry_type* pEntry = FindImpl(kKey);
    if (pEntry)
    {
        rValue = pEntry->kValue;
        return true;
    }
    return false;
}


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
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatObjectBase : public NiRefObject
{
};
struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                     8> >
{
};

class CombatThreat : public CombatObjectBase
{
};

// src: PC_PDB_2019 CombatThreatMap (layout of the fields this function reads)
class CombatThreatMap
{
public:
    CombatThreat* GetThreat(unsigned int aiThreatID);

    void* pSingletonPad;                                                   // +0x00 (BSTSingletonSDM base)
    BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable> ThreatMap;   // +0x08
};

// src: PC_PDB_2019 0x1410a8630
CombatThreat* CombatThreatMap::GetThreat(unsigned int aiThreatID)
{
    NiPointer<CombatThreat> spThreat;
    ThreatMap.GetValue(aiThreatID, spThreat);
    return spThreat;
}
}   // namespace f4m_1410a8630

// @f4 0x1410a8970
// CombatThreatMap::FindThreats   combatthreatmap.cpp:791
namespace f4m_1410a8980 {
// NiPoint3 zero vector (symbol not bound in the map).
extern const NiPoint3 NiPoint3_ZERO;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahRhs) : uiHandle(ahRhs.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR
{
public:
    float GetHealth() const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class CombatObject : public NiRefObject
{
};

class CombatThreat : public CombatObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;   // name is a guess
    void* pData;             // name is a guess
    uint32_t uiCapacity;     // name is a guess
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->pData) {
            DestructItems(0, size);
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->pData) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Shape type id of CombatMathUtilities::Capsule (meaning is a guess; symbol not bound in the map).
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t uiUnknown00;   // meaning unknown
        uint8_t uiShapeType;    // name is a guess
        uint8_t uiUnknown03;    // meaning unknown
    };

    template <class T>
    class ShapeT : public Shape
    {
    public:
        ShapeT()
        {
            uiUnknown00 = 0;
            uiShapeType = CombatMathUtilities_ShapeT_uiShapeType;
            uiUnknown03 = 0;
        }
    };

    class LineSegment
    {
    public:
        LineSegment() : Start(NiPoint3_ZERO), Vector(NiPoint3_ZERO), fSquaredLength(0.0f) {}

        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Capsule : public ShapeT<Capsule>
    {
    public:
        Capsule() : fRadius(0.0f) {}

        LineSegment Segment;
        float fRadius;
    };

    void CreateCapsule(Actor* apActor, const NiPoint3& arLocation, Capsule& arCapsule, float afRadius);
}

class CombatThreatMap
{
public:
    float FindThreats(Actor* apActor, const NiPoint3& arLocation, float afStartTime, float afEndTime,
                      BSScrapArray<NiPointer<CombatThreat> >& arThreatArray, const CombatThreat* apIgnoreThreat) const;
    float FindThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                      const CombatMathUtilities::Shape& arShape, float afHealth, float afStartTime, float afEndTime,
                      BSScrapArray<NiPointer<CombatThreat> >& arThreatArray, const CombatThreat* apIgnoreThreat) const;

    // ThreatMap (BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable>) starts at +8; only
    // its two count fields are needed here.
    uint64_t uiUnknown00;        // singleton base; meaning unknown
    uint64_t uiUnknown08;        // ThreatMap, meaning unknown
    uint32_t uiUnknown10;        // ThreatMap, meaning unknown
    uint32_t uiThreatMapSize;    // ThreatMap uiSize (slot count)
    uint32_t uiThreatMapFree;    // ThreatMap uiFree (free slot count)
};

// src: PC_PDB_2019 0x1410a8980
float CombatThreatMap::FindThreats(Actor* apActor, const NiPoint3& arLocation, float afStartTime, float afEndTime,
                                   BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
                                   const CombatThreat* apIgnoreThreat) const
{
    arThreatArray.Clear();
    float fResult = 0.0f;
    if (uiThreatMapSize - uiThreatMapFree != 0) {
        CombatMathUtilities::Capsule actorCapsule;
        CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
        fResult = FindThreats(apActor->GetActorHandle(), actorCapsule, apActor->GetHealth(), afStartTime, afEndTime,
                              arThreatArray, apIgnoreThreat);
    }
    return fResult;
}
}   // namespace f4m_1410a8980

// @f4 0x1410a8af0
// CombatThreatMap::FindThreats   combatthreatmap.cpp:815
namespace f4m_1410a8b00 {
class CombatThreat : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

template <int Bits, int Gen>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aOther) : m_handle(aOther.m_handle) {}

    Handle m_handle;
};

class TESObjectREFR
{
public:
    float GetHealth() const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t usID;
        uint8_t ucType;
        int8_t Flags;
    };
}

class CombatThreatHashMap
{
public:
    uint64_t tableAllocator;
    uint32_t sentinelPadding;
    uint32_t uiSize;
    uint32_t uiFreeCount;

    uint32_t size() const
    {
        return uiSize - uiFreeCount;
    }
};

class CombatThreatMap
{
public:
    float FindThreats(
        Actor* apActor,
        const CombatMathUtilities::Shape& arShape,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    float FindThreats(
        BSPointerHandle<Actor> ahActor,
        const CombatMathUtilities::Shape& arShape,
        float afHealth,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    uint64_t singletonBase;
    CombatThreatHashMap ThreatMap;
};

// src: PC_PDB_2019 0x1410a8b00
float CombatThreatMap::FindThreats(
    Actor* apActor,
    const CombatMathUtilities::Shape& arShape,
    float afStartTime,
    float afEndTime,
    BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
    const CombatThreat* apIgnoreThreat) const
{
    NiPointer<CombatThreat>* pItems = static_cast<NiPointer<CombatThreat>*>(arThreatArray.data);
    if (pItems)
    {
        uint32_t uiCount = arThreatArray.size;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            pItems[i].~NiPointer<CombatThreat>();
        }
        arThreatArray.size = 0;
    }
    if (ThreatMap.size() != 0)
    {
        return FindThreats(
            apActor->GetActorHandle(),
            arShape,
            apActor->GetHealth(),
            afStartTime,
            afEndTime,
            arThreatArray,
            apIgnoreThreat);
    }
    return 0.0f;
}
}   // namespace f4m_1410a8b00

// @f4 0x1410a8bf0
// CombatThreatMap::FindThreats   combatthreatmap.cpp:832
namespace f4m_1410a8c00 {
class Actor;

template <uint32_t IDBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

namespace CombatMathUtilities {
    class Shape {
    public:
        uint16_t usID;
        uint8_t ucType;
        char Flags;
    };
}

class CombatThreat {
public:
    virtual ~CombatThreat();
    virtual void DeleteThis();

    volatile long uiRefCount;
    uint32_t uiPad0C;
    uint32_t iThreatID;
    uint32_t hThreatRef;
    float fThreatLocationX;
    float fThreatLocationY;
    float fThreatLocationZ;
    float fThreatAngleX;
    float fThreatAngleY;
    float fThreatAngleZ;
    float fRadius;
    float fDamage;
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        T* pObj = m_pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0) {
            pObj->DeleteThis();
        }
    }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (this->data) {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            this->size = 0;
        }
    }

    T* GetData() { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLockWord;
};

struct ReadLockGuard {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

struct ThreatMapEntry {
    uint32_t key;
    uint32_t pad04;
    NiPointer<CombatThreat> value;
    ThreatMapEntry* pNext;
};

struct ThreatMapIterator {
    ThreatMapEntry* pCur;
    ThreatMapEntry* pEnd;

    ThreatMapIterator() : pCur(0), pEnd(0) {}

    void Start(ThreatMapEntry* pFirst, ThreatMapEntry* pLast) {
        pCur = pFirst;
        pEnd = pLast;
        bool bSearching = true;
        while (bSearching && pCur < pEnd) {
            if (pCur->pNext != 0) {
                bSearching = false;
            } else {
                ++pCur;
            }
        }
    }

    void operator++() {
        do {
            ++pCur;
        } while (pCur < pEnd && pCur->pNext == 0);
    }
};

struct ThreatMapTable {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint64_t pSentinel;
    uint64_t pad20;
    ThreatMapEntry* pEntries;

    bool HasEntries() const { return (uiSize - uiFreeCount) != 0; }
};

struct FindThreatsLambda {
    const CombatThreat* const* ppIgnoreThreat;
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* phActor;
    const float* pfStartTime;
    const float* pfEndTime;
    const CombatMathUtilities::Shape* pShape;
    BSScrapArray<NiPointer<CombatThreat> >* pThreatArray;
};

int32_t lambda_d01f0cae_op_call(FindThreatsLambda* pLambda, uint32_t uiKey, const NiPointer<CombatThreat>* pValue);

class CombatThreatMap {
public:
    float FindThreats(
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
        const CombatMathUtilities::Shape& arShape,
        float afHealth,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    uint64_t pad00;
    ThreatMapTable ThreatMap;
    mutable BSReadWriteLock Lock;
    float fLastThreatAddedTimeStamp;
};

// src: PC_PDB_2019 0x1410a8c00
float CombatThreatMap::FindThreats(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
    const CombatMathUtilities::Shape& arShape,
    float afHealth,
    float afStartTime,
    float afEndTime,
    BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
    const CombatThreat* apIgnoreThreat) const
{
    arThreatArray.Clear();

    float fTotalDamage = 0.0f;
    if (ThreatMap.HasEntries()) {
        FindThreatsLambda kFunctor;
        kFunctor.ppIgnoreThreat = &apIgnoreThreat;
        kFunctor.phActor = &ahActor;
        kFunctor.pfStartTime = &afStartTime;
        kFunctor.pfEndTime = &afEndTime;
        kFunctor.pShape = &arShape;
        kFunctor.pThreatArray = &arThreatArray;

        ReadLockGuard kLock;
        kLock.Enter(Lock);

        ThreatMapIterator it;
        ThreatMapEntry* pEntries = ThreatMap.pEntries;
        if (pEntries) {
            it.Start(pEntries, pEntries + ThreatMap.uiSize);
        }
        ThreatMapEntry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + ThreatMap.uiSize;
        }
        int32_t eResult = 1;
        for (; it.pCur != pEnd && eResult == 1; ++it) {
            eResult = lambda_d01f0cae_op_call(&kFunctor, it.pCur->key, &it.pCur->value);
        }

        kLock.Leave();

        uint32_t uiCount = arThreatArray.GetSize();
        if (uiCount) {
            NiPointer<CombatThreat>* pCur = arThreatArray.GetData();
            uint64_t uiRemaining = uiCount;
            do {
                fTotalDamage += pCur->m_pObject->fDamage;
                ++pCur;
            } while (--uiRemaining);
        }
        fTotalDamage /= afHealth;
    }

    return fTotalDamage;
}
}   // namespace f4m_1410a8c00

// @f4 0x1410a8da0
// CombatThreatMap::CalculateThreatScore   combatthreatmap.cpp:869
namespace f4m_1410a8db0 {
// A reference-counted engine object: a vtable, then the count at +0x08.
// src: reasoned name
struct NiRefObject
{
    virtual void Unknown0();  // +0x00
    virtual void Destroy();   // +0x08
    volatile long refCount;   // +0x08
};

struct NiPointer;

// The storage part of a scrap array.  src: reasoned name
struct BSTArrayAllocator
{
    void* m_pAllocator;     // +0x00
    NiPointer* m_pData;     // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
};

// A reference-counted pointer whose destructor releases the pointee.
// src: reasoned name
struct NiPointer
{
    NiRefObject* m_pObject;  // +0x00

    ~NiPointer()
    {
        NiRefObject* pObject = m_pObject;
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->refCount) == 0)
                pObject->Destroy();
        }
    }
};

// An array of reference-counted pointers.  src: reasoned name
struct BSTArray
{
    BSTArrayAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;            // +0x18
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* apBase);
extern "C" void BSScrapArrayAllocator_Deallocate(BSTArray* apArray);
extern "C" float CombatThreatMap_FindThreats(void* a1, void* a2, void* a3, float a4, float a5, BSTArray* apList, void* a6);

// Default-constructs the array.  src: reasoned name
inline void ArrayInit(BSTArray* apArray)
{
    apArray->m_allocator.m_pAllocator = 0;
    apArray->m_allocator.m_pData = 0;
    apArray->m_allocator.m_uiCapacity = 0;
    BSTArrayBase_ctor(&apArray->m_base);
}

// Releases the array: the elements, the storage and the base.  src: reasoned name
inline void ArrayFini(BSTArray* apArray)
{
    if (apArray->m_allocator.m_pData)
    {
        if (apArray->m_base.size)
        {
            size_t count = apArray->m_base.size;
            NiPointer* pItem = apArray->m_allocator.m_pData;
            do
            {
                pItem->~NiPointer();
                ++pItem;
            } while (--count);
        }
        BSScrapArrayAllocator_Deallocate(apArray);
        apArray->m_base.size = 0;
    }
    BSTArrayBase_dtor(&apArray->m_base);
}

// A local working record holding the temporary array.  src: reasoned name
struct LocalRecord
{
    void* m_pUnknown;  // +0x00
    BSTArray m_list;   // +0x08
};

// Builds a temporary list, queries the scene, and releases the list.
// src: reasoned name
float CombatThreatMap_CalculateThreatScore(void* a1, void* a2, void* a3, float a4, float a5, void* a6)
{
    LocalRecord record;
    ArrayInit(&record.m_list);
    float result = CombatThreatMap_FindThreats(a1, a2, a3, a4, a5, &record.m_list, a6);
    ArrayFini(&record.m_list);
    return result;
}
}   // namespace f4m_1410a8db0

// @f4 0x1410a8e90
// CombatThreatMap::CalculateThreatScore   combatthreatmap.cpp:882
namespace f4m_1410a8ea0 {
struct Actor;
struct Shape;
struct CombatThreat;

extern "C" void BSScrapArrayAllocator_Deallocate(void* self);

extern "C" void BSTArrayBase_ctor(void* obj);
extern "C" void BSTArrayBase_dtor(void* obj);

struct ScrapAllocator
{
    void* p0;
    CombatThreat** data;
    unsigned int p2;
};

struct ScrapArray : ScrapAllocator
{
    BSTArrayBase base;
    char padTail[8];
};

struct Wrapper
{
    char pad00[8];
    ScrapArray threats;
};

struct CombatThreatMap
{
    float CombatThreatMap_FindThreats_2(Actor* actor, const Shape& shape, float a3, float a4, ScrapArray& out, const CombatThreat* threat) const;
};

struct CombatThreat
{
    virtual void FUN_v0();
    virtual void FUN_v1();
    long refCount;
};

// src: PC_PDB_2019 0x1410a8ea0
float CombatThreatMap_CalculateThreatScore_2(CombatThreatMap* self, Actor* actor, const Shape& shape, float a3, float a4, const CombatThreat* threat)
{
    Wrapper w;
    ScrapArray* threats = &w.threats;
    threats->p0 = nullptr;
    threats->data = nullptr;
    threats->p2 = 0;
    BSTArrayBase_ctor(&threats->base);

    float score = self->CombatThreatMap_FindThreats_2(actor, shape, a3, a4, *threats, threat);

    CombatThreat** p = threats->data;
    if (p) {
        unsigned int cnt = threats->base.size;
        if (cnt) {
            unsigned __int64 n = cnt;
            do {
                CombatThreat* t = *p;
                if (t) {
                    if (_InterlockedDecrement(&t->refCount) == 0)
                        t->FUN_v1();
                }
                p = p + 1;
            } while (--n);
        }
        BSScrapArrayAllocator_Deallocate(threats);
        threats->base.size = 0;
    }
    BSTArrayBase_dtor(&threats->base);
    return score;
}
}   // namespace f4m_1410a8ea0

// @f4 0x1410a8f80
// CombatThreatMap::CalculateThreatScore   combatthreatmap.cpp:896
namespace f4m_1410a8f90 {
// src: PC_PDB_2019 0x1410a8f90

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) { uiHandle = other.uiHandle; }
};

class Actor;

class CombatThreat {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        T* pObj = m_pObject;
        if (pObj) {
            long c = _InterlockedDecrement(&pObj->m_uiRefCount);
            if (c == 0)
                pObj->DeleteThis();
        }
    }
};

void BSTArrayBase_ctor(BSTArrayBase* array) throw();
void BSTArrayBase_dtor(BSTArrayBase* array) throw();
void BSScrapArrayAllocator_Deallocate(void* allocator) throw();

struct BSScrapArrayAllocator_1410a8f90 {
    void* pScrapHeap;
    NiPointer<CombatThreat>* pData;
    uint32_t uiCapacity;
};

struct BSScrapArray_1410a8f90 : BSScrapArrayAllocator_1410a8f90, BSTArrayBase {
    BSScrapArray_1410a8f90() {
        pScrapHeap = 0;
        pData = 0;
        uiCapacity = 0;
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this));
    }
    ~BSScrapArray_1410a8f90() {
        NiPointer<CombatThreat>* p = pData;
        if (p) {
            uint32_t n = size;
            if (n) {
                uint64_t count = n;
                do {
                    p->~NiPointer<CombatThreat>();
                    ++p;
                } while (--count);
            }
            BSScrapArrayAllocator_Deallocate(static_cast<BSScrapArrayAllocator_1410a8f90*>(this));
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    }
};

struct Shape_1410a8f90 {
    uint16_t unk00;
    uint8_t flag;
    uint8_t unk03;
    NiPoint3 location;
    float radius;
};

class CombatThreatMap {
public:
    float CalculateThreatScore(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                               const NiPoint3& arLocation, float afRadius, float afHealth,
                               float afStartTime, float afEndTime) const;
};

float CombatThreatMap_FindThreats_3(const CombatThreatMap* self,
                    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                    const Shape_1410a8f90& shape,
                    float afHealth, float afStartTime, float afEndTime,
                    BSScrapArray_1410a8f90& threatArray,
                    const CombatThreat* zero) throw();

float CombatThreatMap::CalculateThreatScore(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                                            const NiPoint3& arLocation, float afRadius, float afHealth,
                                            float afStartTime, float afEndTime) const
{
    BSScrapArray_1410a8f90 threatArray;

    Shape_1410a8f90 shape;
    shape.flag = CombatMathUtilities_ShapeT_uiShapeType_2;
    shape.location.x = arLocation.x;
    shape.location.y = arLocation.y;
    shape.location.z = arLocation.z;
    shape.radius = afRadius;
    shape.unk00 = 0;
    shape.unk03 = 0;

    return CombatThreatMap_FindThreats_3(this, ahActor, shape, afHealth, afStartTime, afEndTime, threatArray, 0);
}
}   // namespace f4m_1410a8f90

// @f4 0x1410a90c0
// CombatThreatMap::CheckLocationForThreats   combatthreatmap.cpp:908
namespace f4m_1410a90d0 {
struct Point3 {
  float x, y, z;
  Point3(const Point3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
struct ShapeHeader {
  unsigned short flags;
  unsigned char type, mode;
};
struct QuerySphere : ShapeHeader {
  Point3 center;
  float radius;
  QuerySphere(const Point3 &p, float r) : center(p), radius(r) {
    flags = 0;
    type = CombatMathUtilities_ShapeT_uiShapeType_2;
    mode = 0;
  }
};
struct ThreatShape : ShapeHeader {
  unsigned char geometry[0x9c];
  ThreatShape() { type = 255; }
};
typedef bool (*Overlap)(const ThreatShape &, const QuerySphere &);
extern Overlap **CombatMathUtilities_pCheckIntersectionFunctionArray;
extern float DAT_1437233c0, AITimer_fTimer;
struct ActorHandle {
  unsigned value;
  bool operator==(const ActorHandle &h) const { return value == h.value; }
  bool operator!=(const ActorHandle &h) const { return value != h.value; }
  bool operator!() const { return value == 0; }
};
struct CombatThreat {
  char shapeState[0x48];
  float startTime, endTime;
  unsigned flags;
  ActorHandle source, target;
  bool accepts(const ActorHandle &id) const { return source != id && (!target || target == id); }
  bool CombatThreat_CreateCollisionShape(float start, float end, ThreatShape &out) const;
};
struct ThreatWindow {
  const float &first, &last;
  bool overlaps(const CombatThreat &v) const {
    return !(v.startTime - AITimer_fTimer > last) && v.endTime - AITimer_fTimer >= first;
  }
};
struct ThreatEntry {
  unsigned key;
  CombatThreat *value;
  ThreatEntry *next;
};
struct ThreatMap;
struct ThreatIterator {
  enum Position { First, End };
  ThreatIterator(const ThreatMap &table, Position position);
  ThreatEntry *entry;
  ThreatEntry *limit;

  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  ThreatIterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  ThreatEntry *operator->() const { return entry; }
  bool operator!=(const ThreatIterator &other) const { return entry != other.entry; }
};

struct ThreatLock {
  void BSReadWriteLock_LockForRead();
  void BSReadWriteLock_UnlockRead();
};
struct ThreatReadGuard {
  ThreatLock *lock;
  explicit ThreatReadGuard(ThreatLock &source) : lock(&source) { lock->BSReadWriteLock_LockForRead(); }
  void release() {
    if (lock) {
      lock->BSReadWriteLock_UnlockRead();
      lock = 0;
    }
  }
};
struct ThreatMap {
  char managerState[0x10];
  unsigned flags, capacity, freeCount, lastFree;
  ThreatEntry *sentinel;
  void *allocator;
  ThreatEntry *entries;
  ThreatLock lock;
  unsigned size() const { return capacity - freeCount; }
};
inline ThreatIterator::ThreatIterator(const ThreatMap &t, Position position) : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

bool CombatThreatMap_CheckLocationForThreats(ThreatMap &map, const ActorHandle &actor, const Point3 &center, float radius,
                   float start) {
  bool hit = false;
  if (map.size()) {
    float endTime = DAT_1437233c0 + start;
    ThreatWindow window = {start, endTime};
    QuerySphere sphere(center, radius);

    ThreatReadGuard guard(map.lock);
    ThreatIterator it(map, ThreatIterator::First);
    ThreatIterator end(map, ThreatIterator::End);
    enum VisitResult { Stop, Continue };
    VisitResult action = Continue;
    for (; it != end && action == Continue; ++it) {
      const ActorHandle id = actor;
      const CombatThreat &threat = *it->value;

      if (threat.accepts(id) && window.overlaps(threat)) {
        const QuerySphere &query = sphere;
        ThreatShape shape;
        if (threat.CombatThreat_CreateCollisionShape(window.first, window.last, shape) &&
            CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][query.type](shape, query))
          hit = true;
      }
      action = hit ? Stop : Continue;
    }
    guard.release();
  }
  return hit;
}
}   // namespace f4m_1410a90d0

// @f4 0x1410a93e0
// CombatThreatMap::SaveGame   combatthreatmap.cpp:1019
namespace f4m_1410a93f0 {
struct SaveStream;

void BGSSaveGameBuffer_SaveVariableSizedValue(SaveStream* stream, uint32_t count);

// Writes each table entry to the stream it captures.
struct WriteEntryFunctor
{
    SaveStream** stream;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;

    uint32_t size() const { return capacity - free; }
    void BSTScatterTableBase_ForEachImpl(WriteEntryFunctor& functor);
};

struct TrailingData
{
    void AITimeStamp_SaveGame(SaveStream* stream);
};

struct SavedTables
{
    uint8_t unk00[0x10];
    EntryTable entries;
    uint8_t unk20[0x20];
    TrailingData trailing;

    void CombatThreatMap_SaveGame(SaveStream* stream);
};

void SavedTables::CombatThreatMap_SaveGame(SaveStream* stream)
{
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, entries.size());
    WriteEntryFunctor functor = { &stream };
    entries.BSTScatterTableBase_ForEachImpl(functor);
    trailing.AITimeStamp_SaveGame(stream);
}
}   // namespace f4m_1410a93f0

// @f4 0x1410a9440
// CombatThreatMap::LoadGame   combatthreatmap.cpp:1031
namespace f4m_1410a9450 {
// src: PC_PDB_2019 0x1410a9450

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;           // 00
};

// src: PC_PDB_2019 (NiRefObject part of CombatObject; vtable slots from the code)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019
class CombatThreat : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static T* Load(LoadBuffer* apLoadGameBuffer);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value.m_pObject = 0;
            entry->value = arValue.m_pObject;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue.m_pObject;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value.m_pObject = 0;
            free->value = arValue.m_pObject;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value.m_pObject = 0;
            entry->value = arValue.m_pObject;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<uint32_t, NiPointer<CombatThreat>, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, NiPointer<CombatThreat>,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    ThreatTraits;

// src: PC_PDB_2019 (BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable>)
struct ThreatHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<ThreatTraits> m_table;  // 08
};

// src: PC_PDB_2019 (BSTSingletonSDM base)
class CombatThreatMapBase
{
public:
    void* pad00;
};

// src: PC_PDB_2019
class CombatThreatMap : public CombatThreatMapBase
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    ThreatHashMap ThreatMap;                // 08
    uint64_t Lock;                          // 38 (BSReadWriteLock)
    AITimeStamp fLastThreatAddedTimeStamp;  // 40
};

// src: PC_PDB_2019 0x1410a9450
void CombatThreatMap::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        uint32_t ithreatID;
        NiPointer<CombatThreat> spthreat;
        apLoadGameBuffer->LoadFormID(ithreatID);
        spthreat = static_cast<CombatThreat*>(CombatObjectSaved::Load(apLoadGameBuffer));
        ThreatMap.m_table.SetAt(ithreatID, spthreat);
        spthreat.Release();
    }
    fLastThreatAddedTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410a9450

// @f4 0x1410a97c0
// CombatThreatMap::CalculateExplosionThreatRadius   combatthreatmap.cpp:962
namespace f4m_1410a97d0 {
float CombatFormulas_CalcExplosionDamageDistance(float, float, float, float);

extern float DAT_1437234e0;
extern float DAT_142c4b1f0;
extern float DAT_1437234f8;

float CombatThreatMap_CalculateExplosionThreatRadius(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x120);
    const float value2 = DAT_1437234e0;
    if (!(value1 > value2)) {
        const float value3 = DAT_142c4b1f0;
        return value3;
    }
    const float value3 = *reinterpret_cast<const float*>(arg2 + 0x128);
    const float value4 = *reinterpret_cast<const float*>(arg2 + 0x124);
    const float callResult1 = CombatFormulas_CalcExplosionDamageDistance(value4, value3, value1, value2);
    const float value6 = DAT_1437234f8;
    if (callResult1 > value6) {
        return callResult1;
    }
    const float value7 = DAT_142c4b1f0;
    return value7;
}
}   // namespace f4m_1410a97d0

// @f4 0x1410a9850
// <lambda_1556aa876431686bdad4a9e5f13ada8b>::operator()   combatpathingrequest.h:70
namespace f4m_1410a9860 {
struct Node_1410a9860
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410a9860* a_node, Node_1410a9860* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410a9860
{
    Node_1410a9860* node;
};

uint32_t lambda_1556aa87_op_call(NodeRef_1410a9860* a_this, Node_1410a9860* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410a9860

// @f4 0x1410a98c0
// <lambda_f38caf010f145b2b44c3dbb90ee679f4>::operator()   combatpathingrequest.h:71
namespace f4m_1410a98d0 {
struct Node_1410a98d0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410a98d0* a_node, Node_1410a98d0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410a98d0
{
    Node_1410a98d0* node;
};

uint32_t lambda_f38caf01_op_call(NodeRef_1410a98d0* a_this, Node_1410a98d0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410a98d0

// @f4 0x1410a9930
// <lambda_37c0ec26b6a2878c25a63fd4ecba91bd>::operator()   combatpathingrequest.h:72
namespace f4m_1410a9940 {
struct Node_1410a9940 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1410a9940)(Node_1410a9940*, Node_1410a9940*);
extern PredFn_1410a9940** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_37c0ec26_op_call(Node_1410a9940** a, Node_1410a9940* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1410a9940* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410a9940

// @f4 0x1410a99d0
// <lambda_9c04280e47993e33d810220192b6c744>::operator()   combatthreatmap.cpp:756
namespace f4m_1410a99e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 (BSPointerHandle: a typed handle)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Untyped(arOther) {}
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiPoint3;

// src: PC_PDB_2019 (Actor: its position at 0xd0)
class Actor
{
public:
    ActorHandle GetActorHandle();

    char cData00[0xd0];
    char kPosition[0xc];   // 0xd0 (NiPoint3)

    const NiPoint3& GetPosition() const { return *reinterpret_cast<const NiPoint3*>(kPosition); }
};

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatThreat: the attacker and target handles at 0x54/0x58, its time window at 0x48/0x4c, the sort key at 0x34)
class CombatThreat
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual bool IsInRange(const NiPoint3& arPosition, float afRadius) const;   // slot 8 (+0x40)

    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(const ActorHandle& arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    bool CheckCollision(const CombatMathUtilities::Shape& arShape, float afStartTime, float afEndTime) const;

    char cData08[0x34 - 0x8];
    float fPriority;          // 0x34
    char cData38[0x48 - 0x38];
    float fStartTime;         // 0x48
    float fEndTime;           // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker;    // 0x54
    ActorHandle hTarget;      // 0x58
};

// src: PC_PDB_2019 (NiPointer: the object)
template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BSScrapArrayAllocator;

// src: PC_PDB_2019 (BSTArray over the scrap allocator: data at 8, size at 0x18)
template <class T, class Allocator>
class BSTArray
{
public:
    bool Insert(unsigned int auiIndex, const T& arItem);

    // Inserts the item at its place in the array sorted by the functor; returns the index, or -1.
    template <class F>
    __forceinline unsigned int InsertSorted(const T& arItem, F& arCompare)
    {
        unsigned int uiIndex = (unsigned int)-1;
        int iLow = 0;
        if (uiSize == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            int iHigh = uiSize - 1;
            while (iLow <= iHigh && uiIndex == (unsigned int)-1)
            {
                const int iMiddle = iLow + ((iHigh - iLow) >> 1);
                const int iResult = arCompare(arItem, (*this)[iMiddle]);
                if (iResult > 0)
                    iLow = iMiddle + 1;
                else if (iResult < 0)
                    iHigh = iMiddle - 1;
                else
                    uiIndex = iMiddle;
            }
            if (uiIndex == (unsigned int)-1)
                uiIndex = iLow;
        }
        if (uiIndex != (unsigned int)-1)
            Insert(uiIndex, arItem);
        return uiIndex;
    }

    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    char cData00[0x8];
    T* pData;                  // 0x08
    char cData10[0x18 - 0x10];
    unsigned int uiSize;       // 0x18
};

// Orders threats by priority, highest first.
struct ThreatPriorityCompare
{
    int operator()(const NiPointer<CombatThreat>& arspA, const NiPointer<CombatThreat>& arspB) const
    {
        return !(arspA->fPriority <= arspB->fPriority) ? -1 : 1;
    }
};

extern float AITimer_fTimer;   // the current combat time

// The lambda in the combat threat map that collects the threats aimed at the actor, sorted by priority.
class lambda_9c04280e47993e33d810220192b6c744
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatThreat* const& rpIgnoredThreat;
    Actor* const& rpActor;
    const float& rfStartTime;
    const float& rfEndTime;
    const float& rfRadius;
    const CombatMathUtilities::Shape& rShape;
    BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& rThreats;
};

// src: PC_PDB_2019 0x1410a99e0
BSContainer::ForEachResult lambda_9c04280e47993e33d810220192b6c744::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    CombatThreat* pThreat = arspThreat.get();
    if (pThreat != rpIgnoredThreat)
    {
        if (pThreat->ThreatensActor(rpActor->GetActorHandle())
            && !(arspThreat->fStartTime - AITimer_fTimer > rfEndTime)
            && arspThreat->fEndTime - AITimer_fTimer >= rfStartTime
            && arspThreat->IsInRange(rpActor->GetPosition(), rfRadius)
            && arspThreat->CheckCollision(rShape, rfStartTime, rfEndTime))
        {
            ThreatPriorityCompare kCompare;
            rThreats.InsertSorted(arspThreat, kCompare);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1410a99e0

// @f4 0x1410a9b80
// <lambda_d01f0cae6567f8c47dea01d1ea997392>::operator()   combatthreatmap.cpp:839
namespace f4m_1410a9b90 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 (BSPointerHandle: a typed handle)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Untyped(arOther) {}
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatThreat: the attacker and target handles at 0x54/0x58, its time window at 0x48/0x4c, the sort key at 0x34)
class CombatThreat
{
public:
    bool CheckCollision(const CombatMathUtilities::Shape& arShape, float afStartTime, float afEndTime) const;

    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(ActorHandle arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    char cData00[0x34];
    float fPriority;          // 0x34
    char cData38[0x48 - 0x38];
    float fStartTime;         // 0x48
    float fEndTime;           // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker;    // 0x54
    ActorHandle hTarget;      // 0x58
};

// src: PC_PDB_2019 (NiPointer: the object)
template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BSScrapArrayAllocator;

// src: PC_PDB_2019 (BSTArray over the scrap allocator: data at 8, size at 0x18)
template <class T, class Allocator>
class BSTArray
{
public:
    bool Insert(unsigned int auiIndex, const T& arItem);

    // Inserts the item at its place in the array sorted by the functor; returns the index, or -1.
    template <class F>
    __forceinline unsigned int InsertSorted(const T& arItem, F& arCompare)
    {
        unsigned int uiIndex = (unsigned int)-1;
        int iLow = 0;
        if (uiSize == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            int iHigh = uiSize - 1;
            while (iLow <= iHigh && uiIndex == (unsigned int)-1)
            {
                const int iMiddle = iLow + ((iHigh - iLow) >> 1);
                const int iResult = arCompare(arItem, (*this)[iMiddle]);
                if (iResult > 0)
                    iLow = iMiddle + 1;
                else if (iResult < 0)
                    iHigh = iMiddle - 1;
                else
                    uiIndex = iMiddle;
            }
            if (uiIndex == (unsigned int)-1)
                uiIndex = iLow;
        }
        if (uiIndex != (unsigned int)-1)
            Insert(uiIndex, arItem);
        return uiIndex;
    }

    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    char cData00[0x8];
    T* pData;                  // 0x08
    char cData10[0x18 - 0x10];
    unsigned int uiSize;       // 0x18
};

// Orders threats by priority, highest first.
struct ThreatPriorityCompare
{
    int operator()(const NiPointer<CombatThreat>& arspA, const NiPointer<CombatThreat>& arspB) const
    {
        return !(arspA->fPriority <= arspB->fPriority) ? -1 : 1;
    }
};

extern float AITimer_fTimer;   // the current combat time

// The lambda in the combat threat map that collects the threats aimed at the actor in a time window, sorted by priority.
class lambda_d01f0cae6567f8c47dea01d1ea997392
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatThreat* const& rpIgnoredThreat;
    const ActorHandle& rhActor;
    const float& rfStartTime;
    const float& rfEndTime;
    const CombatMathUtilities::Shape& rShape;
    BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& rThreats;
};

// src: PC_PDB_2019 0x1410a9b90
BSContainer::ForEachResult lambda_d01f0cae6567f8c47dea01d1ea997392::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    CombatThreat* pThreat = arspThreat.get();
    if (pThreat != rpIgnoredThreat
        && pThreat->ThreatensActor(rhActor)
        && !(pThreat->fStartTime - AITimer_fTimer > rfEndTime)
        && pThreat->fEndTime - AITimer_fTimer >= rfStartTime
        && pThreat->CheckCollision(rShape, rfStartTime, rfEndTime))
    {
        ThreatPriorityCompare kCompare;
        rThreats.InsertSorted(arspThreat, kCompare);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1410a9b90

// @f4 0x1410a9d00
// <lambda_42492db2c56243c15d783fe48a92317a>::operator()   combatthreatmap.cpp:916
namespace f4m_1410a9d10 {
namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t uiShapeID;     // inferred
        uint8_t uiShapeType;    // inferred
    };

    class GenericShape
    {
    public:
        union
        {
            Shape header;
            // CreateCollisionShape copies each concrete shape into this 160-byte buffer.
            unsigned char shapeData[160];
        };
    };
}

using CombatMathUtilities::Shape;
using CombatMathUtilities::GenericShape;

typedef bool (*CollisionTest)(const Shape&, const Shape&);
extern CollisionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;
extern float AITimer_fTimer;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// The source and target are serialized as reference handles.
template<unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iHandle(rhs.iHandle) {}
    bool operator!=(const BSUntypedPointerHandle& rhs) const { return iHandle != rhs.iHandle; }
    bool operator==(const BSUntypedPointerHandle& rhs) const { return iHandle == rhs.iHandle; }
    operator bool() const { return iHandle != 0; }
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor;

class AITimeStamp
{
public:
    float fTime;  // inferred
};

class CombatThreat : public NiRefObject
{
public:
    // kLocation, kAngles and fRadius are inferred from CreateCollisionShape; other names unknown.
    unsigned int uiUnknown10;
    unsigned int uiUnknown14;
    NiPoint3 kLocation;
    NiPoint3 kAngles;  // passed to NiMatrix3::FromEulerAnglesZYX
    float fRadius;
    float uiUnknown34;  // meaning unknown
    float uiUnknown38;  // meaning unknown
    float uiUnknown3C;  // meaning unknown
    float uiUnknown40;  // meaning unknown
    float uiUnknown44;  // meaning unknown
    AITimeStamp startTime;
    AITimeStamp endTime;
    unsigned int uiUnknown50;
    BSPointerHandle<Actor> sourceHandle;
    BSPointerHandle<Actor> targetHandle;

protected:
    friend struct lambda_42492db2c56243c15d783fe48a92317a;
    bool CreateCollisionShape(float, float, GenericShape&) const;
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

struct lambda_42492db2c56243c15d783fe48a92317a
{
    // Captures inferred from CheckLocationForThreats.
    const BSPointerHandle<Actor>& actorHandle;
    const float& start;
    const float& end;
    const Shape& query;
    bool& found;

    BSContainer::ForEachResult operator()(const unsigned int& __formal, const NiPointer<CombatThreat>& arspThreat) const;
};

// src: PC_PDB_2019 0x1410a9d10
BSContainer::ForEachResult lambda_42492db2c56243c15d783fe48a92317a::operator()(
    const unsigned int& __formal, const NiPointer<CombatThreat>& arspThreat) const
{
    const BSPointerHandle<Actor> actor = actorHandle;
    const CombatThreat& threat = *arspThreat.m_pObject;
    if (threat.sourceHandle != actor
        && (!threat.targetHandle || threat.targetHandle == actor)
        && !(threat.startTime.fTime - AITimer_fTimer > end)
        && threat.endTime.fTime - AITimer_fTimer >= start)
    {
        const Shape& locationShape = query;
        GenericShape shape;
        shape.header.uiShapeType = 0xff;
        if (threat.CreateCollisionShape(start, end, shape)
            && CombatMathUtilities_pCheckIntersectionFunctionArray[shape.header.uiShapeType][locationShape.uiShapeType](shape.header, locationShape))
            found = true;
    }

    return found ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1410a9d10

// @f4 0x1410a9f30
// <lambda_382bbbf87f95e89384b6439a3acf70c8>::operator()   combatthreatmap.cpp:1023
namespace f4m_1410a9f40 {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, uint32_t value, uint32_t flags);
extern "C" void CombatObjectT_Save(void* self, void* value);

extern "C" int lambda_382bbbf8_op_call(void** self, uint32_t* a, void** b)
{
    void* inner = *self;
    BGSSaveGameBuffer_SaveFormID(*static_cast<void**>(inner), *a, 0);
    CombatObjectT_Save(*static_cast<void**>(*self), *b);
    return 1;
}
}   // namespace f4m_1410a9f40

// @f4 0x1410a9f90
// <lambda_29587eb70a172c00ec8525dc6cb1d65f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410a9fa0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_29587eb7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a9fa0

// @f4 0x1410aa010
// <lambda_cf2bf8c2124505524f8bcb66be2dd494>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410aa020 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cf2bf8c2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410aa020

// @f4 0x1410aa090
// <lambda_2f8655f863dabcd7c382982f95b793fb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410aa0a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2f8655f8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410aa0a0

// @f4 0x1410aa120
// <lambda_367007b3605d006d1f8739aa195a1d09>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410aa130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410aa130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410aa130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410aa130* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1410aa130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_367007b3_op_call(void* context, Entry1410aa130** item)
{
    EntryManager1410aa130* manager = DAT_1438ccfd0;
    Entry1410aa130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410aa130

// @f4 0x1410aa170
// <lambda_367007b3605d006d1f8739aa195a1d09>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410aa180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_367007b3(ManagedObject* const& object)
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
}   // namespace f4m_1410aa180

// @f4 0x1410aa1f0
// <lambda_503545829414f66f50b38076d5cf3f5c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410aa200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_50354582_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410aa200

// @f4 0x1410aa210
// <lambda_503545829414f66f50b38076d5cf3f5c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410aa220 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_50354582(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410aa220

// @f4 0x1410aa240
// <lambda_2d00aead8bc7de884ce584bfeb4504aa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410aa250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2d00aead_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410aa250

// @f4 0x1410aa290
// <lambda_2d00aead8bc7de884ce584bfeb4504aa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410aa2a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2d00aead(ManagedObject* const& object)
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
}   // namespace f4m_1410aa2a0

// @f4 0x1410aa330
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.h:321
namespace f4m_1410aa340 {
struct Rec_1410aa340 { char b[0xa0]; };

Rec_1410aa340* CombatMathUtilities_GenericShape_ctor(Rec_1410aa340* dst, const Rec_1410aa340* src) {
    memcpy_s(dst, 0xa0, src, 0x44);
    return dst;
}
}   // namespace f4m_1410aa340

// @f4 0x1410aa360
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.h:321
namespace f4m_1410aa370 {
uint64_t CombatMathUtilities_GenericShape_ctor_2(uint64_t arg1, uint64_t arg2)
{
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg1), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x48) + 0x58)), reinterpret_cast<const void*>(arg2), static_cast<size_t>(0x48)));
    return arg1;
}
}   // namespace f4m_1410aa370

// @f4 0x1410aa390
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:606
namespace f4m_1410aa3a0 {
struct RefObj_1410aa3a0 {
    virtual ~RefObj_1410aa3a0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1410aa3a0 {
    RefObj_1410aa3a0* ptr;

    __forceinline ~NiPtr_1410aa3a0() {
        RefObj_1410aa3a0* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

    __forceinline NiPtr_1410aa3a0& operator=(const NiPtr_1410aa3a0& o) {
        RefObj_1410aa3a0* old = ptr;
        RefObj_1410aa3a0* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_1410aa3a0 {
    uint32_t key;
    NiPtr_1410aa3a0 value;
    ScatterEntry_1410aa3a0* next;

    __forceinline ~ScatterEntry_1410aa3a0() {
        next = 0;
    }
};

struct ExtractFunctor_1410aa3a0 {
    NiPtr_1410aa3a0* outValue;
};

struct ScatterTable_1410aa3a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1410aa3a0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1410aa3a0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1410aa3a0* pred);
};

// src: PC_PDB_2019 0x1410aa3a0
bool ScatterTable_1410aa3a0::ConditionalRemoveAt(ScatterEntry_1410aa3a0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1410aa3a0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1410aa3a0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1410aa3a0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1410aa3a0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1410aa3a0();
                    } else {
                        cur->~ScatterEntry_1410aa3a0();
                        memcpy_s(cur, sizeof(ScatterEntry_1410aa3a0), next, sizeof(ScatterEntry_1410aa3a0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1410aa3a0

// @f4 0x1410aa520
// CombatMathUtilities::CreateGenericMovingShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.h:508
namespace f4m_1410aa530 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_3), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa530
template <>
GenericShape CreateGenericMovingShape<SweptShape<Capsule>>(
    const SweptShape<Capsule>& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<SweptShape<Capsule>>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aa530

// @f4 0x1410aa700
// CombatMathUtilities::CreateGenericMovingShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.h:508
namespace f4m_1410aa710 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_4), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa710
template <>
GenericShape CreateGenericMovingShape<SweptShape<Cone>>(
    const SweptShape<Cone>& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<SweptShape<Cone>>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aa710

// @f4 0x1410aa8f0
// CombatMathUtilities::CreateGenericMovingShape<CombatMathUtilities::Capsule>   combatmathutilities.h:508
namespace f4m_1410aa900 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_5), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa900
template <>
GenericShape CreateGenericMovingShape<Capsule>(
    const Capsule& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Capsule>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aa900

// @f4 0x1410aaab0
// CombatMathUtilities::CreateGenericMovingShape<CombatMathUtilities::Cone>   combatmathutilities.h:508
namespace f4m_1410aaac0 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_6), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aaac0
template <>
GenericShape CreateGenericMovingShape<Cone>(
    const Cone& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Cone>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aaac0

// @f4 0x1410aac70
// CombatMathUtilities::CreateGenericMovingShape<CombatMathUtilities::Sphere>   combatmathutilities.h:508
namespace f4m_1410aac80 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_7), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aac80
template <>
GenericShape CreateGenericMovingShape<Sphere>(
    const Sphere& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Sphere>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aac80

// @f4 0x1410aae00
// FindFirstGreaterEqualSorted<NiPointer<CombatThreat>,SortThreatFunctor,BSScrapArrayAllocator,NiPointer<CombatThreat> >   bstarrayalg.inl:262
namespace f4m_1410aae10 {
void FindFirstGreaterEqualSorted_f(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_2(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_f(apA, apB, apC, acBuffer);
}
}   // namespace f4m_1410aae10

// @f4 0x1410aaf40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_1410aaf50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }

    T* ptr;
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(uint32_t formID, uint32_t flags);
};

// A combat object that can be saved.  src: modding community (Buffout 4 PDB, name)
class CombatObject {
};

// A threat known to a combat group.  src: modding community (Buffout 4 PDB, name)
class CombatThreat : public CombatObject {
};

// The save and load of combat objects.  src: modding community (Buffout 4 PDB, name)
struct CombatObjectSaver {
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A hash table: ids to combat threats.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ThreatTable {
public:
    struct Entry {
        uint32_t key;
        NiPointer<CombatThreat> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_382bbbf87f95e89384b6439a3acf70c8_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_382bbbf87f95e89384b6439a3acf70c8_: saves each threat with its id (its type has no name in C++).
struct SaveThreats {
    BGSSaveGameBuffer*& buffer;

    BSContainer::ForEachResult operator()(uint32_t& id, NiPointer<CombatThreat>& threat)
    {
        buffer->BGSSaveGameBuffer_SaveFormID(id, 0);
        CombatObjectSaver::CombatObjectT_Save(buffer, threat);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void ThreatTable::BSTScatterTableBase_ForEachImpl<SaveThreats>(SaveThreats& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1410aaf50

// @f4 0x1410aaff0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_1410ab000 {
// Scatter table entry: 0x18 bytes (key: 4 bytes, value: 8 bytes (NiPointer), pNext: 8 bytes)
// src: PDB 1.10.155
struct ScatterEntry {
    uint32_t Key;
    char pad_4[4];
    __int64 Value;
    ScatterEntry* pNext;
};

// Scatter table base: uiSize at 0x4, pTable at 0x20
// src: PDB 1.10.155
struct ScatterTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    ScatterEntry* pTable;
};

// Forward declaration of the lambda's operator()
int lambda_42492db2_op_call(__int64 pFunctor, uint32_t key, __int64* pValue);

void BSTScatterTableBase_ForEachImpl_2(ScatterTable* pTableBase, __int64 pFunctor)
{
    ScatterEntry* pTable = pTableBase->pTable;
    ScatterEntry* pEnd = nullptr;
    ScatterEntry* pCurrent = nullptr;
    ScatterEntry* pScanEnd = nullptr;

    if (pTable != nullptr) {
        pCurrent = pTableBase->pTable;
        pScanEnd = &pTable[pTableBase->uiSize];
        while (pCurrent < pScanEnd ? pCurrent->pNext == nullptr : false)
            ++pCurrent;
    }
    if (pTableBase->pTable != nullptr)
        pEnd = &pTable[pTableBase->uiSize];

    int result = 1;
    while (pCurrent != pEnd) {
        if (result != 1)
            break;
        result = lambda_42492db2_op_call(pFunctor, pCurrent->Key, &pCurrent->Value);
        do
            ++pCurrent;
        while (pCurrent < pScanEnd && pCurrent->pNext == nullptr);
    }
}
}   // namespace f4m_1410ab000

// @f4 0x1410ab090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_1410ab0a0 {
int lambda_6945c082_op_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_3(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = lambda_6945c082_op_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1410ab0a0

// @f4 0x1410ab130
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_1410ab140 {
int lambda_9c04280e_op_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_4(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = lambda_9c04280e_op_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1410ab140

// @f4 0x1410ab1d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_1410ab1e0 {
// One slot in the threat scatter table.  // src: PDB 1.10.155
struct ThreatTableEntry {
    uint32_t key;                  // Key
    uint32_t unusedKeyPadding;
    void* value;                   // Value (NiPointer<CombatThreat>)
    ThreatTableEntry* pNext;
};

// Header of the threat scatter table.  // src: PDB 1.10.155
struct CombatThreatTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    ThreatTableEntry* pTable;
};

// Invokes the caller's functor on one populated slot.
int lambda_d01f0cae_op_call(void* functor, uint32_t key, void* value);

void BSTScatterTableBase_ForEachImpl_5(CombatThreatTable* table, void* aFunctor) {
    ThreatTableEntry* pTable = table->pTable;
    ThreatTableEntry* last = nullptr;
    ThreatTableEntry* current = nullptr;
    ThreatTableEntry* end = nullptr;
    if (pTable != nullptr) {
        current = table->pTable;
        end = &pTable[table->uiSize];
        while (current < end ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        last = &pTable[table->uiSize];
    int keepGoing = 1;
    while (current != last) {
        if (keepGoing != 1)
            break;
        keepGoing = lambda_d01f0cae_op_call(aFunctor, current->key, &current->value);
        do
            ++current;
        while (current < end && current->pNext == nullptr);
    }
}
}   // namespace f4m_1410ab1e0

// @f4 0x1410ab270
// CombatThreatMap::ForEachThreat<<lambda_42492db2c56243c15d783fe48a92317a> >   combatthreatmap.h:196
namespace f4m_1410ab280 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_2(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_3(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_4(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void CombatThreatMap_ForEachThreat(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_2(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_3(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock lock;     // 38
};

// Visits every entry while holding the read lock.
void LockedEntryTable::CombatThreatMap_ForEachThreat(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTScatterTableBase_ForEachImpl_2(visitor);
}
}   // namespace f4m_1410ab280

// @f4 0x1410ab2c0
// CombatThreatMap::ForEachThreat<<lambda_6945c082a0351eb8eb2746ffe9620434> >   combatthreatmap.h:196
namespace f4m_1410ab2d0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_2(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_3(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_4(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void CombatThreatMap_ForEachThreat(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_2(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_3(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock lock;     // 38
};

// Visits every entry while holding the read lock.
void LockedEntryTable::CombatThreatMap_ForEachThreat_2(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTScatterTableBase_ForEachImpl_3(visitor);
}
}   // namespace f4m_1410ab2d0

// @f4 0x1410ab310
// CombatThreatMap::ForEachThreat<<lambda_9c04280e47993e33d810220192b6c744> >   combatthreatmap.h:196
namespace f4m_1410ab320 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_2(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_3(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_4(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void CombatThreatMap_ForEachThreat(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_2(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_3(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock lock;     // 38
};

// Visits every entry while holding the read lock.
void LockedEntryTable::CombatThreatMap_ForEachThreat_3(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTScatterTableBase_ForEachImpl_4(visitor);
}
}   // namespace f4m_1410ab320

// @f4 0x1410ab360
// CombatThreatMap::ForEachThreat<<lambda_d01f0cae6567f8c47dea01d1ea997392> >   combatthreatmap.h:196
namespace f4m_1410ab370 {
// A lock taken and released through the two routines.
struct TableLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for the length of a scope.
struct TableLockGuard {
    TableLockGuard(TableLock& target) throw() : lock(&target) { lock->BSReadWriteLock_LockForRead(); }
    ~TableLockGuard() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    TableLock* lock;
};

struct Table {
    void BSTScatterTableBase_ForEachImpl_5(void* item) throw();
};

struct LockedTable {
    void CombatThreatMap_ForEachThreat_4(void* item);

    uint64_t unk00;
    uint64_t unk08;
    Table table;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    TableLock lock;
};

// Passes the item to the table while holding the table's lock.
void LockedTable::CombatThreatMap_ForEachThreat_4(void* item)
{
    TableLockGuard guard(lock);
    table.BSTScatterTableBase_ForEachImpl_5(item);
}
}   // namespace f4m_1410ab370

// @f4 0x1410ab3b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:342
namespace f4m_1410ab3c0 {
struct RefCountedObject {
    virtual void unk00();
    virtual void Destroy();

    uint32_t unk08;
};

struct HashEntry {
    uint32_t key;             
    uint32_t unk04;           
    RefCountedObject* value;  
    HashEntry* next;          
};

struct HashTable {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t unk08;           
    HashEntry* end;           
    uint64_t unk18;           
    HashEntry* buckets;       
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, const uint32_t* key, RefCountedObject** out)
{
    HashEntry* found = 0;
    if (buckets) {
        HashEntry* entry = &buckets[(table->mask - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        RefCountedObject* incoming = found->value;
        RefCountedObject* current = *out;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->unk08);
            *out = incoming;
            if (current && _InterlockedDecrement((long*)&current->unk08) == 0)
                current->Destroy();
        }
    }

    return result;
}
}   // namespace f4m_1410ab3c0

// @f4 0x1410ab450
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:962
namespace f4m_1410ab460 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1410ab460()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_1410ab460
{
public:
	virtual ~RefObject_1410ab460();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_1410ab460
{
	RefObject_1410ab460* m_object;

	~RefPointer_1410ab460()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_1410ab460
{
	void* m_key;                        // 00
	RefPointer_1410ab460 m_value;       // 08
	HashMapEntry_1410ab460* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_1410ab460
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_1410ab460* m_entries;  // 20

	void BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_1410ab460*, RefPointer_1410ab460*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_1410ab460::BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_1410ab460*, RefPointer_1410ab460*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_1410ab460* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_1410ab460* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_1410ab460* entries = m_entries;
			GetMemoryManager_1410ab460().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_1410ab460

// @f4 0x1410ab520
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatThreat>   combatobject.h:47
namespace f4m_1410ab530 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load(void* apThis);

void CombatObjectT_Load_2(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_1410ab530

// @f4 0x1410ab560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:438
namespace f4m_1410ab570 {
struct NiRefObj_1410ab570 {
    virtual ~NiRefObj_1410ab570();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1410ab570 {
    NiRefObj_1410ab570* ptr;

    __forceinline NiPtr_1410ab570& operator=(const NiPtr_1410ab570& other) {
        NiRefObj_1410ab570* old = ptr;
        NiRefObj_1410ab570* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1410ab570(const NiPtr_1410ab570& other) : ptr(other.ptr) {
        NiRefObj_1410ab570* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1410ab570 {
    uint32_t key;
    NiPtr_1410ab570 value;
    ScatterEntry_1410ab570* next;

    ScatterEntry_1410ab570(const uint32_t& newKey, const NiPtr_1410ab570& newValue, ScatterEntry_1410ab570* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1410ab570;
extern ScatterEntry_1410ab570* BSTScatterTableKernel_GetNewEntry(ScatterTable_1410ab570* table, ScatterEntry_1410ab570* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1410ab570 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1410ab570* sentinel;

    bool SetAt(ScatterEntry_1410ab570* entries, uint32_t hash, const uint32_t* key, const NiPtr_1410ab570* value);
};

// src: PC_PDB_2019 0x1410ab570
bool ScatterTable_1410ab570::SetAt(ScatterEntry_1410ab570* entries, uint32_t hash, const uint32_t* key, const NiPtr_1410ab570* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1410ab570* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1410ab570(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1410ab570* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1410ab570* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1410ab570* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1410ab570(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1410ab570), entry, sizeof(ScatterEntry_1410ab570));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1410ab570(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1410ab570

// @f4 0x1410ab730
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_1410ab740 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1410ab740

// @f4 0x1410ab7c0
// SortedInsert<NiPointer<CombatThreat>,SortThreatFunctor,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_1410ab7d0 {
extern "C" int32_t FindFirstGreaterEqualSorted_f(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_f(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_f(self, param_rdx, param_r8, &local);
    if (index != -1) {
        BSTArray_Insert(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_1410ab7d0

// @f4 0x1410ab810
// AutoRegisterCombatObject<CombatThreatExplosion>::AutoRegisterCombatObject<CombatThreatExplosion>   combatobject.h:106
namespace f4m_1410ab820 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d65740;
extern char DAT_142d65780;
extern unsigned int DAT_145ad87a0;
extern unsigned int DAT_145ad87a4;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad87a4 & 1) == 0) {
        DAT_145ad87a4 |= 1;
        DAT_145ad87a0 = CombatObjectBase_GenerateClassType("CombatThreatExplosion");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad87a0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65740;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d65780;
    return object;
}
}   // namespace f4m_1410ab820

// @f4 0x1410ab900
// AutoRegisterCombatObject<CombatThreatLOF>::AutoRegisterCombatObject<CombatThreatLOF>   combatobject.h:106
namespace f4m_1410ab910 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d65840;
extern char DAT_142d65880;
extern unsigned int DAT_145ad87b0;
extern unsigned int DAT_145ad87b4;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145ad87b4 & 1) == 0) {
        DAT_145ad87b4 |= 1;
        DAT_145ad87b0 = CombatObjectBase_GenerateClassType("CombatThreatLOF");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad87b0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65840;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d65880;
    return object;
}
}   // namespace f4m_1410ab910

// @f4 0x1410ab9f0
// AutoRegisterCombatObject<CombatThreatMelee>::AutoRegisterCombatObject<CombatThreatMelee>   combatobject.h:106
namespace f4m_1410aba00 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d658c0;
extern char DAT_142d65900;
extern unsigned int DAT_145ad87b8;
extern unsigned int DAT_145ad87bc;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_3(Registrant* object)
{
    if ((DAT_145ad87bc & 1) == 0) {
        DAT_145ad87bc |= 1;
        DAT_145ad87b8 = CombatObjectBase_GenerateClassType("CombatThreatMelee");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad87b8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d658c0;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d65900;
    return object;
}
}   // namespace f4m_1410aba00

// @f4 0x1410abae0
// AutoRegisterCombatObject<CombatThreatProjectile>::AutoRegisterCombatObject<CombatThreatProjectile>   combatobject.h:106
namespace f4m_1410abaf0 {
// AutoRegisterCombatObject<CombatThreatProjectile>: registers a combat object
// type with the combat object factory. The registration object becomes the
// creator of its own type, keyed by the type's class type.  src: PDB 1.10.155

extern const char DAT_142d655f0[];  // "CombatThreatProjectile"
extern void* DAT_142d657c0;         // vtable of the registration base class  src: PDB 1.10.155
extern void* DAT_142d65800;         // vtable of the registered creator  src: PDB 1.10.155
extern unsigned int DAT_145ad87a8;  // cached class type of CombatThreatProjectile  src: PDB 1.10.155
extern unsigned int DAT_145ad87ac;  // guard of the cached class type  src: PDB 1.10.155

unsigned int CombatObjectBase_GenerateClassType(const char* name);  // CombatObjectBase::GenerateClassType
void* BSTSingletonImplicit_QInstance();                         // BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance
void BSCRC32_GenerateCRC(unsigned int* crc, unsigned int key, unsigned int seed);  // BSCRC32::GenerateCRC

// One entry of the factory's scatter table: key, creator, chain link.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager: capacity, free count and the entry block.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager; its scatter table sits behind the manager's header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that keeps the value an overwritten bucket held.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool BSTScatterTableKernel_SetAt_2(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void BSTScatterTableBase_Rehash_2(FactoryScatterTable* table);                  // Rehash

void* AutoRegisterCombatObject_ctor_4(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    // Class types are generated once and cached.
    if ((DAT_145ad87ac & 1) == 0)
    {
        DAT_145ad87ac |= 1;
        classType = CombatObjectBase_GenerateClassType(DAT_142d655f0);
        DAT_145ad87a8 = classType;
    }
    else
    {
        classType = DAT_145ad87a8;
    }

    key = classType;
    value = self;
    *(void**)self = &DAT_142d657c0;

    manager = (FactoryManager*)BSTSingletonImplicit_QInstance();
    table = &manager->factories;
    BSCRC32_GenerateCRC(&crc, classType, 0);
    hash = crc;

    entries = table->entries;
    // Insert the pair, growing the table until a free bucket takes it.
    while (!BSTScatterTableKernel_SetAt_2(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        BSTScatterTableBase_Rehash_2(table);
        entries = table->entries;
    }

    *(void**)self = &DAT_142d65800;
    return self;
}
}   // namespace f4m_1410abaf0

// @f4 0x1410abbd0
// AutoRegisterCreator<CombatThreatExplosion,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatThreatExplosion,BSTCreateFactoryManager<unsigned int,CombatObjectBase,   bstcreatefactory.h:124
namespace f4m_1410abbe0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d65740[];
extern const void* const DAT_142d65760[];

struct FixedString1410abbe0 {
    const char* data;
};

struct FactoryManager1410abbe0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410abbe0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString1410abbe0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410abbe0 {
    const void* const* vftable;

    AutoRegisterCreator1410abbe0* AutoRegisterCreator_ctor(const FixedString1410abbe0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410abbe0* AutoRegisterCreator1410abbe0::AutoRegisterCreator_ctor(const FixedString1410abbe0& name)
{
    vftable = DAT_142d65740;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d65760;
    return this;
}
}   // namespace f4m_1410abbe0

// @f4 0x1410abc20
// AutoRegisterCreator<CombatThreatLOF,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatThreatLOF,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >   bstcreatefactory.h:124
namespace f4m_1410abc30 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatLOF;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410abc30

// @f4 0x1410abc70
// AutoRegisterCreator<CombatThreatMelee,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatThreatMelee,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >   bstcreatefactory.h:124
namespace f4m_1410abc80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatMelee;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410abc80

// @f4 0x1410abcc0
// AutoRegisterCreator<CombatThreatProjectile,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatThreatProjectile,BSTCreateFactoryManager<unsigned int,CombatObjectBas   bstcreatefactory.h:124
namespace f4m_1410abcd0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatProjectile;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410abcd0

// @f4 0x1410abd10
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion,   bstfactory.h:205
namespace f4m_1410abd20 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d65740[];

struct Key1410abd20 {
    const void* data;
};

struct FactoryManager1410abd20 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1410abd20* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const Key1410abd20& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1410abd20 {
    const void* const* vftable;

    AutoRegisterFactory1410abd20* AutoRegisterFactory_ctor(const Key1410abd20& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1410abd20* AutoRegisterFactory1410abd20::AutoRegisterFactory_ctor(const Key1410abd20& key)
{
    vftable = DAT_142d65740;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_1410abd20

// @f4 0x1410abd60
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF,CombatObject   bstfactory.h:205
namespace f4m_1410abd70 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatLOF;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1410abd70

// @f4 0x1410abdb0
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee,CombatOb   bstfactory.h:205
namespace f4m_1410abdc0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatMelee;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1410abdc0

// @f4 0x1410abe00
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectil   bstfactory.h:205
namespace f4m_1410abe10 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatProjectile;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1410abe10

// @f4 0x1410ac3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_1410ac400 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_1410ac400

// @f4 0x1410ac5c0
// BSTScatterTableEntry<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1410ac5d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A 32-bit value, a reference-counted pointer at +8 and a pointer-sized value at +0x10; BSTScatterTableEntry_op_assign is its copy
// assignment: the first value, the pointer as a counted assignment written out (new reference taken before the old
// one is dropped), then the last value; returns *this.
struct ValuePointerValueac5d0
{
	unsigned int           m_first;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_last;    // 10

	ValuePointerValueac5d0& BSTScatterTableEntry_op_assign(const ValuePointerValueac5d0& a_source);
};

ValuePointerValueac5d0& ValuePointerValueac5d0::BSTScatterTableEntry_op_assign(const ValuePointerValueac5d0& a_source)
{
	m_first = a_source.m_first;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_last = a_source.m_last;
	return *this;
}
}   // namespace f4m_1410ac5d0

// @f4 0x1410ac6c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:137
namespace f4m_1410ac6d0 {
struct RefCountedObject_1410ac6d0 {
    virtual void unk00();
    virtual void unk08();

    long refCount;     
};

struct RefHandle_1410ac6d0 {
    RefCountedObject_1410ac6d0* object;
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(RefHandle_1410ac6d0** handle, void* unused, RefCountedObject_1410ac6d0** source)
{
    RefHandle_1410ac6d0* holder = *handle;
    RefCountedObject_1410ac6d0* incoming = *source;
    RefCountedObject_1410ac6d0* current = holder->object;

    if (current != incoming) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        holder->object = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->unk08();
            }
        }
    }
    return true;
}
}   // namespace f4m_1410ac6d0

// @f4 0x1410ac720
// AutoRegisterCombatObject<CombatThreatExplosion>::`scalar deleting destructor'
namespace f4m_1410ac730 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatExplosion@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatExplosion@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatExplosion> : public AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatExplosion>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatExplosion>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatExplosion>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac730

// @f4 0x1410ac770
// AutoRegisterCombatObject<CombatThreatLOF>::`scalar deleting destructor'
namespace f4m_1410ac780 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatLOF@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatLOF@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatLOF> : public AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatLOF>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatLOF>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatLOF>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac780

// @f4 0x1410ac7c0
// AutoRegisterCombatObject<CombatThreatMelee>::`scalar deleting destructor'
namespace f4m_1410ac7d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatMelee@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatMelee> : public AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatMelee>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatMelee>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatMelee>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac7d0

// @f4 0x1410ac810
// AutoRegisterCombatObject<CombatThreatProjectile>::`scalar deleting destructor'
namespace f4m_1410ac820 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatProjectile@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatProjectile@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatProjectile> : public AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatProjectile>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatProjectile>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatProjectile>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac820

// @f4 0x1410ac860
// AutoRegisterCreator<CombatThreatExplosion,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410ac870 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatExplosion@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac870

// @f4 0x1410ac8b0
// AutoRegisterCreator<CombatThreatLOF,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410ac8c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatLOF@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac8c0

// @f4 0x1410ac900
// AutoRegisterCreator<CombatThreatMelee,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410ac910 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac910

// @f4 0x1410ac950
// AutoRegisterCreator<CombatThreatProjectile,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410ac960 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatProjectile@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac960

// @f4 0x1410ac9a0
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410ac9b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ac9b0

// @f4 0x1410ac9f0
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410aca00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410aca00

// @f4 0x1410aca40
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410aca50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410aca50

// @f4 0x1410aca90
// AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410acaa0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acaa0

// @f4 0x1410acae0
// BSTDerivedCreator<CombatThreatExplosion,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410acaf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acaf0

// @f4 0x1410acb30
// BSTDerivedCreator<CombatThreatLOF,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410acb40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acb40

// @f4 0x1410acb80
// BSTDerivedCreator<CombatThreatMelee,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410acb90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acb90

// @f4 0x1410acbd0
// BSTDerivedCreator<CombatThreatProjectile,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410acbe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acbe0

// @f4 0x1410acc20
// BSTScatterTableEntry<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1410acc30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410acc30

// @f4 0x1410acc90
// CombatThreat::`scalar deleting destructor'
namespace f4m_1410acca0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatThreat;

void CombatObjectBase_dtor(CombatThreat* object);  // CombatThreat's destructor

// src: RTTI (slot 0 of CombatThreat's vtable, .?AVCombatThreat@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreat* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acca0

// @f4 0x1410accf0
// CombatThreatExplosion::`scalar deleting destructor'
namespace f4m_1410acd00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatThreatExplosion;

void CombatObjectBase_dtor(CombatThreatExplosion* object);  // CombatThreatExplosion's destructor

// src: RTTI (slot 0 of CombatThreatExplosion's vtable, .?AVCombatThreatExplosion@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatExplosion* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acd00

// @f4 0x1410acd50
// CombatThreatLOF::`scalar deleting destructor'
namespace f4m_1410acd60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatThreatLOF;

void CombatObjectBase_dtor(CombatThreatLOF* object);  // CombatThreatLOF's destructor

// src: RTTI (slot 0 of CombatThreatLOF's vtable, .?AVCombatThreatLOF@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatLOF* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acd60

// @f4 0x1410acdb0
// CombatThreatMelee::`scalar deleting destructor'
namespace f4m_1410acdc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatThreatMelee;

void CombatObjectBase_dtor(CombatThreatMelee* object);  // CombatThreatMelee's destructor

// src: RTTI (slot 0 of CombatThreatMelee's vtable, .?AVCombatThreatMelee@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatMelee* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410acdc0

// @f4 0x1410ace10
// CombatThreatProjectile::`scalar deleting destructor'
namespace f4m_1410ace20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatThreatProjectile;

void CombatObjectBase_dtor(CombatThreatProjectile* object);  // CombatThreatProjectile's destructor

// src: RTTI (slot 0 of CombatThreatProjectile's vtable, .?AVCombatThreatProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatProjectile* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ace20

// @f4 0x1410ace70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1410ace80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1410ace80

// @f4 0x1410ad030
// BSTDerivedCreator<CombatThreatExplosion,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410ad040 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new explosion threat from the pool.
// src: RTTI
class CombatThreatExplosion : public CombatThreat {
public:
    CombatThreatExplosion() {}
    virtual ~CombatThreatExplosion();
};

CombatThreatExplosion* BSTDerivedCreator_Create()
{
    return new CombatThreatExplosion();
}
}   // namespace f4m_1410ad040

// @f4 0x1410ad0c0
// BSTDerivedCreator<CombatThreatLOF,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410ad0d0 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatLOF threat from the pool.
// src: RTTI
class CombatThreatLOF : public CombatThreat {
public:
    CombatThreatLOF() {}
    virtual ~CombatThreatLOF();
};

CombatThreatLOF* BSTDerivedCreator_Create_2()
{
    return new CombatThreatLOF();
}
}   // namespace f4m_1410ad0d0

// @f4 0x1410ad150
// BSTDerivedCreator<CombatThreatMelee,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410ad160 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatMelee threat from the pool.
// src: RTTI
class CombatThreatMelee : public CombatThreat {
public:
    CombatThreatMelee() {}
    virtual ~CombatThreatMelee();
};

CombatThreatMelee* BSTDerivedCreator_Create_3()
{
    return new CombatThreatMelee();
}
}   // namespace f4m_1410ad160

// @f4 0x1410ad1e0
// BSTDerivedCreator<CombatThreatProjectile,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410ad1f0 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatProjectile threat from the pool.
// src: RTTI
class CombatThreatProjectile : public CombatThreat {
public:
    CombatThreatProjectile() {}
    virtual ~CombatThreatProjectile();
};

CombatThreatProjectile* BSTDerivedCreator_Create_4()
{
    return new CombatThreatProjectile();
}
}   // namespace f4m_1410ad1f0

// @f4 0x1410ad270
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1410ad280 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1410ad280

// @f4 0x1410ad2b0
// BSTDerivedCreator<CombatThreatExplosion,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad2c0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad2c0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad2d0
// BSTDerivedCreator<CombatThreatLOF,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad2e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad2e0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad2f0
// BSTDerivedCreator<CombatThreatMelee,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad300 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad300
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad310
// BSTDerivedCreator<CombatThreatProjectile,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad320 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad320
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad330
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:211
namespace f4m_1410ad340 {
// An intrusively reference-counted object.  src: reasoned name
class RefCounted
{
public:
    virtual void Unknown00();   // +0x00
    virtual void DeleteThis();  // +0x08

    long m_iRefCount;   // +0x08
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[8];
    RefCounted* m_p8;   // 0x08
    void* m_p10;        // 0x10
};

// The iterator handed back.  src: reasoned name
struct Iter
{
    void* m_p0;   // 0x00
    void* m_p8;   // 0x08
};

// The iterated container.  src: reasoned name
struct Obj2
{
    char pad000[0x0c];
    int m_iC;            // 0x0c
    char pad010[0x18];
    void* m_p28;         // 0x28
};

// Releases the held object.
// src: reasoned name
void BSTScatterTableKernel_DestructEntry(Self* self)
{
    self->m_p10 = NULL;
    RefCounted* p = self->m_p8;
    if (p != NULL && _InterlockedDecrement(&p->m_iRefCount) == 0)
        p->DeleteThis();
}

// Hands back the current iterator position.
// src: reasoned name
Iter* GetIter(Obj2* self, Iter* out)
{
    if (self->m_p28 != NULL)
    {
        Iter* p = (Iter*)((char*)self->m_p28 + self->m_iC * 0x18);
        out->m_p0 = p;
        out->m_p8 = p;
    }
    else
    {
        out->m_p0 = NULL;
        out->m_p8 = NULL;
    }
    return out;
}
}   // namespace f4m_1410ad340

// @f4 0x1410ad350
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CombatThreat>,BSTDefaultScatterTable<unsigned int,NiPointer<CombatThreat> > > >::End   bsthashmap.h:361
namespace f4m_1410ad360 {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0xc];
    uint32_t index;
    uint8_t unknown010[0x18];
    Item* unknown028;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTHashMapBase_End(Object* object, OutputRange* result)
{
    if (object->unknown028 != nullptr)
    {
        Item* item = &object->unknown028[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_1410ad360

// @f4 0x1410ad380
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1354
namespace f4m_1410ad390 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_1410ad390

// @f4 0x1410ad3b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1340
namespace f4m_1410ad3c0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_2(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_1410ad3c0

// @f4 0x1410ad3e0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CombatThreat>,BSTDefaultScatterTable<unsigned int,NiPointer<CombatThreat> > > >::GetAt   bsthashmap.h:211
namespace f4m_1410ad3f0 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1410ad3f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1410ad3f0
{
	void*           vtbl;   // 00
	Table_1410ad3f0 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_1410ad3f0::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_1410ad3f0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1410ad3f0

// @f4 0x1410ad440
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:301
namespace f4m_1410ad450 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1410ad450

// @f4 0x1410ad4a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1133
namespace f4m_1410ad4b0 {
struct MapEntries;

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Hash map keyed by 32-bit values.
struct HashMap32
{
    uint8_t pad00[0x20];
    MapEntries* entries;  // 0x20

    bool BSTScatterTableBase_GetAtImpl(const uint32_t& key, void* value);
};

bool BSTScatterTableKernel_GetAt(HashMap32* map, MapEntries* entries, uint32_t hash, const uint32_t& key, void* value);

// Hashes the key and runs the table operation with it.
bool HashMap32::BSTScatterTableBase_GetAtImpl(const uint32_t& key, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
}
}   // namespace f4m_1410ad4b0

// @f4 0x1410ad4f0
// CombatThreatExplosion::GetClassType   combatthreatmap.h:126
namespace f4m_1410ad500 {
extern uint32_t DAT_145ad87a4, DAT_145ad87a0;
extern const char DAT_142d65570[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatExplosion; caches the registered type ID.
uint32_t CombatThreatExplosion_GetClassType() {
    if (!(DAT_145ad87a4 & 1)) {
        DAT_145ad87a4 |= 1;
        return DAT_145ad87a0 = CombatObjectBase_GenerateClassType(DAT_142d65570);
    }
    return DAT_145ad87a0;
}
}   // namespace f4m_1410ad500

// @f4 0x1410ad530
// CombatThreatLOF::GetClassType   combatthreatmap.h:148
namespace f4m_1410ad540 {
extern uint32_t DAT_145ad87b4, DAT_145ad87b0;
extern const char DAT_142d65670[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatLOF; caches the registered type ID.
uint32_t CombatThreatLOF_GetClassType() {
    if (!(DAT_145ad87b4 & 1)) {
        DAT_145ad87b4 |= 1;
        return DAT_145ad87b0 = CombatObjectBase_GenerateClassType(DAT_142d65670);
    }
    return DAT_145ad87b0;
}
}   // namespace f4m_1410ad540

// @f4 0x1410ad570
// CombatThreatMelee::GetClassType   combatthreatmap.h:159
namespace f4m_1410ad580 {
extern uint32_t DAT_145ad87bc, DAT_145ad87b8;
extern const char DAT_142d656e0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatMelee; caches the registered type ID.
uint32_t CombatThreatMelee_GetClassType() {
    if (!(DAT_145ad87bc & 1)) {
        DAT_145ad87bc |= 1;
        return DAT_145ad87b8 = CombatObjectBase_GenerateClassType(DAT_142d656e0);
    }
    return DAT_145ad87b8;
}
}   // namespace f4m_1410ad580

// @f4 0x1410ad5b0
// CombatThreatProjectile::GetClassType   combatthreatmap.h:137
namespace f4m_1410ad5c0 {
extern uint32_t DAT_145ad87ac, DAT_145ad87a8;
extern const char DAT_142d655f0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatProjectile; caches the registered type ID.
uint32_t CombatThreatProjectile_GetClassType() {
    if (!(DAT_145ad87ac & 1)) {
        DAT_145ad87ac |= 1;
        return DAT_145ad87a8 = CombatObjectBase_GenerateClassType(DAT_142d655f0);
    }
    return DAT_145ad87a8;
}
}   // namespace f4m_1410ad5c0

// @f4 0x1410ad5f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_1410ad600 {
// BSTScatterTableEntry<uint, NiPointer<CombatThreat>>: one slot of the hash table.
struct UintNiPointerCombatThreatEntry {
    uint32_t key;
    void* value;
    UintNiPointerCombatThreatEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<CombatThreat>: the counts of a hash table.
struct UintNiPointerCombatThreatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerCombatThreatEntry* GetNewEntry(UintNiPointerCombatThreatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerCombatThreatEntry* UintNiPointerCombatThreatEntryKernel::GetNewEntry(UintNiPointerCombatThreatEntry* entries)
{
    UintNiPointerCombatThreatEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1410ad600

// @f4 0x1410ad650
// CombatThreatExplosion::GetObjectType   combatthreatmap.h:125
namespace f4m_1410ad660 {
extern uint32_t DAT_145ad87a4, DAT_145ad87a0;
extern const char DAT_142d65570[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatExplosion; caches the registered type ID.
uint32_t CombatThreatExplosion_GetObjectType() {
    if (!(DAT_145ad87a4 & 1)) {
        DAT_145ad87a4 |= 1;
        return DAT_145ad87a0 = CombatObjectBase_GenerateClassType(DAT_142d65570);
    }
    return DAT_145ad87a0;
}
}   // namespace f4m_1410ad660

// @f4 0x1410ad690
// CombatThreatLOF::GetObjectType   combatthreatmap.h:147
namespace f4m_1410ad6a0 {
extern uint32_t DAT_145ad87b4, DAT_145ad87b0;
extern const char DAT_142d65670[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatLOF; caches the registered type ID.
uint32_t CombatThreatLOF_GetObjectType() {
    if (!(DAT_145ad87b4 & 1)) {
        DAT_145ad87b4 |= 1;
        return DAT_145ad87b0 = CombatObjectBase_GenerateClassType(DAT_142d65670);
    }
    return DAT_145ad87b0;
}
}   // namespace f4m_1410ad6a0

// @f4 0x1410ad6d0
// CombatThreatMelee::GetObjectType   combatthreatmap.h:158
namespace f4m_1410ad6e0 {
extern uint32_t DAT_145ad87bc, DAT_145ad87b8;
extern const char DAT_142d656e0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatMelee; caches the registered type ID.
uint32_t CombatThreatMelee_GetObjectType() {
    if (!(DAT_145ad87bc & 1)) {
        DAT_145ad87bc |= 1;
        return DAT_145ad87b8 = CombatObjectBase_GenerateClassType(DAT_142d656e0);
    }
    return DAT_145ad87b8;
}
}   // namespace f4m_1410ad6e0

// @f4 0x1410ad710
// CombatThreatProjectile::GetObjectType   combatthreatmap.h:136
namespace f4m_1410ad720 {
extern uint32_t DAT_145ad87ac, DAT_145ad87a8;
extern const char DAT_142d655f0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatProjectile; caches the registered type ID.
uint32_t CombatThreatProjectile_GetObjectType() {
    if (!(DAT_145ad87ac & 1)) {
        DAT_145ad87ac |= 1;
        return DAT_145ad87a8 = CombatObjectBase_GenerateClassType(DAT_142d655f0);
    }
    return DAT_145ad87a8;
}
}   // namespace f4m_1410ad720

// @f4 0x1410ad8a0
// BSTArray<NiPointer<CombatThreat>,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1410ad8b0 {
struct ScrapHeap;

// CombatThreat // src: PDB 1.10.155
struct CombatThreat
{
    void* vtable;
    volatile long m_uiRefCount;
};

// NiPointer // src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct ScrapArrayAllocatorFunctor
{
    const void* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    bool Insert(uint32_t aiIndex, const T& aValue);
};

extern "C" const unsigned char DAT_142c49db8[];
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, BSTArrayBase::IAllocatorFunctor* pFunctor,
                              void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<NiPointer<CombatThreat>,BSScrapArrayAllocator>::Insert // src: PC_PDB_2019 0x1410ad8b0
template <>
bool BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::Insert(
    uint32_t aiIndex, const NiPointer<CombatThreat>& aValue)
{
    uint32_t uiIndex = aiIndex;
    uint32_t uiAllocSize = this->capacity;
    void* pBuffer = this->data;
    ScrapArrayAllocatorFunctor arFunctor;
    arFunctor.vtable = DAT_142c49db8;
    arFunctor.allocator = static_cast<BSScrapArrayAllocator*>(this);

    bool result = BSTArrayBase_InsertUninitialized(static_cast<BSTArrayBase*>(this),
                                reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                                pBuffer, uiAllocSize, uiIndex, 8);
    if (result)
    {
        NiPointer<CombatThreat>* pDestination = reinterpret_cast<NiPointer<CombatThreat>*>(this->data) + uiIndex;
        if (pDestination != nullptr)
        {
            pDestination->m_pObject = aValue.m_pObject;
            CombatThreat* pObject = aValue.m_pObject;
            if (pObject != nullptr)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            pDestination->m_pObject = pObject;
        }
    }
    return result;
}
}   // namespace f4m_1410ad8b0

// @f4 0x1410ad920
// BSTArray<NiPointer<CombatThreat>,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1410ad930 {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x8);
    return result3;
}
}   // namespace f4m_1410ad930

// @f4 0x1410ad960
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_1410ad970 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1410ad970

// @f4 0x1410ad970
// CombatThreat::QDamage   combatthreatmap.h:65
namespace f4m_1410ad980 {
struct Self1410ad980 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; int f030;
    float value;
};

// src: reasoned - float accessor at offset 0x34
float CombatThreat_QDamage(Self1410ad980* self)
{
    return self->value;
}
}   // namespace f4m_1410ad980

// @f4 0x1410ad980
// CombatThreat::QFlag   combatthreatmap.h:47
namespace f4m_1410ad990 {
struct UnkObject_1410ad990 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
};

// True when any bit of the mask is set in the word at 0x50.
bool CombatThreat_QFlag(UnkObject_1410ad990* obj, uint32_t mask)
{
    return (obj->unk50 & mask) != 0;
}
}   // namespace f4m_1410ad990

// @f4 0x1410ad990
// BSTScatterTableDefaultKVStorage<unsigned int,NiPointer<CombatThreat> >::QKey   bstscattertable.h:1615
namespace f4m_1410ad9a0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1410ad9a0

// @f4 0x1410ad9a0
// BSTScatterTableEntry<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1410ad9b0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1410ad9b0

// @f4 0x1410ad9b0
// CombatThreat::QRadius   combatthreatmap.h:64
namespace f4m_1410ad9c0 {
struct Self1410ad9c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - float accessor at offset 0x30
float CombatThreat_QRadius(Self1410ad9c0* self)
{
    return self->value;
}
}   // namespace f4m_1410ad9c0

// @f4 0x1410ad9c0
// BGSAttackData::QStrikeAngle   bgsattackdata.h:69
namespace f4m_1410ad9d0 {
// Stand-in for the object whose float field at 0x30 this getter returns.
struct FloatAt30 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    float unk30;
};

float BGSAttackData_QStrikeAngle(FloatAt30* self)
{
    return self->unk30;
}
}   // namespace f4m_1410ad9d0

// @f4 0x1410ad9d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:163
namespace f4m_1410ad9e0 {
extern char DAT_1437cc8d8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1437cc8d8;
}
}   // namespace f4m_1410ad9e0

// @f4 0x1410ad9e0
// CombatThreat::QThreatLinearVelocity   combatthreatmap.h:59
namespace f4m_1410ad9f0 {
struct UnkObject {
    uint64_t unk00;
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
    uint32_t unk58;
    uint8_t unk5C;
};

void* CombatThreat_QThreatLinearVelocity(UnkObject* self) {
    return &self->unk5C;
}
}   // namespace f4m_1410ad9f0

// @f4 0x1410ad9f0
// CombatThreat::QThreatLocation   combatthreatmap.h:58
namespace f4m_1410ada00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* CombatThreat_QThreatLocation(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1410ada00

// @f4 0x1410ada00
// BSTScatterTableDefaultKVStorage<unsigned int,NiPointer<CombatThreat> >::QValue   bstscattertable.h:1616
namespace f4m_1410ada10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410ada10

// @f4 0x1410ada10
// BSTScatterTableEntry<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1410ada20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410ada20

// @f4 0x1410ada20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:916
namespace f4m_1410ada30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_3(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1410ada30

// @f4 0x1410adb30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CombatThreat>,BSTDefaultScatterTable<unsigned int,NiPointer<CombatThreat> > > >::RemoveAt   bsthashmap.h:410
namespace f4m_1410adb40 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1410adb40

// @f4 0x1410adb50
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CombatThreat>,BSTDefaultScatterTable<unsigned int,NiPointer<CombatThreat> > > >::RemoveAt   bsthashmap.h:228
namespace f4m_1410adb60 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_1410adb60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_1410adb60
{
	void*           vtbl;   // 00
	Table_1410adb60 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_1410adb60::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_1410adb60* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1410adb60

// @f4 0x1410adbb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:681
namespace f4m_1410adbc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_1410adbc0

// @f4 0x1410adbe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1442
namespace f4m_1410adbf0 {
void BSCRC32_GenerateCRC(uint32_t& result, uint32_t key, uint32_t start);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct ScatterEntry
{
    uint32_t key;               // 00
    NiRefObject* value;         // 08
    ScatterEntry* next;         // 10

    ScatterEntry& BSTScatterTableEntry_op_assign(const ScatterEntry& other);
};

struct ScatterIterator
{
    ScatterIterator(ScatterEntry* e, ScatterEntry* last) : entry(e), end(last) {}

    ScatterEntry* entry;
    ScatterEntry* end;
};

struct ScatterTable
{
    uint32_t unk00;             // 00
    uint32_t capacity;          // 04
    uint32_t free;              // 08
    uint32_t good;              // 0C
    ScatterEntry* sentinel;     // 10
    uint64_t unk18;             // 18
    ScatterEntry* entries;      // 20

    ScatterIterator BSTScatterTableBase_RemoveAtImpl(const ScatterIterator& where);
};

ScatterIterator ScatterTable::BSTScatterTableBase_RemoveAtImpl(const ScatterIterator& where)
{
    ScatterEntry* entry = where.entry;
    if (entry)
    {
        ScatterEntry* next = entry->next;
        if (next)
        {
            ScatterEntry* removed;
            if (next == sentinel)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(hash, entry->key, 0);
                ScatterEntry* previous = &entries[hash & (capacity - 1)];
                if (previous != entry)
                {
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = sentinel;
                }
                removed = entry;
                ++entry;
            }
            else
            {
                entry->BSTScatterTableEntry_op_assign(*next);
                removed = next;
                if (removed < entry)
                    ++entry;
            }
            NiRefObject* value = removed->value;
            removed->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0)
                value->DeleteThis();
            ++free;
        }
        bool found = false;
        while (!found && entry < where.end)
        {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    return ScatterIterator(entry, where.end);
}
}   // namespace f4m_1410adbf0

// @f4 0x1410adce0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1150
namespace f4m_1410adcf0 {
struct Table { uint64_t a,b,c,d; void* entries; };
void BSCRC32_GenerateCRC(uint32_t*, uint32_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt(Table*, void*, uint32_t, uint32_t*, void**);
void BSTScatterTableBase_RemoveAtImpl_2(Table* table, uint32_t* key, void* value) {
 uint32_t hash; BSCRC32_GenerateCRC(&hash, *key, 0);
 void* copy = value; BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &copy);
}
}   // namespace f4m_1410adcf0

// @f4 0x1410addd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:370
namespace f4m_1410adde0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1410adde0

// @f4 0x1410adf20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_1410adf30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1410adf30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1410adf30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1410adf30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_1410adf30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1410adf30

// @f4 0x142abaff0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abb000 {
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
}   // namespace f4m_142abb000

// @f4 0x142abb020
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abb030 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abb030

// @f4 0x142abb030
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abb040 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abb040

// @f4 0x142abb040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142abb050 {
extern char destroy_MaxKeyValue_2;
void atexit_f(void *object);

void init_MaxKeyValue_2() { atexit_f(&destroy_MaxKeyValue_2); }
}   // namespace f4m_142abb050

// @f4 0x142abb050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abb060 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abb060

// @f4 0x142abb060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142abb070 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abb070

// @f4 0x142abb070
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abb080 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142abb080

// @f4 0x142abb080
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abb090 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abb090

// @f4 0x142abb0a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abb0b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abb0b0

// @f4 0x142abb0c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abb0d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abb0d0

// @f4 0x142abb130
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abb140 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abb140

// @f4 0x142abb150
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abb160 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abb160

// @f4 0x142abb170
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abb180 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abb180

// @f4 0x142abb190
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abb1a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abb1a0

// @f4 0x142abb1b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatThreatExplosion''   combatthreatmap.cpp:69
namespace f4m_142abb1c0 {
struct GlobalObject;
extern GlobalObject DAT_145ad8760;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerCombatThreatExplosion();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatExplosion()
{
    AutoRegisterCombatObject_ctor(&DAT_145ad8760);
    return atexit_f(destroy_registerCombatThreatExplosion);
}
}   // namespace f4m_142abb1c0

// @f4 0x142abb1d0
// `anonymous namespace'::`dynamic initializer for 'registerCombatThreatLOF''   combatthreatmap.cpp:71
namespace f4m_142abb1e0 {
struct GlobalObject;
extern GlobalObject DAT_145ad8770;
void AutoRegisterCombatObject_ctor_2(GlobalObject* object);
void destroy_registerCombatThreatLOF();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatLOF()
{
    AutoRegisterCombatObject_ctor_2(&DAT_145ad8770);
    return atexit_f(destroy_registerCombatThreatLOF);
}
}   // namespace f4m_142abb1e0

// @f4 0x142abb1f0
// `anonymous namespace'::`dynamic initializer for 'registerCombatThreatMelee''   combatthreatmap.cpp:72
namespace f4m_142abb200 {
struct GlobalObject;
extern GlobalObject DAT_145ad8778;
void AutoRegisterCombatObject_ctor_3(GlobalObject* object);
void destroy_registerCombatThreatMelee();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatMelee()
{
    AutoRegisterCombatObject_ctor_3(&DAT_145ad8778);
    return atexit_f(destroy_registerCombatThreatMelee);
}
}   // namespace f4m_142abb200

// @f4 0x142abb210
// `anonymous namespace'::`dynamic initializer for 'registerCombatThreatProjectile''   combatthreatmap.cpp:70
namespace f4m_142abb220 {
struct GlobalObject;
extern GlobalObject DAT_145ad8768;
void AutoRegisterCombatObject_ctor_4(GlobalObject* object);
void destroy_registerCombatThreatProjectile();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatProjectile()
{
    AutoRegisterCombatObject_ctor_4(&DAT_145ad8768);
    return atexit_f(destroy_registerCombatThreatProjectile);
}
}   // namespace f4m_142abb220

// @f4 0x142abb230
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abb240 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8794;
extern float DAT_145ad8798;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8794 = fBS2HkScaleSC_f;
	DAT_145ad8798 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abb240

// @f4 0x142abb260
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abb270 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8784;
extern float DAT_145ad8788;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8784 = fHk2BSScaleSC;
	DAT_145ad8788 = fHk2BSScaleSC;
}
}   // namespace f4m_142abb270

// @f4 0x142beaef0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beaf00 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142beaf00

// @f4 0x142beaf50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beaf60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beaf60

// @f4 0x142beaf60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142beaf70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142beaf70

// @f4 0x142beaf70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beaf80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beaf80

// @f4 0x142beaf80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142beaf90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142beaf90

// @f4 0x142beaf90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beafa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142beafa0

// @f4 0x142beafe0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatThreatExplosion''
namespace f4m_142beaff0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8760;

void destroy_registerCombatThreatExplosion()
{
    DAT_145ad8760 = &DAT_142d096b8;
}
}   // namespace f4m_142beaff0

// @f4 0x142beaff0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatThreatLOF''
namespace f4m_142beb000 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8770;

void destroy_registerCombatThreatLOF()
{
    DAT_145ad8770 = &DAT_142d096b8;
}
}   // namespace f4m_142beb000

// @f4 0x142beb000
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatThreatMelee''
namespace f4m_142beb010 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8778;

void destroy_registerCombatThreatMelee()
{
    DAT_145ad8778 = &DAT_142d096b8;
}
}   // namespace f4m_142beb010

// @f4 0x142beb010
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatThreatProjectile''
namespace f4m_142beb020 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8768;

void destroy_registerCombatThreatProjectile()
{
    DAT_145ad8768 = &DAT_142d096b8;
}
}   // namespace f4m_142beb020
