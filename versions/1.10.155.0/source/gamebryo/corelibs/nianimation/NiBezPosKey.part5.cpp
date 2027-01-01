#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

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
