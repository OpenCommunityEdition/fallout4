#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x140235b90
// Workshop::CheckBuildRadiusCollector::CheckBuildRadiusCollector   workshop.cpp:5353
namespace f4m_140235ba0 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* __restrict m78; // +0x78
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    void* m90; // +0x90
    void* m98; // +0x98
};


extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142c65b68[];

Object* Workshop_CheckBuildRadiusCollector_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c4a7d8;
    apArg1->m8 = 0;
    apArg1->m10 = DAT_143828670;
    apArg1->m0 = DAT_142c4a818;
    apArg1->m78 = 0;
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    (&apArg1->m4c)[0] = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    (&apArg1->m64)[0] = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m10 = DAT_143828670;
    (&apArg1->m78)[0] = 0;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    (&apArg1->m4c)[0] = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    (&apArg1->m64)[0] = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    (&apArg1->m8)[0] |= 1;
    apArg1->m90 = apArg3;
    (&apArg1->m0)[0] = DAT_142c65b68;
    (&apArg1->m98)[0] = apArg2;
    return apArg1;
}
}   // namespace f4m_140235ba0

// @f4 0x140235cc0
// hknpCollisionFilter::FilterInput::FilterInput
namespace f4m_140235cd0 {
struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};


Object* hknpCollisionFilter_FilterInput_ctor(Object* apThis)
{
	apThis->u0 = 0xffff;
	apThis->u4 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_140235cd0

// @f4 0x140235d10
// Workshop::ForwardCastCollector::ForwardCastCollector   workshop.cpp:10311
namespace f4m_140235d20 {
// addr: 0x140235d20
// src: public symbol name, PC_PDB_2019 0x140235d20 (Workshop::ForwardCastCollector::ForwardCastCollector, param arWorld)

extern void* DAT_142c4a7d8[];            // hknpCollisionQueryCollector vftable
extern void* DAT_142c4a818[];            // hknpClosestHitCollector vftable
extern void* DAT_142c66128[];            // Workshop::ForwardCastCollector vftable
extern "C" const __m128 DAT_143828670;   // early out hit fraction reset value

struct hknpBSWorld_140235d20;

struct hknpBodyInfo_140235d20
{
    uint32_t bodyId[1];       // 0x00
    uint16_t shapeTag[1];     // 0x04
    uint32_t shapeKey;        // 0x08
    uint32_t filterInfo;      // 0x0c
    void* userData;           // 0x10
};

struct hknpCollisionResult_140235d20
{
    __m128 position;                      // 0x00
    __m128 normal;                        // 0x10
    float fraction;                       // 0x20
    hknpBodyInfo_140235d20 queryBodyInfo; // 0x28
    hknpBodyInfo_140235d20 hitBodyInfo;   // 0x40
    void* hitResult;                      // 0x58

    void clear()
    {
        hitResult = 0;
        position = _mm_setzero_ps();
        fraction = 3.402820018375656e+38f;
        normal = _mm_setzero_ps();
        queryBodyInfo.bodyId[0] = 0x7fffffff;
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.shapeTag[0] = 0xffff;
        queryBodyInfo.filterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId[0] = 0x7fffffff;
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.shapeTag[0] = 0xffff;
        hitBodyInfo.filterInfo = 0;
        hitBodyInfo.userData = 0;
    }
};

struct hkBool_140235d20
{
    char value;

    hkBool_140235d20& operator=(bool aValue)
    {
        value = aValue;
        return *this;
    }
};

struct ForwardCastCollector_140235d20
{
    void* vftable;                              // 0x00
    uint32_t hints;                             // 0x08
    __m128 earlyOutHitFraction;                 // 0x10
    hknpCollisionResult_140235d20 hit;          // 0x20
    hkBool_140235d20 hasHit;                    // 0x80
    uint8_t pad81[0x90 - 0x81];
    const hknpBSWorld_140235d20* pPhysicsWorld; // 0x90

    void reset()
    {
        earlyOutHitFraction = DAT_143828670;
        hit.clear();
        hasHit = false;
    }

    ForwardCastCollector_140235d20* Workshop_ForwardCastCollector_ctor(const hknpBSWorld_140235d20& arWorld);
};

ForwardCastCollector_140235d20* ForwardCastCollector_140235d20::Workshop_ForwardCastCollector_ctor(const hknpBSWorld_140235d20& arWorld)
{
    vftable = DAT_142c4a7d8;
    hints = 0;
    earlyOutHitFraction = DAT_143828670;
    vftable = DAT_142c4a818;
    hit.clear();
    reset();
    vftable = DAT_142c66128;
    pPhysicsWorld = &arWorld;
    return this;
}
}   // namespace f4m_140235d20

// @f4 0x140235e70
// Workshop::GroundInfo::GroundInfo   workshop.cpp:5412
namespace f4m_140235e80 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class TESObjectREFR;

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct RefArray {
    RefArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

class NiPoint3 {
public:
    NiPoint3() {}

    float x;
    float y;
    float z;
};

struct hknpBodyId {
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}

    uint32_t m_serialAndIndex;
};

namespace Workshop {

struct GroundInfo {
    GroundInfo();

    RefArray SupportingRefsA;            // 00
    NiPoint3 ForwardClampPosWS;          // 18
    TESObjectREFR* pSettledRef;          // 28
    TESObjectREFR* pCeilingRef;          // 30
    float GroundHeight;                  // 38
    float GroundHeightAtCenter;          // 3C
    float CeilingHeight;                 // 40
    float DepthSunk;                     // 44
    float BoundHeight;                   // 48
    float BoundMaxZ;                     // 4C
    hknpBodyId SettledBody;              // 50
    hknpBodyId CeilingBody;              // 54
    bool SinkValid;                      // 58
    bool IsGround;                       // 59
    bool Unsupported;                    // 5A
    bool Intersects;                     // 5B
};

// src: PC_PDB_2019 0x140235e80
GroundInfo::GroundInfo()
    : pSettledRef(0), pCeilingRef(0), GroundHeight(-FLT_MAX), GroundHeightAtCenter(-FLT_MAX), CeilingHeight(-FLT_MAX),
      DepthSunk(-FLT_MAX), BoundHeight(0.0f), BoundMaxZ(0.0f), SinkValid(true), IsGround(false), Unsupported(false),
      Intersects(false)
{
}

}
}   // namespace f4m_140235e80

// @f4 0x140235ed0
// Workshop::GroundIntersectCollector::GroundIntersectCollector   workshop.cpp:10989
namespace f4m_140235ee0 {
struct GroundIntersectCollector;

struct GroundIntersectCollector
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    int m54;
    void* m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    void* m90;
    void* m98;
};

extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142c66228[];

GroundIntersectCollector* Workshop_GroundIntersectCollector_ctor(GroundIntersectCollector* apThis, void* arWorld, void* apIgnore)
{
    apThis->m0 = DAT_142c4a7d8;
    apThis->m8 = 0;
    apThis->m10 = DAT_143828670;
    apThis->m0 = DAT_142c4a818;
    apThis->m78 = 0;
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m10 = DAT_143828670;
    (&apThis->m78)[0] = 0;
    apThis->m20 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m80 = 0;
    (&apThis->m8)[0] |= 1;
    (&apThis->m90)[0] = arWorld;
    (&apThis->m0)[0] = DAT_142c66228;
    (&apThis->m98)[0] = apIgnore;
    return apThis;
}
}   // namespace f4m_140235ee0

// @f4 0x140235fc0
// ExamineConfirmMenu::ICallback::ICallback   examineconfirmmenu.h:55
namespace f4m_140235fd0 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142c632e0;
Obj* ExamineConfirmMenu_ICallback_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142c632e0; return self; }
}   // namespace f4m_140235fd0
