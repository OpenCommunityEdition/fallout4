#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bd2b20
// NiParticlesData::LinkObject   niparticlesdata.cpp:473
namespace f4m_141bd2b30 {
extern void NiStream_GetObjectFromLinkID(void* value);

void NiParticlesData_LinkObject(void*, void* value)
{
    NiStream_GetObjectFromLinkID(value);
}
}   // namespace f4m_141bd2b30

// @f4 0x141bd2b30
// NiParticlesData::RegisterStreamables   niparticlesdata.cpp:480
namespace f4m_141bd2b40 {
void NiObject_RegisterStreamables();

void NiParticlesData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd2b40

// @f4 0x141bd2b40
// NiParticlesData::SaveBinary   niparticlesdata.cpp:485
namespace f4m_141bd2b50 {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    bool WriteBytes(const void* data, unsigned int size) {
        size_t written = DoWrite(data, size);
        position += written;
        return written == size;
    }

    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(value));
    }
};

class NiObject;
struct NiStream {
    struct Methods {
        void* preceding[11];
        void (*saveLink)(NiStream*, const NiObject*);
    };
    const Methods* methods;
    uint8_t unknown08[0x398];
    NiBinaryStream* output;

    void SaveLink(const NiObject* object) { methods->saveLink(this, object); }
};

class NiObject {
public:
    uint8_t objectData[0x10];
};
struct NiPoint4 { float x, y, z, w; };
struct NiBound { NiPoint3 center; float radius; };
struct NiColorA { float r, g, b, a; };

void NiObject_SaveBinary(NiObject*, NiStream&);
void NiBound_SaveBinary(const NiBound*, NiStream&);
void NiColorA_SaveBinary(const NiPoint4*, NiStream&);

class NiParticlesData : public NiObject {
public:
    uint8_t state10[2];
    uint16_t maxParticles, activeParticles;
    uint8_t state16[10];
    NiBound bound;
    struct NiQuaternion;
    NiQuaternion* rotations;
    uint8_t state38[8];
    NiColorA* colors;
    float* radii;
    float* sizes;
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiPoint4* subtextureOffsets;
    uint8_t* textureIndices;
    uint32_t numSubtextureOffsets;
    float aspectRatio, speedToAspect2, speed1, speed2;
    uint16_t aspectFlags;

    void SaveBinary(NiStream& stream);
};

// src: NiParticlesData RTTI, serializer slot and the NIF particle-data field order.
void NiParticlesData::SaveBinary(NiStream& stream)
{
    NiObject_SaveBinary(this, stream);
    uint32_t groupID = 0;
    stream.output->Write(groupID);
    stream.output->Write(maxParticles);
    uint8_t geometryFlags = 0;
    stream.output->Write(geometryFlags);
    stream.output->Write(geometryFlags);
    bool hasVertices = true;
    stream.output->Write(hasVertices);
    uint16_t dataFlags = 0;
    stream.output->Write(dataFlags);
    uint32_t materialCRC = 0;
    stream.output->Write(materialCRC);
    bool hasNormals = false;
    stream.output->Write(hasNormals);
    NiBound_SaveBinary(&bound, stream);
    bool hasColors = colors != 0;
    stream.output->Write(hasColors);
    stream.output->Write(dataFlags);
    stream.SaveLink(0);

    bool hasRadii = radii != 0;
    stream.output->Write(hasRadii);
    stream.output->Write(activeParticles);
    bool hasSizes = sizes != 0;
    stream.output->Write(hasSizes);
    bool hasRotations = rotations != 0;
    stream.output->Write(hasRotations);
    bool hasRotationAngles = rotationAngles != 0;
    stream.output->Write(hasRotationAngles);
    bool hasRotationAxes = rotationAxes != 0;
    stream.output->Write(hasRotationAxes);
    bool hasTextureIndices = textureIndices != 0;
    stream.output->Write(hasTextureIndices);
    stream.output->Write(numSubtextureOffsets);
    for (uint32_t i = 0; i < numSubtextureOffsets; ++i)
        NiColorA_SaveBinary(&subtextureOffsets[i], stream);
    stream.output->Write(aspectRatio);
    stream.output->Write(aspectFlags);
    stream.output->Write(speedToAspect2);
    stream.output->Write(speed1);
    stream.output->Write(speed2);
}
}   // namespace f4m_141bd2b50

// @f4 0x141bd2e90
// NiParticlesData::IsEqual   niparticlesdata.cpp:559
namespace f4m_141bd2ea0 {
class NiParticlesData;

bool NiParticlesData_IsEqual(const NiParticlesData*)
{
    return false;
}
}   // namespace f4m_141bd2ea0

// @f4 0x141bd2ea0
// NiParticlesData::CreateObject   niparticlesdata.cpp:235
namespace f4m_141bd2eb0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int etMemContextS;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);

// The thread's memory context, saved for restoring.
struct SavedContext {
    int context;
};

class NiParticlesData {
public:
    NiParticlesData* NiParticlesData_ctor();
    virtual ~NiParticlesData();
};

// Allocates and constructs a NiParticlesData under memory context 0x3b.
NiParticlesData* NiParticlesData_CreateObject()
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x3b;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, false);
    if (memory) {
        NiParticlesData* object = static_cast<NiParticlesData*>(memory)->NiParticlesData_ctor();
        etMemContextS = saved.context;
        return object;
    }
    etMemContextS = saved.context;
    return 0;
}
}   // namespace f4m_141bd2eb0

// @f4 0x141bd2f30
// NiParticlesData::NiParticlesData   niparticlesdata.cpp:44
namespace f4m_141bd2f40 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
        : x(other.x)
        , y(other.y)
        , z(other.z)
    {
    }
};

extern "C" void* DAT_142e1a2f8;
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" void NiObject_ctor(void*);

struct NiObject {
    void* vftable;
    uint64_t refCount;

    NiObject()
    {
        NiObject_ctor(this);
    }
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound()
        : m_kCenter(NiPoint3_ZERO)
        , m_fRadius(0.0f)
    {
    }
};

struct NiParticlesData : NiObject {
    bool m_bIsOldRotatingParticlesObject;
    uint16_t m_usVertices;
    uint16_t m_usActive;
    uint8_t pad16[10];
    NiBound m_kBound;
    void* m_pkRotations;
    void* pPositions;
    void* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    void* m_pkRotationAxes;
    void* m_pkSubTextureOffsets;
    uint8_t* m_pucTextureIndices;
    uint32_t m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    uint16_t usFlags;

    NiParticlesData(uint16_t usVertices);
};

NiParticlesData::NiParticlesData(uint16_t usVertices)
    : NiObject()
    , m_usVertices(usVertices)
    , m_usActive((vftable = &DAT_142e1a2f8, 0))
    , m_kBound()
    , m_pkRotations(0)
    , pPositions(0)
    , pColors(0)
    , m_pfRadii(0)
    , m_pfSizes(0)
    , m_pfRotationAngles(0)
    , m_pkRotationAxes(0)
    , m_pkSubTextureOffsets(0)
    , m_pucTextureIndices(0)
    , m_uiSubTextureOffsetCount(0)
    , fAspectRatio(1.0f)
    , fSpeedToAspectAspect2(1.0f)
    , fSpeedToAspectSpeed1(1.0f)
    , fSpeedToAspectSpeed2(1.0f)
    , usFlags(0)
{
    m_bIsOldRotatingParticlesObject = false;
}
}   // namespace f4m_141bd2f40

// @f4 0x141bd2ff0
// NiParticlesData::NiParticlesData   niparticlesdata.cpp:77
namespace f4m_141bd3000 {
struct Object2;

struct NiParticlesData {
    void* vtable;
    uint64_t refCount;
    bool m_bIsOldRotatingParticlesObject;
    uint8_t pad11[0x1];
    uint16_t m_usVertices;
    int16_t m_usActive;
    uint8_t pad16[0xa];
    float boundX;
    float boundY;
    float boundZ;
    float boundRadius;
    void* m_pkRotations;
    void* pPositions;
    void* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    void* m_pkRotationAxes;
    void* m_pkSubTextureOffsets;
    uint8_t* m_pucTextureIndices;
    uint32_t m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    uint16_t usFlags;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int8_t DAT_142e1a2f8[];
void* NiObject_ctor(Object2*) throw();
NiParticlesData* NiParticlesData_ctor(NiParticlesData* self)
{
    auto t3 = (Object2*)self;
    NiObject_ctor((t3));
    auto t2 = (void**)self;
    (t2)[0] = DAT_142e1a2f8;
    auto t1 = (int8_t*)self;
    *(int32_t*)(0x12 + (t1)) = 0;
    self->boundX = NiPoint3_ZERO;
    self->boundY = DAT_145c08da4;
    self->boundZ = DAT_145c08da8;
    (&self->boundRadius)[0] = 0.0f;
    self->m_pkRotations = 0;
    self->pPositions = 0;
    self->pColors = 0;
    self->m_pfRadii = 0;
    self->m_pfSizes = 0;
    self->m_pfRotationAngles = 0;
    self->m_pkRotationAxes = 0;
    self->m_pkSubTextureOffsets = 0;
    self->m_pucTextureIndices = 0;
    (&self->m_uiSubTextureOffsetCount)[0] = 0;
    self->fAspectRatio = 1.0f;
    self->usFlags = 0;
    self->m_bIsOldRotatingParticlesObject = false;
    self->fSpeedToAspectAspect2 = 1.0f;
    self->fSpeedToAspectSpeed1 = 1.0f;
    self->fSpeedToAspectSpeed2 = 1.0f;
    return self;
}
}   // namespace f4m_141bd3000

// @f4 0x141bd30a0
// NiParticlesData::~NiParticlesData   niparticlesdata.cpp:91
namespace f4m_141bd30b0 {
extern "C" void NiFree_f(void* ptr);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* DAT_142e1a2f8;
extern "C" void* DAT_142c4cc38;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct Cls_141bd30b0 {
    void* vtable;
    uint8_t unk08[0x28];
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

extern "C" void NiParticlesData_dtor(Cls_141bd30b0* self)
{
    self->vtable = &DAT_142e1a2f8;
    NiFree_f(self->unk38);
    NiFree_f(self->unk40);
    NiFree_f(self->unk48);
    NiFree_f(self->unk50);
    NiFree_f(self->unk58);

    void* p30 = self->unk30;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p30, false);

    void* p60 = self->unk60;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p60, false);

    if (self->unk70 != nullptr) {
        NiFree_f(self->unk70);
    }
    if (self->unk68 != nullptr) {
        NiFree_f(self->unk68);
    }

    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141bd30b0

// @f4 0x141bd3190
// NiParticlesData::SortData::SortData   niparticlesdata.cpp:613
namespace f4m_141bd31a0 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" uint8_t DAT_142c49db8[];

struct Cls_141bd31a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x20];
    uint8_t unk30[0x20];
};

struct FunctorHolder_141bd31a0 {
    void* vtbl;
    void* allocator;
};

extern "C" Cls_141bd31a0* NiParticlesData_SortData_ctor(Cls_141bd31a0* self, uint32_t count, const uint32_t* src)
{
    self->unk00 = src[0];
    self->unk04 = src[1];
    self->unk08 = src[2];

    uint8_t* a = self->unk10;
    *reinterpret_cast<void**>(a) = nullptr;
    *reinterpret_cast<void**>(a + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(a + 0x10) = 0;
    BSTArrayBase_ctor(a + 0x18);

    void* vtbl = DAT_142c49db8;
    FunctorHolder_141bd31a0 f1;
    f1.vtbl = vtbl;
    f1.allocator = a;
    BSTArrayBase_InitialReserve(a + 0x18, &f1, count, 2);

    uint8_t* b = self->unk30;
    *reinterpret_cast<void**>(b) = nullptr;
    *reinterpret_cast<void**>(b + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(b + 0x10) = 0;
    BSTArrayBase_ctor(b + 0x18);

    f1.vtbl = vtbl;
    f1.allocator = b;
    BSTArrayBase_InitialReserve(b + 0x18, &f1, count, 4);

    return self;
}
}   // namespace f4m_141bd31a0

// @f4 0x141bd3260
// NiParticlesData::SortData::Sort   niparticlesdata.cpp:624
namespace f4m_141bd3270 {
// Builds the render order for a particle system: the vertices are first given the
// identity order 0..auiActive-1, then a depth per vertex is produced by projecting
// the vertex position onto the sort direction, and the order is sorted by that depth
// so the list can be drawn back to front. Depth sorting only makes sense with more
// than one vertex, and sorting zero or one vertex would be wasted work.


class NiPoint3 {
public:
    // Dot product: the projection of this point onto another.
    float operator*(const NiPoint3& point) const {
        return x*point.x+y*point.y+z*point.z;
    }
    float x, y, z;
};
class UshortArrayScrap : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    void clear() { if (data) size=0; }
    unsigned short& operator[](unsigned int index) { return static_cast<unsigned short*>(data)[index]; }
};
class FloatArrayScrap : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    void clear() { if (data) size=0; }
    float& operator[](unsigned int index) { return static_cast<float*>(data)[index]; }
};
class NiParticlesData {
public:
    class SortData {
    public:
        NiPoint3 SortDir;              // direction the depths are measured along
        UshortArrayScrap usRenderOrderA;   // vertex indices, back to front
        FloatArrayScrap fDepthA;           // depth of each vertex
        void Sort(unsigned int auiActive, const NiPoint3* apVerts);
    protected:
        void QuickSort(int left, int right);
    };
};

// src: PC_PDB_2019 0x141bd3270
void NiParticlesData::SortData::Sort(unsigned int auiActive, const NiPoint3* apVerts) {
    // Start from the identity order, so a failed or skipped sort still draws every vertex.
    usRenderOrderA.clear();
    usRenderOrderA.SetSize(auiActive);
    for (unsigned int index=0; index<auiActive; ++index)
        usRenderOrderA[index]=static_cast<unsigned short>(index);

    if (auiActive>1) {
        // One depth per vertex: how far along the sort direction it sits.
        fDepthA.clear();
        fDepthA.SetSize(auiActive);
        for (unsigned int index=0, count=auiActive; index<count; ++index)
            fDepthA[index]=SortDir*apVerts[index];

        // Order the indices by those depths, farthest first.
        QuickSort(0,auiActive-1);
    }
}
}   // namespace f4m_141bd3270

// @f4 0x141bd3570
// NiParticlesData::ReplaceRadii   niparticlesdata.cpp:126
namespace f4m_141bd3580 {
void NiFree_f(void* memory);  // NiFree

struct Object_141bd3580 {
    char unk00[0x48];
    void* buffer;  // 48
};

// src: reasoned; frees the old +0x48 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData_ReplaceRadii(Object_141bd3580* object, void* buffer)
{
    NiFree_f(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd3580

// @f4 0x141bd35a0
// NiParticlesData::ReplaceSizes   niparticlesdata.cpp:136
namespace f4m_141bd35b0 {
void NiFree_f(void* memory);  // NiFree

struct Object_141bd35b0 {
    char unk00[0x50];
    void* buffer;  // 50
};

// src: reasoned; frees the old +0x50 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData_ReplaceSizes(Object_141bd35b0* object, void* buffer)
{
    NiFree_f(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd35b0

// @f4 0x141bd35d0
// NiParticlesData::ReplaceRotations   niparticlesdata.cpp:146
namespace f4m_141bd35e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141bd35e0 {
    uint8_t unk00[0x30];
    void* ptr30;
};

extern "C" void NiParticlesData_ReplaceRotations(Cls_141bd35e0* self, void* value)
{
    void* old = self->ptr30;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, old, false);
    self->ptr30 = value;
}
}   // namespace f4m_141bd35e0

// @f4 0x141bd3640
// NiParticlesData::ReplaceRotationAngles   niparticlesdata.cpp:152
namespace f4m_141bd3650 {
void NiFree_f(void* memory);  // NiFree

struct Object_141bd3650 {
    char unk00[0x58];
    void* buffer;  // 58
};

// src: reasoned; frees the old +0x58 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData_ReplaceRotationAngles(Object_141bd3650* object, void* buffer)
{
    NiFree_f(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd3650

// @f4 0x141bd3670
// NiParticlesData::ReplaceRotationAxes   niparticlesdata.cpp:162
namespace f4m_141bd3680 {
struct Object;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void NiParticlesData_ReplaceRotationAxes(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u60;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u60 = auiArg1;
}
}   // namespace f4m_141bd3680

// @f4 0x141bd36e0
// NiParticlesData::ReplaceTextureIndices   niparticlesdata.cpp:169
namespace f4m_141bd36f0 {
void NiFree_f(void* memory);  // NiFree

struct Object_141bd36f0 {
    char unk00[0x70];
    void* buffer;  // 70
};

// src: reasoned; frees the old +0x70 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData_ReplaceTextureIndices(Object_141bd36f0* object, void* buffer)
{
    NiFree_f(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd36f0

// @f4 0x141bd3710
// NiParticlesData::ReplaceSubTextureOffsets   niparticlesdata.cpp:179
namespace f4m_141bd3720 {
void NiFree(void* pointer);

struct Object
{
    uint8_t unknown000[0x68];
    void* unknown068;
    uint8_t unknown070[0x8];
    uint32_t unknown078;
};

void NiParticlesData_ReplaceSubTextureOffsets(Object* object, void* replacement, uint32_t count)
{
    NiFree(object->unknown068);
    object->unknown068 = replacement;
    object->unknown078 = count < 0x100 ? count : 0x100;
}
}   // namespace f4m_141bd3720

// @f4 0x141bd3760
// NiParticlesData::RemoveParticle   niparticlesdata.cpp:189
namespace f4m_141bd3770 {
struct NiColorA
{
    float r, g, b, a;
};

struct NiQuaternion
{
    float m_fW, m_fX, m_fY, m_fZ;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// NiParticlesData  // src: PDB 1.10.155
struct NiParticlesData
{
    char base[0x14];
    unsigned short m_usActive;      // 0x14
    char pad0[0x1a];                // 0x16 - 0x2f
    NiQuaternion *m_pkRotations;    // 0x30
    NiPoint3 *pPositions;           // 0x38
    NiColorA *pColors;              // 0x40
    float *m_pfRadii;               // 0x48
    float *m_pfSizes;               // 0x50
    float *m_pfRotationAngles;      // 0x58
    NiPoint3 *m_pkRotationAxes;     // 0x60
    char pad1[8];                   // 0x68 - 0x6f (m_pkSubTextureOffsets)
    unsigned char *m_pucTextureIndices; // 0x70
};

// NiParticlesData::RemoveParticle  // src: PDB 1.10.155
void NiParticlesData_RemoveParticle(NiParticlesData *thisPtr, unsigned short usParticle)
{
    unsigned short active = thisPtr->m_usActive;
    if (active != 0)
    {
        unsigned short last = active - 1;
        if (usParticle != last)
        {
            thisPtr->pPositions[usParticle] = thisPtr->pPositions[last];
            NiPoint3 *positions = thisPtr->pPositions;
            positions[last].x = NiPoint3_ZERO;
            positions[last].y = DAT_145c08da4;
            positions[last].z = DAT_145c08da8;

            NiColorA *pColors = thisPtr->pColors;
            if (pColors != nullptr)
            {
                pColors[usParticle] = pColors[last];
            }
            float *m_pfRadii = thisPtr->m_pfRadii;
            if (m_pfRadii != nullptr)
            {
                m_pfRadii[usParticle] = m_pfRadii[last];
            }
            float *m_pfSizes = thisPtr->m_pfSizes;
            if (m_pfSizes != nullptr)
            {
                m_pfSizes[usParticle] = m_pfSizes[last];
            }
            NiQuaternion *m_pkRotations = thisPtr->m_pkRotations;
            if (m_pkRotations != nullptr)
            {
                m_pkRotations[usParticle] = m_pkRotations[last];
            }
            float *m_pfRotationAngles = thisPtr->m_pfRotationAngles;
            if (m_pfRotationAngles != nullptr)
            {
                m_pfRotationAngles[usParticle] = m_pfRotationAngles[last];
            }
            NiPoint3 *m_pkRotationAxes = thisPtr->m_pkRotationAxes;
            if (m_pkRotationAxes != nullptr)
            {
                m_pkRotationAxes[usParticle] = m_pkRotationAxes[last];
            }
            if (thisPtr->m_pucTextureIndices != nullptr)
            {
                thisPtr->m_pucTextureIndices[usParticle] = thisPtr->m_pucTextureIndices[last];
            }
        }
        --thisPtr->m_usActive;
    }
}
}   // namespace f4m_141bd3770

// @f4 0x141bd38e0
// NiParticlesData::CreateOldRotatingParticlesObject   niparticlesdata.cpp:245
namespace f4m_141bd38f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Object_141bd38f0
{
    char pad00[0x10];
    uint8_t flag;                       // 0x10
    char pad11[0x90 - 0x11];
};

Object_141bd38f0* NiParticlesData_ctor(void* memory) throw();

static inline Object_141bd38f0* Create_141bd38f0()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Object_141bd38f0* object = (Object_141bd38f0*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x90, 0, false);
    if (object)
        return NiParticlesData_ctor(object);
    return object;
}

Object_141bd38f0* NiParticlesData_CreateOldRotatingParticlesObject()
{
    Object_141bd38f0* object = Create_141bd38f0();
    object->flag = 1;
    return object;
}
}   // namespace f4m_141bd38f0

// @f4 0x141bd3970
// NiParticlesData::`scalar deleting destructor'
namespace f4m_141bd3980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiParticlesData;

void NiParticlesData_dtor(NiParticlesData* object);  // NiParticlesData's destructor

// src: RTTI (slot 0 of NiParticlesData's vtable, .?AVNiParticlesData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiParticlesData* object, unsigned int flags)
{
    NiParticlesData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bd3980

// @f4 0x141bd39d0
// NiParticlesData::CalculateNormals   niparticlesdata.inl:106
namespace f4m_141bd39e0 {
class NiParticlesData;

void NiParticlesData_CalculateNormals(NiParticlesData*)
{
}
}   // namespace f4m_141bd39e0

// @f4 0x141bd39e0
// BSTArray<unsigned short,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141bd39f0 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems()
{
}
}   // namespace f4m_141bd39f0

// @f4 0x141bd39f0
// NiParticlesData::GetActiveVertexCount   niparticlesdata.inl:101
namespace f4m_141bd3a00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
};

unsigned int NiParticlesData_GetActiveVertexCount(UnkObject* self) {
    return self->unk14;
}
}   // namespace f4m_141bd3a00

// @f4 0x141bd3a00
// NiParticlesData::GetRTTI   niparticlesdata.h:38
namespace f4m_141bd3a10 {
struct NiRTTI;
extern const NiRTTI NiParticlesData_ms_RTTI;

class NiParticlesData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticlesData::GetRTTI() const
{
    return &NiParticlesData_ms_RTTI;
}
}   // namespace f4m_141bd3a10

// @f4 0x141bd3a10
// NiParticlesData::SetActiveVertexCount   niparticlesdata.inl:93
namespace f4m_141bd3a20 {
struct Object_141bd3a20 {
    char unk00[0x12];
    unsigned short limit;    // 12
    unsigned short current;  // 14
};

// src: reasoned; sets the current value, capped at the limit. Name unknown.
void NiParticlesData_SetActiveVertexCount(Object_141bd3a20* object, unsigned short value)
{
    object->current = value <= object->limit ? value : object->limit;
}
}   // namespace f4m_141bd3a20

// @f4 0x141bd3a20
// BSTArray<unsigned short,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_141bd3a30 {
struct Ushort;  // ushort
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UshortArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 2  /* sizeof(ushort) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 2  /* sizeof(ushort) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141bd3a30

// @f4 0x142aeff60
// `dynamic initializer for 'NiParticlesData::ms_RTTI''   niparticlesdata.cpp:21
namespace f4m_142aeff70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticlesData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticlesData type by name.  src: STRING "NiParticlesData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiParticlesData_ms_RTTI, "NiParticlesData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aeff70
