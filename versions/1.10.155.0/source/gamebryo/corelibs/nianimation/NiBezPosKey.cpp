#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c4b560
// NiBezPosKey::RegisterLoader   nibezposkey.cpp:21
namespace f4m_141c4b570 {
typedef void (*ObjectCallback)();
void NiBezPosKey_CreateFromStream();
void NiBezPosKey_SaveToStream();
void NiBezPosKey_Copy();
void NiBezPosKey_CreateArray();
void NiBezPosKey_DeleteArray();
void NiBezPosKey_ComputeMaxCurvature();
void NiBezPosKey_Interpolate();
void NiBezPosKey_InterpolateD1();
void NiBezPosKey_InterpolateD2();
void NiBezPosKey_Equal();
void NiBezPosKey_FillDerivedVals();
void NiBezPosKey_Insert();

extern bool bRegistered;
extern uint8_t DAT_145c0b7e8;
extern ObjectCallback DAT_145c0aaa0;
extern ObjectCallback DAT_145c0b5e0;
extern ObjectCallback DAT_145c0b160;
extern ObjectCallback DAT_145c0b280;
extern ObjectCallback DAT_145c0b3a0;
extern ObjectCallback DAT_145c0abc0;
extern ObjectCallback DAT_145c0ace0;
extern ObjectCallback DAT_145c0ae00;
extern ObjectCallback DAT_145c0af20;
extern ObjectCallback DAT_145c0b040;
extern ObjectCallback DAT_145c0b700;
extern ObjectCallback DAT_145c0b4c0;

int NiBezPosKey_RegisterLoader()
{
    if (bRegistered)
        return 0;

    bRegistered = true;
    DAT_145c0b7e8 = 0x40;
    DAT_145c0aaa0 = NiBezPosKey_CreateFromStream;
    DAT_145c0b5e0 = NiBezPosKey_SaveToStream;
    DAT_145c0b160 = NiBezPosKey_Copy;
    DAT_145c0b280 = NiBezPosKey_CreateArray;
    DAT_145c0b3a0 = NiBezPosKey_DeleteArray;
    DAT_145c0abc0 = NiBezPosKey_ComputeMaxCurvature;
    DAT_145c0ace0 = NiBezPosKey_Interpolate;
    DAT_145c0ae00 = NiBezPosKey_InterpolateD1;
    DAT_145c0af20 = NiBezPosKey_InterpolateD2;
    DAT_145c0b040 = NiBezPosKey_Equal;
    DAT_145c0b700 = NiBezPosKey_FillDerivedVals;
    DAT_145c0b4c0 = NiBezPosKey_Insert;
    return 1;
}
}   // namespace f4m_141c4b570

// @f4 0x141c4b630
// NiBezPosKey::RegisterSupportedFunctions   nibezposkey.cpp:26
namespace f4m_141c4b640 {
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_interps[];
extern char NiBezPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiBezPosKey_ComputeMaxCurvature();
void NiBezPosKey_InterpolateD1();
void NiBezPosKey_InterpolateD2();
void NiBezPosKey_Equal();
void NiBezPosKey_FillDerivedVals();
void NiBezPosKey_Insert();

void NiBezPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_ComputeMaxCurvature;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiBezPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_FillDerivedVals;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_Insert;
}
}   // namespace f4m_141c4b640

// @f4 0x141c4b7c0
// NiBezPosKey::LoadBinary   nibezposkey.cpp:254
namespace f4m_141c4b7d0 {
struct Object;

struct Member10_Object
{
	char data[0xc];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member1c_Object k1c;
};

void NiPosKey_LoadBinary();
void NiPoint3_LoadBinary(void*, unsigned __int64);

void NiBezPosKey_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiPosKey_LoadBinary();
	NiPoint3_LoadBinary(&apThis->k10, auiArg1);
	NiPoint3_LoadBinary(&apThis->k1c, auiArg1);
}
}   // namespace f4m_141c4b7d0

// @f4 0x141c4b800
// NiBezPosKey::SaveToStream   nibezposkey.cpp:263
namespace f4m_141c4b810 {
class NiStream;

// One 0x40-byte record of the streamed array; only the fields this function touches.
struct StreamedRecord {
    uint8_t header[0x10];
    NiPoint3 first;
    NiPoint3 second;
    uint8_t tail[0x18];
};

void NiPosKey_SaveBinary(NiStream* stream, StreamedRecord* record);
void NiPoint3_SaveBinary(NiPoint3* point, NiStream* stream);

// src: reasoned name (streams each record's header and two points through the NiStream)
void StreamRecordArray(NiStream* stream, StreamedRecord* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        NiPosKey_SaveBinary(stream, &records[i]);
        NiPoint3_SaveBinary(&records[i].first, stream);
        NiPoint3_SaveBinary(&records[i].second, stream);
    }
}
}   // namespace f4m_141c4b810

// @f4 0x141c4b870
// NiBezPosKey::SaveBinary   nibezposkey.cpp:273
namespace f4m_141c4b880 {
struct Arg1;

struct Member10_Arg1
{
	char data[0xc];
};

struct Member1c_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	Member1c_Arg1 k1c;
};

void NiPosKey_SaveBinary();
void NiPoint3_SaveBinary(void*, unsigned __int64);

void NiBezPosKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiPosKey_SaveBinary();
	NiPoint3_SaveBinary(&apArg1->k10, auiArg0);
	NiPoint3_SaveBinary(&apArg1->k1c, auiArg0);
}
}   // namespace f4m_141c4b880

// @f4 0x141c4b8b0
// NiBezPosKey::Copy   nibezposkey.cpp:51
namespace f4m_141c4b8c0 {
class NiAnimationKey;
struct BezierPositionKeyData
{
    BezierPositionKeyData& operator=(const BezierPositionKeyData& other)
    {
        time = other.time;
        positionX = other.positionX;
        positionY = other.positionY;
        positionZ = other.positionZ;
        inTangentX = other.inTangentX;
        inTangentY = other.inTangentY;
        inTangentZ = other.inTangentZ;
        firstCoefficientX = other.firstCoefficientX;
        firstCoefficientY = other.firstCoefficientY;
        firstCoefficientZ = other.firstCoefficientZ;
        secondCoefficientX = other.secondCoefficientX;
        secondCoefficientY = other.secondCoefficientY;
        secondCoefficientZ = other.secondCoefficientZ;
        thirdCoefficientX = other.thirdCoefficientX;
        thirdCoefficientY = other.thirdCoefficientY;
        thirdCoefficientZ = other.thirdCoefficientZ;
        return *this;
    }

    float time;     // 0x00
    float positionX;     // 0x04
    float positionY;     // 0x08
    float positionZ;     // 0x0c
    float inTangentX;     // 0x10
    float inTangentY;     // 0x14
    float inTangentZ;     // 0x18
    float firstCoefficientX;     // 0x1c
    float firstCoefficientY;     // 0x20
    float firstCoefficientZ;     // 0x24
    float secondCoefficientX;     // 0x28
    float secondCoefficientY;     // 0x2c
    float secondCoefficientZ;     // 0x30
    float thirdCoefficientX;     // 0x34
    float thirdCoefficientY;     // 0x38
    float thirdCoefficientZ;     // 0x3c
};

// Copy function in the table of the animation keys: assigns one cubic position key to another.
void NiBezPosKey_Copy_2(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<BezierPositionKeyData*>(target) = *reinterpret_cast<const BezierPositionKeyData*>(source);
}
}   // namespace f4m_141c4b8c0

// @f4 0x141c4b9c0
// NiBezPosKey::DeleteArray   nibezposkey.cpp:69
namespace f4m_141c4b9d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiBezPosKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c4b9d0

// @f4 0x141c4c1b0
// NiBezPosKey::InterpolateD1   nibezposkey.cpp:86
namespace f4m_141c4c1c0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
    static void InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c1c0
void NiBezPosKey::InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiBezPosKey* pBez0 = (NiBezPosKey*)pKey0;
    *(NiPoint3*)pResult = (pBez0->m_A * 2.0f + pBez0->m_B * (3.0f * fTime)) * fTime + pBez0->m_OutTan;
}
}   // namespace f4m_141c4c1c0

// @f4 0x141c4c250
// NiBezPosKey::InterpolateD2   nibezposkey.cpp:96
namespace f4m_141c4c260 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
    static void InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c260
void NiBezPosKey::InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiBezPosKey* pBez0 = (NiBezPosKey*)pKey0;
    *(NiPoint3*)pResult = pBez0->m_A * 2.0f + pBez0->m_B * (6.0f * fTime);
}
}   // namespace f4m_141c4c260

// @f4 0x141c4c360
// NiBezPosKey::FillDerivedVals   nibezposkey.cpp:105
namespace f4m_141c4c370 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
public:
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c370
void NiBezPosKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char)
{
    NiBezPosKey* pkBezKeys = (NiBezPosKey*)pkKeys;
    for (unsigned int i = 0; i < uiNumKeys - 1; i++) {
        NiBezPosKey* pkBez0 = &pkBezKeys[i];
        NiBezPosKey* pkBez1 = &pkBezKeys[i + 1];
        pkBez0->m_A = (pkBez1->m_Pos - pkBez0->m_Pos) * 3.0f - (pkBez0->m_OutTan * 2.0f + pkBez1->m_InTan);
        pkBez0->m_B = pkBez0->m_OutTan + pkBez1->m_InTan - (pkBez1->m_Pos - pkBez0->m_Pos) * 2.0f;
    }
}
}   // namespace f4m_141c4c370

// @f4 0x141c4c490
// NiBezPosKeyautoloader::NiBezPosKeyautoloader   nibezposkey.cpp:21
namespace f4m_141c4c4a0 {
extern int NiBezPosKeyautoloaderresult;
int NiBezPosKey_RegisterLoader(void*);

void* NiBezPosKeyautoloader_ctor(void* apArg1)
{
    NiBezPosKeyautoloaderresult = NiBezPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4c4a0

// @f4 0x141c4c4e0
// NiBezPosKey::`vector deleting destructor'
namespace f4m_141c4c4f0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* initState);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

struct HeapObject
{
    int unk00;

    void* NiBezPosKey_vector_deleting_destructor(unsigned int flags);
};

// Frees the object (or the array block that starts 4 bytes before it) on the game heap and returns the block.
void* HeapObject::NiBezPosKey_vector_deleting_destructor(unsigned int flags)
{
    if (flags & 2)
    {
        void* block = reinterpret_cast<char*>(this) - 4;
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        }
        return block;
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141c4c4f0

// @f4 0x142af1f30
// `dynamic initializer for 'theNiBezPosKeyautoloader''   nibezposkey.cpp:21
namespace f4m_142af1f40 {
extern uint32_t NiBezPosKeyautoloaderresult;
uint32_t NiBezPosKey_RegisterLoader();

void init_theNiBezPosKeyautoloader()
{
    NiBezPosKeyautoloaderresult = NiBezPosKey_RegisterLoader();
}
}   // namespace f4m_142af1f40
