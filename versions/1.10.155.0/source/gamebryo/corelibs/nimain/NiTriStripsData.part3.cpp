#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141bd6590
// NiTriStripsData::LoadBinary   nitristripsdata.cpp:254
namespace f4m_141bd65a0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiStream;
class NiTriBasedGeomData;
extern void NiTriBasedGeomData_LoadBinary(NiTriBasedGeomData *self, class NiStream & kStream);
extern void * NiMalloc_f(unsigned __int64 stSizeInBytes);
template<class T>
inline void NiStreamLoadBinary(NiStream& stream, T* values, unsigned count) {
    stream.m_pkIstr->Read(values, count * sizeof(T));
}
class NiObjectGroup {
    char allocationState[0x10];
    char* next;
    unsigned allocations;
public:
    void* Allocate(unsigned bytes) {
        char* start = next;
        next += bytes;
        ++allocations;
        return start;
    }
};
class NiTriBasedGeomData {
protected:
    struct Methods {
        void (*geometryMethods[37])();
        NiObjectGroup* (*GetGroup)(NiTriBasedGeomData*);
    } *methods;
    char geometryState[0x68];
    unsigned short m_usTriangles;
    char triangleState[14];
    NiObjectGroup* GetGroup() { return methods->GetGroup(this); }
};
class NiTriStripsData : public NiTriBasedGeomData {
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
public:
    void LoadBinary(NiStream&);
};

// src: PC_PDB_2019 0x141bd65a0
void NiTriStripsData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData_LoadBinary(this, kStream);
    kStream.Read(m_usStrips);
    if (m_usStrips > 0) {
        if (GetGroup()) {
            unsigned bytes = m_usStrips * sizeof(unsigned short);
            m_pusStripLengths = static_cast<unsigned short*>(GetGroup()->Allocate(bytes));
        } else
            m_pusStripLengths = static_cast<unsigned short*>(NiMalloc_f(m_usStrips * sizeof(unsigned short)));
        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);
        bool bHasList;
        kStream.Read(bHasList);
        if (bHasList) {
            unsigned count = static_cast<unsigned short>(m_usTriangles + 2 * m_usStrips);
            if (GetGroup())
                m_pusStripLists = static_cast<unsigned short*>(GetGroup()->Allocate(count * sizeof(unsigned short)));
            else
                m_pusStripLists = static_cast<unsigned short*>(NiMalloc_f(count * sizeof(unsigned short)));
            kStream.m_pkIstr->Read(m_pusStripLists, count * sizeof(unsigned short));
        }
    }
}
}   // namespace f4m_141bd65a0

// @f4 0x141bd6730
// NiTriStripsData::SaveBinary   nitristripsdata.cpp:309
namespace f4m_141bd6740 {
class NiBinaryStream {
    size_t absoluteCurrentPos;

public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    void Write(const void* buffer, size_t size)
    {
        absoluteCurrentPos += DoWrite(buffer, size);
    }

protected:
    virtual size_t DoRead(void* buffer, size_t size) = 0;
    virtual size_t DoWrite(const void* buffer, size_t size) = 0;
};

class NiStream {
    unsigned char objectStreamState[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;

public:
    template <class T> void Save(const T* elements, unsigned count = 1)
    {
        output->Write(elements, count * static_cast<unsigned>(sizeof(T)));
    }
};

class NiGeometryData {
public:
    virtual void SaveBinary(NiStream& stream);

private:
    unsigned char geometryState[0x68];
};

class NiTriBasedGeomData : public NiGeometryData {
public:
    void SaveBinary(NiStream& stream) override;

protected:
    unsigned short triangleCount;

private:
    unsigned char triangleState[0xe];
};

class NiTriStripsData : public NiTriBasedGeomData {
public:
    void SaveBinary(NiStream& stream) override;

private:
    unsigned short stripCount;
    unsigned short* stripLengths;
    unsigned short* stripIndices;
};

// src: PC_PDB_2019 0x141bd6740
void NiTriStripsData::SaveBinary(NiStream& stream)
{
    NiTriBasedGeomData::SaveBinary(stream);
    stream.Save(&stripCount);
    if (stripCount) {
        stream.Save(stripLengths, stripCount);
        bool hasIndices = stripIndices != nullptr;
        stream.Save(&hasIndices);
        if (hasIndices) {
            unsigned short indexCount = static_cast<unsigned short>(triangleCount + 2 * stripCount);
            stream.Save(stripIndices, indexCount);
        }
    }
}
}   // namespace f4m_141bd6740

// @f4 0x141bd69d0
// NiTriStripsData::NiTriStripsData   nitristripsdata.cpp:34
namespace f4m_141bd69e0 {
extern const void* const DAT_142e1aed8[];

class NiPoint3;
class NiColorA;
class NiPoint2;

namespace NiGeometryData
{
    template <class T>
    class TPtrAllocation
    {
    public:
        T* m_pData;
    };

    enum DataFlags : unsigned int
    {
        DATA_FLAG_NONE = 0
    };
}

using NiGeometryData::DataFlags;

struct NiTriBasedGeomData
{
    unsigned char m_data[128];

protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                       NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                       NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short a6, DataFlags eNBTMethod, unsigned short usTriangles);
};

struct NiTriStripsData : NiTriBasedGeomData
{
    unsigned short m_usStrips;
    unsigned short m_pad;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;

    NiTriStripsData(unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                    unsigned short* pusStripLengths, unsigned short* pusStripLists);
};

// src: PC_PDB_2019 0x141bd69e0
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                                 unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
                         (unsigned short)(pkTexture.m_pData != 0), eNBTMethod, usTriangles)
{
    *(const void**)this = DAT_142e1aed8;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd69e0

// @f4 0x141bd6a70
// NiTriStripsData::NiTriStripsData   nitristripsdata.cpp:47
namespace f4m_141bd6a80 {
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

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    TPtrAllocation<NiColorA> pkColor,
                    TPtrAllocation<NiPoint2> pkTexture,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6a80
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 TPtrAllocation<NiColorA> pkColor,
                                 TPtrAllocation<NiPoint2> pkTexture,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6a80

// @f4 0x141bd6b00
// NiTriStripsData::NiTriStripsData   nitristripsdata.cpp:60
namespace f4m_141bd6b10 {
struct NiPoint2;
struct NiPoint3;
struct NiColorA;

namespace NiGeometryData
{
    enum DataFlags : uint32_t
    {
        DATA_FLAGS_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        T* m_ptr;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
}

struct NiTriBasedGeomData
{
    void* vtable;
    uint8_t pad08[0x78];
};

void NiTriBasedGeomData_ctor(NiTriBasedGeomData* data, uint16_t vertices,
                   NiGeometryData::TPtrAllocation<NiPoint3> vertex,
                   NiGeometryData::TPtrAllocation<NiPoint3> normal,
                   NiGeometryData::TPtrAllocation<NiColorA> color,
                   NiGeometryData::TPtrAllocation<NiPoint2> texture,
                   uint16_t uvSets, NiGeometryData::DataFlags flags, uint16_t triangles);

extern unsigned char DAT_142e1aed8[];

struct NiTriStripsData : NiTriBasedGeomData
{
    uint16_t m_usStrips;
    uint8_t pad82[6];
    uint16_t* m_pusStripLengths;
    uint16_t* m_pusStripLists;

    NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                    uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists);
};

// src: PC_PDB_2019 0x141bd6b10
NiTriStripsData::NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                                 uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists)
{
    NiTriBasedGeomData* base = this;
    NiGeometryData::TPtrAllocation<NiColorA> color;
    color.m_ptr = nullptr;
    uint16_t uvSets = pkTexture.m_ptr != nullptr ? 1 : 0;

    NiTriBasedGeomData_ctor(base, usVertices, pkVertex, pkNormal, color, pkTexture, uvSets, eNBTMethod, usTriangles);

    vtable = DAT_142e1aed8;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6b10

// @f4 0x141bd6ba0
// NiTriStripsData::NiTriStripsData   nitristripsdata.cpp:72
namespace f4m_141bd6bb0 {
// src: PC_PDB_2019 0x141bd6bb0
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), NiGeometryData::TPtrAllocation<NiColorA>(), pkTexture, (unsigned short)(pkTexture.m_pkData != 0), NiGeometryData::NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6bb0

// @f4 0x142af0180
// `dynamic initializer for 'NiTriStripsData::ms_RTTI''   nitristripsdata.cpp:22
namespace f4m_142af0190 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriStripsData_ms_RTTI;
extern TypeInfo NiTriBasedGeomData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStripsData type by name.  src: STRING "NiTriStripsData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriStripsData_ms_RTTI, "NiTriStripsData", &NiTriBasedGeomData_ms_RTTI);
}
}   // namespace f4m_142af0190
