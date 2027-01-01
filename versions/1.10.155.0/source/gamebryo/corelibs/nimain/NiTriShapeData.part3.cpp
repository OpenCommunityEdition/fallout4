#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <string.h>
#include <new>
#include <intrin.h>
#include <stddef.h>

// @f4 0x141bd5f30
// NiTriShapeData::NiTriShapeData   nitrishapedata.cpp:34
namespace f4m_141bd5f40 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiPoint3> pkNormal,
                   TPtrAllocation<NiColorA> pkColor,
                   TPtrAllocation<NiPoint2> pkTexture,
                   DataFlags eNBTMethod,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd5f40
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiPoint3> pkNormal,
                               TPtrAllocation<NiColorA> pkColor,
                               TPtrAllocation<NiPoint2> pkTexture,
                               DataFlags eNBTMethod,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, eNBTMethod,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd5f40

// @f4 0x141bd5fc0
// NiTriShapeData::NiTriShapeData   nitrishapedata.cpp:47
namespace f4m_141bd5fd0 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiColorA> pkColor,
                   TPtrAllocation<NiPoint2> pkTexture,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd5fd0
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiColorA> pkColor,
                               TPtrAllocation<NiPoint2> pkTexture,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd5fd0

// @f4 0x141bd6050
// NiTriShapeData::NiTriShapeData   nitrishapedata.cpp:60
namespace f4m_141bd6060 {
class NiPoint3;
class NiPoint2;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T> class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(T* pkData) : m_pkData(pkData) {}
        T* m_pkData;
    };

    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
        NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets,
        NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);

    virtual ~NiTriBasedGeomData();

    unsigned char m_baseData[120];
};

// src: PC_PDB_2019 0x141bd6060
class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
    NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, 0, pkTexture,
          pkTexture.m_pkData != 0, eNBTMethod, (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd6060

// @f4 0x141bd60e0
// NiTriShapeData::NiTriShapeData   nitrishapedata.cpp:73
namespace f4m_141bd60f0 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiPoint2> pkTexture,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd60f0
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiPoint2> pkTexture,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, 0, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd60f0

// @f4 0x141bd63e0
// NiTriShapeData::GetTriangleIndices   nitrishapedata.cpp:169
namespace f4m_141bd63f0 {
struct NiTriShapeData {
    char unknown[0x88];
    const uint16_t* triangleIndices;

    void NiTriShapeData_GetTriangleIndices(uint16_t index, uint16_t& first, uint16_t& second, uint16_t& third) const;
};

void NiTriShapeData::NiTriShapeData_GetTriangleIndices(uint16_t index, uint16_t& first, uint16_t& second, uint16_t& third) const
{
    unsigned firstIndex = index * 3;
    const uint16_t* vertices = triangleIndices;
    unsigned secondIndex = firstIndex + 1;
    unsigned thirdIndex = secondIndex + 1;
    first = vertices[firstIndex];
    second = vertices[secondIndex];
    third = vertices[thirdIndex];
}
}   // namespace f4m_141bd63f0

// @f4 0x141bd6420
// NiTriShapeData::Replace   nitrishapedata.cpp:143
namespace f4m_141bd6430 {
void NiFree(void* pointer);

struct Object
{
    uint8_t unknown000[0x70];
    uint16_t unknown070;
    uint8_t unknown072[0xe];
    uint32_t unknown080;
    uint8_t unknown084[0x4];
    void* unknown088;
};

void NiTriShapeData_Replace(Object* object, uint32_t value, void* pointer)
{
    void* previous = (void*)_InterlockedExchange64((int64_t*)&object->unknown088, (int64_t)pointer);
    if (pointer != previous && previous != NULL)
        NiFree(previous);
    object->unknown070 = value;
    object->unknown080 = value * 3;
}
}   // namespace f4m_141bd6430

// @f4 0x142af0160
// `dynamic initializer for 'NiTriShapeData::ms_RTTI''   nitrishapedata.cpp:22
namespace f4m_142af0170 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriShapeData_ms_RTTI;
extern TypeInfo NiTriBasedGeomData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShapeData type by name.  src: STRING "NiTriShapeData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriShapeData_ms_RTTI, "NiTriShapeData", &NiTriBasedGeomData_ms_RTTI);
}
}   // namespace f4m_142af0170
