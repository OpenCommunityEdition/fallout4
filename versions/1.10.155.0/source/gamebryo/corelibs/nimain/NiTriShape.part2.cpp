#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141bc9f40
// NiTriShape::NiTriShape   nitrishape.cpp:41
namespace f4m_141bc9f50 {
// src: PC_PDB_2019 0x141bc9f50
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiPoint3;
class NiColorA;
class NiPoint2;

class NiGeometryData
{
public:
    template <class T> class TConstPtrAllocation
    {
    public:
        T* m_pPtr;
    };
    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
};

class NiTriShapeData
{
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        unsigned int uiTriangles, unsigned short* pusTriList);
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    char data[0x90];
};

void NiTriBasedGeom_ctor(void* apThis, NiTriShapeData* apData); // NiTriBasedGeom::NiTriBasedGeom

class __declspec(novtable) NiTriBasedGeom
{
public:
    NiTriBasedGeom(NiTriShapeData* apData) { NiTriBasedGeom_ctor(this, apData); }
    virtual ~NiTriBasedGeom();
    char pad08[0x148];
};

class NiTriShape : public NiTriBasedGeom
{
public:
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        unsigned short usTriangles, unsigned short* pusTriList);
    virtual ~NiTriShape();
};

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
    unsigned short usTriangles, unsigned short* pusTriList)
    : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkColor, pkTexture, usTriangles, pusTriList))
{
}
}   // namespace f4m_141bc9f50

// @f4 0x141bca2d0
// NiTriShape::NiTriShape   nitrishape.cpp:87
namespace f4m_141bca2e0 {
// src: PC_PDB_2019 0x141bca2e0
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(char* manager, int32_t* state);

struct NiPoint3;

struct NiGeometryData
{
    enum DataFlags { NBT_METHOD_NONE = 0 };
    template <class T> struct TPtrAllocation { T* pointer; };
};

namespace NiTriShapeData_ctor
{
struct NiTriShapeData
{
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                   NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
                   unsigned int uiTriangles, unsigned short* pusTriList);
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    void operator delete(void*) {}

    void* vtable;
    uint8_t geometryState[0x90 - 8];
};
}
using NiTriShapeData_ctor::NiTriShapeData;

namespace NiTriBasedGeom_ctor
{
struct NiTriBasedGeom
{
    NiTriBasedGeom(NiTriShapeData* pkModelData);
    virtual ~NiTriBasedGeom();
};
}
using NiTriBasedGeom_ctor::NiTriBasedGeom;

struct NiTriShape : NiTriBasedGeom
{
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
               unsigned short usTriangles, unsigned short* pusTriList);
    virtual ~NiTriShape();
};

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
                       unsigned short usTriangles, unsigned short* pusTriList)
    : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal, eNBTMethod, usTriangles, pusTriList))
{
}
}   // namespace f4m_141bca2e0
