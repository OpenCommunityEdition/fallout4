#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c4c5e0
// NiBezRotKey::RegisterLoader   nibezrotkey.cpp:20
namespace f4m_141c4c5f0 {
extern uint8_t bRegistered;
extern unsigned char NiBezRotKey_CreateFromStream[];
extern uint64_t DAT_145c0aad0;
extern unsigned char NiBezRotKey_SaveToStream[];
extern uint8_t DAT_145c0b7ee;
extern uint64_t DAT_145c0b610;
extern unsigned char NiBezRotKey_Copy[];
extern uint64_t DAT_145c0abf0;
extern uint64_t DAT_145c0b190;
extern unsigned char NiBezRotKey_CreateArray[];
extern uint64_t DAT_145c0ae30;
extern uint64_t DAT_145c0b2b0;
extern unsigned char NiBezRotKey_DeleteArray[];
extern uint64_t DAT_145c0af50;
extern uint64_t DAT_145c0b3d0;
extern unsigned char NiBezRotKey_Interpolate[];
extern uint64_t DAT_145c0ad10;
extern unsigned char NiBezRotKey_Equal[];
extern uint64_t DAT_145c0b070;
extern unsigned char NiBezRotKey_FillDerivedVals[];
extern uint64_t DAT_145c0b730;
extern unsigned char NiBezRotKey_Insert[];
extern uint64_t DAT_145c0b4f0;

uint32_t NiBezRotKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered = 1;
    DAT_145c0aad0 = reinterpret_cast<uintptr_t>(NiBezRotKey_CreateFromStream);
    DAT_145c0b7ee = 0x24;
    DAT_145c0b610 = reinterpret_cast<uintptr_t>(NiBezRotKey_SaveToStream);
    DAT_145c0abf0 = static_cast<uint64_t>(0);
    DAT_145c0b190 = reinterpret_cast<uintptr_t>(NiBezRotKey_Copy);
    DAT_145c0ae30 = static_cast<uint64_t>(0);
    DAT_145c0b2b0 = reinterpret_cast<uintptr_t>(NiBezRotKey_CreateArray);
    DAT_145c0af50 = static_cast<uint64_t>(0);
    DAT_145c0b3d0 = reinterpret_cast<uintptr_t>(NiBezRotKey_DeleteArray);
    DAT_145c0ad10 = reinterpret_cast<uintptr_t>(NiBezRotKey_Interpolate);
    DAT_145c0b070 = reinterpret_cast<uintptr_t>(NiBezRotKey_Equal);
    DAT_145c0b730 = reinterpret_cast<uintptr_t>(NiBezRotKey_FillDerivedVals);
    DAT_145c0b4f0 = reinterpret_cast<uintptr_t>(NiBezRotKey_Insert);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c4c5f0

// @f4 0x141c4c6a0
// NiBezRotKey::RegisterSupportedFunctions   nibezrotkey.cpp:25
namespace f4m_141c4c6b0 {
void NiBezRotKey_Interpolate_2(); void NiBezRotKey_Equal_2(); void NiBezRotKey_FillDerivedVals_2(); void NiBezRotKey_Insert_2();
extern void* NiAnimationKey_ms_interps[6][6]; extern void* NiAnimationKey_ms_curves[6][6]; extern void* NiAnimationKey_ms_equals[6][6]; extern void* NiAnimationKey_ms_interpd1s[6][6]; extern void* NiAnimationKey_ms_fillderived[6][6]; extern void* NiAnimationKey_ms_interpd2s[6][6]; extern void* NiAnimationKey_ms_inserts[6][6];
void RegisterHandlerTable_141c4c6b0(int i, int j) { NiAnimationKey_ms_interps[i][j] = (void*)&NiBezRotKey_Interpolate_2; NiAnimationKey_ms_curves[i][j] = 0; NiAnimationKey_ms_equals[i][j] = (void*)&NiBezRotKey_Equal_2; NiAnimationKey_ms_interpd1s[i][j] = 0; NiAnimationKey_ms_fillderived[i][j] = (void*)&NiBezRotKey_FillDerivedVals_2; NiAnimationKey_ms_interpd2s[i][j] = 0; NiAnimationKey_ms_inserts[i][j] = (void*)&NiBezRotKey_Insert_2; }
}   // namespace f4m_141c4c6b0

// @f4 0x141c4c830
// NiBezRotKey::SaveToStream   nibezrotkey.cpp:170
namespace f4m_141c4c840 {
struct Entry36_141c4c840
{
    uint8_t unk00[0x24];
};

void NiRotKey_SaveBinary(void* target, Entry36_141c4c840* entry);

void NiBezRotKey_SaveToStream_2(void* target, Entry36_141c4c840* entries, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Entry36_141c4c840* current = entries;
    do
    {
        NiRotKey_SaveBinary(target, current);
        current = (Entry36_141c4c840*)((uint8_t*)current + 0x24);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141c4c840

// @f4 0x141c4c890
// NiBezRotKey::Copy   nibezrotkey.cpp:49
namespace f4m_141c4c8a0 {
// Same code as 0x1402a2c30 (matched). Original name unknown.
struct S_141c4c8a0 { uint32_t f0,f1,f2,f3,f4,f5,f6,f7,f8; };
void NiBezRotKey_Copy_2(S_141c4c8a0* self, S_141c4c8a0* src)
{
    self->f0 = src->f0; self->f1 = src->f1; self->f2 = src->f2;
    self->f3 = src->f3; self->f4 = src->f4; self->f5 = src->f5;
    self->f6 = src->f6; self->f7 = src->f7; self->f8 = src->f8;
}
}   // namespace f4m_141c4c8a0

// @f4 0x141c4c9a0
// NiBezRotKey::DeleteArray   nibezrotkey.cpp:64
namespace f4m_141c4c9b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiBezRotKey_DeleteArray_2(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4c9b0

// @f4 0x141c4cc40
// NiBezRotKey::Interpolate   nibezrotkey.cpp:71
namespace f4m_141c4cc50 {
struct Arg2;
struct Arg1;

struct Member4_Arg2
{
	char data[0x10];
};

struct Member14_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x4];
	Member4_Arg2 k4;
	Member14_Arg2 k14;
};

struct Member4_Arg1
{
	char data[0x10];
};

struct Member14_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
	Member14_Arg1 k14;
};

void NiQuaternion_Squad(unsigned __int64, float, void*, void*, void*, void*);

void NiBezRotKey_Interpolate_2(float afArg0, Arg1* apArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	NiQuaternion_Squad(auiArg3, afArg0, &apArg1->k4, &apArg1->k14, &apArg2->k14, &apArg2->k4);
}
}   // namespace f4m_141c4cc50

// @f4 0x141c4cd00
// NiBezRotKey::FillDerivedVals   nibezrotkey.cpp:80
namespace f4m_141c4cd10 {
// src: PC_PDB_2019 0x141ba8f50
class NiQuaternion {
public:
    static NiQuaternion Intermediate(const NiQuaternion& q0, const NiQuaternion& q1, const NiQuaternion& q2);  // src: PC_PDB_2019 0x141ba8f50

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 NiAnimationKey
class NiAnimationKey {
public:
    float m_fTime;
};

// src: PC_PDB_2019 0x141c2de90
class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;

protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);  // src: PC_PDB_2019 0x141c2de90
};

// src: PC_PDB_2019 NiBezRotKey
class NiBezRotKey : public NiRotKey {
public:
    NiQuaternion m_IntQuat;

    void SetIntQuat(const NiQuaternion& kQuat) { m_IntQuat = kQuat; }  // src: PC_PDB_2019 NiBezRotKey

protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);  // src: PC_PDB_2019 0x141c4cd10
};

// src: PC_PDB_2019 0x141c4cd10
void NiBezRotKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys < 2) {
        return;
    }

    NiRotKey::FillDerivedVals(pkKeys, uiNumKeys, ucSize);

    NiBezRotKey* pkBezKeys = static_cast<NiBezRotKey*>(pkKeys);
    pkBezKeys[0].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[0].m_quat, pkBezKeys[0].m_quat, pkBezKeys[1].m_quat));

    unsigned int uiLast = uiNumKeys - 1;
    for (unsigned int i = 1; i < uiLast; ++i) {
        pkBezKeys[i].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[i - 1].m_quat, pkBezKeys[i].m_quat, pkBezKeys[i + 1].m_quat));
    }

    pkBezKeys[uiLast].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[uiNumKeys - 2].m_quat, pkBezKeys[uiLast].m_quat, pkBezKeys[uiLast].m_quat));
}
}   // namespace f4m_141c4cd10

// @f4 0x141c4ce30
// NiBezRotKey::NiBezRotKey   nibezrotkey.inl:17
namespace f4m_141c4ce40 {
void NiQuaternion_ctor(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* NiBezRotKey_ctor(Object* object)
{
    object->unknown000 = -1.0f;
    NiQuaternion_ctor(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c4ce40

// @f4 0x141c4ce60
// NiBezRotKeyautoloader::NiBezRotKeyautoloader   nibezrotkey.cpp:20
namespace f4m_141c4ce70 {
extern uint32_t NiBezRotKeyautoloaderresult;

struct Object_141c4ce70
{
    Object_141c4ce70* NiBezRotKeyautoloader_ctor();
    uint32_t          NiBezRotKey_RegisterLoader(); // registers the object
};

// Constructor: registers the object and records its id.
Object_141c4ce70* Object_141c4ce70::NiBezRotKeyautoloader_ctor()
{
    NiBezRotKeyautoloaderresult = NiBezRotKey_RegisterLoader();
    return this;
}
}   // namespace f4m_141c4ce70

// @f4 0x141c4ce90
// NiBezRotKey::`vector deleting destructor'
namespace f4m_141c4cea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBezRotKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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
}   // namespace f4m_141c4cea0

// @f4 0x142af1fa0
// `dynamic initializer for 'theNiBezRotKeyautoloader''   nibezrotkey.cpp:20
namespace f4m_142af1fb0 {
extern uint32_t NiBezRotKeyautoloaderresult;
uint32_t NiBezRotKey_RegisterLoader();

void init_theNiBezRotKeyautoloader()
{
    NiBezRotKeyautoloaderresult = NiBezRotKey_RegisterLoader();
}
}   // namespace f4m_142af1fb0
