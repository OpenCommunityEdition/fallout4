#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"

// @f4 0x141c638a0
// NiPSysData::CopyMembers   nipsysdata.cpp:136
namespace f4m_141c638b0 {
// src: PC_PDB_2019 0x141c638b0

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    void Deallocate(void* data, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


class NiCloningProcess;
void* NiMalloc(size_t bytes);
void NiFree(void* data);

class NiMemObject
{
public:
    static void* operator new[](size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void operator delete[](void* data) { MemoryManager::GetSingleton()->Deallocate(data, false); }
};

class NiPoint3 : public NiMemObject
{
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    float x, y, z;
};

class NiQuaternion : public NiMemObject
{
public:
    NiQuaternion() {}
    float w, x, y, z;
};

class NiColorA
{
public:
    float r, g, b, a;
};

struct NiBound
{
    NiPoint3 center;
    union { float radius; int radiusBits; };
    void Set(const NiPoint3& position, float extent)
    {
        center = position;
        radius = extent;
    }
};

class NiParticleInfo : public NiMemObject
{
public:
    NiParticleInfo();
private:
    unsigned char particleState[32];
};
class NiObject
{
public:
    void CopyMembers(NiObject*, NiCloningProcess&);
private:
    unsigned char baseState[16];
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

class NiParticlesData : public NiObject
{
public:
    void ReplaceRotations(NiQuaternion*);
    void NiParticlesData_ReplaceSizes(float* values); // ReplaceSizes for the array at 0x50
    void NiParticlesData_ReplaceRadii(float* values); // ReplaceSizes for the array at 0x48
    void ReplaceRotationAngles(float*);
    void ReplaceRotationAxes(NiPoint3*);
    void ReplaceTextureIndices(unsigned char*);
    void ReplaceSubTextureOffsets(NiColorA*, unsigned int);

protected:
    unsigned short initialCount, vertexCount, activeCount;
    unsigned char beforeBound[10];
    NiBound bound;
    NiQuaternion* rotations;
    NiPoint3* vertices;
    NiColorA* colors;
    float* sizes;
    float* radii;
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiColorA* subTextureOffsets;
    unsigned char* textureIndices;
    unsigned int subTextureCount;
    float textureAspectRatio;
    float aspectParameters[3];
    NiTFlags<unsigned short, NiParticlesData> flags;
};

class __declspec(align(16)) NiPSysData : public NiParticlesData
{
public:
    void CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning);
private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

static_assert(sizeof(NiPSysData) == 176, "NiPSysData size");

void NiPSysData::CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->vertexCount = vertexCount;
    pkDest->activeCount = activeCount;
    pkDest->vertices = static_cast<NiPoint3*>(NiMalloc(vertexCount * sizeof(NiPoint3)));
    memset(pkDest->vertices, 0, vertexCount * sizeof(NiPoint3));
    if (colors)
        pkDest->colors = static_cast<NiColorA*>(NiMalloc(vertexCount * sizeof(NiColorA)));

    NiQuaternion* newRotations = 0;
    if (rotations)
    {
        newRotations = new NiQuaternion[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiQuaternion);
        memcpy_s(newRotations, bytes, rotations, bytes);
    }
    pkDest->ReplaceRotations(newRotations);

    float* newRadii = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
    unsigned int floatBytes = vertexCount * sizeof(float);
    memcpy_s(newRadii, floatBytes, radii, floatBytes);
    pkDest->NiParticlesData_ReplaceSizes(newRadii);

    float* newSizes = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
    memcpy_s(newSizes, floatBytes, sizes, floatBytes);
    pkDest->NiParticlesData_ReplaceRadii(newSizes);
    pkDest->activeCount = activeCount;

    if (rotationAngles)
    {
        float* angles = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
        memcpy_s(angles, floatBytes, rotationAngles, floatBytes);
        pkDest->ReplaceRotationAngles(angles);
    }
    if (rotationAxes)
    {
        NiPoint3* axes = new NiPoint3[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiPoint3);
        memcpy_s(axes, bytes, rotationAxes, bytes);
        pkDest->ReplaceRotationAxes(axes);
    }
    if (textureIndices)
    {
        unsigned char* indices = static_cast<unsigned char*>(NiMalloc(vertexCount));
        unsigned int bytes = vertexCount;
        memcpy_s(indices, bytes, textureIndices, bytes);
        pkDest->ReplaceTextureIndices(indices);
    }
    if (subTextureOffsets)
    {
        NiColorA* offsets = static_cast<NiColorA*>(NiMalloc(subTextureCount * sizeof(NiColorA)));
        unsigned int bytes = subTextureCount * sizeof(NiColorA);
        memcpy_s(offsets, bytes, subTextureOffsets, bytes);
        pkDest->ReplaceSubTextureOffsets(offsets, subTextureCount);
    }
    pkDest->textureAspectRatio = textureAspectRatio;
    pkDest->flags.Set(0, flags.Get(0));
    pkDest->flags.Set(1, flags.Get(1));
    pkDest->flags.Set(8, flags.Get(8));
    pkDest->aspectParameters[0] = aspectParameters[0];
    pkDest->aspectParameters[1] = aspectParameters[1];
    pkDest->aspectParameters[2] = aspectParameters[2];

    NiParticleInfo* info = 0;
    if (m_pkParticleInfo)
    {
        info = new NiParticleInfo[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiParticleInfo);
        memcpy_s(info, bytes, m_pkParticleInfo, bytes);
    }
    delete[] pkDest->m_pkParticleInfo;
    pkDest->m_pkParticleInfo = info;

    float* speeds = 0;
    if (m_pfRotationSpeeds)
    {
        speeds = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
        unsigned int bytes = vertexCount * sizeof(float);
        memcpy_s(speeds, bytes, m_pfRotationSpeeds, bytes);
    }
    NiFree(pkDest->m_pfRotationSpeeds);
    pkDest->m_pfRotationSpeeds = speeds;
    pkDest->m_usNumAddedParticles = m_usNumAddedParticles;
    pkDest->m_usAddedParticlesBase = m_usAddedParticlesBase;
    pkDest->bound.Set(bound.center, bound.radius);
}
}   // namespace f4m_141c638b0
