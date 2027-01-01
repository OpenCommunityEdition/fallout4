#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <intrin.h>
#include <new>

// @f4 0x14030e910
// TESCombatStyle::QOffensiveMult   tescombatstyle.h:196
namespace f4m_14030e920 {
// Returns the float stored at offset 0x20 of the object.
float TESCombatStyle_QOffensiveMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x20);
}
}   // namespace f4m_14030e920

// @f4 0x14030e920
// TESCombatStyle::QDefensiveMult   tescombatstyle.h:197
namespace f4m_14030e930 {
// Returns the float stored at offset 0x24 of the object.
float TESCombatStyle_QDefensiveMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x24);
}
}   // namespace f4m_14030e930

// @f4 0x14030e930
// TESCombatStyle::QGroupOffensiveMult   tescombatstyle.h:198
namespace f4m_14030e940 {
// Returns the float stored at offset 0x28 of the object.
float TESCombatStyle_QGroupOffensiveMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x28);
}
}   // namespace f4m_14030e940

// @f4 0x14030e940
// TESCombatStyle::QAvoidThreatChance   tescombatstyle.h:199
namespace f4m_14030e950 {
// Returns the float stored at offset 0x44 of the object.
float TESCombatStyle_QAvoidThreatChance(float* self)
{
    return self[17];
}
}   // namespace f4m_14030e950

// @f4 0x14030e950
// TESCombatStyle::QDodgeThreatChance   tescombatstyle.h:200
namespace f4m_14030e960 {
// Returns the float stored at offset 0x48 of the object.
float TESCombatStyle_QDodgeThreatChance(float* self)
{
    return self[18];
}
}   // namespace f4m_14030e960

// @f4 0x14030e960
// TESCombatStyle::QEvadeThreatChance   tescombatstyle.h:201
namespace f4m_14030e970 {
// Returns the float stored at offset 0x4c of the object.
float TESCombatStyle_QEvadeThreatChance(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x4c);
}
}   // namespace f4m_14030e970

// @f4 0x14030e970
// TESCombatStyle::QMeleeScoreMult   tescombatstyle.h:202
namespace f4m_14030e980 {
// Returns the float stored at offset 0x2c of the object.
float TESCombatStyle_QMeleeScoreMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x2c);
}
}   // namespace f4m_14030e980

// @f4 0x14030e980
// TESCombatStyle::QRangedScoreMult   tescombatstyle.h:203
namespace f4m_14030e990 {
// Returns the float stored at offset 0x34 of the object.
float TESCombatStyle_QRangedScoreMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x34);
}
}   // namespace f4m_14030e990

// @f4 0x14030e990
// TESCombatStyle::QMagicScoreMult   tescombatstyle.h:204
namespace f4m_14030e9a0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    float unk30;
};

float TESCombatStyle_QMagicScoreMult(C* self)
{
    return self->unk30;
}
}   // namespace f4m_14030e9a0

// @f4 0x14030e9a0
// TESCombatStyle::QShoutScoreMult   tescombatstyle.h:205
namespace f4m_14030e9b0 {
// Owner of a float at 0x38; the class is not identified yet.
class Unknown14030e9b0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    float unk38;

    float TESCombatStyle_QShoutScoreMult() const;
};

// Returns the float stored at 0x38.
float Unknown14030e9b0::TESCombatStyle_QShoutScoreMult() const
{
    return unk38;
}
}   // namespace f4m_14030e9b0

// @f4 0x14030e9b0
// TESCombatStyle::QUnarmedScoreMult   tescombatstyle.h:206
namespace f4m_14030e9c0 {
// Returns the float stored at offset 0x3c of the object.
float TESCombatStyle_QUnarmedScoreMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x3c);
}
}   // namespace f4m_14030e9c0

// @f4 0x14030e9c0
// TESCombatStyle::QStaffScoreMult   tescombatstyle.h:207
namespace f4m_14030e9d0 {
// Owner of a float at 0x40; the class is not identified yet.
class Unknown14030e9d0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    float unk40;

    float TESCombatStyle_QStaffScoreMult() const;
};

// Returns the float stored at 0x40.
float Unknown14030e9d0::TESCombatStyle_QStaffScoreMult() const
{
    return unk40;
}
}   // namespace f4m_14030e9d0

// @f4 0x14030e9d0
// TESCombatStyle::QAttackIncapacitatedMult   tescombatstyle.h:223
namespace f4m_14030e9e0 {
// Owner of a float at 0x50; the class is not identified yet.
class Unknown14030e9e0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    float unk50;

    float TESCombatStyle_QAttackIncapacitatedMult() const;
};

// Returns the float stored at 0x50.
float Unknown14030e9e0::TESCombatStyle_QAttackIncapacitatedMult() const
{
    return unk50;
}
}   // namespace f4m_14030e9e0

// @f4 0x14030e9e0
// TESCombatStyle::QAttackWhenIncapacitatedMult   tescombatstyle.h:224
namespace f4m_14030e9f0 {
// Returns the float stored at offset 0x74 of the object.
float TESCombatStyle_QAttackWhenIncapacitatedMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x74);
}
}   // namespace f4m_14030e9f0

// @f4 0x14030e9f0
// TESCombatStyle::QPowerAttackIncapacitatedMult   tescombatstyle.h:225
namespace f4m_14030ea00 {
// Owner of a float at 0x54; the class is not identified yet.
class Unknown14030ea00 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    int unk50;
    float unk54;

    float TESCombatStyle_QPowerAttackIncapacitatedMult() const;
};

// Returns the float stored at 0x54.
float Unknown14030ea00::TESCombatStyle_QPowerAttackIncapacitatedMult() const
{
    return unk54;
}
}   // namespace f4m_14030ea00

// @f4 0x14030ea00
// TESCombatStyle::QPowerAttackBlockingMult   tescombatstyle.h:226
namespace f4m_14030ea10 {
// Owner of a float at 0x58; the class is not identified yet.
class Unknown14030ea10 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    float unk58;

    float TESCombatStyle_QPowerAttackBlockingMult() const;
};

// Returns the float stored at 0x58.
float Unknown14030ea10::TESCombatStyle_QPowerAttackBlockingMult() const
{
    return unk58;
}
}   // namespace f4m_14030ea10

// @f4 0x14030ea10
// TESCombatStyle::QBashMult   tescombatstyle.h:227
namespace f4m_14030ea20 {
// Owner of a float at 0x5c; the class is not identified yet.
class Unknown14030ea20 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    int unk58;
    float unk5c;

    float TESCombatStyle_QBashMult() const;
};

// Returns the float stored at 0x5c.
float Unknown14030ea20::TESCombatStyle_QBashMult() const
{
    return unk5c;
}
}   // namespace f4m_14030ea20

// @f4 0x14030ea20
// TESCombatStyle::QBashRecoiledMult   tescombatstyle.h:228
namespace f4m_14030ea30 {
// Owner of a float at 0x60; the class is not identified yet.
class Unknown14030ea30 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    float unk60;

    float TESCombatStyle_QBashRecoiledMult() const;
};

// Returns the float stored at 0x60.
float Unknown14030ea30::TESCombatStyle_QBashRecoiledMult() const
{
    return unk60;
}
}   // namespace f4m_14030ea30

// @f4 0x14030ea30
// TESCombatStyle::QBashAttackMult   tescombatstyle.h:229
namespace f4m_14030ea40 {
// Owner of a float at 0x64; the class is not identified yet.
class Unknown14030ea40 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    int unk60;
    float unk64;

    float TESCombatStyle_QBashAttackMult() const;
};

// Returns the float stored at 0x64.
float Unknown14030ea40::TESCombatStyle_QBashAttackMult() const
{
    return unk64;
}
}   // namespace f4m_14030ea40

// @f4 0x14030ea40
// TESCombatStyle::QBashPowerAttackMult   tescombatstyle.h:230
namespace f4m_14030ea50 {
// Owner of a float at 0x68; the class is not identified yet.
class Unknown14030ea50 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    float unk68;

    float TESCombatStyle_QBashPowerAttackMult() const;
};

// Returns the float stored at 0x68.
float Unknown14030ea50::TESCombatStyle_QBashPowerAttackMult() const
{
    return unk68;
}
}   // namespace f4m_14030ea50

// @f4 0x14030ea50
// TESCombatStyle::QBlockWhenIncapacitatedMult   tescombatstyle.h:231
namespace f4m_14030ea60 {
// Owner of a float at 0x70; the class is not identified yet.
class Unknown14030ea60 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    float unk70;

    float TESCombatStyle_QBlockWhenIncapacitatedMult() const;
};

// Returns the float stored at 0x70.
float Unknown14030ea60::TESCombatStyle_QBlockWhenIncapacitatedMult() const
{
    return unk70;
}
}   // namespace f4m_14030ea60

// @f4 0x14030ea60
// TESCombatStyle::QSpecialAttackMult   tescombatstyle.h:232
namespace f4m_14030ea70 {
// Owner of a float at 0x6c; the class is not identified yet.
class Unknown14030ea70 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int unk68;
    float unk6c;

    float TESCombatStyle_QSpecialAttackMult() const;
};

// Returns the float stored at 0x6c.
float Unknown14030ea70::TESCombatStyle_QSpecialAttackMult() const
{
    return unk6c;
}
}   // namespace f4m_14030ea70

// @f4 0x14030ea70
// TESCombatStyle::QAccuracyMult   tescombatstyle.h:246
namespace f4m_14030ea80 {
// Owner of a float at 0x78; the class is not identified yet.
class Unknown14030ea80 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    float unk78;

    float TESCombatStyle_QAccuracyMult() const;
};

// Returns the float stored at 0x78.
float Unknown14030ea80::TESCombatStyle_QAccuracyMult() const
{
    return unk78;
}
}   // namespace f4m_14030ea80

// @f4 0x14030ea80
// TESCombatStyle::QCircleMult   tescombatstyle.h:251
namespace f4m_14030ea90 {
// Owner of a float at 0x7c; the class is not identified yet.
class Unknown14030ea90 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    int unk78;
    float unk7c;

    float TESCombatStyle_QCircleMult() const;
};

// Returns the float stored at 0x7c.
float Unknown14030ea90::TESCombatStyle_QCircleMult() const
{
    return unk7c;
}
}   // namespace f4m_14030ea90

// @f4 0x14030ea90
// TESCombatStyle::QFallbackMult   tescombatstyle.h:252
namespace f4m_14030eaa0 {
struct Obj {
    char m_pad_0x0[0x80];
    float m_value;
};

float TESCombatStyle_QFallbackMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eaa0

// @f4 0x14030eaa0
// TESCombatStyle::QFlankDistanceMult   tescombatstyle.h:253
namespace f4m_14030eab0 {
struct Obj {
    char m_pad_0x0[0x84];
    float m_value;
};

float TESCombatStyle_QFlankDistanceMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eab0

// @f4 0x14030eab0
// TESCombatStyle::QFlankVarianceMult   tescombatstyle.h:254
namespace f4m_14030eac0 {
struct Obj {
    char m_pad_0x0[0xa4];
    float m_value;
};

float TESCombatStyle_QFlankVarianceMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eac0

// @f4 0x14030eac0
// TESCombatStyle::QStalkTimeMult   tescombatstyle.h:255
namespace f4m_14030ead0 {
struct Obj {
    char m_pad_0x0[0x88];
    float m_value;
};

float TESCombatStyle_QStalkTimeMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030ead0

// @f4 0x14030ead0
// TESCombatStyle::QStrafeMult   tescombatstyle.h:276
namespace f4m_14030eae0 {
struct Obj {
    char m_pad_0x0[0xa8];
    float m_value;
};

float TESCombatStyle_QStrafeMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eae0

// @f4 0x14030eae0
// TESCombatStyle::QAdjustRangeMult   tescombatstyle.h:277
namespace f4m_14030eaf0 {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float TESCombatStyle_QAdjustRangeMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eaf0

// @f4 0x14030eaf0
// TESCombatStyle::QCrouchMult   tescombatstyle.h:278
namespace f4m_14030eb00 {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float TESCombatStyle_QCrouchMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb00

// @f4 0x14030eb00
// TESCombatStyle::QWaitMult   tescombatstyle.h:279
namespace f4m_14030eb10 {
struct Obj {
    char m_pad_0x0[0xb4];
    float m_value;
};

float TESCombatStyle_QWaitMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb10

// @f4 0x14030eb10
// TESCombatStyle::QRangeMult   tescombatstyle.h:280
namespace f4m_14030eb20 {
struct Obj {
    char m_pad_0x0[0xb8];
    float m_value;
};

float TESCombatStyle_QRangeMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb20

// @f4 0x14030eb20
// TESCombatStyle::QCoverSearchDistanceMult   tescombatstyle.h:289
namespace f4m_14030eb30 {
struct Obj {
    char m_pad_0x0[0xbc];
    float m_value;
};

float TESCombatStyle_QCoverSearchDistanceMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb30

// @f4 0x14030eb30
// TESCombatStyle::QHoverChance   tescombatstyle.h:294
namespace f4m_14030eb40 {
struct Obj {
    char m_pad_0x0[0xc0];
    float m_value;
};

float TESCombatStyle_QHoverChance(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb40

// @f4 0x14030eb40
// TESCombatStyle::QDiveBombChance   tescombatstyle.h:295
namespace f4m_14030eb50 {
struct Obj {
    char m_pad_0x0[0xc4];
    float m_value;
};

float TESCombatStyle_QDiveBombChance(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb50

// @f4 0x14030eb50
// TESCombatStyle::QGroundAttackChance   tescombatstyle.h:296
namespace f4m_14030eb60 {
struct Obj {
    char m_pad_0x0[0xc8];
    float m_value;
};

float TESCombatStyle_QGroundAttackChance(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb60

// @f4 0x14030eb60
// TESCombatStyle::QHoverTimeMult   tescombatstyle.h:297
namespace f4m_14030eb70 {
struct Obj {
    char m_pad_0x0[0xcc];
    float m_value;
};

float TESCombatStyle_QHoverTimeMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb70

// @f4 0x14030eb70
// TESCombatStyle::QGroundAttackTimeMult   tescombatstyle.h:298
namespace f4m_14030eb80 {
struct Obj {
    char m_pad_0x0[0xd0];
    float m_value;
};

float TESCombatStyle_QGroundAttackTimeMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb80

// @f4 0x14030eb80
// TESCombatStyle::QPerchAttackChance   tescombatstyle.h:299
namespace f4m_14030eb90 {
struct Obj {
    char m_pad_0x0[0xd4];
    float m_value;
};

float TESCombatStyle_QPerchAttackChance(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb90

// @f4 0x14030eb90
// TESCombatStyle::QPerchAttackTimeMult   tescombatstyle.h:300
namespace f4m_14030eba0 {
struct Obj {
    char m_pad_0x0[0xd8];
    float m_value;
};

float TESCombatStyle_QPerchAttackTimeMult(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eba0

// @f4 0x14030eba0
// TESCombatStyle::QFlyingAttackChance   tescombatstyle.h:301
namespace f4m_14030ebb0 {
float TESCombatStyle_QFlyingAttackChance(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_14030ebb0

// @f4 0x14030ebb0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14030ebc0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030ebc0

// @f4 0x14030ebd0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14030ebe0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14030ebe0

// @f4 0x14030ec10
// CombatStyleGeneralData::CombatStyleGeneralData   tescombatstyle.cpp:30
namespace f4m_14030ec20 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};


Object* CombatStyleGeneralData_ctor(Object* apThis)
{
	apThis->u0 = 0x3f000000;
	apThis->u4 = 0x3f000000;
	apThis->u8 = 0x3f800000;
	apThis->uc = 0x3f800000;
	apThis->u10 = 0x3f800000;
	apThis->u14 = 0x3f800000;
	apThis->u18 = 0x3f800000;
	apThis->u1c = 0x3f800000;
	apThis->u20 = 0x3f800000;
	apThis->u24 = 0x3e4ccccd;
	apThis->u28 = 0x3e4ccccd;
	apThis->u2c = 0x3e4ccccd;
	return apThis;
}
}   // namespace f4m_14030ec20

// @f4 0x14030ec70
// CombatStyleMeleeData::CombatStyleMeleeData   tescombatstyle.cpp:54
namespace f4m_14030ec80 {
struct FUN_14030ec80_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" FUN_14030ec80_Struct* CombatStyleMeleeData_ctor(FUN_14030ec80_Struct* self)
{
    self->unk00 = 0x3F800000U;
    self->unk04 = 0x3F800000U;
    self->unk08 = 0x3F800000U;
    self->unk0c = 0x3F800000U;
    self->unk10 = 0x3F800000U;
    self->unk14 = 0x3F800000U;
    self->unk18 = 0x3F800000U;
    self->unk1c = 0x3DCCCCCDU;
    self->unk20 = 0x3F800000U;
    self->unk24 = 0x3F800000U;
    return self;
}
}   // namespace f4m_14030ec80

// @f4 0x14030ecc0
// CombatStyleRangedData::CombatStyleRangedData   tescombatstyle.cpp:76
namespace f4m_14030ecd0 {
struct Object_14030ecd0
{
    Object_14030ecd0* CombatStyleRangedData_ctor();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 0x3f400000.
Object_14030ecd0* Object_14030ecd0::CombatStyleRangedData_ctor()
{
    value = 0x3f400000;
    return this;
}
}   // namespace f4m_14030ecd0

// @f4 0x14030ecd0
// CombatStyleCloseRangeData::CombatStyleCloseRangeData   tescombatstyle.cpp:89
namespace f4m_14030ece0 {
struct FUN_14030ece0_Struct
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    float unk28;
};

extern "C" FUN_14030ece0_Struct* CombatStyleCloseRangeData_ctor(FUN_14030ece0_Struct* self)
{
    self->unk00 = 0.2f;
    self->unk04 = 0.2f;
    self->unk08 = 0.2f;
    self->unk0c = 0.2f;
    self->unk10 = 0x3e4ccccd;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk24 = 1;
    self->unk28 = 0.5f;
    return self;
}
}   // namespace f4m_14030ece0

// @f4 0x14030ed20
// CombatStyleLongRangeData::CombatStyleLongRangeData   tescombatstyle.cpp:112
namespace f4m_14030ed30 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};


Object* CombatStyleLongRangeData_ctor(Object* apThis)
{
	apThis->u0 = 0x3f000000;
	apThis->u4 = 0x3f000000;
	apThis->u8 = 0x3f000000;
	apThis->uc = 0x3f000000;
	apThis->u10 = 0x3f000000;
	return apThis;
}
}   // namespace f4m_14030ed30

// @f4 0x14030ed50
// CombatStyleCoverData::CombatStyleCoverData   tescombatstyle.cpp:129
namespace f4m_14030ed60 {
struct Object_14030ed60
{
    Object_14030ed60* CombatStyleCoverData_ctor();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 0x3f000000.
Object_14030ed60* Object_14030ed60::CombatStyleCoverData_ctor()
{
    value = 0x3f000000;
    return this;
}
}   // namespace f4m_14030ed60

// @f4 0x14030ed60
// CombatStyleFlightData::CombatStyleFlightData   tescombatstyle.cpp:142
namespace f4m_14030ed70 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
};


Object* CombatStyleFlightData_ctor(Object* apThis)
{
	apThis->u0 = 0x3f000000;
	apThis->u4 = 0x3f800000;
	apThis->u8 = 0x3f000000;
	apThis->uc = 0x3f000000;
	apThis->u10 = 0x3f000000;
	apThis->u14 = 0x3f000000;
	apThis->u18 = 0x3f000000;
	apThis->u1c = 0x3f400000;
	return apThis;
}
}   // namespace f4m_14030ed70

// @f4 0x14030ef90
// TESCombatStyle::GetDefaultCombatStyle   tescombatstyle.cpp:163
namespace f4m_14030efa0 {
extern void *BSTSingletonImplicit_QInstance();
inline bool IsRegistryInitialized(const void *object) {
  return (*reinterpret_cast<const uint32_t *>(
              static_cast<const uint8_t *>(object) + 0x10) >>
          3) &
         1;
}
// src: reasoned — retrieves the selected registry object only after
// initialization.
void *GetInitializedRegistryObject25() {
  if (IsRegistryInitialized(BSTSingletonImplicit_QInstance())) {
    return *reinterpret_cast<void **>(static_cast<uint8_t *>(BSTSingletonImplicit_QInstance()) +
                                      0xE8);
  }
  return 0;
}
}   // namespace f4m_14030efa0

// @f4 0x14030efd0
// TESCombatStyle::InitializeData   tescombatstyle.cpp:183
namespace f4m_14030efe0 {
struct CombatStyleData20 {
    uint8_t bytes[0x5C];
};

struct CombatStyleData7C {
    uint8_t bytes[0x2C];
};

struct CombatStyleDataA8 {
    uint8_t bytes[0x10];
};

struct CombatStyleDataC0 {
    uint8_t bytes[0x24];
};

class TESCombatStyle;

struct DefaultCombatStyleInfo {
    uint8_t unk00[0x10];
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t bit3 : 1;
    uint8_t unk14[0xD4];
    TESCombatStyle* defaultStyle;

    bool HasDefaultStyle() const {
        return bit3 != 0;
    }
};

extern "C" DefaultCombatStyleInfo* BSTSingletonImplicit_QInstance();

class TESCombatStyle {
public:
    uint8_t unk08[0x18];
    CombatStyleData20 data20;
    CombatStyleData7C data7C;
    CombatStyleDataA8 dataA8;
    uint32_t unkB8;
    uint32_t unkBC;
    CombatStyleDataC0 dataC0;

    virtual void InitializeData();
};

void TESCombatStyle::InitializeData() {
    if (BSTSingletonImplicit_QInstance()->HasDefaultStyle()) {
        TESCombatStyle* def = BSTSingletonImplicit_QInstance()->defaultStyle;
        if (def) {
            data20 = def->data20;
            data7C = def->data7C;
            dataA8 = def->dataA8;
            unkB8 = def->unkB8;
            unkBC = def->unkBC;
            dataC0 = def->dataC0;
        }
    }
}
}   // namespace f4m_14030efe0

// @f4 0x14030f130
// TESCombatStyle::Load   tescombatstyle.cpp:203
namespace f4m_14030f140 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_CSGD = 0x44475343,
    CHUNK_CSME = 0x454D5343,
    CHUNK_CSRA = 0x41525343,
    CHUNK_CSCR = 0x52435343,
    CHUNK_CSLR = 0x524C5343,
    CHUNK_CSCV = 0x56435343,
    CHUNK_CSFL = 0x4C465343,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


// Combat style data blocks.  src: modding community (TESCombatStyle layout)
struct CombatStyleGeneralData { float m_values[0x30 / 4]; };      // CSGD
struct CombatStyleMeleeData { float m_values[0x28 / 4]; };        // CSME
struct CombatStyleRangedData { float m_accuracyMult; };           // CSRA
struct CombatStyleCloseRangeData { float m_values[0x2c / 4]; };   // CSCR
struct CombatStyleLongRangeData { float m_values[0x14 / 4]; };    // CSLR
struct CombatStyleCoverData { float m_coverSearchDistanceMult; }; // CSCV
struct CombatStyleFlightData { float m_values[0x20 / 4]; };       // CSFL

// src: RTTI (TESCombatStyle)
class TESCombatStyle : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    CombatStyleGeneralData m_generalData;       // 20
    CombatStyleMeleeData m_meleeData;           // 50
    CombatStyleRangedData m_rangedData;         // 78
    CombatStyleCloseRangeData m_closeRangeData; // 7c
    CombatStyleLongRangeData m_longRangeData;   // a8
    CombatStyleCoverData m_coverData;           // bc
    CombatStyleFlightData m_flightData;         // c0
    uint32_t m_flags;                           // e0
};

// src: symbol map (TESCombatStyle::Load)
bool TESCombatStyle::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x53)
        return false;
    ClearData();
    TESForm_LoadForm(file);
    TESForm_SetInitialized(false);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_CSGD:
            file->TESFile_GetChunkData_2(&m_generalData, sizeof(m_generalData));
            break;
        case CHUNK_CSME:
            file->TESFile_GetChunkData_2(&m_meleeData, sizeof(m_meleeData));
            break;
        case CHUNK_CSRA:
            file->TESFile_GetChunkData_2(&m_rangedData, sizeof(m_rangedData));
            break;
        case CHUNK_CSCR:
            file->TESFile_GetChunkData_2(&m_closeRangeData, sizeof(m_closeRangeData));
            break;
        case CHUNK_CSLR:
            file->TESFile_GetChunkData_2(&m_longRangeData, sizeof(m_longRangeData));
            break;
        case CHUNK_CSCV:
            file->TESFile_GetChunkData_2(&m_coverData, sizeof(m_coverData));
            break;
        case CHUNK_CSFL:
            file->TESFile_GetChunkData_2(&m_flightData, sizeof(m_flightData));
            break;
        case CHUNK_DATA:
            file->TESFile_GetChunkData_2(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_14030f140

// @f4 0x14030f3d0
// TESCombatStyle::DisplayDebugText   tescombatstyle.cpp:370
namespace f4m_14030f3e0 {
// The debug text output: a column/line break and formatted lines.
class DebugTextOutput_14030f3e0
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void Break(int column, int lines);
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void Print(int column, int lines, const char* format, ...);
};

// The combat style form: its name and its dueling/flanking flag.
class StyleForm_14030f3e0
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual const char* GetEditorID();   // 0x1d0

    uint8_t unk008[0xe0 - 0x08];
    uint8_t flags;                       // 0xe0
};

// One named combat style setting and the function that reads it.
struct StyleSetting_14030f3e0
{
    const char* name;
    float (*get)(StyleForm_14030f3e0* style);
};

extern StyleSetting_14030f3e0 DAT_1436e2d30[];   // general
extern StyleSetting_14030f3e0 DAT_1436e2e00[];   // melee
extern StyleSetting_14030f3e0 DAT_1436e2ea0[];   // ranged
extern StyleSetting_14030f3e0 DAT_1436e2ec0[];   // close range
extern StyleSetting_14030f3e0 DAT_1436e2f10[];   // long range
extern StyleSetting_14030f3e0 DAT_1436e2f68[];   // cover
extern StyleSetting_14030f3e0 DAT_1436e2f80[];   // flight
extern uint32_t DAT_1436e2df0;
extern uint32_t DAT_1436e2df4;
extern uint32_t DAT_1436e2df8;
extern uint32_t DAT_1436e2dfc;
extern uint32_t DAT_1436e2f60;
extern uint32_t DAT_1436e2f64;
extern uint32_t DAT_1436e2f78;

// Prints a combat style's settings, group by group, to the debug text output.
void TESCombatStyle_DisplayDebugText(StyleForm_14030f3e0* style, DebugTextOutput_14030f3e0* output)
{
    output->Print(0, 1, "COMBAT STYLE: %s", style->GetEditorID());
    output->Break(0, 1);
    output->Break(2, 2);
    output->Break(1, 2);

    output->Print(0, 1, "General:");
    for (uint32_t i = 0; i < DAT_1436e2df0; ++i)
        output->Print(0, 1, "%s: %.2f", DAT_1436e2d30[i].name, DAT_1436e2d30[i].get(style));
    output->Break(0, 1);

    output->Print(0, 1, "Melee:");
    for (uint32_t i = 0; i < DAT_1436e2df4; ++i)
        output->Print(0, 1, "%s: %.2f", DAT_1436e2e00[i].name, DAT_1436e2e00[i].get(style));
    output->Break(0, 1);

    output->Print(0, 1, "Ranged:");
    for (uint32_t i = 0; i < DAT_1436e2df8; ++i)
        output->Print(0, 1, "%s: %.2f", DAT_1436e2ea0[i].name, DAT_1436e2ea0[i].get(style));
    output->Break(0, 1);

    output->Print(2, 1, "Close Range( %s ):", (style->flags & 1) ? "Dueling" : "Flanking");
    for (uint32_t i = 0; i < DAT_1436e2dfc; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2ec0[i].name, DAT_1436e2ec0[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Long Range:");
    for (uint32_t i = 0; i < DAT_1436e2f60; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2f10[i].name, DAT_1436e2f10[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Cover:");
    for (uint32_t i = 0; i < DAT_1436e2f64; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2f68[i].name, DAT_1436e2f68[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Flight:");
    for (uint32_t i = 0; i < DAT_1436e2f78; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2f80[i].name, DAT_1436e2f80[i].get(style));
    output->Break(2, 1);
}
}   // namespace f4m_14030f3e0

// @f4 0x14030f850
// <lambda_f9045d475f47ca93218f526353db55c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14030f860 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f9045d47_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030f860

// @f4 0x14030f8d0
// <lambda_0afd1125a5b51877a546f1a7b88bc891>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14030f8e0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0afd1125_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030f8e0

// @f4 0x14030f960
// <lambda_cfd9703b2c5e562666a1a8d192774658>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14030f970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cfd9703b_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030f970

// @f4 0x14030f9b0
// <lambda_cfd9703b2c5e562666a1a8d192774658>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14030f9c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cfd9703b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030f9c0

// @f4 0x14030fa30
// <lambda_1b02b3ce218d8cbb2b6491c307744957>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14030fa40 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1b02b3ce_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14030fa40

// @f4 0x14030fa50
// <lambda_1b02b3ce218d8cbb2b6491c307744957>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14030fa60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1b02b3ce(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14030fa60

// @f4 0x14030faf0
// ConcreteFormFactory<TESCombatStyle,83>::ConcreteFormFactory<TESCombatStyle,83>   tesform.h:206
namespace f4m_14030fb00 {
class TESForm;
class TESCombatStyle;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESCombatStyle, 83>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(83, this);
}
}   // namespace f4m_14030fb00

// @f4 0x14030fb60
// ConcreteFormFactory<TESCombatStyle,83>::~ConcreteFormFactory<TESCombatStyle,83>   tesform.h:207
namespace f4m_14030fb70 {
class TESForm;
class TESCombatStyle;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(83);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14030fb70

// @f4 0x14030fbc0
// ConcreteFormFactory<TESCombatStyle,83>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030fbd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESCombatStyle;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESCombatStyle, 83>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESCombatStyle, 83>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030fbd0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030fc30
// ConcreteObjectFormFactory<TESCombatStyle,83,25,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030fc40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESCombatStyle;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESCombatStyle, 83>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESCombatStyle, 83>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030fc40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030fca0
// TESCombatStyle::`scalar deleting destructor'
namespace f4m_14030fcb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (TESCombatStyle, vtable slot 0 is its scalar deleting destructor)
class TESCombatStyle
{
public:
	virtual ~TESCombatStyle() { TESForm_dtor(this); }

	void* TESCombatStyle_scalar_deleting_destructor(unsigned int flags);
};

void* TESCombatStyle::TESCombatStyle_scalar_deleting_destructor(unsigned int flags)
{
	this->TESCombatStyle::~TESCombatStyle();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14030fcb0

// @f4 0x14030fd00
// ConcreteFormFactory<TESCombatStyle,83>::Create   tesform.h:210
namespace f4m_14030fd10 {
class MemoryManager;
class TESCombatStyle;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESCombatStyle* TESCombatStyle_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESCombatStyle, static_cast<ENUM_FORM_ID>(83)> {
public:
    virtual TESCombatStyle* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
TESCombatStyle* ConcreteFormFactory<TESCombatStyle, static_cast<ENUM_FORM_ID>(83)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xe8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESCombatStyle_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14030fd10

// @f4 0x14030fd50
// ConcreteFormFactory<TESCombatStyle,83>::GetFormID   tesform.h:219
namespace f4m_14030fd60 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESCombatStyle factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESCombatStyleFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x53);
}
}   // namespace f4m_14030fd60

// @f4 0x14030fd60
// ConcreteFormFactory<TESCombatStyle,83>::GetFormName   tesform.h:215
namespace f4m_14030fd70 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030fd70

// @f4 0x14030fd70
// ConcreteObjectFormFactory<TESCombatStyle,83,25,4>::GetObjectCategory   tesform.h:235
namespace f4m_14030fd80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESCombatStyle factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESCombatStyleFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_14030fd80

// @f4 0x14030fd80
// ConcreteObjectFormFactory<TESCombatStyle,83,25,4>::GetObjectName   tesform.h:233
namespace f4m_14030fd90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030fd90

// @f4 0x14030fd90
// ConcreteObjectFormFactory<TESCombatStyle,83,25,4>::GetObjectType   tesform.h:234
namespace f4m_14030fda0 {
class CombatStyleFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned int CombatStyleFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 0x19;
}
}   // namespace f4m_14030fda0

// @f4 0x14030fda0
// TESCombatStyle::QCloseRangeData   tescombatstyle.h:190
namespace f4m_14030fdb0 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t unk78;
    uint8_t unk7C;
};

void* TESCombatStyle_QCloseRangeData(UnkObject* self) {
    return &self->unk7C;
}
}   // namespace f4m_14030fdb0

// @f4 0x14030fdb0
// TESCombatStyle::QCoverData   tescombatstyle.h:192
namespace f4m_14030fdc0 {
struct Obj { char m_pad[1]; };
Obj* TESCombatStyle_QCoverData(Obj* self) { return (Obj*)((char*)self + 0xbc); }
}   // namespace f4m_14030fdc0

// @f4 0x14030fdc0
// TESCombatStyle::QFlag   tescombatstyle.h:322
namespace f4m_14030fdd0 {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtE0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[56] & mask) != 0;
}
}   // namespace f4m_14030fdd0

// @f4 0x14030fdd0
// TESCombatStyle::QFlags   tescombatstyle.h:323
namespace f4m_14030fde0 {
struct Obj {
    char m_pad[0xe0];
    int m_value;
};

int TESCombatStyle_QFlags(Obj* self) { return self->m_value; }
}   // namespace f4m_14030fde0

// @f4 0x14030fde0
// TESCombatStyle::QFlightData   tescombatstyle.h:193
namespace f4m_14030fdf0 {
struct Obj { char m_pad[1]; };
Obj* TESCombatStyle_QFlightData(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_14030fdf0

// @f4 0x14030fdf0
// TESCombatStyle::QGeneralData   tescombatstyle.h:187
namespace f4m_14030fe00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* TESCombatStyle_QGeneralData(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14030fe00

// @f4 0x14030fe00
// TESCombatStyle::QLongRangeData   tescombatstyle.h:191
namespace f4m_14030fe10 {
struct Obj { char m_pad[1]; };
Obj* TESCombatStyle_QLongRangeData(Obj* self) { return (Obj*)((char*)self + 0xa8); }
}   // namespace f4m_14030fe10

// @f4 0x14030fe10
// TESCombatStyle::QMeleeData   tescombatstyle.h:188
namespace f4m_14030fe20 {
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
    uint8_t unk50;
};

void* TESCombatStyle_QMeleeData(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_14030fe20

// @f4 0x14030fe20
// TESCombatStyle::QRangedData   tescombatstyle.h:189
namespace f4m_14030fe30 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint8_t unk78;
};

void* TESCombatStyle_QRangedData(UnkObject* self) {
    return &self->unk78;
}
}   // namespace f4m_14030fe30

// @f4 0x1429c3310
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c3320 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c3320

// @f4 0x1429c3320
// `anonymous namespace'::`dynamic initializer for 'sCombatStyleFactory''   tescombatstyle.cpp:23
namespace f4m_1429c3330 {
extern void* sCombatStyleFactory_f;
extern void* DAT_142c758d8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sCombatStyleFactory();
int atexit_f(void (*apFunc)());

void init_sCombatStyleFactory()
{
	IFormFactory_RegisterFormFactory(0x53, &sCombatStyleFactory_f);
	sCombatStyleFactory_f = DAT_142c758d8;
	atexit_f(destroy_sCombatStyleFactory);
}
}   // namespace f4m_1429c3330

// @f4 0x142b63c20
// `anonymous namespace'::`dynamic atexit destructor for 'sCombatStyleFactory''
namespace f4m_142b63c30 {
class TESForm_FUN_140151e30;
class TESCombatStyle;

void IFormFactory_UnregisterFormFactory(uint8_t formType) throw();
void IFormFactory_dtor(void* factory) throw();

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    ConcreteFormFactory() throw()
    {
        IFormFactory_UnregisterFormFactory(TypeID);
        IFormFactory_dtor(this);
    }
    virtual TESForm_FUN_140151e30* Create();
};


extern ConcreteFormFactory<TESCombatStyle, 0x53> sCombatStyleFactory_f;

void destroy_sCombatStyleFactory()
{
    new (&sCombatStyleFactory_f) ConcreteFormFactory<TESCombatStyle, 0x53>();
}
}   // namespace f4m_142b63c30
