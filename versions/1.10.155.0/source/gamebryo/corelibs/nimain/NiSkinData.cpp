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

// @f4 0x141bccb00
// NiSkinData::LinkObject   niskindata.cpp:318
namespace f4m_141bccb10 {
void NiObject_LinkObject();

void NiSkinData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141bccb10

// @f4 0x141bccb10
// NiSkinData::RegisterStreamables   niskindata.cpp:324
namespace f4m_141bccb20 {
unsigned char NiObject_RegisterStreamables();

bool NiSkinData_RegisterStreamables()
{
    unsigned char result = NiObject_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141bccb20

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

// @f4 0x141bccde0
// NiSkinData::CreateObject   niskindata.cpp:252
namespace f4m_141bccdf0 {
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
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kSkinData = 0x3d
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

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiSkinData : public NiObject
{
public:
    static NiObject* CreateObject();
    __declspec(nothrow) NiSkinData();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

private:
    char skinDataState[80];
};

// src: PC_PDB_2019 0x141bccdf0
NiObject* NiSkinData::CreateObject()
{
    AutoMemContext context(kSkinData);
    return new NiSkinData;
}
}   // namespace f4m_141bccdf0

// @f4 0x141bcce90
// NiSkinData::BoneVertData::Compare   niskindata.cpp:99
namespace f4m_141bccea0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141bccea0;
struct Object2_141bccea0;

struct Object_141bccea0
{
    unsigned short m0; // +0x0
};

struct Object2_141bccea0
{
    unsigned short m0; // +0x0
};


int NiSkinData_BoneVertData_Compare(Object_141bccea0* apArg1, Object2_141bccea0* apArg2)
{
    if (apArg1->m0 < apArg2->m0)
    {
        return -1;
    }
    return (apArg1->m0 > apArg2->m0);
}
}   // namespace f4m_141bccea0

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

// @f4 0x141bccfd0
// NiSkinData::BoneData::SortAndMerge   niskindata.cpp:39
namespace f4m_141bccfe0 {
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

extern "C" int NiSkinData_BoneVertData_Compare(const void* a, const void* b);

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

        void SortAndMerge();
    };
};

// src: PC_PDB_2019 0x141bccfe0
void NiSkinData::BoneData::SortAndMerge()
{
    qsort(m_pkBoneVertData, m_usVerts, sizeof(BoneVertData), NiSkinData_BoneVertData_Compare);

    unsigned int uiNewVerts = 1;
    for (unsigned int i = 1; i < m_usVerts; i++) {
        if (m_pkBoneVertData[i - 1].m_usVert != m_pkBoneVertData[i].m_usVert)
            uiNewVerts++;
    }

    if (uiNewVerts != m_usVerts) {
        BoneVertData* pkNew = new BoneVertData[uiNewVerts];
        unsigned int uiOld = 0;
        for (unsigned int i = 0; i < uiNewVerts; i++) {
            unsigned short usVert = m_pkBoneVertData[uiOld].m_usVert;
            float fWeight = 0.0f;
            do {
                fWeight += m_pkBoneVertData[uiOld].m_fWeight;
                uiOld++;
            } while (uiOld < m_usVerts && m_pkBoneVertData[uiOld].m_usVert == usVert);
            pkNew[i].m_usVert = usVert;
            pkNew[i].m_fWeight = fWeight;
        }
        delete[] m_pkBoneVertData;
        m_pkBoneVertData = pkNew;
        m_usVerts = (unsigned short)uiNewVerts;
    }
}
}   // namespace f4m_141bccfe0

// @f4 0x141bcd170
// NiSkinData::~NiSkinData   niskindata.cpp:129
namespace f4m_141bcd180 {
// The NiSkinData vtable and the NiRefObject base vtable.  src: RTTI (class keys)
extern "C" uint8_t DAT_142e18fa8[];
extern "C" uint8_t DAT_142c4cc38[];

// The memory-manager state word: 2 means the manager is running normally.
extern "C" uint32_t DAT_1438cce00;

// The memory manager itself.  src: reasoned name (global used by the
// engine's allocation routines)
extern "C" uint8_t DAT_1438cc980[];

// The engine's heap.  src: symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
typedef class
{
public:
    void Deallocate(void* block, bool flag);
} MemoryManager;

// The live reference-counted engine object counter.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

// Releases the object's per-bone data.  src: reasoned name
extern "C" void NiSkinData_FreeBoneVertData(void* self);

// Brings the memory manager back to a usable state.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

// A skin binding: the base vtable at 0, the bone-data block at 0x50.
// src: RTTI (??_7NiSkinData@@6B@)
struct NiSkinDataObject
{
    void* vtable;      // 0x00
    char pad08[0x48];
    void* boneData;    // 0x50
};

// Releases the skin data and its bone-data block, then returns to the
// NiRefObject base and drops the live-object count.  src: reasoned name
void NiSkinData_Destroy(NiSkinDataObject* self)
{
    self->vtable = DAT_142e18fa8;

    NiSkinData_FreeBoneVertData(self);

    void* boneData = self->boneData;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    ((MemoryManager*)DAT_1438cc980)->Deallocate(boneData, false);

    self->vtable = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141bcd180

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

// @f4 0x141bcd3c0
// NiSkinData::SortAndMergeBoneData   niskindata.cpp:241
namespace f4m_141bcd3d0 {
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
protected:
    static void UpdateInitState(char* manager, unsigned int* state);
    friend class NiSkinData;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" int NiSkinData_BoneVertData_Compare_2(const void* first, const void* second);

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject
{
public:
    virtual ~NiObject();
    unsigned int m_uiRefCount;
};

class NiSkinData : public NiObject
{
public:
    class BoneVertData;
    friend class BoneVertData;
    class BoneVertData
    {
    public:
        BoneVertData() : m_usVert(0), m_fWeight(0.0f) {}

        static void* operator new[](size_t size)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            return DAT_1438cc980.Allocate(size, 0, false);
        }
        static void operator delete[](void* memory)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
        }

        unsigned short m_usVert;
        float m_fWeight;
    };

    class BoneData
    {
    public:
        NiTransform m_kSkinToBone;
        NiBound m_kBound;
        BoneVertData* m_pkBoneVertData;
        unsigned short m_usVerts;
    };

    void SortAndMergeBoneData();

    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PC_PDB_2019 0x141bcd3d0
void NiSkinData::SortAndMergeBoneData()
{
    for (unsigned int i = 0; i < m_uiBones; i++)
    {
        BoneData* pkBoneData = &m_pkBoneData[i];
        qsort(pkBoneData->m_pkBoneVertData, pkBoneData->m_usVerts, sizeof(BoneVertData), NiSkinData_BoneVertData_Compare_2);

        unsigned int uiNewVerts = 1;
        for (unsigned int j = 1; j < pkBoneData->m_usVerts; j++)
        {
            if (pkBoneData->m_pkBoneVertData[j - 1].m_usVert != pkBoneData->m_pkBoneVertData[j].m_usVert)
                uiNewVerts++;
        }

        if (uiNewVerts == pkBoneData->m_usVerts)
            continue;

        BoneVertData* pkNewVertData = new BoneVertData[uiNewVerts];

        unsigned int uiSrc = 0;
        for (unsigned int j = 0; j < uiNewVerts; j++)
        {
            unsigned short usVert = pkBoneData->m_pkBoneVertData[uiSrc].m_usVert;
            float fWeight = 0.0f;
            do
            {
                fWeight += pkBoneData->m_pkBoneVertData[uiSrc].m_fWeight;
                uiSrc++;
            } while (uiSrc < pkBoneData->m_usVerts && pkBoneData->m_pkBoneVertData[uiSrc].m_usVert == usVert);
            pkNewVertData[j].m_fWeight = fWeight;
            pkNewVertData[j].m_usVert = usVert;
        }

        delete[] pkBoneData->m_pkBoneVertData;
        pkBoneData->m_pkBoneVertData = pkNewVertData;
        pkBoneData->m_usVerts = (unsigned short)uiNewVerts;
    }
}
}   // namespace f4m_141bcd3d0

// @f4 0x141bcd5a0
// NiSkinData::FreeBoneVertData   niskindata.cpp:136
namespace f4m_141bcd5b0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;       // the allocator's initialization state; 2 once ready
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the allocator, initializing it on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Entry_141bcd5b0
{
    char pad00[0x50];
    void* buffer;                   // 0x50
    char pad58[0x60 - 0x58];
};

struct Owner_141bcd5b0
{
    void NiSkinData_FreeBoneVertData();

    char pad00[0x50];
    Entry_141bcd5b0* entries;       // 0x50
    uint32_t entryCount;            // 0x58
};

// Frees the buffer of every entry and clears the pointers.
void Owner_141bcd5b0::NiSkinData_FreeBoneVertData()
{
    if (entries)
    {
        for (uint32_t i = 0; i < entryCount; ++i)
        {
            void* buffer = entries[i].buffer;
            GetMemoryManager().Deallocate(buffer, false);
            entries[i].buffer = 0;
        }
    }
}
}   // namespace f4m_141bcd5b0

// @f4 0x141bcd840
// NiSkinData::NiSkinData   niskindata.inl:19
namespace f4m_141bcd850 {
// src: PC_PDB_2019 (class key); only what this function needs
class NiObject : public NiRefObject {
protected:
    NiObject();                                                                           // 0x141b94ee0
};

struct NiPoint4 {
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        const float fW = arOther.w;
        const float fZ = arOther.z;
        const float fY = arOther.y;
        const float fX = arOther.x;
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
        return *this;
    }

    float x, y, z, w;
};

// src: PC_PDB_2019 (class key): three rows of four floats
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = arOther.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

extern NiMatrix3 NiMatrix3_IDENTITY;   // NiMatrix3::IDENTITY
extern NiPoint3 NiPoint3_ZERO;    // NiPoint3::ZERO

// src: PC_PDB_2019 (class key; field names from the modding community)
class NiTransform {
public:
    NiTransform() { m_fScale = 1.0f; }

    NiMatrix3 m_Rotate;                   // 0x00
    NiPoint3 m_Translate;                 // 0x30
    float m_fScale;                       // 0x3c
};

// src: PC_PDB_2019 (layout)
class NiSkinData : public NiObject {
public:
    class BoneData;

    NiSkinData();
    virtual ~NiSkinData();

    NiTransform m_kRootParentToSkin;      // 0x10
    BoneData* m_pkBoneData;               // 0x50
    unsigned int m_uiBones;               // 0x58
};

// src: PC_PDB_2019 0x141bcd850
NiSkinData::NiSkinData()
    : m_pkBoneData(0)
    , m_uiBones(0)
{
    // Reset the root transform to identity.
    m_kRootParentToSkin.m_fScale = 1.0f;
    m_kRootParentToSkin.m_Rotate = NiMatrix3_IDENTITY;
    m_kRootParentToSkin.m_Translate.x = NiPoint3_ZERO.x;
    m_kRootParentToSkin.m_Translate.y = NiPoint3_ZERO.y;
    m_kRootParentToSkin.m_Translate.z = NiPoint3_ZERO.z;
}
}   // namespace f4m_141bcd850

// @f4 0x141bcd940
// NiSkinData::operator new   niskindata.h:39
namespace f4m_141bcd950 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiSkinData_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141bcd950

// @f4 0x141bcd990
// NiSkinData::operator delete   niskindata.h:39
namespace f4m_141bcd9a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiSkinData_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141bcd9a0

// @f4 0x141bcd9d0
// NiSkinData::`scalar deleting destructor'
namespace f4m_141bcd9e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiSkinData_dtor(void*, int);

void* NiSkinData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiSkinData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bcd9e0

// @f4 0x141bcda70
// NiSkinData::GetRTTI   niskindata.h:35
namespace f4m_141bcda80 {
struct NiRTTI;
extern const NiRTTI NiSkinData_ms_RTTI;

class NiSkinData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSkinData::GetRTTI() const
{
    return &NiSkinData_ms_RTTI;
}
}   // namespace f4m_141bcda80

// @f4 0x141bcda80
// NiMessageBox   nimessagebox.inl:37
namespace f4m_141bcda90 {
typedef uint64_t (*HelperCallback141bcda90_e)();

extern uint64_t NiMessageBox_ms_pfnMessageBox;

uint64_t NiMessageBox_f()
{
    const uint64_t value1 = NiMessageBox_ms_pfnMessageBox;
    if (!(value1 != 0)) {
        return value1;
    } else {
        return reinterpret_cast<HelperCallback141bcda90_e>(value1)();
    }
}
}   // namespace f4m_141bcda90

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
