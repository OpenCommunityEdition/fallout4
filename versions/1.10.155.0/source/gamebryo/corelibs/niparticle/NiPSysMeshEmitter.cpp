#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <stddef.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x141c588c0
// NiPSysMeshEmitter::CreateClone   nipsysmeshemitter.cpp:591
namespace f4m_141c588d0 {
// NiPSysMeshEmitter::CreateClone (vtable slot 26): makes a new mesh emitter on
// the game heap (memory context 0x3E, 16-byte aligned), copies the base emitter
// members, the mesh array grow size, the emission settings and the emit axis.

extern __declspec(thread) uint32_t etMemContextS;

struct NiObject;
struct NiCloningProcess;

struct EmitterMeshArray_FUN_141c588d0
{
	void* vtbl;             // +0x00
	void* data;             // +0x08
	uint16_t capacity;      // +0x10
	uint16_t freeIndex;     // +0x12
	uint16_t size;          // +0x14
	uint16_t growBy;        // +0x16
};

struct NiPSysMeshEmitter
{
	void* vtbl;
	char pad08[0x98];
	bool dirty;                             // +0xA0
	char padA1[0xF];
	EmitterMeshArray_FUN_141c588d0 meshes;  // +0xB0
	char padC8[0x18];
	uint32_t initVelocityType;              // +0xE0
	uint32_t emissionType;                  // +0xE4
	char padE8[8];
	__m128 emissionAxis;                    // +0xF0
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysMeshEmitter* NiPSysMeshEmitter_ctor(void* memory);
void NiPSysEmitter_CopyMembers(void* self, void* clone, void* cloning);
void NiTArray_SetSize(EmitterMeshArray_FUN_141c588d0* array, uint16_t growBy);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c588d0
{
	explicit ContextSave_FUN_141c588d0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysMeshEmitter_CreateClone(NiPSysMeshEmitter* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c588d0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysMeshEmitter), 0x10, true);
	NiPSysMeshEmitter* clone;
	if (memory)
		clone = NiPSysMeshEmitter_ctor(memory);
	else
		clone = 0;
	NiPSysEmitter_CopyMembers(self, clone, cloning);
	NiTArray_SetSize(&clone->meshes, self->meshes.freeIndex);
	clone->initVelocityType = self->initVelocityType;
	clone->emissionType = self->emissionType;
	_mm_store_ps((float*)&clone->emissionAxis, _mm_load_ps((float*)&self->emissionAxis));
	clone->dirty = true;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c588d0

// @f4 0x141c589d0
// NiPSysMeshEmitter::CopyMembers   nipsysmeshemitter.cpp:595
namespace f4m_141c589e0 {
uint64_t NiPSysEmitter_CopyMembers();
uint64_t NiTArray_SetSize(uint64_t, uint32_t);

uint32_t NiPSysMeshEmitter_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    NiPSysEmitter_CopyMembers();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0xc2);
    NiTArray_SetSize(arg2 + 0xb0, static_cast<uint32_t>(value2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe0);
    *reinterpret_cast<uint32_t*>(arg2 + 0xe0) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe4);
    *reinterpret_cast<uint32_t*>(arg2 + 0xe4) = value6;
    const __m128 value8 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0xf0));
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0xf0), value8);
    *reinterpret_cast<uint8_t*>(arg2 + 0xa0) = 1;
    return value6;
}
}   // namespace f4m_141c589e0

// @f4 0x141c58a40
// NiPSysMeshEmitter::LoadBinary   nipsysmeshemitter.cpp:640
namespace f4m_141c58a50 {
// NiPSysMeshEmitter::LoadBinary (vtable slot 27): loads the base emitter
// data, the mesh link array, the initial velocity and emission types and the
// emission axis.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysMeshEmitter
{
	char pad00[0xE0];
	uint32_t velocityType;   // +0xE0
	uint32_t emissionType;   // +0xE4
	char padE8[8];
	NiPoint3 emissionAxis;   // +0xF0
};

void NiPSysEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream* stream);
void NiStream_ReadMultipleLinkIDs(NiStream* stream);

void NiPSysMeshEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream* stream)
{
	NiPSysEmitter_LoadBinary(self, stream);
	NiStream_ReadMultipleLinkIDs(stream);
	StreamRead(stream, &self->velocityType, 4);
	StreamRead(stream, &self->emissionType, 4);
	NiPoint3_LoadBinary(&self->emissionAxis, stream);
}
}   // namespace f4m_141c58a50

// @f4 0x141c58bc0
// NiPSysMeshEmitter::RegisterStreamables   nipsysmeshemitter.cpp:679
namespace f4m_141c58bd0 {
// src: PC_PDB_2019 0x141c58bd0
class NiStream;

class NiPSysMeshEmitter
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool NiPSysEmitter_RegisterStreamables(NiPSysMeshEmitter* emitter, NiStream& kStream);

// src: PC_PDB_2019 0x141c58bd0
bool NiPSysMeshEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysEmitter_RegisterStreamables(this, kStream);
}
}   // namespace f4m_141c58bd0

// @f4 0x141c58bd0
// NiPSysMeshEmitter::SaveBinary   nipsysmeshemitter.cpp:684
namespace f4m_141c58be0 {
class NiBinaryStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t position;
};

class NiObject;

class NiStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void SaveLinkID(NiObject* object);

    uint8_t unk08[0x3a0 - 8];
    NiBinaryStream* output;
};

__forceinline void WriteValue(NiStream* stream, const void* value) {
    NiBinaryStream* output = stream->output;
    output->position += output->Write(value, 4);
}

struct NiBoundData {
    void NiPoint3_SaveBinary(NiStream* stream);
};

struct NiSkinPartitionHolder {
    void NiPSysEmitter_SaveBinary(NiStream* stream);
    void NiPSysMeshEmitter_SaveBinary(NiStream* stream);

    uint8_t unk00[0xb8];
    NiObject** objects;
    uint8_t unkc0[2];
    uint16_t objectCount;
    uint8_t unkc4[0x1c];
    uint32_t first;
    uint32_t second;
    uint8_t unke8[8];
    NiBoundData bound;
};

// Saves the holder to the stream.
void NiSkinPartitionHolder::NiPSysMeshEmitter_SaveBinary(NiStream* stream) {
    NiPSysEmitter_SaveBinary(stream);
    uint32_t count = objectCount;
    WriteValue(stream, &count);
    for (uint32_t i = 0; i < count; ++i) {
        stream->SaveLinkID(objects[i]);
    }
    WriteValue(stream, &first);
    WriteValue(stream, &second);
    bound.NiPoint3_SaveBinary(stream);
}
}   // namespace f4m_141c58be0

// @f4 0x141c590a0
// NiPSysMeshEmitter::AddGeometryEmitter   nipsysmeshemitter.cpp:565
namespace f4m_141c590b0 {
// src: PC_PDB_2019 0x141c590b0

class BSTriShape {
public:
    virtual ~BSTriShape();
    virtual void Delete();

    void IncRefCount() {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            Delete();
    }

private:
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_object(object) {}

    T* m_object;
};

template <class T>
class NiTNewInterface {};

template <class T, class Alloc>
class NiTArray {
public:
    unsigned int AddFirstEmpty(const T& element);
};

class NiPSysMeshEmitter {
public:
    void AddGeometryEmitter(BSTriShape* pkGeomEmitter);

private:
    char reservedBeforeChanged[0xa0];
    bool bGeomListChanged;
    char reservedBeforeEmitters[0xf];
    NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > m_kGeomEmitterArray;
};

void NiPSysMeshEmitter::AddGeometryEmitter(BSTriShape* pkGeomEmitter) {
    if (!pkGeomEmitter)
        return;

    NiPointer<BSTriShape> emitter(pkGeomEmitter);
    pkGeomEmitter->IncRefCount();
    m_kGeomEmitterArray.AddFirstEmpty(emitter);
    pkGeomEmitter->DecRefCount();
    bGeomListChanged = true;
}
}   // namespace f4m_141c590b0

// @f4 0x141c59100
// NiPSysMeshEmitter::AddNiGeometryEmitter   nipsysmeshemitter.cpp:577
namespace f4m_141c59110 {
struct RefObject_141c59110
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;

    long refCount;
};

struct OwnerObject_141c59110
{
    uint8_t unk00[0xc8];
    void* listener;
};

void NiTArray_AddFirstEmpty(void* self, RefObject_141c59110** object);

void NiPSysMeshEmitter_AddNiGeometryEmitter(OwnerObject_141c59110* owner, RefObject_141c59110* object)
{
    if (object != 0)
    {
        RefObject_141c59110* current = object;
        _InterlockedIncrement(&object->refCount);
        NiTArray_AddFirstEmpty((uint8_t*)owner + 0xc8, &current);
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk08();
    }
}
}   // namespace f4m_141c59110

// @f4 0x141c593d0
// NiPSysMeshEmitter::QEmitRateMultiplier   nipsysmeshemitter.cpp:198
namespace f4m_141c593e0 {
struct Emitter_141c593e0 {
    char pad[0xa0];
    bool dirty;
    float value;
    bool enabled;
};

void NiPSysMeshEmitter_RecomputeCDFs(Emitter_141c593e0* self);

float NiPSysMeshEmitter_QEmitRateMultiplier(Emitter_141c593e0* self)
{
    if (self->enabled) {
        if (self->dirty) {
            NiPSysMeshEmitter_RecomputeCDFs(self);
            self->dirty = false;
        }
        return powf(self->value * 0.00004f, 0.33333f);
    }
    return 1.0f;
}
}   // namespace f4m_141c593e0

// @f4 0x141c59430
// NiPSysMeshEmitter::QRadiusMultiplier   nipsysmeshemitter.cpp:212
namespace f4m_141c59440 {
extern "C" float powf(float, float);

class NiPSysMeshEmitter
{
    char pad0[0x98];
protected:
    bool bGeomListChanged;            // 0xA0
    float fSurfaceArea;               // 0xA4
    bool bUseEmitterSizeAdjustments;  // 0xA8
    void RecomputeCDFs();
    virtual float QRadiusMultiplier();
};

// src: PC_PDB_2019 0x141c59440
float NiPSysMeshEmitter::QRadiusMultiplier()
{
    if (bUseEmitterSizeAdjustments)
    {
        if (bGeomListChanged)
        {
            RecomputeCDFs();
            bGeomListChanged = false;
        }

        return powf(fSurfaceArea * 4e-5f, 0.33333f);
    }

    return 1.0f;
}
}   // namespace f4m_141c59440

// @f4 0x141c59490
// NiPSysMeshEmitter::ComputeInitialPositionAndVelocity   nipsysmeshemitter.cpp:227
namespace f4m_141c594a0 {
struct Mesh_141c594a0
{
    char pad000[0x140];
    void* data;                 // 0x140
};

struct Slot_141c594a0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class NiPSysMeshEmitter_141c594a0
{
public:
    void NiPSysMeshEmitter_ComputeInitialPositionAndVelocity(void* a, void* b);

    void NiPSysMeshEmitter_EmitFromFace(Mesh_141c594a0* mesh, Slot_141c594a0* slot, void* a, void* b);
    void NiPSysMeshEmitter_EmitFromSkinnedVertex(Mesh_141c594a0* mesh, void* a, void* b);
    void NiPSysMeshEmitter_EmitFromSkinnedFace(Mesh_141c594a0* mesh, Slot_141c594a0* slot, void* a, void* b);
    void NiPSysMeshEmitter_RecomputeCDFs();

    char pad000[0x70];
    void* source;               // 0x70
    char pad078[0x10];
    Slot_141c594a0* slots;      // 0x88
    char pad090[0x10];
    uint8_t dirty;              // 0xa0
    char pad0a1[0x17];
    Mesh_141c594a0** meshes;    // 0xb8
    char pad0c0[4];
    uint16_t meshCount;         // 0xc4
    char pad0c6[0x1e];
    uint32_t mode;              // 0xe4
};

uint32_t WeightedRandom_BinarySearch_f(void* source, uint32_t count);

void NiPSysMeshEmitter_141c594a0::NiPSysMeshEmitter_ComputeInitialPositionAndVelocity(void* a, void* b)
{
    uint32_t count = meshCount;
    if (count)
    {
        if (dirty)
        {
            NiPSysMeshEmitter_RecomputeCDFs();
            dirty = 0;
        }
        uint32_t index = WeightedRandom_BinarySearch_f(source, count);
        if (index < meshCount)
        {
            Mesh_141c594a0* mesh = meshes[index];
            if (mesh)
            {
                void* data = mesh->data;
                switch (mode)
                {
                case 1:
                case 3:
                    if (data)
                        NiPSysMeshEmitter_EmitFromSkinnedFace(mesh, &slots[index], a, b);
                    else
                        NiPSysMeshEmitter_EmitFromFace(mesh, &slots[index], a, b);
                    break;
                case 2:
                case 4:
                    break;
                default:
                    if (data)
                        NiPSysMeshEmitter_EmitFromSkinnedVertex(mesh, a, b);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_141c594a0

// @f4 0x141c5a0d0
// NiPSysMeshEmitter::RecomputeCDFs   nipsysmeshemitter.cpp:112
namespace f4m_141c5a0e0 {
#define NDEBUG
#define BS_USE_DIRECTX_MATH
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


class NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};

template<class T, class Owner> class NiTFlags { public: T Flags; };
class NiTimeController;
class NiExtraDataContainer;
class NiBinaryExtraData : public NiExtraData
{
public:
    char* m_pcBinaryData;
    unsigned int m_uiSize;
};
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
class NiNode;
class NiCollisionObject;
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};
class NiProperty;
namespace BSSkin { class Instance; }
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};
class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};
class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};
class NiColorA { public: float r, g, b, a; };
class NiPSysEmitter : public NiPSysModifier
{
public:
    float fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    NiColorA m_kInitialColor;
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fScale;
};
template<class T> class NiTNewInterface {};
template<class T, class Policy> class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};
template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};
class NiGeometry;
class NiPSysMeshEmitter : public NiPSysEmitter
{
protected:
    void RecomputeCDFs();
public:
    // PDB names and32-bit field storage; exact underlying signedness inferred.
    enum InitialVelocityType : int;
    enum MeshEmissionType : int;
    BSTArray<float, BSTArrayHeapAllocator> GeomAreaCDF;
    BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> TriangleAreaCDF;
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry> > m_kNiGeomEmitterArray;
    InitialVelocityType m_eInitVelocityType;
    MeshEmissionType m_eEmissionType;
    // The owning layout places this real aligned point at 0xf0.
    __declspec(align(16)) NiPoint3A m_kEmitAxis;
};

extern BSFixedString BSPositionData_TagS;
extern const __m128 DirectX_g_XMInfinity;
extern const char DAT_142e25f60[];
namespace BSCoreMessage { void Assert(const char* apMessage, ...); }

// Existing member ABIs whose declarations are not in the generic shared array header.
bool BSTArray_SetSize(BSTArray<float, BSTArrayHeapAllocator>*, unsigned int);
bool BSTArray_SetSize_2(BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>*, unsigned int);

namespace {
// Q14: the three half-float components of a position written into a 16-byte aligned point
void ConvertHALFToVector(DirectX::XMFLOAT4A& aPoint, const unsigned short* apHalfs)
{
    using DirectX::PackedVector::XMConvertHalfToFloat;
    aPoint.x = XMConvertHalfToFloat(apHalfs[0]);
    aPoint.y = XMConvertHalfToFloat(apHalfs[1]);
    aPoint.z = XMConvertHalfToFloat(apHalfs[2]);
}

// Q14: the length of a SIMD point, zero when infinite
inline float LengthXM(const __m128& aXM)
{
    __m128 length = DirectX::XMVector3Length(aXM);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

// Q14: the float array's inline SetSize (clear when empty, grow through the heap allocator)
void ResizeTriangleCDF(BSTArray<float, BSTArrayHeapAllocator>& array, unsigned int count)
{
    if (count == 0)
    {
        if (array.QBuffer()) array.size = 0;
    }
    else if (count != array.size && count > array.capacity)
    {
        bool allocated;
        if (array.capacity == 0)
            allocated = array.Allocate(count, sizeof(float));
        else
            allocated = array.Reallocate(count, array.size, 0, 0, sizeof(float));
        if (!allocated) return;
    }
    array.size = count;
}
// Q14: the float array's element access through its buffer
float& CDFItem(BSTArray<float, BSTArrayHeapAllocator>& array, unsigned int index)
{
    return static_cast<float*>(array.QBuffer())[index];
}
}

static_assert(sizeof(NiObjectNET) == 40 && sizeof(NiAVObject) == 288
              && sizeof(BSGeometry) == 352 && sizeof(BSTriShape) == 368, "PDB scene layouts");
static_assert(sizeof(NiPSysModifier) == 48 && sizeof(NiPSysEmitter) == 112
              && sizeof(NiPSysMeshEmitter) == 256, "PDB emitter layouts");

// src: PC_PDB_2019 0x141c5a0e0
void NiPSysMeshEmitter::RecomputeCDFs()
{
    using namespace DirectX;
    unsigned int geometryCount = m_kGeomEmitterArray.m_usSize;
    if (TriangleAreaCDF.size < geometryCount)
        BSTArray_SetSize_2(&TriangleAreaCDF, geometryCount);
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        BSTriShape* shape = m_kGeomEmitterArray.m_pBase[i];
        const unsigned int triangleCount = shape->TriangleCount;
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        ResizeTriangleCDF(cdf, triangleCount);
        const unsigned int vertexCount = shape->VertexCount;
        const NiBinaryExtraData* extra = static_cast<const NiBinaryExtraData*>(
            shape->GetExtraData(BSPositionData_TagS));
        if (!extra)
        {
            BSCoreMessage::Assert(DAT_142e25f60, shape, shape->m_kName.QString());
            memset(cdf.QBuffer(), 0, cdf.size * sizeof(float));
        }
        else
        {
            const unsigned short* positions = reinterpret_cast<const unsigned short*>(extra->m_pcBinaryData);
            const float scale = shape->m_kWorld.m_fScale;
            const unsigned short* normals = positions + vertexCount * 3;
            for (unsigned int j = 0; j < triangleCount; ++j)
            {
                const unsigned short* indices = normals + vertexCount * 3;
                // Q14: the triangle's first index as a 64-bit offset
                const size_t k = j * 3;
                const unsigned int i0 = indices[k];
                const unsigned int i1 = indices[k + 1];
                const unsigned int i2 = indices[k + 2];
                XMFLOAT4A vertex0, vertex1, vertex2;
                ConvertHALFToVector(vertex0, positions + i0 * 3u);
                ConvertHALFToVector(vertex1, positions + i1 * 3u);
                ConvertHALFToVector(vertex2, positions + i2 * 3u);
                XMVECTOR normal = XMVector3Cross(XMVectorSubtract(XMLoadFloat4A(&vertex1), XMLoadFloat4A(&vertex0)), XMVectorSubtract(XMLoadFloat4A(&vertex2), XMLoadFloat4A(&vertex0)));
                static_cast<float*>(cdf.QBuffer())[j] = LengthXM(normal) * scale;


            }
            for (unsigned int j = 1; j < triangleCount; ++j)
                CDFItem(cdf, j) += CDFItem(cdf, j - 1);
        }
    }
    geometryCount = m_kGeomEmitterArray.m_usSize;
    if (GeomAreaCDF.size < geometryCount)
        BSTArray_SetSize(&GeomAreaCDF, geometryCount);
    fSurfaceArea = 0.0f;
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        const float area = CDFItem(cdf, cdf.size - 1);
        fSurfaceArea += area;
        CDFItem(GeomAreaCDF, i) = area;
    }
    for (unsigned int i = 1; i < geometryCount; ++i)
        CDFItem(GeomAreaCDF, i) += CDFItem(GeomAreaCDF, i - 1);
    for (unsigned int i = 0; i < geometryCount; ++i)
        CDFItem(GeomAreaCDF, i) = CDFItem(GeomAreaCDF, i) / fSurfaceArea;
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        const BSTriShape* shape = m_kGeomEmitterArray.m_pBase[i];
        const unsigned int triangleCount = shape->TriangleCount;
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        const float area = CDFItem(cdf, cdf.size - 1);
        for (unsigned int j = 0; j < triangleCount; ++j)

            CDFItem(cdf, j) *= (1.0f / area);


    }
}
}   // namespace f4m_141c5a0e0

// @f4 0x141c5ab60
// `anonymous namespace'::WeightedRandom_BinarySearch   nipsysmeshemitter.cpp:82
namespace f4m_141c5ab70 {
extern "C" float BSRandom_Float0To1();

// Locates a generated value within a sorted array of floats, returning the
// index of a match or the position at which the value belongs.
int WeightedRandom_BinarySearch_f(float* values, int count)
{
    if (count == 1)
        return 0;

    float value = BSRandom_Float0To1();
    int low = 0;
    int high = count - 1;
    if (high < 0)
        return 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        float x = values[mid];

        // A gap immediately before this element fixes the insertion point.
        if (x > value && (mid == 0 || value > values[mid - 1]))
            return mid;

        if (!(x >= value))
            low = mid + 1;
        else if (x > value)
            high = mid - 1;
        else
            return mid;
    }
    return 0;
}
}   // namespace f4m_141c5ab70

// @f4 0x141c5aea0
// CreateNS_NiPSysMeshEmitter::Create   nipsysmeshemitter.cpp:637
namespace f4m_141c5aeb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysMeshEmitter_CreateObject();

void CreateNS_NiPSysMeshEmitter_Create(void)
{
    NiPSysMeshEmitter_CreateObject();
    return;
}
}   // namespace f4m_141c5aeb0

// @f4 0x141c5aeb0
// NiBinaryStreamLoadEnum<enum NiPSysMeshEmitter::InitialVelocityType>   nibinaryloadsave.h:77
namespace f4m_141c5aec0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_f(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c5aec0

// @f4 0x141c5aed0
// NiBinaryStreamLoadEnum<enum NiPSysMeshEmitter::MeshEmissionType>   nibinaryloadsave.h:77
namespace f4m_141c5aee0 {
// Data stream with a running position; reads go through its sixth virtual function.
class DataStream
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual uint64_t ReadBytes(void* buffer, uint32_t size);

    uint64_t position;  // 0x08

    void NiBinaryStreamLoadEnum_2(uint32_t* value);
};

// Reads a 32-bit value and advances the position by the bytes read.
void DataStream::NiBinaryStreamLoadEnum_2(uint32_t* value)
{
    position += ReadBytes(value, sizeof(*value));
}
}   // namespace f4m_141c5aee0

// @f4 0x141c5aef0
// NiBinaryStreamSaveEnum<enum NiPSysMeshEmitter::InitialVelocityType>   nibinaryloadsave.h:130
namespace f4m_141c5af00 {
struct PositionTrackingStream141c5af00 {
    typedef size_t (*Transfer)(PositionTrackingStream141c5af00*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c5af00(PositionTrackingStream141c5af00* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c5af00

// @f4 0x141c5af10
// NiBinaryStreamSaveEnum<enum NiPSysMeshEmitter::MeshEmissionType>   nibinaryloadsave.h:130
namespace f4m_141c5af20 {
struct PositionTrackingStream141c5af20 {
    typedef size_t (*Transfer)(PositionTrackingStream141c5af20*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c5af20(PositionTrackingStream141c5af20* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c5af20

// @f4 0x141c5af30
// NiStreamLoadEnum<enum NiPSysMeshEmitter::InitialVelocityType>   nistream.inl:42
namespace f4m_141c5af40 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_f(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c5af40

// @f4 0x141c5af60
// NiStreamLoadEnum<enum NiPSysMeshEmitter::MeshEmissionType>   nistream.inl:42
namespace f4m_141c5af70 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_2(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c5af70

// @f4 0x141c5af90
// NiStreamSaveEnum<enum NiPSysMeshEmitter::InitialVelocityType>   nistream.inl:69
namespace f4m_141c5afa0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveEnum_f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c5afa0

// @f4 0x141c5afc0
// NiStreamSaveEnum<enum NiPSysMeshEmitter::MeshEmissionType>   nistream.inl:69
namespace f4m_141c5afd0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveEnum_2(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c5afd0

// @f4 0x141c5aff0
// BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141c5b000 {
// Constructor helper calls.  src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
// constructor: initializes the allocator base and the element-count base.  src: PDB 1.10.155
struct FloatArrayArray {
    BSTArrayHeapAllocator allocator; // offset 0
    BSTArrayBase base;               // offset 0x10
};

FloatArrayArray* BSTArray_ctor(FloatArrayArray* self) {
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141c5b000

// @f4 0x141c5b040
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >   nitarray.inl:19
namespace f4m_141c5b050 {
// NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_BSTriShape {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (src: RTTI)
extern const void* const DAT_142e25d78[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_Allocate(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>(maxSize, growBy)
NiTArray_NiPointer_BSTriShape* ConstructNiTArray_NiPointer_BSTriShape(NiTArray_NiPointer_BSTriShape* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e25d78;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiTNewInterface_Allocate(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c5b050

// @f4 0x141c5b090
// NiTArray<NiPointer<NiGeometry>,NiTNewInterface<NiPointer<NiGeometry> > >::NiTArray<NiPointer<NiGeometry>,NiTNewInterface<NiPointer<NiGeometry> > >   nitarray.inl:19
namespace f4m_141c5b0a0 {
// NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiGeometry {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (src: RTTI)
extern const void* const DAT_142e25d98[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_Allocate_2(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>(maxSize, growBy)
NiTArray_NiPointer_NiGeometry* ConstructNiTArray_NiPointer_NiGeometry(NiTArray_NiPointer_NiGeometry* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e25d98;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiTNewInterface_Allocate_2(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c5b0a0

// @f4 0x141c5b0e0
// NiTObjectArray<NiPointer<BSTriShape> >::NiTObjectArray<NiPointer<BSTriShape> >   nitarray.inl:464
namespace f4m_141c5b0f0 {
// src: RTTI (the vftable names the element type as NiPointer<BSTriShape>)
class BSTriShape {};
template <class T> class NiPointer {};
template <class T> class NiTNewInterface {};

// Allocates and zero-fills the element block for the requested capacity.
void* NiTNewInterface_Allocate(uint32_t count);

#pragma pack(push, 2)
// src: RTTI (vftable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>)
template <class T, class Alloc>
class NiTArray {
public:
    NiTArray(uint16_t count, uint16_t growBy);
    virtual void Unk00() {}
    T* m_pBase;
    uint16_t m_uiSize;
    uint32_t m_uiAllocated;
    uint16_t m_uiGrowBy;
};

// src: RTTI (vftable of NiTObjectArray<NiPointer<BSTriShape>>)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(uint16_t count, uint16_t growBy)
        : NiTArray<T, NiTNewInterface<T> >(count, growBy) {}
};
#pragma pack(pop)

template <class T, class Alloc>
NiTArray<T, Alloc>::NiTArray(uint16_t count, uint16_t growBy)
{
    m_uiSize = count;
    m_uiGrowBy = growBy;
    m_uiAllocated = 0;
    if (count)
        m_pBase = static_cast<T*>(NiTNewInterface_Allocate(count));
    else
        m_pBase = nullptr;
}

template class NiTObjectArray<NiPointer<BSTriShape> >;
}   // namespace f4m_141c5b0f0

// @f4 0x141c5b140
// NiTObjectArray<NiPointer<NiGeometry> >::NiTObjectArray<NiPointer<NiGeometry> >   nitarray.inl:464
namespace f4m_141c5b150 {
struct NiTArray_NiGeometry_141c5b150 { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const DAT_142e25d98[]; extern const void* const DAT_142e25da8[];
void* NiTNewInterface_Allocate_2(size_t count);
NiTArray_NiGeometry_141c5b150* ConstructNiTObjectArray_NiPointer_NiGeometry(NiTArray_NiGeometry_141c5b150* a, uint16_t maxSize, uint16_t growBy) { a->vtable = DAT_142e25d98; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)NiTNewInterface_Allocate_2(maxSize); else a->m_pBase = nullptr; a->vtable = DAT_142e25da8; return a; }
}   // namespace f4m_141c5b150

// @f4 0x141c5b1a0
// BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::~BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141c5b1b0 {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void BSTArray_dtor(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            BSTArrayBase_dtor(&item->base);
            BSTArrayHeapAllocator_dtor(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_141c5b1b0

// @f4 0x141c5b2e0
// NiPSysMeshEmitter::~NiPSysMeshEmitter
namespace f4m_141c5b2f0 {
class NiGeometry;
class BSTriShape;

template<class T> class NiPointer {
public:
    T* object;
};

void NiTNewInterface_Deallocate(NiPointer<NiGeometry>* items);
void NiTNewInterface_Deallocate_2(NiPointer<BSTriShape>* items);

template<class T> class NiTNewInterface {
public:
    static void Deallocate(T* items);
};

template<> inline void NiTNewInterface<NiPointer<NiGeometry> >::Deallocate(NiPointer<NiGeometry>* items) {
    NiTNewInterface_Deallocate(items);
}

template<> inline void NiTNewInterface<NiPointer<BSTriShape> >::Deallocate(NiPointer<BSTriShape>* items) {
    NiTNewInterface_Deallocate_2(items);
}

template<class T, class Alloc> class NiTArray {
public:
    __forceinline virtual ~NiTArray() {
        Alloc::Deallocate(base);
    }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t escapeSize;
    uint16_t growBy;
};

typedef NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > > GeometryArray;
typedef NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > TriShapeArray;

struct ShapeGroup;
void BSTArray_dtor(ShapeGroup* group);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ShapeGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct GeometryCollector;
void NiPSysModifier_dtor(GeometryCollector* collector);

struct ShapeArray {
    __forceinline void Destroy() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct GeometryCollector {
    void NiPSysMeshEmitter_dtor();

    uint8_t unk00[0x70];
    ShapeArray array;
    ShapeGroup group;
    TriShapeArray shapes;
    GeometryArray geometries;
};

// Destroys the members, then the base.
void GeometryCollector::NiPSysMeshEmitter_dtor() {
    geometries.GeometryArray::~GeometryArray();
    shapes.TriShapeArray::~TriShapeArray();
    BSTArray_dtor(&group);
    array.Destroy();
    NiPSysModifier_dtor(this);
}
}   // namespace f4m_141c5b2f0

// @f4 0x141c5b370
// NiPSysMeshEmitter::operator new   nipsysmeshemitter.h:38
namespace f4m_141c5b380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiPSysMeshEmitter_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141c5b380

// @f4 0x141c5b3c0
// NiPSysMeshEmitter::operator delete   nipsysmeshemitter.h:38
namespace f4m_141c5b3d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiPSysMeshEmitter_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141c5b3d0

// @f4 0x141c5b400
// NiPointer<NiGeometry>::operator=   nismartpointer.h:143
namespace f4m_141c5b410 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c5b410

// @f4 0x141c5b490
// NiPointer<BSTriShape>::`vector deleting destructor'
namespace f4m_141c5b4a0 {
// src: PC_PDB_2019 0x141c5b4a0

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct BSTriShape
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(BSTriShape* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(BSTriShape*))vt[1])(o);
        }
    }
}

void* DestroyBSTriShapePointers(NiPointer<BSTriShape>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<BSTriShape>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c5b4a0

// @f4 0x141c5b580
// NiPointer<NiGeometry>::`vector deleting destructor'
namespace f4m_141c5b590 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_vector_deleting_destructor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c5b590

// @f4 0x141c5b670
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::`scalar deleting destructor'
namespace f4m_141c5b680 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e25d78;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_Deallocate_2(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e25d78;
    NiTNewInterface_Deallocate_2(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c5b680

// @f4 0x141c5b6e0
// NiTArray<NiPointer<NiGeometry>,NiTNewInterface<NiPointer<NiGeometry> > >::`scalar deleting destructor'
namespace f4m_141c5b6f0 {
// The NiTArray vtable address installed by the deleting destructor.  src: RTTI (class key) via the shared symbol map
extern "C" uint8_t DAT_142e25d98[];

// Releases the array's elements and its backing block.  src: reasoned name
extern "C" void NiTNewInterface_Deallocate(void* elements);

extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// The array object being destroyed: the vtable and the element block pointer.  src: reasoned name
struct NiGeometryArray {
    void* vtable;       // 0x00
    void* elements;     // 0x08
};

// Tears down the array, releases its elements and returns the block to the engine heap when the low flag bit is
// set.  src: reasoned name
void* NiGeometryArray_Delete(NiGeometryArray* self, uint32_t flags)
{
    *(void**)self = DAT_142e25d98;
    NiTNewInterface_Deallocate(self->elements);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_141c5b6f0

// @f4 0x141c5b750
// NiTObjectArray<NiPointer<BSTriShape> >::`scalar deleting destructor'
namespace f4m_141c5b760 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e25d78;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_Deallocate_2(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e25d78;
    NiTNewInterface_Deallocate_2(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c5b760

// @f4 0x141c5b7c0
// NiTObjectArray<NiPointer<NiGeometry> >::`scalar deleting destructor'
namespace f4m_141c5b7d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e25d98;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_scalar_deleting_destructor_2(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e25d98;
    NiTNewInterface_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c5b7d0

// @f4 0x141c5b830
// NiPSysMeshEmitter::`scalar deleting destructor'
namespace f4m_141c5b840 {
extern int DAT_1438cce00;      // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void NiPSysMeshEmitter_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* NiPSysMeshEmitter_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NiPSysMeshEmitter_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141c5b840

// @f4 0x141c5b8a0
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::Add   nitarray.inl:203
namespace f4m_141c5b8b0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_Add(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize(object, count + object->unknown016, capacity);
    NiTArray_SetAt(object, count, source);
    return count;
}
}   // namespace f4m_141c5b8b0

// @f4 0x141c5b8f0
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::AddFirstEmpty   nitarray.inl:209
namespace f4m_141c5b900 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTriShape : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141c5b900
template <>
unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::AddFirstEmpty(const NiPointer<BSTriShape>& element)
{
    if (element == NiPointer<BSTriShape>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<BSTriShape>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace f4m_141c5b900

// @f4 0x141c5b9d0
// NiTArray<NiPointer<NiGeometry>,NiTNewInterface<NiPointer<NiGeometry> > >::AddFirstEmpty   nitarray.inl:209
namespace f4m_141c5b9e0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiGeometry : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141c5b9e0
template <>
unsigned int NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::AddFirstEmpty(const NiPointer<NiGeometry>& element)
{
    if (element == NiPointer<NiGeometry>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiGeometry>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace f4m_141c5b9e0

// @f4 0x141c5bc90
// BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141c5bca0 {
// A BSTArray laid out as its heap block followed by the array base.
struct Array141c5bca0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys every inner array, frees the outer storage when asked to and empties it.
void BSTArray_Clear(Array141c5bca0* array, bool freeMemory)
{
    Array141c5bca0* inner = static_cast<Array141c5bca0*>(array->allocator.data);
    if (inner) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            if (inner->allocator.data) {
                inner->allocator.Deallocate();
                inner->base.size = 0;
            }
            BSTArrayBase_dtor(&inner->base);
            BSTArrayHeapAllocator_dtor(&inner->allocator);
            ++inner;
        }
        if (freeMemory)
            array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_141c5bca0

// @f4 0x141c5bd20
// BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141c5bd30 {
struct ArraySlot24_141c5bd30 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray_141c5bd30 { ArraySlot24_141c5bd30* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray_141c5bd30::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24_141c5bd30* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24_141c5bd30* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace f4m_141c5bd30

// @f4 0x141c5bd70
// `anonymous namespace'::ConvertHALFToNiPoint3   nipsysmeshemitter.cpp:73
namespace f4m_141c5bd80 {
float DirectX_PackedVector_XMConvertHalfToFloat(uint32_t);

float ConvertHALFToNiPoint3_f(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    const float callResult1 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value1));
    *reinterpret_cast<float*>(arg1) = callResult1;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg2 + 0x2);
    const float callResult2 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value4));
    *reinterpret_cast<float*>(arg1 + 0x4) = callResult2;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg2 + 0x4);
    const float callResult3 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value7));
    *reinterpret_cast<float*>(arg1 + 0x8) = callResult3;
    return callResult3;
}
}   // namespace f4m_141c5bd80

// @f4 0x141c5bdc0
// NiTNewInterface<NiPointer<BSTriShape> >::Deallocate   nitcollection.h:42
namespace f4m_141c5bdd0 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_Deallocate_2(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_141c5bdd0

// @f4 0x141c5be60
// NiTNewInterface<NiPointer<NiGeometry> >::Deallocate   nitcollection.h:42
namespace f4m_141c5be70 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_141c5be70

// @f4 0x141c5bf00
// BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141c5bf10 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems(uint32_t index, uint32_t count);
};

// Destroys count inner arrays starting at index.
void InnerArrayArray::BSTArray_DestructItems(uint32_t index, uint32_t count)
{
    InnerArray* item = static_cast<InnerArray*>(data) + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        item->Destroy();
        ++item;
    }
}
}   // namespace f4m_141c5bf10

// @f4 0x141c5bfa0
// NiPSysMeshEmitter::GetRTTI   nipsysmeshemitter.h:32
namespace f4m_141c5bfb0 {
struct NiRTTI;
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;

class NiPSysMeshEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysMeshEmitter::GetRTTI() const
{
    return &NiPSysMeshEmitter_ms_RTTI;
}
}   // namespace f4m_141c5bfb0

// @f4 0x141c5bfb0
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::GetSize   nitarray.inl:53
namespace f4m_141c5bfc0 {
// The owner class of this getter is not in the shared headers yet; declare the
// fields the function touches, by name, at their offsets.
class Struct_141c5bfc0
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t NiTArray_GetSize();
};

// src: unknown (no class binding in the pack); placeholder name
uint16_t Struct_141c5bfc0::NiTArray_GetSize()
{
    return unk12;
}
}   // namespace f4m_141c5bfc0

// @f4 0x141c5bfc0
// NiSymmetricRandom   nimath.inl:200
namespace f4m_141c5bfd0 {
void BSRandom_Float(float, float);

void NiSymmetricRandom_f()
{
    BSRandom_Float(-1.0f, 1.0f);
}
}   // namespace f4m_141c5bfd0

// @f4 0x141c5bfe0
// NiUnitRandom   nimath.inl:195
namespace f4m_141c5bff0 {
void BSRandom_Float0To1();

void NiUnitRandom_f(void)
{
    BSRandom_Float0To1();
    return;
}
}   // namespace f4m_141c5bff0

// @f4 0x141c5bff0
// BSPositionData::QData   bspositiondata.h:68
namespace f4m_141c5c000 {
struct Self141c5c000 {
    long long unk00, unk08, unk10;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x18
long long BSPositionData_QData(Self141c5c000* self)
{
    return self->value;
}
}   // namespace f4m_141c5c000

// @f4 0x141c5c000
// BSPositionData::QSkinningData   bspositiondata.h:72
namespace f4m_141c5c010 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * BSPositionData_QSkinningData();
};

// BSPositionData_QSkinningData: returns the pointer stored at offset 0x20 of the object.
void * Object20::BSPositionData_QSkinningData()
{
    return this->unk20;
}
}   // namespace f4m_141c5c010

// @f4 0x141c5c010
// NiPointer<NiGeometry>::Release   nismartpointer.h:82
namespace f4m_141c5c020 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c5c020 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c5c020 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_141c5c020* a_object);
};

void Object_141c5c020::NiPointer_Release(Inner_141c5c020* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c5c020

// @f4 0x141c5c030
// NiPSysModifier::SetActive   nipsysmodifier.inl:47
namespace f4m_141c5c040 {
struct Object_141c5c040
{
    uint8_t unk00[0x28];
    uint8_t value; // 0x28
};

// Sets the 8-bit field at offset 0x28.
void NiPSysModifier_SetActive(Object_141c5c040* object, uint8_t value)
{
    object->value = value;
}
}   // namespace f4m_141c5c040

// @f4 0x141c5c040
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::SetAt   nitarray.inl:151
namespace f4m_141c5c050 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class BSTriShape : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int DAT_145c0bd80;
    extern NiPointer<BSTriShape> DAT_145c0bd78;
    void SetAt_2_destroy_tcmp();
    int atexit_f(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >
{
public:
    virtual ~NiTArray();
    NiPointer<BSTriShape>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element);
};

// src: PC_PDB_2019 0x141c5c050
void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element)
{
    if (!(DAT_145c0bd80 & 1)) {
        DAT_145c0bd80 |= 1;
        DAT_145c0bd78.m_pObject = 0;
        atexit_f(SetAt_2_destroy_tcmp);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_145c0bd78)
            ++m_usESize;
    } else if (element != DAT_145c0bd78) {
        if (m_pBase[uiIndex] == DAT_145c0bd78)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_145c0bd78) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141c5c050

// @f4 0x141c5c110
// NiTArray<NiPointer<NiGeometry>,NiTNewInterface<NiPointer<NiGeometry> > >::SetAt   nitarray.inl:151
namespace f4m_141c5c120 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiGeometry : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int DAT_145c0bd90;
    extern NiPointer<NiGeometry> DAT_145c0bd88;
    void SetAt_2_destroy_tcmp_2();
    int atexit_f(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiGeometry>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element);
};

// src: PC_PDB_2019 0x141c5c120
void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element)
{
    if (!(DAT_145c0bd90 & 1)) {
        DAT_145c0bd90 |= 1;
        DAT_145c0bd88.m_pObject = 0;
        atexit_f(SetAt_2_destroy_tcmp_2);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_145c0bd88)
            ++m_usESize;
    } else if (element != DAT_145c0bd88) {
        if (m_pBase[uiIndex] == DAT_145c0bd88)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_145c0bd88) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141c5c120

// @f4 0x141c5c1e0
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::SetAtGrow   nitarray.inl:189
namespace f4m_141c5c1f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize(Object* object, uint32_t index);
void NiTArray_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize(object, object->offset + index);
    }
    NiTArray_SetAt(object, index, context);
    return index;
}
}   // namespace f4m_141c5c1f0

// @f4 0x141c5c230
// NiTArray<NiPointer<NiGeometry>,NiTNewInterface<NiPointer<NiGeometry> > >::SetAtGrow   nitarray.inl:189
namespace f4m_141c5c240 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_2(Object* object, uint32_t index);
void NiTArray_SetAt_2(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_2(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize_2(object, object->offset + index);
    }
    NiTArray_SetAt_2(object, index, context);
    return index;
}
}   // namespace f4m_141c5c240

// @f4 0x141c5c280
// BSTArray<BSTArray<float,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141c5c290 {
// src: PC_PDB_2019 0x141c5c290 (Gamebryo/CoreLibs/NiParticle/NiPSysMeshEmitter.cpp)
// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize: size 0 destroys every element;
// growing past the capacity allocates or reallocates (returning false when that fails), then constructs the new
// elements; shrinking destroys the extra ones.

// BSTArrayBase::~BSTArrayBase / BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// BSTArray<float, BSTArrayHeapAllocator> (the element; only its destructor is used here)
class NiPSysFloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~NiPSysFloatArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
class NiPSysFloatArrayArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize_2(uint32_t aiNewSize);

    // ConstructDefaultItems / DestructItems
    void BSTArray_ConstructDefaultItems(uint32_t auiStart, uint32_t auiCount);
    void BSTArray_DestructItems(uint32_t auiStart, uint32_t auiCount);
};

bool NiPSysFloatArrayArray::BSTArray_SetSize_2(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        NiPSysFloatArray* pData = (NiPSysFloatArray*)data;
        if (pData)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~NiPSysFloatArray();
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = capacity;
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(NiPSysFloatArray));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(NiPSysFloatArray));
            if (bResult)
                BSTArray_ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_141c5c290

// @f4 0x142af23f0
// `dynamic initializer for 'NiPSysMeshEmitter::ms_RTTI''   nipsysmeshemitter.cpp:33
namespace f4m_142af2400 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysMeshEmitter_ms_RTTI;
extern TypeInfo NiPSysEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysMeshEmitter type by name.  src: STRING "NiPSysMeshEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysMeshEmitter_ms_RTTI, "NiPSysMeshEmitter", &NiPSysEmitter_ms_RTTI);
}
}   // namespace f4m_142af2400

// @f4 0x142bfe230
// `NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::SetAt'::`2'::`dynamic atexit destructor for 'tcmp''
namespace f4m_142bfe240 {
struct RefObject_142bfe240
{
    virtual ~RefObject_142bfe240();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe240* DAT_145c0bd78;

void SetAt_2_destroy_tcmp()
{
    RefObject_142bfe240* object = DAT_145c0bd78;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe240

// @f4 0x142bfe250
// `NiTArray<NiPointer<NiGeometry>,NiTNewInterface<NiPointer<NiGeometry> > >::SetAt'::`2'::`dynamic atexit destructor for 'tcmp''
namespace f4m_142bfe260 {
struct RefObject_142bfe260
{
    virtual ~RefObject_142bfe260();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe260* DAT_145c0bd88;

void SetAt_2_destroy_tcmp_2()
{
    RefObject_142bfe260* object = DAT_145c0bd88;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe260
