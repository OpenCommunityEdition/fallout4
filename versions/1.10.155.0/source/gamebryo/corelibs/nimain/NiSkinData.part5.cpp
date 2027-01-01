#include "f4_common.h"
#include <type_traits>
#include "NiRefObject.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x141bccb30
// NiSkinData::SaveBinary   niskindata.cpp:333
namespace f4m_141bccb40 {
// src: PC_PDB_2019 0x141bccb40

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiTransform
{
public:
    float rotation[12];
    float translation[3];
    float scale;
    void SaveBinary(NiStream&);
};
class NiBound
{
public:
    float center[3];
    float radius;
    void SaveBinary(NiStream&);
};
class NiSkinData : public NiObject
{
public:
    struct BoneVertData
    {
        unsigned short vertexIndex;
        float weight;
    };
    struct BoneData
    {
        NiTransform skinToBone;
        NiBound bound;
        BoneVertData* vertices;
        unsigned short vertexCount;
    };
    virtual void SaveBinary(NiStream& kStream);
    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};
static_assert(sizeof(NiSkinData::BoneData) == 96, "bone layout");

void NiSkinData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    m_kRootParentToSkin.SaveBinary(kStream);
    kStream.m_pkOstr->Write(m_uiBones);
    bool bBoneVertData = m_pkBoneData[0].vertices != 0;
    kStream.m_pkOstr->Write(bBoneVertData);
    for (unsigned int i = 0; i < m_uiBones; ++i)
    {
        BoneData& bone = m_pkBoneData[i];
        bone.skinToBone.SaveBinary(kStream);
        bone.bound.SaveBinary(kStream);
        kStream.m_pkOstr->Write(bone.vertexCount);
        if (bBoneVertData)
        {
            for (unsigned int j = 0; j < bone.vertexCount; ++j)
            {
                BoneVertData& vertex = bone.vertices[j];
                kStream.m_pkOstr->Write(vertex.vertexIndex);
                kStream.m_pkOstr->Write(vertex.weight);
            }
        }
    }
}
}   // namespace f4m_141bccb40

// @f4 0x141bccec0
// NiSkinData::BoneData::BoneData   niskindata.cpp:30
namespace f4m_141bcced0 {
// A point of three floats, copied member by member.
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3& operator=(const NiPoint3& a_other)
	{
		x = a_other.x;
		y = a_other.y;
		z = a_other.z;
		return *this;
	}
};

// A row of four floats, copied member by member.
struct NiPoint4
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
	float w;  // 0C

	void Set(float a_x, float a_y, float a_z, float a_w)
	{
		x = a_x;
		y = a_y;
		z = a_z;
		w = a_w;
	}

	NiPoint4& operator=(const NiPoint4& a_other)
	{
		Set(a_other.x, a_other.y, a_other.z, a_other.w);
		return *this;
	}
};

// A rotation as three rows of four floats.
struct NiMatrix3
{
	NiPoint4 m_rows[3];  // 00
};

// The global zero point and identity rotation (zero-initialised storage, set elsewhere).
extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_ZERO;

// The object set up here: a transform (rotation, translation, scale), a point and three cleared values.
struct TransformedPoint
{
	NiMatrix3 m_rotate;        // 00
	NiPoint3 m_translate;      // 30
	float m_scale;             // 3C
	NiPoint3 m_point;          // 40
	int m_value4C;             // 4C
	void* m_value50;           // 50
	unsigned short m_value58;  // 58

	TransformedPoint* NiSkinData_BoneData_ctor();
};

// Sets the object up: the point at the origin, the values cleared, the transform reset to the identity rotation
// and the origin with a scale of 0; returns the object.
TransformedPoint* TransformedPoint::NiSkinData_BoneData_ctor()
{
	m_scale = 1.0f;
	m_point = NiPoint3_ZERO;
	m_value4C = 0;
	m_value50 = 0;
	m_value58 = 0;
	m_scale = 0.0f;
	m_rotate = NiMatrix3_ZERO;
	m_translate = NiPoint3_ZERO;
	return this;
}
}   // namespace f4m_141bcced0

// @f4 0x141bcd1e0
// NiSkinData::RemoveUnusedVertices   niskindata.cpp:178
namespace f4m_141bcd1f0 {
class MemoryManager {
public:
    void* Allocate(size_t aeSize, unsigned int aeAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState);
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        struct Access : MemoryManager {
            static void Init() { UpdateInitState(DAT_1438cc980, &DAT_1438cce00); }
        };
        Access::Init();
    }
    return *(MemoryManager*)DAT_1438cc980;
}

class NiSkinData {
public:
    struct BoneVertData {
        unsigned short m_usVert;
        float m_fWeight;
        BoneVertData() : m_usVert(0), m_fWeight(0) {}
        static void* operator new[](size_t aeSize) { return GetMemoryManager().Allocate(aeSize, 0, false); }
        static void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    };
    struct BoneData {
        char m_pad[0x50];
        BoneVertData* m_pkBoneVertData;
        unsigned short m_usVerts;
    };

    bool RemoveUnusedVertices(const int* piOldToNew);

    char m_pad[0x50];
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PC_PDB_2019 0x141bcd1f0
bool NiSkinData::RemoveUnusedVertices(const int* piOldToNew)
{
    bool bAllBonesHaveVerts = true;
    for (unsigned int i = 0; i < m_uiBones; i++) {
        BoneVertData* pkOld = m_pkBoneData[i].m_pkBoneVertData;
        unsigned int uiKept = 0;
        for (unsigned int j = 0; j < m_pkBoneData[i].m_usVerts; j++) {
            if (piOldToNew[pkOld[j].m_usVert] >= 0)
                uiKept++;
        }
        if (uiKept == 0)
            bAllBonesHaveVerts = false;

        BoneVertData* pkNew = new BoneVertData[uiKept];
        unsigned int uiNext = 0;
        for (unsigned int j = 0; j < m_pkBoneData[i].m_usVerts; j++) {
            int iNew = piOldToNew[pkOld[j].m_usVert];
            if (iNew >= 0) {
                pkNew[uiNext].m_usVert = (unsigned short)iNew;
                pkNew[uiNext].m_fWeight = pkOld[j].m_fWeight;
                uiNext++;
            }
        }
        GetMemoryManager().Deallocate(pkOld, false);
        m_pkBoneData[i].m_pkBoneVertData = pkNew;
        m_pkBoneData[i].m_usVerts = (unsigned short)uiKept;
    }
    return bAllBonesHaveVerts;
}
}   // namespace f4m_141bcd1f0

// @f4 0x142aefc30
// `dynamic initializer for 'NiSkinData::ms_RTTI''   niskindata.cpp:24
namespace f4m_142aefc40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSkinData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinData type by name.  src: STRING "NiSkinData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSkinData_ms_RTTI, "NiSkinData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aefc40
