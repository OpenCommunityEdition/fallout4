#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <cfloat>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c37dc0
// NiBSplineCompTransformInterpolator::CopyMembers   nibsplinecomptransforminterpolator.cpp:190
namespace f4m_141c37dd0 {
extern "C" void NiBSplineTransformInterpolator_CopyMembers(void* self, void* other);

struct FUN_141c37dd0_Struct
{
    uint8_t unk00[0x60];
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
};

extern "C" void NiBSplineCompTransformInterpolator_CopyMembers(FUN_141c37dd0_Struct* self, FUN_141c37dd0_Struct* other)
{
    NiBSplineTransformInterpolator_CopyMembers(self, other);
    other->unk60 = self->unk60;
    other->unk64 = self->unk64;
    other->unk68 = self->unk68;
    other->unk6c = self->unk6c;
    other->unk70 = self->unk70;
    other->unk74 = self->unk74;
}
}   // namespace f4m_141c37dd0

// @f4 0x141c37e10
// NiBSplineCompTransformInterpolator::LoadBinary   nibsplinecomptransforminterpolator.cpp:207
namespace f4m_141c37e20 {
struct SplineInterp;

struct TransformInterpArg {
    char pad00[0x398];
    SplineInterp* spline;
};

struct TransformInterp {
    char pad00[0x60];
    char buffer[0x18];
};

struct SplineInterp {
    void** vtable;
    int64_t total;
};

typedef int64_t (*SplineFn)(SplineInterp*, void*, unsigned int);

void NiBSplineTransformInterpolator_LoadBinary(TransformInterp*, TransformInterpArg*);

void NiBSplineCompTransformInterpolator_LoadBinary(TransformInterp* self, TransformInterpArg* arg)
{
    NiBSplineTransformInterpolator_LoadBinary(self, arg);
    SplineInterp* spline = arg->spline;
    spline->total += ((SplineFn)spline->vtable[5])(spline, self->buffer, 0x18u);
}
}   // namespace f4m_141c37e20

// @f4 0x141c37e60
// NiBSplineCompTransformInterpolator::LinkObject   nibsplinecomptransforminterpolator.cpp:213
namespace f4m_141c37e70 {
void NiBSplineTransformInterpolator_LinkObject();

void NiBSplineCompTransformInterpolator_LinkObject(void)
{
    NiBSplineTransformInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c37e70

// @f4 0x141c37e70
// NiBSplineCompTransformInterpolator::RegisterStreamables   nibsplinecomptransforminterpolator.cpp:218
namespace f4m_141c37e80 {
// Virtual slot 29: forwards to NiBSplineTransformInterpolator_RegisterStreamables and returns its byte result as a bool.

class NiBSplineCompTransformInterpolator  // src: RTTI
{
public:
	uint8_t NiBSplineTransformInterpolator_RegisterStreamables();
	bool NiBSplineCompTransformInterpolator_RegisterStreamables();
};

bool NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator_RegisterStreamables()
{
	return NiBSplineTransformInterpolator_RegisterStreamables() != 0;
}
}   // namespace f4m_141c37e80

// @f4 0x141c37e90
// NiBSplineCompTransformInterpolator::SaveBinary   nibsplinecomptransforminterpolator.cpp:227
namespace f4m_141c37ea0 {
// NiBSplineCompTransformInterpolator_SaveBinary: NiBSplineCompTransformInterpolator, virtual function slot 30 (save). Saves the
// base interpolator, then writes the 0x18 bytes of compression data at +0x60 to the stream's file
// and advances the file position.

class NiBinaryFile
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05();
    virtual uint64_t Write(const void* a_data, uint32_t a_size);

    uint64_t position;
};

struct NiStream
{
    unsigned char pad000[0x3a0];
    NiBinaryFile* file;
};

class NiBSplineTransformInterpolator
{
public:
    virtual void Unk_00();

    void NiBSplineTransformInterpolator_SaveBinary(NiStream* a_stream);
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    void NiBSplineCompTransformInterpolator_SaveBinary(NiStream* a_stream);

    unsigned char pad008[0x58];
    unsigned char compressionData[0x18];
};

void NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator_SaveBinary(NiStream* a_stream)
{
    NiBSplineTransformInterpolator::NiBSplineTransformInterpolator_SaveBinary(a_stream);
    NiBinaryFile* file = a_stream->file;
    file->position += file->Write(compressionData, sizeof(compressionData));
}
}   // namespace f4m_141c37ea0

// @f4 0x141c38020
// NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator   nibsplinecomptransforminterpolator.cpp:30
namespace f4m_141c38030 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
};

extern void* DAT_142e21318[];
void NiBSplineTransformInterpolator_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

Object* NiBSplineCompTransformInterpolator_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	NiBSplineTransformInterpolator_ctor(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	apThis->pVtable = DAT_142e21318;
	apThis->u60 = 0x7f7fffff7f7fffff;
	apThis->u68 = 0x7f7fffff7f7fffff;
	apThis->u70 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c38030

// @f4 0x141c38070
// NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator   nibsplinecomptransforminterpolator.cpp:39
namespace f4m_141c38080 {
struct NiQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;

    NiQuatTransform(const NiQuatTransform& rhs) {
        m_kTranslate = rhs.m_kTranslate;
        m_kRotate = rhs.m_kRotate;
        m_fScale = rhs.m_fScale;
    }
};

class NiBSplineTransformInterpolator {
public:
    virtual ~NiBSplineTransformInterpolator();
    NiBSplineTransformInterpolator(NiQuatTransform kPoseValue);

    uint64_t m_base08;
    uint64_t m_base10;
    uint64_t m_base18;
    uint64_t m_base20;
    uint64_t m_base28;
    uint64_t m_base30;
    uint64_t m_base38;
    uint64_t m_base40;
    uint64_t m_base48;
    uint64_t m_base50;
    uint64_t m_base58;
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator {
public:
    float m_afCompScalars[6];

    NiBSplineCompTransformInterpolator(NiQuatTransform kPoseValue);
};

// src: PC_PDB_2019 0x141c38080
NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator(NiQuatTransform kPoseValue)
    : NiBSplineTransformInterpolator(kPoseValue)
{
    for (unsigned int ui = 0; ui < 6; ++ui) {
        m_afCompScalars[ui] = FLT_MAX;
    }
}
}   // namespace f4m_141c38080

// @f4 0x141c38440
// NiBSplineCompTransformInterpolator::UsesCompressedControlPoints   nibsplinecomptransforminterpolator.cpp:177
namespace f4m_141c38450 {
class NiBSplineCompTransformInterpolator;

bool NiBSplineCompTransformInterpolator_UsesCompressedControlPoints(const NiBSplineCompTransformInterpolator*)
{
    return true;
}
}   // namespace f4m_141c38450

// @f4 0x141c38450
// CreateNS_NiBSplineCompTransformInterpolator::Create   nibsplinecomptransforminterpolator.cpp:203
namespace f4m_141c38460 {
void NiBSplineCompTransformInterpolator_CreateObject();

void CreateNS_NiBSplineCompTransformInterpolator_Create(void)
{
    NiBSplineCompTransformInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c38460

// @f4 0x141c38460
// NiBSplineCompTransformInterpolator::~NiBSplineCompTransformInterpolator
namespace f4m_141c38470 {
void NiBSplineInterpolator_dtor();

void NiBSplineCompTransformInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace f4m_141c38470

// @f4 0x141c38470
// NiBSplineTransformInterpolator::~NiBSplineTransformInterpolator
namespace f4m_141c38480 {
void NiBSplineInterpolator_dtor();

void NiBSplineTransformInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace f4m_141c38480

// @f4 0x141c38480
// NiBSplineCompTransformInterpolator::`scalar deleting destructor'
namespace f4m_141c38490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineCompTransformInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c38490

// @f4 0x141c384e0
// NiBSplineCompTransformInterpolator::GetRTTI   nibsplinecomptransforminterpolator.h:23
namespace f4m_141c384f0 {
struct NiRTTI;
extern const NiRTTI NiBSplineCompTransformInterpolator_ms_RTTI;

class NiBSplineCompTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompTransformInterpolator::GetRTTI() const
{
    return &NiBSplineCompTransformInterpolator_ms_RTTI;
}
}   // namespace f4m_141c384f0

// @f4 0x141c384f0
// NiBSplineCompTransformInterpolator::Update   nibsplinecomptransforminterpolator.h:50
namespace f4m_141c38500 {
void NiInterpolator_Update();

void NiBSplineCompTransformInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c38500

// @f4 0x141c38500
// NiBSplineCompTransformInterpolator::Update   nibsplinecomptransforminterpolator.h:52
namespace f4m_141c38510 {
void NiInterpolator_Update_2();

void NiBSplineCompTransformInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c38510

// @f4 0x141c38510
// NiBSplineCompTransformInterpolator::Update   nibsplinecomptransforminterpolator.h:51
namespace f4m_141c38520 {
void NiInterpolator_Update_3();

void NiBSplineCompTransformInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c38520

// @f4 0x141c38520
// NiBSplineCompTransformInterpolator::Update   nibsplinecomptransforminterpolator.h:53
namespace f4m_141c38530 {
void NiInterpolator_Update_4();

void NiBSplineCompTransformInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c38530

// @f4 0x141c38530
// NiBSplineCompTransformInterpolator::Update   nibsplinecomptransforminterpolator.h:49
namespace f4m_141c38540 {
void NiInterpolator_Update_5();

void NiBSplineCompTransformInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c38540

// @f4 0x142af1680
// `dynamic initializer for 'NiBSplineCompTransformInterpolator::ms_RTTI''   nibsplinecomptransforminterpolator.cpp:21
namespace f4m_142af1690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompTransformInterpolator_ms_RTTI;
extern TypeInfo NiBSplineTransformInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompTransformInterpolator type by name.  src: STRING "NiBSplineCompTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompTransformInterpolator_ms_RTTI, "NiBSplineCompTransformInterpolator", &NiBSplineTransformInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1690
