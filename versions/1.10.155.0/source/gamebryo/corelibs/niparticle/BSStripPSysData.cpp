#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141c7d150
// BSStripPSysData::CopyMembers   bsstrippsysdata.cpp:152
namespace f4m_141c7d160 {
void* NiMalloc(size_t uiSize);

class NiCloningProcess;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAdditionalGeometryData;
class NiPoint2;

template <class T> class NiPointer
{
public:
    T* m_pObject;
};

// Layout not in the pdb (8 bytes).
class BSReadWriteLock
{
public:
    unsigned long long uiUnknown00;   // meaning unknown
};

class NiGeometryData : public NiObject
{
public:
    // Layout not in the pdb (8 bytes).
    template <class T> class TPtrAllocation
    {
    public:
        unsigned long long uiUnknown00;   // meaning unknown
    };

    unsigned short m_usVertices;
    unsigned short m_usID;
    unsigned short m_usDirtyFlags;
    unsigned short m_usDataFlags;
    unsigned long long uiUnknown18;   // no field here in the pdb
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    TPtrAllocation<NiPoint3> NormalA;
    TPtrAllocation<NiColorA> ColorA;
    TPtrAllocation<NiPoint2> TextureA;
    BSReadWriteLock VBLock;
    unsigned int m_uiMaterialCRC;
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData;
    unsigned char m_ucKeepFlags;
    unsigned char m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;
};

// The pdb size of NiPSysData (176) needs 16-byte alignment.
class __declspec(align(16)) NiParticlesData : public NiGeometryData
{
public:
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
};

struct NiParticleInfo;

class NiPSysData : public NiParticlesData
{
public:
    void CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning);

    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class BSStripPSysData : public NiPSysData
{
public:
    // One point of a strip (184 bytes, see UpdatePoints); type and field names are guesses.
    struct StripPoint
    {
        NiPoint3 kPosition;
        NiPoint3 kUnknown0C;   // meaning unknown
        NiPoint3 kUnknown18;   // meaning unknown
        NiPoint3 kUnknown24;   // meaning unknown
        NiPoint3 kUnknown30;   // meaning unknown
        NiPoint3 kUnknown3C;   // meaning unknown
        NiPoint3 kUnknown48;   // meaning unknown
        NiPoint3 kUnknown54;   // meaning unknown
        NiPoint3 kUnknown60;   // meaning unknown
        NiPoint3 kUnknown6C;   // meaning unknown
        NiPoint3 kUnknown78;   // meaning unknown
        NiPoint3 kUnknown84;   // meaning unknown
        NiPoint3 kUnknown90;   // meaning unknown
        NiColorA kColor;
        float fUnknownAC;      // meaning unknown
        float fUnknownB0;      // meaning unknown
        float fTime;
    };

    // Field names are guesses (from CreatePointData, GetPointCount and UpdatePoints).
    struct StripData
    {
        StripPoint* pPoints;
        int iPointCount;
        int iUnknown0C;        // meaning unknown
        int iMaxPointCount;
        int iUnknown14;        // meaning unknown
        int iUnknown18;        // meaning unknown
        float fLastUpdateTime;
        float fUnknown20;      // meaning unknown
    };

    void CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning);

    StripData* pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
};

// src: PC_PDB_2019 0x141c7d160
void BSStripPSysData::CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiPSysData::CopyMembers(pkDest, kCloning);

    pkDest->usMaxPointCount = usMaxPointCount;
    pkDest->fStartCapSize = fStartCapSize;
    pkDest->fEndCapSize = fEndCapSize;
    pkDest->bDoZPrePass = bDoZPrePass;
    pkDest->fPointAge = fPointAge;

    unsigned short usStripCount = m_usID;
    StripData* pNewList = (StripData*)NiMalloc(usStripCount * sizeof(StripData));
    for (unsigned int i = 0; i < usStripCount; i++)
    {
        pNewList[i].fLastUpdateTime = pStripList[i].fLastUpdateTime;
        pNewList[i].iPointCount = pStripList[i].iPointCount;
        pNewList[i].iUnknown0C = pStripList[i].iUnknown0C;
        pNewList[i].iMaxPointCount = pStripList[i].iMaxPointCount;
        pNewList[i].iUnknown14 = pStripList[i].iUnknown14;
        pNewList[i].iUnknown18 = pStripList[i].iUnknown18;
        pNewList[i].pPoints = (StripPoint*)NiMalloc(pNewList[i].iMaxPointCount * sizeof(StripPoint));
        memcpy(pNewList[i].pPoints, pStripList[i].pPoints, pStripList[i].iPointCount * sizeof(StripPoint));
    }
    pkDest->pStripList = pNewList;
}
}   // namespace f4m_141c7d160

// @f4 0x141c7d2b0
// BSStripPSysData::LoadBinary   bsstrippsysdata.cpp:206
namespace f4m_141c7d2c0 {
// src: PC_PDB_2019 0x141c7d2c0
// BSStripPSysData::LoadBinary(NiStream&)

class NiStream;

class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t Read(void* pvBuffer, size_t uiSize);
    size_t m_uiBytesRead;
};

class NiStream
{
public:
    void Read(void* pvBuffer, size_t uiSize)
    {
        NiBinaryStream* pkReader = m_pkReader;
        pkReader->m_uiBytesRead += pkReader->Read(pvBuffer, uiSize);
    }
private:
    uint8_t m_pad[0x398];
    NiBinaryStream* m_pkReader;
};

class NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    uint8_t m_pad0[0xA];
    uint16_t m_usNumVertices;
    uint32_t m_uiPadding;
};

struct StripPointData
{
    float m_fValue[10];
};

class BSStripPSysData : public NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    void CreatePointData(uint16_t usCount);
    uint8_t m_pad18[0xB0 - 0x18];
    StripPointData* m_pkPointData;
    uint32_t m_uiDataFlags;
    uint32_t m_uiDataCount;
    float m_fPointSpacing;
    uint16_t m_usPointCount;
    uint8_t m_ucStripFlags;
};

extern void* NiMalloc(size_t uiSize);

void BSStripPSysData::LoadBinary(NiStream& kStream)
{
    NiPSysData::LoadBinary(kStream);

    kStream.Read(&m_usPointCount, 2);
    kStream.Read(&m_uiDataFlags, 4);
    kStream.Read(&m_uiDataCount, 4);
    kStream.Read(&m_ucStripFlags, 1);

    uint16_t usNumVertices = m_usNumVertices;

    m_fPointSpacing = (float)m_usPointCount * (1.0f / 60.0f);
    m_usPointCount += 3;

    m_pkPointData = (StripPointData*)NiMalloc(sizeof(StripPointData) * usNumVertices);
    CreatePointData(usNumVertices);
}
}   // namespace f4m_141c7d2c0

// @f4 0x141c7d3c0
// BSStripPSysData::LinkObject   bsstrippsysdata.cpp:228
namespace f4m_141c7d3d0 {
void NiPSysData_LinkObject();

void BSStripPSysData_LinkObject(void)
{
    NiPSysData_LinkObject();
    return;
}
}   // namespace f4m_141c7d3d0

// @f4 0x141c7d3d0
// BSStripPSysData::RegisterStreamables   bsstrippsysdata.cpp:233
namespace f4m_141c7d3e0 {
void NiPSysData_RegisterStreamables();

void BSStripPSysData_RegisterStreamables(void)
{
    NiPSysData_RegisterStreamables();
    return;
}
}   // namespace f4m_141c7d3e0

// @f4 0x141c7d3e0
// BSStripPSysData::SaveBinary   bsstrippsysdata.cpp:238
namespace f4m_141c7d3f0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSStripPSysData@@); the fields this function streams
struct BSStripPSysDataStreamView {
    void* vtable;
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
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    uint32_t valueB8;  // B8
    uint32_t valueBC;  // BC
    uint32_t unkC0;
    uint16_t valueC4;  // C4
    uint8_t valueC6;  // C6
};

void NiPSysData_SaveBinary(BSStripPSysDataStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSStripPSysData) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(BSStripPSysDataStreamView* object, PairStream& stream)
{
    NiPSysData_SaveBinary(object, stream);
    PairSaveBinary(stream, object->valueC4);
    PairSaveBinary(stream, object->valueB8);
    PairSaveBinary(stream, object->valueBC);
    PairSaveBinary(stream, object->valueC6);
}
}   // namespace f4m_141c7d3f0

// @f4 0x141c7d740
// BSStripPSysData::~BSStripPSysData   bsstrippsysdata.cpp:103
namespace f4m_141c7d750 {
void NiFree(void* memory) throw();

class NiPSysData
{
public:
    virtual ~NiPSysData() throw();

    char pad08[0xa];
    uint16_t activeCount;               // 0x12
    char pad14[0xb0 - 0x14];
};

struct Strip_141c7d750
{
    void* buffer;                       // 0x00
    char pad08[0x20];
};

class BSStripPSysData : public NiPSysData
{
public:
    virtual ~BSStripPSysData() throw();

    Strip_141c7d750* strips;            // 0xb0
};

BSStripPSysData::~BSStripPSysData() throw()
{
    uint32_t count = activeCount;
    for (uint32_t i = 0; i < count; ++i)
        NiFree(strips[i].buffer);
    NiFree(strips);
}
}   // namespace f4m_141c7d750

// @f4 0x141c7d7c0
// BSStripPSysData::RemoveParticle   bsstrippsysdata.cpp:125
namespace f4m_141c7d7d0 {
// One entry of the strip particle array.
struct StripParticleData {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: RTTI (BSStripPSysData), virtual function slot 42.
class BSStripPSysData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t particleCount;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    StripParticleData* particles;
};

void NiPSysData_RemoveParticle(BSStripPSysData* self, uint16_t index);

// Removes the strip particle at index, reusing the last slot.
void BSStripPSysData_RemoveParticle(BSStripPSysData* self, uint16_t index) {
    if (self->particles[index].refCount > 1)
        return;
    uint16_t last = self->particleCount - 1;
    NiPSysData_RemoveParticle(self, index);
    if (index == last)
        return;
    StripParticleData tmp = self->particles[index];
    self->particles[index] = self->particles[last];
    self->particles[last] = tmp;
}
}   // namespace f4m_141c7d7d0

// @f4 0x141c7d8a0
// BSStripPSysData::InitializePoint   bsstrippsysdata.cpp:517
namespace f4m_141c7d8b0 {
struct Cls_141c7d8b0 {
    uint8_t unk00[0xb0];
    uint8_t* unk_b0;
    uint8_t unk_b8[0xc];
    uint16_t unk_c4;
};

extern "C" void BSStripPSysData_InitializePoint(Cls_141c7d8b0* self, uint16_t index)
{
    uint32_t r9d = 0;
    uint64_t r8 = static_cast<uint64_t>(index) * 5;
    uint8_t* rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 8) = r9d;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0xc) = r9d;
    rax = self->unk_b0;
    uint16_t edx = self->unk_c4;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x10) = edx;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x1c) = 0xff7fffff;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x14) = 0xffffffff;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x18) = r9d;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x20) = r9d;
}
}   // namespace f4m_141c7d8b0

// @f4 0x141c7ded0
// BSStripPSysData::GetPointCount   bsstrippsysdata.cpp:539
namespace f4m_141c7dee0 {
struct Entry_141c7dee0 {
    void* items;           // 00
    unsigned short count;  // 08
    char unk0a[0x12];
    float weight;          // 1c
    char unk20[8];
};

struct Object_141c7dee0 {
    char unk00[0xb0];
    Entry_141c7dee0* entries;  // b0
};

// src: reasoned; the 16-bit count of entry i. Name unknown.
unsigned short BSStripPSysData_GetPointCount(const Object_141c7dee0* object, unsigned short i)
{
    return object->entries[i].count;
}
}   // namespace f4m_141c7dee0

// @f4 0x141c7def0
// BSStripPSysData::GetTexCoordDelta   bsstrippsysdata.cpp:703
namespace f4m_141c7df00 {
// One record in the bound list; the float source is the dword at +0x0c.
// src: reasoned name
struct SubBound {
    uint8_t pad00[0x0c];
    int32_t value;     // +0x0c
    uint8_t pad10[0x18];
};

// An owner holding the record array at +0xb0.  src: reasoned name
struct BoundOwner {
    uint8_t pad00[0xb0];
    SubBound* bounds;  // +0xb0
};

// Maps a record's integer value to a 0..1 ratio.  src: reasoned name
float BSStripPSysData_GetTexCoordDelta(BoundOwner* self, uint16_t index)
{
    float scale = 1.0f;
    return scale / ((float)self->bounds[index].value - scale);
}
}   // namespace f4m_141c7df00

// @f4 0x141c7df20
// BSStripPSysData::GetMaxPointCount   bsstrippsysdata.cpp:553
namespace f4m_141c7df30 {
// BSStripPSysData_GetMaxPointCount: returns the 16-bit value at +0xC4.
// src: reasoned (name unknown)
struct Object_141c7df30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint16_t value;  // C4

    uint16_t BSStripPSysData_GetMaxPointCount();
};

uint16_t Object_141c7df30::BSStripPSysData_GetMaxPointCount()
{
    return value;
}
}   // namespace f4m_141c7df30

// @f4 0x141c7df30
// BSStripPSysData::GetPointLastUpdateTime   bsstrippsysdata.cpp:568
namespace f4m_141c7df40 {
struct Entry_141c7df40 {
    void* items;           // 00
    unsigned short count;  // 08
    char unk0a[0x12];
    float weight;          // 1c
    char unk20[8];
};

struct Object_141c7df40 {
    char unk00[0xb0];
    Entry_141c7df40* entries;  // b0
};

// src: reasoned; the +0x1c float of entry i. Name unknown.
float BSStripPSysData_GetPointLastUpdateTime(const Object_141c7df40* object, unsigned short i)
{
    return object->entries[i].weight;
}
}   // namespace f4m_141c7df40

// @f4 0x141c7df50
// BSStripPSysData::GetPointPoint   bsstrippsysdata.cpp:617
namespace f4m_141c7df60 {
struct Item_141c7df60 {
    char data[0xb8];
};

struct Entry_141c7df60 {
    Item_141c7df60* items;  // 00
    char unk08[0x20];
};

struct Object_141c7df60 {
    char unk00[0xb0];
    Entry_141c7df60* entries;  // b0
};

// src: reasoned; address of item j of entry i. Name unknown.
Item_141c7df60* BSStripPSysData_GetPointPoint(const Object_141c7df60* object, unsigned short i, unsigned short j)
{
    return &object->entries[i].items[j];
}
}   // namespace f4m_141c7df60

// @f4 0x141c7df80
// BSStripPSysData::GetPointVelocity   bsstrippsysdata.cpp:633
namespace f4m_141c7df90 {
struct Object;
struct Type1_b0;

struct Object
{
	char pad00[0xb0];
	Type1_b0* pb0;
};

struct Type1_b0
{
	unsigned __int64 a0[1];
};



unsigned __int64 BSStripPSysData_GetPointVelocity(Object* apThis, unsigned short auiArg1, unsigned short auiArg2)
{

	return apThis->pb0->a0[(unsigned __int64)((unsigned short)auiArg1) * 5] + (((unsigned __int64)((unsigned short)auiArg2) * 0xb8) + 0x90);
}
}   // namespace f4m_141c7df90

// @f4 0x141c7dfb0
// BSStripPSysData::GetPointColor   bsstrippsysdata.cpp:649
namespace f4m_141c7dfc0 {
extern "C" void* NiColorA_WHITE;

extern "C" void* BSStripPSysData_GetPointColor(void* self, uint16_t a, uint16_t b)
{
    if (*(void**)((uint8_t*)self + 0x40) != nullptr) {
        uint64_t idx = (uint64_t)a + (uint64_t)a * 4;
        uint8_t* base = *(uint8_t**)((uint8_t*)self + 0xB0);
        uint8_t* entry = *(uint8_t**)(base + idx * 8);
        uint64_t offset = (uint64_t)b * 0xB8 + 0x9C;
        return entry + offset;
    }
    return &NiColorA_WHITE;
}
}   // namespace f4m_141c7dfc0

// @f4 0x141c7dff0
// BSStripPSysData::GetPointSize   bsstrippsysdata.cpp:672
namespace f4m_141c7e000 {
struct Element
{
    uint8_t unknown000[0xac];
    float value;
    uint8_t unknown0b0[0x8];
};

struct Object
{
    uint8_t unknown000[0xb0];
    Element** elementTable;
};

float BSStripPSysData_GetPointSize(Object* object, uint16_t firstIndex, uint16_t secondIndex)
{
    uint64_t groupIndex = firstIndex;
    groupIndex *= 5;
    Element* element = object->elementTable[groupIndex];
    return element[secondIndex].value;
}
}   // namespace f4m_141c7e000

// @f4 0x141c7e020
// BSStripPSysData::GetPointRadii   bsstrippsysdata.cpp:688
namespace f4m_141c7e030 {
struct Inner
{
    uint8_t unknown000[0xb0];
    float unknown0b0;
    uint8_t unknown0b4[4];
};

struct Outer
{
    uint8_t unknown000[0xb0];
    Inner** unknown0b0;
};

float BSStripPSysData_GetPointRadii(const Outer* object, uint16_t firstIndex, uint16_t secondIndex)
{
    return object->unknown0b0[firstIndex * 5][secondIndex].unknown0b0;
}
}   // namespace f4m_141c7e030

// @f4 0x141c7e050
// BSStripPSysData::GetPointVerts   bsstrippsysdata.cpp:693
namespace f4m_141c7e060 {
struct Object;
struct Type1_b0;

struct Object
{
	char pad00[0xb0];
	Type1_b0* pb0;
};

struct Type1_b0
{
	unsigned __int64 a0[1];
};



unsigned __int64 BSStripPSysData_GetPointVerts(Object* apThis, unsigned short auiArg1, unsigned short auiArg2)
{

	return apThis->pb0->a0[(unsigned __int64)((unsigned short)auiArg1) * 5] + (((unsigned __int64)((unsigned short)auiArg2) * 0xb8) + 0xc);
}
}   // namespace f4m_141c7e060

// @f4 0x141c7e080
// BSStripPSysData::GetPointNorms   bsstrippsysdata.cpp:698
namespace f4m_141c7e090 {
struct Element_141c7e090 {
    char unk00[0x78];
    char data[0x40];  // 78
};

struct Group_141c7e090 {
    Element_141c7e090* elements;  // 00
    char unk08[0x20];
};

struct Owner_141c7e090 {
    char unk00[0xb0];
    Group_141c7e090* groups;  // b0
};

// src: reasoned; the address of the +0x78 data of element `element` in group `group`. Name unknown.
void* BSStripPSysData_GetPointNorms(Owner_141c7e090* owner, unsigned short group, unsigned short element)
{
    return owner->groups[group].elements[element].data;
}
}   // namespace f4m_141c7e090

// @f4 0x141c7e0b0
// BSStripPSysData::BSStripPSysData   bsstrippsysdata.cpp:93
namespace f4m_141c7e0c0 {
extern "C" void NiPSysData_ctor(void* self);
extern "C" void* DAT_142e2cd78;

struct BSStripPSysData_141c7e0c0 {
    void* vtable;
    uint8_t unk08[0xa8];
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint32_t unk0c0;
    uint16_t unk0c4;
    uint8_t unk0c6;
};

extern "C" BSStripPSysData_141c7e0c0* BSStripPSysData_ctor(BSStripPSysData_141c7e0c0* self)
{
    NiPSysData_ctor(self);
    self->vtable = &DAT_142e2cd78;
    self->unk0b0 = 0;
    self->unk0b8 = 0;
    self->unk0c0 = 0;
    self->unk0c4 = 0;
    self->unk0c6 = 0;
    return self;
}
}   // namespace f4m_141c7e0c0

// @f4 0x141c7e100
// CreateNS_BSStripPSysData::Create   bsstrippsysdata.cpp:203
namespace f4m_141c7e110 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSStripPSysData_CreateObject();

void CreateNS_BSStripPSysData_Create(void)
{
    BSStripPSysData_CreateObject();
    return;
}
}   // namespace f4m_141c7e110

// @f4 0x141c7e8d0
// BSStripPSysData::`scalar deleting destructor'
namespace f4m_141c7e8e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStripPSysData_dtor(void*, int);

void* BSStripPSysData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSStripPSysData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c7e8e0

// @f4 0x141c7e930
// BSStripPSysData::CreatePointData   bsstrippsysdata.cpp:25
namespace f4m_141c7e940 {
void* NiMalloc_f(uint64_t bytes);

struct Block_141c7e940 {
    void* data;         // 0x00
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t stride;    // 0x10
    uint32_t unk14;
    uint32_t unk18;
    float unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct Particles_141c7e940 {
    uint8_t unk00[0xb0];
    Block_141c7e940* blocks;    // 0xb0
    uint8_t unkb8[0xc];
    uint16_t stride;            // 0xc4
};

void BSStripPSysData_CreatePointData(Particles_141c7e940* self, uint16_t count)
{
    for (uint16_t i = 0; i < count; i++) {
        self->blocks[i].data = NiMalloc_f((uint64_t)self->stride * 0xb8);
        self->blocks[i].unk08 = 0;
        self->blocks[i].unk0c = 0;
        self->blocks[i].stride = self->stride;
        self->blocks[i].unk1c = -FLT_MAX;
        self->blocks[i].unk14 = 0xffffffff;
        self->blocks[i].unk18 = 0;
        self->blocks[i].unk20 = 0;
    }
}
}   // namespace f4m_141c7e940

// @f4 0x141c7ea30
// BSStripPSysData::GetRTTI   bsstrippsysdata.h:29
namespace f4m_141c7ea40 {
struct NiRTTI;
extern const NiRTTI BSStripPSysData_ms_RTTI;

class BSStripPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSStripPSysData::GetRTTI() const
{
    return &BSStripPSysData_ms_RTTI;
}
}   // namespace f4m_141c7ea40

// @f4 0x141c7ea40
// BSStripPSysData::StripData::IncFirstIndex   bsstrippsysdata.h:150
namespace f4m_141c7ea50 {
// Reasoned: a ring index (size at 0x10, index at 0x14); advances it.
struct FUN_141c7ea50_Ring
{
    void BSStripPSysData_StripData_IncFirstIndex();

    uint8_t unk00[0x10];
    int32_t size;  // 0x10
    int32_t index; // 0x14
};

void FUN_141c7ea50_Ring::BSStripPSysData_StripData_IncFirstIndex()
{
    int32_t next = (index + 1) % size;
    if (next < 0)
        next += size;
    index = next;
}
}   // namespace f4m_141c7ea50

// @f4 0x141c7ea60
// BSStripPSysData::StripData::IncLastIndex   bsstrippsysdata.h:155
namespace f4m_141c7ea70 {
struct Ring_141c7ea70 {
    char unk00[0x10];
    int count;    // 10
    int unk14;    // 14
    int current;  // 18
};

// src: reasoned; advances the ring position by one, wrapping at the count. Name unknown.
void BSStripPSysData_StripData_IncLastIndex(Ring_141c7ea70* ring)
{
    int next = (ring->current + 1) % ring->count;
    if (next < 0) {
        next += ring->count;
    }
    ring->current = next;
}
}   // namespace f4m_141c7ea70

// @f4 0x141c7ea80
// BSStripPSysData::StripData::PrevIndex   bsstrippsysdata.h:145
namespace f4m_141c7ea90 {
struct Ring_141c7ea90 {
    char unk00[0x10];
    int count;  // 10
};

// src: reasoned; the ring position before the index, wrapping at the count. Name unknown.
int BSStripPSysData_StripData_PrevIndex(const Ring_141c7ea90* ring, int index)
{
    int previous = (index - 1) % ring->count;
    if (previous < 0) {
        previous += ring->count;
    }
    return previous;
}
}   // namespace f4m_141c7ea90

// @f4 0x142af3ee0
// `dynamic initializer for 'BSStripPSysData::ms_RTTI''   bsstrippsysdata.cpp:12
namespace f4m_142af3ef0 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSStripPSysData_ms_RTTI;
extern uint8_t NiPSysData_ms_RTTI;
}

// src: string BSStripPSysData; registers this Gamebryo type.
void RegisterType_BSStripPSysData()
{
    NiRTTI_ctor(&BSStripPSysData_ms_RTTI, "BSStripPSysData", &NiPSysData_ms_RTTI);
}
}   // namespace f4m_142af3ef0
