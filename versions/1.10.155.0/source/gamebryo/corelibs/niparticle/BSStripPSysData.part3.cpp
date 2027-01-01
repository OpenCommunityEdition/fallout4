#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <float.h>

// @f4 0x141c7d060
// BSStripPSysData::CreateClone   bsstrippsysdata.cpp:148
namespace f4m_141c7d070 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticle = 0x3e
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiPSysData : public NiObject
{
protected:
    __declspec(nothrow) NiPSysData();

    unsigned char m_padding[0xb0 - 0x10];
};

class BSStripPSysData : public NiPSysData
{
public:
    __declspec(nothrow) BSStripPSysData()
        : pStripList(nullptr), fStartCapSize(0), fEndCapSize(0), fPointAge(0), usMaxPointCount(0), bDoZPrePass(false) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSStripPSysData* clone, NiCloningProcess& kCloning);

private:
    struct StripData;
    StripData* pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
    unsigned char m_padding[9];
};

// src: PC_PDB_2019 0x141c7d070
NiObject* BSStripPSysData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    BSStripPSysData* clone = new BSStripPSysData;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141c7d070

// @f4 0x141c7d5f0
// BSStripPSysData::BSStripPSysData   bsstrippsysdata.cpp:65
namespace f4m_141c7d600 {
void* NiMalloc(size_t size);

class NiPSysData {
public:
    NiPSysData(unsigned short maxParticles, bool hasColors, bool hasRotationSpeeds);
    virtual ~NiPSysData();

private:
    unsigned char particleSystemData[0xa8];
};

class BSStripPSysData : public NiPSysData {
public:
    BSStripPSysData(unsigned short maxParticles, bool hasColors, unsigned short maxSegments,
                   float pointLifetime, float pointInterval, bool connectParticles);
    virtual ~BSStripPSysData();

private:
    struct StripPoint {
        unsigned char data[0xb8];
    };

    struct Strip {
        StripPoint* points;
        int firstPoint;
        int pointCount;
        int capacity;
        int lastPoint;
        int previousPointCount;
        float lastPointTime;
        float updateTime;
    };

    Strip* strips;
    float pointLifetime;
    float pointInterval;
    float elapsedTime;
    unsigned short pointsPerStrip;
    bool connectParticles;
};

// src: PC_PDB_2019 0x141c7d600
BSStripPSysData::BSStripPSysData(unsigned short maxParticles, bool hasColors, unsigned short maxSegments,
                               float pointLifetime, float pointInterval, bool connectParticles)
    : NiPSysData(maxParticles, hasColors, false), pointLifetime(pointLifetime), pointInterval(pointInterval),
      elapsedTime(0.0f), pointsPerStrip(maxSegments + 1), connectParticles(connectParticles)
{
    strips = static_cast<Strip*>(NiMalloc(maxParticles * sizeof(Strip)));
    for (unsigned short index = 0; index < maxParticles; ++index) {
        strips[index].points = static_cast<StripPoint*>(NiMalloc(pointsPerStrip * sizeof(StripPoint)));
        strips[index].firstPoint = 0;
        strips[index].pointCount = 0;
        strips[index].capacity = pointsPerStrip;
        strips[index].lastPointTime = -FLT_MAX;
        strips[index].lastPoint = -1;
        strips[index].previousPointCount = 0;
        strips[index].updateTime = 0.0f;
    }
}
}   // namespace f4m_141c7d600
