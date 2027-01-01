#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstring>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x1401cc580
// BSMagicShaderParticles::BSMagicShaderParticles   bsmagicshaderparticles.cpp:124
namespace f4m_1401cc590 {
struct BlockLinks {
    void* previous;
    void* next;
    uint32_t flags;
    uint32_t pad;
    void* tail;
};
BlockLinks* BSMagicShaderParticles_ctor(BlockLinks* self) {
    memset(&self->previous, 0, 8);
    self->next = 0;
    self->tail = 0;
    self->flags = 0x1000000;
    return self;
}
}   // namespace f4m_1401cc590

// @f4 0x1401cc640
// BSMagicShaderParticles::Load   bsmagicshaderparticles.cpp:135
namespace f4m_1401cc650 {
namespace BSModelDB {
struct DBTraits
{
    struct ArgsType
    {
        ArgsType() : pLODFade(), bPostProcess(1), bOnlyIfLoaded(0), bFaceGen(1), bLoadTextures(1), bBlockUntilLoaded(0), bKeepUV(1) {}
        struct LODFade { void* p; } pLODFade;
        uint8_t bPostProcess : 1;
        uint8_t bOnlyIfLoaded : 1;
        uint8_t bFaceGen : 1;
        uint8_t bLoadTextures : 1;
        uint8_t bBlockUntilLoaded : 1;
        uint8_t bKeepUV : 1;
        uint8_t uiRest : 2;
    };
};
}

struct ModelHandle { void* pEntry; };

int BSModelDB_Request(const char* apName, ModelHandle& arHandle, const BSModelDB::DBTraits::ArgsType& arArgs, uint32_t auiPriority);
int BSModelDB_Demand(const char* apName, ModelHandle& arHandle, const BSModelDB::DBTraits::ArgsType& arArgs);

class BSMagicShaderParticles
{
public:
    void Load(const char* apSourceNIF, bool abForce);

    ModelHandle kModel;
    char pad8[8];
    bool bFailed;
};

// src: PC_PDB_2019 0x1401cc650
void BSMagicShaderParticles::Load(const char* apSourceNIF, bool abForce)
{
    BSModelDB::DBTraits::ArgsType kArgs;
    if (!abForce)
        bFailed = BSModelDB_Request(apSourceNIF, kModel, kArgs, 1) != 1;
    else
        bFailed = BSModelDB_Demand(apSourceNIF, kModel, kArgs) != 1;
}
}   // namespace f4m_1401cc650

// @f4 0x1401cc6b0
// BSMagicShaderParticles::QReady   bsmagicshaderparticles.cpp:148
namespace f4m_1401cc6c0 {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and the two places that call it name it no better, so it keeps its
// address.
//
// It answers a yes-or-no question about the object it is given.  The gate at
// +0x10 says whether that object holds anything to check.  With the gate unset
// there is nothing there to fail the check, so the answer is yes without looking
// any further.  With the gate set the question belongs to the object held at +0,
// and one that is missing answers no, because only something actually present can
// satisfy the check.
//
// What gets checked is three flags - bits 28, 29 and 30 of a word at +0xc of the
// held object - and two of their eight combinations answer yes: the lower two set
// with the top one clear, or the top one set with the lower two clear.  What those
// three flags mean is not visible from here, so they are left unnamed and only the
// two combinations that answer yes are listed; every other combination, and every
// other part of that word, answers no.
//
// Only the widths the code uses are claimed here: the gate is one byte, the flags
// sit inside a whole word, the held object is reached through a whole pointer, and
// the answer is a byte.  Nothing else about either object is known, so the fields
// before the ones used are left as filler rather than guessed at.
struct Flagged
{
    char         unused[0x0c];   // nothing before the flags is used here
    unsigned int flags;
};

struct Owner
{
    Flagged* flagged;
    char     unused[0x08];       // nothing between the two used here is modelled
    bool     gate;
};

bool BSMagicShaderParticles_QReady(Owner* owner)
{
    if (owner->gate)
    {
        Flagged* flagged = owner->flagged;
        if (flagged != 0)
        {
            switch (flagged->flags & 0x70000000)
            {
                case 0x30000000:
                case 0x40000000:
                    return true;
                default:
                    break;
            }
        }

        return false;
    }

    return true;
}
}   // namespace f4m_1401cc6c0

// @f4 0x1401cc6e0
// BSMagicShaderParticles::Apply   bsmagicshaderparticles.cpp:189
namespace f4m_1401cc6f0 {
struct Object_1401cc6f0 {
    virtual void unk00() = 0;
    virtual void Release() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* unk30() = 0;

    long refCount;              
    uint8_t unk0c[0xfc];        
    uint64_t flags;             
};

struct Provider_1401cc6f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual Object_1401cc6f0* unk460() = 0;
};

void BSMagicShaderParticles_Apply(void* self, void* value, uint32_t arg3);

void BSMagicShaderParticles_Apply_2(void* self, Provider_1401cc6f0* provider, uint32_t arg3)
{
    Object_1401cc6f0* object = provider->unk460();
    if (object != 0) {
        _InterlockedIncrement(&object->refCount);
        Object_1401cc6f0* current = provider->unk460();
        void* value;
        if (((uint8_t)(current->flags >> 14) & 1) != 0)
            value = current->unk30();
        else
            value = 0;
        BSMagicShaderParticles_Apply(self, value, arg3);
        long count0 = _InterlockedDecrement(&object->refCount);
        if (count0 == 0)
            object->Release();
    }
}
}   // namespace f4m_1401cc6f0

// @f4 0x1401cc8b0
// BSMagicShaderParticles::Update3D   bsmagicshaderparticles.cpp:198
namespace f4m_1401cc8c0 {
class BSTPointerArray2 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Owner {
    void* first;
    void* second;
    void* third;
    void* fourth;
};

struct Context {
    Owner* owner;
    BSTPointerArray2* arr;
    void* target;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSVisit_TraverseScenegraphAVObjects(void*, Context*);
void SetupMSTarget_f(void*, BSTPointerArray2*, void*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

void BSMagicShaderParticles_Update3D(Owner* self, void* target)
{
    BSTPointerArray2 arr;
    BSTArrayHeapAllocator_ctor(&arr);
    BSTArrayBase_ctor(&arr);
    Context ctx;
    ctx.owner = self;
    ctx.arr = &arr;
    ctx.target = target;
    BSVisit_TraverseScenegraphAVObjects(self->second, &ctx);
    SetupMSTarget_f(target, &arr, self->fourth);
    if (arr.data != 0)
    {
        arr.Deallocate();
        arr.size = 0;
    }
    BSTArrayBase_dtor(&arr);
    BSTArrayHeapAllocator_dtor(&arr);
}
}   // namespace f4m_1401cc8c0

// @f4 0x1401cc950
// BSMagicShaderParticles::Remove   bsmagicshaderparticles.cpp:239
namespace f4m_1401cc960 {
struct BSMagicShaderParticles;
struct NodeBase;

struct BSMagicShaderParticles
{
    uint8_t pad0[0x8];
    NodeBase* m8;
    uint8_t pad10[0x1];
    unsigned char m11;
    unsigned char m12;
};

struct FadeNode;

struct NodeBase
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0x1c];
    FadeNode* m28;
};

struct FlagsObj
{
    uint8_t pad0[0x18];
    int m18;
};

struct RefObj
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0xfc];
    __int64 m108;
};

struct FadeNode
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void* vf61(NodeBase*);
};

struct StopFlag
{
    bool stopped;
};

extern "C" void BSVisit_TraverseScenegraphAVObjects_2(void*, const bool&);
extern "C" FlagsObj* BSXFlags_Find(void*);
extern "C" RefObj* BSFadeNode_FindParentFadeNode(void*);
extern "C" void* BSFadeNode_AtomicUpdateGeomArray(RefObj*, int);

void BSMagicShaderParticles_Remove(BSMagicShaderParticles* apThis)
{
    if (apThis->m11 != 0)
    {
        void* value = apThis->m8;
        StopFlag flag = {};
        BSVisit_TraverseScenegraphAVObjects_2(value, flag.stopped);
        NodeBase* value9 = (NodeBase *)(apThis->m8->m28);
        if (apThis->m8->m28 != 0)
        {
            FadeNode* value3 = apThis->m8->m28;
            FlagsObj* result2 = BSXFlags_Find(apThis->m8->m28);
            result2->m18 &= -0x401;
            RefObj* result3 = BSFadeNode_FindParentFadeNode(apThis->m8);
            if (result3 != 0)
            {
                _InterlockedIncrement((long*)&result3->m8);
            }
            value3->vf61(apThis->m8);
            if (result3 != 0)
            {
                result3->m108 &= -0x40000001;
                BSFadeNode_AtomicUpdateGeomArray(result3, 0);
                long count0 = _InterlockedDecrement((long*)&result3->m8);
                if (count0 == 0)
                {
                    result3->vf1();
                }
            }
            value9 = (NodeBase *)(value3);
        }
    }
    if (apThis->m8 != 0)
    {
        NodeBase* value10 = apThis->m8;
        apThis->m8 = 0;
        long count1 = _InterlockedDecrement((long*)&value10->m8);
        if (count1 == 0)
        {
            value10->vf1();
        }
    }
    apThis->m11 = 0;
    apThis->m12 = 0;
}
}   // namespace f4m_1401cc960

// @f4 0x1401cca30
// BSMagicShaderParticles::Stop   bsmagicshaderparticles.cpp:303
namespace f4m_1401cca40 {
struct Owner;
struct Tag {}; void BSVisit_TraverseScenegraphAVObjects_3(Owner* owner, const Tag* tag);

// src: reasoned name
struct Object {
    void* unknown000;
    Owner* owner;
    char unknown010[2];
    bool started;

    void BSMagicShaderParticles_Stop();
};

// Starts once.
void Object::BSMagicShaderParticles_Stop()
{
    if (!started) {
        started = true;
        BSVisit_TraverseScenegraphAVObjects_3(owner, &Tag());
    }
}
}   // namespace f4m_1401cca40

// @f4 0x1401cca60
// BSMagicShaderParticles::QParticleRoot   bsmagicshaderparticles.cpp:319
namespace f4m_1401cca70 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSMagicShaderParticles_QParticleRoot(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1401cca70

// @f4 0x1401cca70
// `anonymous namespace'::QSupportedShape   bsmagicshaderparticles.cpp:30
namespace f4m_1401cca80 {
// src: reasoned — recognizes the object's three supported category values.
bool IsSupportedObjectCategory(const void *object) {
  switch (*(static_cast<const uint8_t *>(object) + 0x158)) {
  case 3:
  case 5:
  case 8:
    return true;
  default:
    return false;
  }
}
}   // namespace f4m_1401cca80

// @f4 0x1401ccaa0
// `anonymous namespace'::CreatePositionData   bsmagicshaderparticles.cpp:38
namespace f4m_1401ccab0 {
struct BuiltGeometry;
struct LockRegistry;

// Vertex size and byte offsets of the vertex attributes, unpacked from the packed vertex description.
struct VertexOffsets
{
    uint32_t vertexSize;
    uint32_t position;
    uint32_t normal;
    uint32_t skinning;
};

// Mapped view of the geometry's buffers.
struct GeometryLock
{
    void* mapping;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint32_t indexOffset;
    char* vertices;
    char* indices;
};

extern LockRegistry BSGraphics_gRenderer;

BuiltGeometry* BSPositionData_CreateFromVertexIndexData(char* vertices, char* indices, uint32_t vertexCount, uint32_t indexCount,
                             VertexOffsets* offsets, bool skinned);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(LockRegistry* registry, GeometryLock* lock);

struct TriShape
{
    uint64_t reserved000;
    uint8_t reserved008[0x138];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    uint64_t reserved158;
    uint32_t triangleCount;
    uint16_t vertexCount;

    GeometryLock* BSGraphics_Utility_GetTriShapeDataAccess(bool forRead);
    BuiltGeometry* CreatePositionData_f();
};

// Builds a geometry object from the shape's mapped vertex and index data, or returns null without renderer data.
BuiltGeometry* TriShape::CreatePositionData_f()
{
    uint32_t vertices = vertexCount;
    uint32_t indexCount = triangleCount * 3;
    if (rendererData)
    {
        GeometryLock* lock = BSGraphics_Utility_GetTriShapeDataAccess(true);
        char* vertexData = lock->vertices;
        char* indexData = lock->mapping ? vertexData + lock->indexOffset : lock->indices;
        VertexOffsets offsets;
        offsets.vertexSize = (uint32_t)((vertexDesc << 2) & 0x3C);
        offsets.position = (uint32_t)((vertexDesc >> 2) & 0x3C);
        offsets.normal = (uint32_t)((vertexDesc >> 14) & 0x3C);
        bool skinned = skinInstance != 0;
        if (skinned)
        {
            offsets.skinning = (uint32_t)((vertexDesc >> 26) & 0x3C);
        }
        BuiltGeometry* geometry = BSPositionData_CreateFromVertexIndexData(vertexData, indexData, vertices, indexCount, &offsets, skinned);
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, lock);
        return geometry;
    }
    return 0;
}
}   // namespace f4m_1401ccab0

// @f4 0x1401ccba0
// `anonymous namespace'::SetupMSTarget   bsmagicshaderparticles.cpp:79
namespace f4m_1401ccbb0 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

struct NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

// The cast queries through IsTriShape follow NiObject vtable order.
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual class NiTriBasedGeom* IsTriBasedGeom();
    virtual class BSTriShape* IsTriShape();
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

namespace BSStringPool { class Entry; }
class NiExtraData : public NiObject { public: BSFixedString m_kName; };

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString&) const;
    bool AddExtraData(NiExtraData*);
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool GetBit(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Alpha and shader properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char geometryType;
};

class BSTriShape : public BSGeometry {};

class BSPositionData : public NiExtraData
{
public:
    uint16_t* uiUnknown18; // meaning unknown
    uint16_t* uiUnknown20; // meaning unknown
    unsigned int uiUnknown28; // meaning unknown
    unsigned int uiUnknown2C; // meaning unknown
    unsigned int uiUnknown30; // meaning unknown
};

class NiPSysMeshEmitter
{
public:
    void AddGeometryEmitter(BSTriShape*);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

extern BSFixedString MSParticleRootName_f; // MSParticleRootName
extern BSFixedString BSPositionData_TagS; // BSPositionData extra-data name
BSPositionData* CreatePositionData_f(BSTriShape*); // CreatePositionData

namespace
{
// src: PC_PDB_2019 0x1401ccbb0
void SetupMSTarget(NiAVObject* apObject, BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>& apEmitters,
                   bool (*apFilter)(NiAVObject*))
{
    if (apObject->m_uFlags.GetBit(10) || (apFilter && !apFilter(apObject)))
        return;

    if (apObject->IsTriShape())
    {
        switch (apObject->IsTriShape()->geometryType)
        {
        case 3:
        case 5:
        case 8:
            break;
        default:
            return;
        }

        BSPositionData* positionData = static_cast<BSPositionData*>(apObject->IsTriShape()->GetExtraData(BSPositionData_TagS));
        if (positionData)
            ++positionData->uiUnknown30;
        else
        {
            positionData = CreatePositionData_f(apObject->IsTriShape());
            if (!positionData)
                return;
            apObject->AddExtraData(positionData);
        }

        for (auto it = apEmitters.begin(), end = apEmitters.end(); it != end; ++it)
        {
            NiPSysMeshEmitter* emitter = *it;
            emitter->AddGeometryEmitter(apObject->IsTriShape());
        }
    }
    else if (apObject->IsNode() && apObject->m_kName.pData != MSParticleRootName_f.pData)
    {
        NiNode* node = static_cast<NiNode*>(apObject);
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
            if (child)
                SetupMSTarget(child, apEmitters, apFilter);
        }
    }
}
}
}   // namespace f4m_1401ccbb0

// @f4 0x1401ccd40
// <lambda_dd55891446b6cd5809f1a342b9f18f6b>::operator()   bsmagicshaderparticles.cpp:201
namespace f4m_1401ccd50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401ccd50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The run-time type of a scene graph object: its name and its parent type.  src: PC_PDB_2019 NiRTTI
struct NiRTTI {
    const char* name;
    const NiRTTI* parent;
};

// NiPSysMeshEmitter::ms_RTTI and BSPSysInheritVelocityModifier::ms_RTTI (by the casts that follow them).
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;
extern const NiRTTI BSPSysInheritVelocityModifier_ms_RTTI;

// A reference-counted scene graph object.  src: PC_PDB_2019 NiObject
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    bool IsKindOf(const NiRTTI& rtti) const
    {
        const NiRTTI* type = GetRTTI();
        while (type) {
            if (type == &rtti) {
                return true;
            }
            type = type->parent;
        }
        return false;
    }

    uint32_t m_uiRefCount;
};

// A counted reference to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTriShape : public NiObject {
};

// An array of counted references.  src: PC_PDB_2019 NiTObjectArray
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    void RemoveAll()
    {
        for (uint16_t i = 0; i < m_usSize; ++i) {
            m_pBase[i] = nullptr;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiAVObject;
class NiParticleSystem;

// A particle system modifier.  src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject {
public:
};

// The emitter that emits from meshes.  src: PC_PDB_2019 NiPSysMeshEmitter
class NiPSysMeshEmitter : public NiPSysModifier {
public:
    char unk10[0xa0 - 0x10];
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    char unkc8[0xe0 - 0xc8];
    uint32_t m_eInitVelocityType;
    uint32_t m_eEmissionType;
};

// The modifier that hands the emitter's velocity on.  src: f4decomp_symbols.json (SetEmitter)
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    void SetEmitter(NiAVObject* emitter);
};

// A node of a pointer list.  src: PC_PDB_2019 NiTListItem
template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// A list of counted references.  src: PC_PDB_2019 NiTPointerList
template <class T>
class NiTPointerList {
public:
    const T& GetNext(NiTListItem<T>*& pos) const
    {
        const T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint32_t m_uiCount;
};

// A particle system.  src: PC_PDB_2019 NiParticleSystem
class NiParticleSystem {
public:
    char unk00[0x170];
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;
};

// A scene graph object.  src: PC_PDB_2019 NiAVObject
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual NiParticleSystem* Unk90();
};

// The settings the visitor reads.
struct Unknown1401ccd50Settings {
    char unk00[0x13];
    bool unk13;
};

// A BSTArray of mesh emitters on the heap allocator.
class Unknown1401ccd50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(NiPSysMeshEmitter* item)
    {
        Unknown1401ccd50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPSysMeshEmitter*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiPSysMeshEmitter** slot = static_cast<NiPSysMeshEmitter**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The visitor of BSMagicShaderParticles that points the particle systems of a model at an emitter: mesh emitters
// emit from the given meshes and are collected, velocity modifiers inherit the emitter's velocity.
// src: PC_PDB_2019 0x1401ccd50
class Unknown1401ccd50Visitor {
public:
    uint32_t lambda_dd558914_op_call(NiAVObject* apObj);

    Unknown1401ccd50Settings* settings;
    Unknown1401ccd50Array* emitters;
    NiAVObject* emitter;
};

uint32_t Unknown1401ccd50Visitor::lambda_dd558914_op_call(NiAVObject* apObj)
{
    NiParticleSystem* system = apObj->Unk90();
    if (system) {
        NiTListItem<NiPointer<NiPSysModifier> >* pos = system->m_kModifierList.m_pkHead;
        while (pos) {
            NiPSysModifier* modifier = system->m_kModifierList.GetNext(pos);
            if (modifier) {
                if (modifier->IsKindOf(NiPSysMeshEmitter_ms_RTTI)) {
                    NiPSysMeshEmitter* meshEmitter = static_cast<NiPSysMeshEmitter*>(modifier);
                    meshEmitter->m_kGeomEmitterArray.RemoveAll();
                    meshEmitter->bGeomListChanged = true;
                    meshEmitter->m_eEmissionType = 3;
                    meshEmitter->bUseEmitterSizeAdjustments = settings->unk13;
                    emitters->Add(meshEmitter);
                } else if (modifier->IsKindOf(BSPSysInheritVelocityModifier_ms_RTTI)) {
                    static_cast<BSPSysInheritVelocityModifier*>(modifier)->SetEmitter(emitter);
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401ccd50

// @f4 0x1401ccf20
// <lambda_4d73cf716155d9f723a3608a0efc3248>::operator()   bsmagicshaderparticles.cpp:245
namespace f4m_1401ccf30 {
// src: modding community (engine RTTI and particle emitter types)
struct NiRTTI {
    const char* name;
    const NiRTTI* baseType;

    static bool IsKindOf(const NiRTTI* type, const NiRTTI* expected)
    {
        for (; type; type = type->baseType) {
            if (type == expected)
                return true;
        }
        return false;
    }
};

struct NiParticleSystem;
struct NiPSysModifier;
struct NiAVObject;
struct NiObjectNET;

// src: reasoned name (a named attachment shared by mesh users)
struct MeshAttachment {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t useCount;
};

struct BSFixedString;
extern const BSFixedString BSPositionData_TagS;
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;
MeshAttachment* NiObjectNET_GetExtraData(NiObjectNET* object, const BSFixedString& name);
void NiObjectNET_RemoveExtraData(NiAVObject* object, const BSFixedString& name);

// src: modding community (vtable slots)
struct NiObject {
    virtual void Reserved00();
    virtual void Reserved01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual NiObjectNET* AsObjectNET();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual NiParticleSystem* AsParticleSystem();
};

struct NiAVObject : NiObject {
};

struct NiPSysModifier : NiObject {
};

// src: reasoned name (linked list of particle system modifiers)
struct ParticleModifierEntry {
    ParticleModifierEntry* next;
    ParticleModifierEntry* previous;
    NiPSysModifier* modifier;

    static NiPSysModifier* const& Next(ParticleModifierEntry*& position)
    {
        NiPSysModifier* const& modifier = position->modifier;
        position = position->next;
        return modifier;
    }
};

struct NiParticleSystem : NiObject {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    ParticleModifierEntry* modifiers;
};

// src: reasoned name (bounded array of emitter meshes)
struct EmitterMeshes {
    void* allocatorVtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;

    NiAVObject* At(uint32_t index) const
    {
        return index < size ? data[index] : nullptr;
    }
};

struct NiPSysMeshEmitter : NiPSysModifier {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    EmitterMeshes meshes;
};

// src: reasoned name (release mesh attachments used by particle emitters)
int ReleaseParticleMeshAttachments(void*, NiObject* object)
{
    NiParticleSystem* system = object->AsParticleSystem();
    if (system) {
        ParticleModifierEntry* position = system->modifiers;
        while (position) {
            NiPSysModifier* modifier = ParticleModifierEntry::Next(position);
            if (!modifier)
                continue;

            const NiRTTI* type = modifier->GetRTTI();
            if (NiRTTI::IsKindOf(type, &NiPSysMeshEmitter_ms_RTTI)) {
                NiPSysMeshEmitter* emitter = static_cast<NiPSysMeshEmitter*>(modifier);
                const uint32_t count = emitter->meshes.size;
                for (uint32_t index = 0; index < count; ++index) {
                    NiAVObject* mesh = emitter->meshes.At(index);
                    MeshAttachment* attachment = NiObjectNET_GetExtraData(mesh->AsObjectNET(), BSPositionData_TagS);
                    if (attachment) {
                        if (attachment->useCount == 1)
                            NiObjectNET_RemoveExtraData(mesh, BSPositionData_TagS);
                        else
                            --attachment->useCount;
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1401ccf30

// @f4 0x1401cd0a0
// <lambda_6d1d82296ab41060a96e678664849226>::operator()   bsmagicshaderparticles.cpp:308
namespace f4m_1401cd0b0 {
struct Obj_1401cd0b0;

struct Vtbl_1401cd0b0 {
    void* unk00[18];
    void* (__fastcall* GetSomething)(Obj_1401cd0b0* self);
};

struct Obj_1401cd0b0 {
    Vtbl_1401cd0b0* vtable;
    uint8_t unk08[0x18C];
    uint32_t unk194;
};

extern "C" void* lambda_6d1d8229_op_call(Obj_1401cd0b0* self, Obj_1401cd0b0* obj)
{
    void* p = obj->vtable->GetSomething(obj);
    if (p != nullptr) {
        Obj_1401cd0b0* q = static_cast<Obj_1401cd0b0*>(obj->vtable->GetSomething(obj));
        q->unk194 = 0;
    }
    return nullptr;
}
}   // namespace f4m_1401cd0b0

// @f4 0x1401cd0e0
// <lambda_6d1d82296ab41060a96e678664849226>::<helper_func_cdecl>   bsmagicshaderparticles.cpp:314
namespace f4m_1401cd0f0 {
struct Vtbl_1401cd0f0 {
    uint8_t unk00[0x90];
    void* (__fastcall* fn90)(void* self);
};

struct Obj_1401cd0f0 {
    Vtbl_1401cd0f0* vtable;
};

extern "C" void* lambda_6d1d8229(Obj_1401cd0f0* self)
{
    void* p = self->vtable->fn90(self);
    if (p != nullptr) {
        void* q = self->vtable->fn90(self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x194) = 0;
    }
    return nullptr;
}
}   // namespace f4m_1401cd0f0

// @f4 0x1401cd140
// <lambda_4c62fc7354dbee30c33560d83e414cc5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401cd150 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4c62fc73_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401cd150

// @f4 0x1401cd1c0
// <lambda_58675fe6625650de32f7180a46c2424d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401cd1d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_58675fe6_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401cd1d0

// @f4 0x1401cd250
// <lambda_4b51aa596b93ddd2c151812821961e6a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401cd260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b51aa59_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401cd260

// @f4 0x1401cd2a0
// <lambda_4b51aa596b93ddd2c151812821961e6a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401cd2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b51aa59(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401cd2b0

// @f4 0x1401cd320
// <lambda_d5971bbc88d1d6fdc4450b2f8e308021>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401cd330 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_d5971bbc_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401cd330

// @f4 0x1401cd340
// <lambda_d5971bbc88d1d6fdc4450b2f8e308021>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401cd350 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d5971bbc(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401cd350

// @f4 0x1401cd370
// <lambda_13df97d2808a438f42315f1cb1588cd9>::operator()   niobjectnet.h:127
namespace f4m_1401cd380 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_13df97d2_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1401cd380

// @f4 0x1401cd3d0
// <lambda_13df97d2808a438f42315f1cb1588cd9>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_1401cd3e0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_13df97d2()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1401cd3e0

// @f4 0x1401cd440
// BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>::Add<NiExtraData *>   bstarray.inl:629
namespace f4m_1401cd450 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1401cd450

// @f4 0x1401cd5f0
// NiObjectNET::GetOrCreateExtraData<<lambda_13df97d2808a438f42315f1cb1588cd9> >   niobjectnet.h:107
namespace f4m_1401cd600 {
struct SubMap_1401cd600 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1401cd600* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_1401cd600* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_1401cd600* sub, void* a2, void* a3);

extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_1401cd600() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1401cd600 {
    void* lock;
    AutoWriteLock_1401cd600(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_1401cd600() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_1401cd600 {
    uint32_t prev;
    AutoTag_1401cd600(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_1401cd600() { etMemContextS = prev; }
};

struct Handler_1401cd600 {
    uint64_t unk00[4];
    SubMap_1401cd600* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: PC_PDB_2019 0x1401cd600
void Handler_1401cd600::Dispatch(void* a2, void* a3) {
    AutoTag_1401cd600 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_1401cd600(), sizeof(SubMap_1401cd600), 0, false);
        SubMap_1401cd600* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1401cd600 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_1401cd600(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_1401cd600

// @f4 0x1401cd750
// BSVisit::TraverseScenegraphAVObjects<<lambda_4d73cf716155d9f723a3608a0efc3248> >   bsnodevisitation.h:431
namespace f4m_1401cd760 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_4d73cf71_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_2(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_4d73cf71_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cd760

// @f4 0x1401cd820
// BSVisit::TraverseScenegraphAVObjects<<lambda_6d1d82296ab41060a96e678664849226> >   bsnodevisitation.h:431
namespace f4m_1401cd830 {
class NiNode;
struct VisitContext;

// Attached record whose counter this pass resets.
struct ObjectExtra
{
    uint8_t headerData[0x194];
    int counter;  // 0x194
};

// Scene graph object. Only the queries this function uses are named; the slot numbers come from the calls.
class NiAVObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode* AsNode();  // slot 4
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual ObjectExtra* GetExtra();  // slot 18
};

// The node's child list (NiTObjectArray<NiAVObject>, public modding-community layout).
struct NiAVObjectArray
{
    void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t firstFree;
};

class NiNode : public NiAVObject
{
public:
    uint8_t avObjectData[0x118];
    NiAVObjectArray children;  // 0x120
};

// Resets the counter on every object under object; stops once a call returns 1.
int BSVisit_TraverseScenegraphAVObjects_3(NiAVObject* object, VisitContext* context)
{
    int result = 0;
    if (object)
    {
        if (object->GetExtra())
            object->GetExtra()->counter = 0;

        NiNode* node = object->AsNode();
        if (node)
        {
            unsigned int count = node->children.firstFree;
            for (unsigned int i = 0; i < count; ++i)
            {
                if (result == 1)
                    break;
                NiAVObject* child = node->children.entries[i];
                result = BSVisit_TraverseScenegraphAVObjects_3(child, context);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cd830

// @f4 0x1401cd8f0
// BSVisit::TraverseScenegraphAVObjects<<lambda_dd55891446b6cd5809f1a342b9f18f6b> >   bsnodevisitation.h:431
namespace f4m_1401cd900 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_dd558914_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_dd558914_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cd900

// @f4 0x1401cd9c0
// BSTArray<NiPSysMeshEmitter *,BSTArrayHeapAllocator>::BSTArray<NiPSysMeshEmitter *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401cd9d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401cd9d0

// @f4 0x1401cd9e0
// BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1401cd9f0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1401cd9f0
{
    void* value;
};

// BSTArray<PointerEntry_1401cd9f0, BSTArrayHeapAllocator>
struct PointerEntryArray_1401cd9f0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1401cd9f0* BSTArray_ctor_2(PointerEntryArray_1401cd9f0* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_1401cd9f0));
    return array;
}
}   // namespace f4m_1401cd9f0

// @f4 0x1401cdaa0
// NiExtraDataContainer::NiExtraDataContainer   niextradata.h:111
namespace f4m_1401cdab0 {
void BSTArrayHeapAllocator_ctor(void* self) throw();
void BSTArrayBase_ctor(void* self) throw();

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};


class ArrayOwner_1401cdab0
{
public:
    ArrayOwner_1401cdab0* NiExtraDataContainer_ctor(uint32_t count);

    BSTArrayHeapAllocator allocator;      // 0x00
    BSTArrayBase base;                    // 0x10
    char pad14[4];
    BSSpinLock_FUN_141b10910 lock;        // 0x18
};

ArrayOwner_1401cdab0* ArrayOwner_1401cdab0::NiExtraDataContainer_ctor(uint32_t count)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
    lock.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
    return this;
}
}   // namespace f4m_1401cdab0

// @f4 0x1401cdb10
// BSTArray<NiPSysMeshEmitter *,BSTArrayHeapAllocator>::~BSTArray<NiPSysMeshEmitter *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401cdb20 {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPSysMeshEmitterPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1401cdb20

// @f4 0x1401cdb50
// BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401cdb60 {
struct RefBase_1401cdb60 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1401cdb60 { RefBase_1401cdb60* obj; };

struct ScrapArr_1401cdb60 {
    Elem_1401cdb60* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1401cdb60::BSTArray_dtor() {
    Elem_1401cdb60* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1401cdb60

// @f4 0x1401cdc00
// NiExtraDataContainer::~NiExtraDataContainer   niextradata.h:114
namespace f4m_1401cdc10 {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);
extern "C" void BSTArray_dtor(void* self);

struct Cls_1401cdc10 {
    uint8_t unk00[0x18];
    uint8_t lock[0x10];
};

extern "C" void NiExtraDataContainer_dtor(Cls_1401cdc10* self)
{
    uint8_t* lock = self->unk00 + 0x18;
    BSReadWriteLock_LockForWrite(lock);
    if (lock != nullptr) {
        BSReadWriteLock_UnlockWrite(lock);
    }
    BSTArray_dtor(self);
}
}   // namespace f4m_1401cdc10

// @f4 0x1401cdc80
// NiPointer<NiExtraData>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1401cdc90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401cdc90
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1401cdd80
// BSTArray<NiPSysMeshEmitter *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401cdd90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1401cdd90

// @f4 0x1401cdde0
// BSTArray<NiPSysMeshEmitter *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401cddf0 {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPSysMeshEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPSysMeshEmitter*));
}
}   // namespace f4m_1401cddf0

// @f4 0x1401cde20
// BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401cde30 {
struct NiPointerNiExtraData;  // NiPointer<NiExtraData>

// BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
struct NiPointerNiExtraDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiExtraDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiExtraData>) */);
}
}   // namespace f4m_1401cde30

// @f4 0x1401cde90
// BSTArray<NiPSysMeshEmitter *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401cdea0 {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPSysMeshEmitterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401cdea0

// @f4 0x1401cdec0
// BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401cded0 {
struct RefBase_1401cded0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1401cded0 {
    RefBase_1401cded0* obj;
};
struct Elem16_1401cded0 {
    RefBase_1401cded0* obj;
    uint64_t unk08;
};

struct ScrapArr_1401cded0 {
    Elem8_1401cded0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1401cded0::BSTArray_Clear(bool freeMem) {
    Elem8_1401cded0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401cded0

// @f4 0x1401cdf70
// BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401cdf80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1401cdf80

// @f4 0x1401ce090
// BSTArray<NiPointer<NiExtraData>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401ce0a0 {
struct DispatchView1401ce0a0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1401ce0a0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1401ce0a0 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1401ce0a0

// @f4 0x1401ce140
// NiTArray<NiPointer<BSTriShape>,NiTNewInterface<NiPointer<BSTriShape> > >::RemoveAll   nitarray.inl:362
namespace f4m_1401ce150 {
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** data;    // 0x08
    uint16_t capacity;      // 0x10
    uint16_t size;          // 0x12
    uint16_t growBy;        // 0x14
};

// NiTArray_RemoveAll: releases every element, then marks the array empty.
void NiTArray_RemoveAll(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->size; ++i) {
        UnkRefObject* item = self->data[i];
        if (item) {
            self->data[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->size = 0;
    self->growBy = 0;
}
}   // namespace f4m_1401ce150

// @f4 0x1401ce1a0
// NiPSysMeshEmitter::RemoveAllGeometryEmitters   nipsysmeshemitter.inl:26
namespace f4m_1401ce1b0 {
// src: PDB 1.10.155 (NiPSysMeshEmitter::RemoveAllGeometryEmitters)

// An object of the engine's reference-counted hierarchy: vtable at +0, count at +8.
class GeometryEmitter {
public:
    virtual ~GeometryEmitter();
    virtual void DeleteThis();
    void DecRefCount();
    long m_uiRefCount;
};

inline void GeometryEmitter::DecRefCount()
{
    long lOldCount = _InterlockedDecrement(&m_uiRefCount);
    if (lOldCount == 0)
        DeleteThis();
}

// The engine's fixed-size pointer array: block at +0, then 16-bit capacity, size and grow-by.
struct GeometryEmitterArray {
    GeometryEmitter** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    GeometryEmitter* GetAt(uint16_t usIndex) const { return m_pBase[usIndex]; }
    void SetAt(uint16_t usIndex, GeometryEmitter* pkValue) { m_pBase[usIndex] = pkValue; }
    void SetSize(uint16_t usSize) { m_usSize = usSize; }
    void SetGrowBy(uint16_t usGrowBy) { m_usGrowBy = usGrowBy; }
};

class NiPSysMeshEmitter {
public:
    void RemoveAllGeometryEmitters();

private:
    uint8_t m_unk000[0xa0];
    bool m_bDirty;                              // +0xa0
    uint8_t m_unk0a1[0xb8 - 0xa1];
    GeometryEmitterArray m_kGeometryEmitters;   // +0xb8
};

void NiPSysMeshEmitter::RemoveAllGeometryEmitters()
{
    for (uint16_t i = 0; i < m_kGeometryEmitters.GetSize(); i++)
    {
        GeometryEmitter* pkEmitter = m_kGeometryEmitters.GetAt(i);
        if (pkEmitter)
        {
            m_kGeometryEmitters.SetAt(i, 0);
            pkEmitter->DecRefCount();
        }
    }

    m_kGeometryEmitters.SetSize(0);
    m_kGeometryEmitters.SetGrowBy(0);
    m_bDirty = true;
}
}   // namespace f4m_1401ce1b0

// @f4 0x1429af9a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429af9b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429af9b0

// @f4 0x1429af9b0
// `anonymous namespace'::`dynamic initializer for 'MSParticleRootName''   bsmagicshaderparticles.cpp:26
namespace f4m_1429af9c0 {
struct BSFixedString;
extern BSFixedString MSParticleRootName_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_MSParticleRootName();
int atexit_f(void (*function)());

// Builds the global "Magic Shader Particles" string and schedules its release.  src: STRING "Magic Shader Particles"
int init_MSParticleRootName()
{
    BSFixedString_ctor(&MSParticleRootName_f, "Magic Shader Particles");
    return atexit_f(destroy_MSParticleRootName);
}
}   // namespace f4m_1429af9c0

// @f4 0x142b59bd0
// `anonymous namespace'::`dynamic atexit destructor for 'MSParticleRootName''
namespace f4m_142b59be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MSParticleRootName_f;
void BSFixedString_dtor(void *object);

void destroy_MSParticleRootName() { BSFixedString_dtor(&MSParticleRootName_f); }
}   // namespace f4m_142b59be0
