#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14288ae10
// BSCubeMapCamera::~BSCubeMapCamera   bscubemapcamera.cpp:53
namespace f4m_14288ae20 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSCubeMapCamera@@6B@ at DAT_143099bd8, the vtable this teardown installs).
extern const void* DAT_143099bd8;

// The member at +0x1a0, torn down by BSTArray_dtor.
struct CubeMapCameraMember
{
	void* m_data;  // 00

	void BSTArray_dtor();
};

// A BSCubeMapCamera: the camera base part (torn down by NiCamera_dtor) up to +0x1a0, then a member and three
// reference-counted pointers of its own.
struct BSCubeMapCamera
{
	const void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100;  // 0C8-107
	uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;  // 108-147
	uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;  // 148-187
	uint64_t unk188, unk190, unk198;                                          // 188-19F
	CubeMapCameraMember    m_member;      // 1A0
	uint64_t               unk1A8, unk1B0;  // 1A8-1B7
	NiPointer<NiRefObject> m_object1B8;   // 1B8
	NiPointer<NiRefObject> m_object1C0;   // 1C0
	NiPointer<NiRefObject> m_object1C8;   // 1C8

	void BSCubeMapCamera_dtor();
	void NiCamera_dtor();
};

// The destructor written out: installs the class's vtable, releases the pointers at +0x1c8, +0x1c0 and +0x1b8, tears
// down the member at +0x1a0, then the base part's teardown.
void BSCubeMapCamera::BSCubeMapCamera_dtor()
{
	m_vtable = &DAT_143099bd8;
	m_object1C8.Release();
	m_object1C0.Release();
	m_object1B8.Release();
	m_member.BSTArray_dtor();
	NiCamera_dtor();
}
}   // namespace f4m_14288ae20

// @f4 0x14288aea0
// BSCubeMapCamera::Click   bscubemapcamera.cpp:65
namespace f4m_14288aeb0 {
void BSCubeMapCamera_ClickCubeMap(void* a_1, void* a_2, void* a_3, void* a_4, bool a_5);

// Forwards all five arguments to BSCubeMapCamera_ClickCubeMap.
void BSCubeMapCamera_Click(void* a_1, void* a_2, void* a_3, void* a_4, bool a_5)
{
	BSCubeMapCamera_ClickCubeMap(a_1, a_2, a_3, a_4, a_5);
}
}   // namespace f4m_14288aeb0

// @f4 0x14288aec0
// BSCubeMapCamera::SetupTransformation   bscubemapcamera.cpp:178
namespace f4m_14288aed0 {
// src: PC_PDB_2019 0x14288aed0 (function name)
// src: PDB 1.10.155 (class, enum, enumerator, member, method, parameter and local names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiNode;
class NiCamera;

// src: PDB 1.10.155 (members, constructors, assignment, unary minus)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float x;
    float y;
    float z;
};

// NiPoint3::UNIT_X, NiPoint3::UNIT_Y and NiPoint3::UNIT_Z (src: PDB 1.10.155), static members the shared map does
// not name
extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_UNIT_Y;
extern const NiPoint3 NiPoint3_UNIT_Z;

// src: PDB 1.10.155 (members, X / Y / Z / W, Set, QXMVector, assignments); 16-byte aligned, as the game's layouts and
// aligned copies show
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    const NiPoint4& operator=(const NiPoint4& pt)
    {
        Set(pt.X(), pt.Y(), pt.Z(), pt.W());
        return *this;
    }

    const NiPoint4& operator=(__m128 arVector)
    {
        _mm_store_ps(m_pt, arVector);
        return *this;
    }

    __m128 QXMVector() const { return _mm_load_ps(m_pt); }

    float X() const { return v.x; }
    float Y() const { return v.y; }
    float Z() const { return v.z; }
    float W() const { return v.w; }

    void Set(float fX, float fY, float fZ, float fW)
    {
        m_pt[0] = fX;
        m_pt[1] = fY;
        m_pt[2] = fZ;
        m_pt[3] = fW;
    }

    void Set(const NiPoint3& pt, float fW)
    {
        v.x = pt.x;
        v.y = pt.y;
        v.z = pt.z;
        v.w = fW;
    }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member, the constructor from three vectors and the copy constructor with their parameters);
// column i is entry i, as the game's kept copies of the constructor and GetCol write and read it
class NiMatrix3
{
public:
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
    {
        m_pEntry[0].Set(col0, 0.0f);
        m_pEntry[1].Set(col1, 0.0f);
        m_pEntry[2].Set(col2, 0.0f);
    }

    NiMatrix3(const NiMatrix3& aRhs)
    {
        m_pEntry[0] = aRhs.m_pEntry[0].QXMVector();
        m_pEntry[1] = aRhs.m_pEntry[1].QXMVector();
        m_pEntry[2] = aRhs.m_pEntry[2].QXMVector();
    }

    NiPoint4 m_pEntry[3];
};

// NiMatrix3::IDENTITY (src: PDB 1.10.155), a static member the shared map does not name
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PDB 1.10.155 (members, constructor and its parameters)
class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (virtual slots 0 to 52, members, SetRotate); the reference count, name, controllers and extra
// data in between are not touched here
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();  // slot 1
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
    virtual void UpdateControllers(NiUpdateData&);  // slot 40
    virtual void PerformOp(PerformOpFunc&);  // slot 41
    virtual void AttachProperty(NiAlphaProperty*);  // slot 42
    virtual void SetMaterialNeedsUpdate(bool);  // slot 43
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);  // slot 44
    virtual void SetAppCulled(bool);  // slot 45
    virtual NiAVObject* GetObjectByName(const BSFixedString&);  // slot 46
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);  // slot 47
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);  // slot 48
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);  // slot 49
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);  // slot 50
    virtual void UpdateWorldBound();  // slot 51
    virtual void UpdateWorldData(NiUpdateData*);  // slot 52

    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }

protected:
    uint8_t unknown008[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PDB 1.10.155 (base)
class NiCamera : public NiAVObject
{
};

// src: PDB 1.10.155 (base, face enum, SetupTransformation)
class BSCubeMapCamera : public NiCamera
{
public:
    enum etFace
    {
        FACE_POS_X = 0,
        FACE_NEG_X = 1,
        FACE_POS_Y = 2,
        FACE_NEG_Y = 3,
        FACE_POS_Z = 4,
        FACE_NEG_Z = 5,
        FACE_NUM = 6
    };

    void SetupTransformation(etFace aeFace);
};

// Turns the cube map camera to one face of the cube: the rotation's three vectors are the world axes (some reversed)
// that look out through that face. Then updates the camera's world transform and bound.
void BSCubeMapCamera::SetupTransformation(etFace aeFace)
{
    NiMatrix3 kRot = NiMatrix3_IDENTITY;
    switch (aeFace)
    {
    case FACE_POS_X:
        kRot = NiMatrix3(NiPoint3_UNIT_X, NiPoint3_UNIT_Y, -NiPoint3_UNIT_Z);
        break;
    case FACE_NEG_X:
        kRot = NiMatrix3(-NiPoint3_UNIT_X, NiPoint3_UNIT_Y, NiPoint3_UNIT_Z);
        break;
    case FACE_POS_Y:
        kRot = NiMatrix3(NiPoint3_UNIT_Y, -NiPoint3_UNIT_Z, NiPoint3_UNIT_X);
        break;
    case FACE_NEG_Y:
        kRot = NiMatrix3(-NiPoint3_UNIT_Y, NiPoint3_UNIT_Z, NiPoint3_UNIT_X);
        break;
    case FACE_POS_Z:
        kRot = NiMatrix3(NiPoint3_UNIT_Z, NiPoint3_UNIT_Y, NiPoint3_UNIT_X);
        break;
    case FACE_NEG_Z:
        kRot = NiMatrix3(-NiPoint3_UNIT_Z, NiPoint3_UNIT_Y, -NiPoint3_UNIT_X);
        break;
    }
    SetRotate(kRot);
    NiUpdateData UpdateData(0.0f, 0);
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
}
}   // namespace f4m_14288aed0

// @f4 0x14288b7b0
// BSScrapArray<BSCullingGroup>::BSScrapArray<BSCullingGroup>   bsscraparray.inl:48
namespace f4m_14288b7c0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_14288b7c0

// @f4 0x14288b800
// BSTArray<BSCullingGroup,BSScrapArrayAllocator>::BSTArray<BSCullingGroup,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14288b810 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_14288b810

// @f4 0x14288b850
// BSScrapArray<BSCullingGroup>::~BSScrapArray<BSCullingGroup>
namespace f4m_14288b860 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14288b860

// @f4 0x14288b870
// BSTArray<BSCullingGroup,BSScrapArrayAllocator>::~BSTArray<BSCullingGroup,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14288b880 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14288b880

// @f4 0x14288b8a0
// BSCubeMapCamera::`scalar deleting destructor'
namespace f4m_14288b8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSCubeMapCamera_dtor(void*, int);

void* BSCubeMapCamera_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSCubeMapCamera_dtor(apArg1, apArg2);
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
}   // namespace f4m_14288b8b0

// @f4 0x14288b900
// BSTArray<BSCullingGroup,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14288b910 {
// src: PDB 1.10.155  --  BSTArray<BSCullingGroup,BSScrapArrayAllocator>::Clear

class BSCuller {};
struct CullingJob { struct SubGroup {}; };

struct BSCullingGroup {
    struct CullerArenaAlloc {};
    void Cleanup(bool first, bool second);
};

template <class T, class Alloc, int Index>
struct BSTObjectArena {
    ~BSTObjectArena();
};

struct BSScrapArrayAllocator {
    void Deallocate();
    void* heap;
};

struct CullingArray : BSScrapArrayAllocator {
    BSCullingGroup* data;
    unsigned int capacity;
    unsigned int reserved;
    unsigned int size;
};

void BSTArray_Clear(CullingArray* self, bool release)
{
    if (self->data) {
        BSCullingGroup* elem = self->data;
        unsigned int n = self->size;
        if (n) {
            unsigned __int64 count = n;
            do {
                elem->Cleanup(true, true);
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0x118))->~BSTObjectArena();
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0xd8))->~BSTObjectArena();
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0x98))->~BSTObjectArena();
                ((BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>*)((char*)elem + 0x60))->~BSTObjectArena();
                elem = (BSCullingGroup*)((char*)elem + 0x170);
            } while (--count);
        }
        if (release)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace f4m_14288b910

// @f4 0x14288b9b0
// BSTArray<BSCullingGroup,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14288b9c0 {
struct Sub_14288b9c0 {
    uint64_t f00;
    uint64_t* f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    uint32_t unk34;

    Sub_14288b9c0() : f00(0), f08(&f00), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};

struct Elem_14288b9c0 {
    uint64_t unk00[12];
    Sub_14288b9c0 s0;
    Sub_14288b9c0 s1;
    uint64_t fd0;
    Sub_14288b9c0 s2;
    uint64_t f110;
    Sub_14288b9c0 s3;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint16_t f168;
    uint8_t f16a;
    uint8_t unk16b[5];

    Elem_14288b9c0() : fd0(0), f110(0), f150(0), f158(0), f160(0), f168(0), f16a(0) {}
};

struct Arr_14288b9c0 {
    uint64_t unk0;
    Elem_14288b9c0* data;
};

void BSTArray_ConstructDefaultItems(Arr_14288b9c0* arr, uint32_t start, uint32_t count) {
    Elem_14288b9c0* p = arr->data + start;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            new (p) Elem_14288b9c0();
        }
    }
}
}   // namespace f4m_14288b9c0

// @f4 0x14288bac0
// BSTArray<BSCullingGroup,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14288bad0 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

struct CullingQueueState {
    void* firstBlock;
    void** nextBlockLink;
    void* lastBlock;
    void* writeCursor;
    void* writeEnd;
    void* readCursor;
    unsigned count;
};

struct SmallRecordQueue : CullingQueueState {
    void BSTObjectArena_dtor() throw();
    ~SmallRecordQueue() { BSTObjectArena_dtor(); }
};

struct LargeRecordQueue : CullingQueueState {
    void BSTObjectArena_dtor_2() throw();
    ~LargeRecordQueue() { BSTObjectArena_dtor_2(); }
};

struct CullingBatch {
    LargeRecordQueue queue;
    void* current;
};

class BSCullingGroup {
    unsigned char cullingData[0x60];
    SmallRecordQueue smallRecords;
    CullingBatch firstPrimary;
    CullingBatch secondPrimary;
    CullingBatch secondary;
    void* firstPending;
    void* lastPending;
    unsigned short state;
    bool active;
    void BSCullingGroup_Cleanup(bool clearPrimary, bool clearSecondary) throw();
public:
    ~BSCullingGroup() { BSCullingGroup_Cleanup(true, true); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14288bad0
void BSTArray<BSCullingGroup, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSCullingGroup* next = static_cast<BSCullingGroup*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSCullingGroup();
}
}   // namespace f4m_14288bad0

// @f4 0x14288bb40
// BSCubeMapCamera::GetRTTI   bscubemapcamera.h:28
namespace f4m_14288bb50 {
class NiRTTI;
class BSCubeMapCamera;
extern const NiRTTI BSCubeMapCamera_ms_RTTI;

// src: RTTI identifies the receiver of BSCubeMapCamera_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSCubeMapCamera_GetRTTI(const BSCubeMapCamera*)
{
    return &BSCubeMapCamera_ms_RTTI;
}
}   // namespace f4m_14288bb50

// @f4 0x14288bb50
// BSTArray<BSCullingGroup,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14288bb60 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 368);
}
}   // namespace f4m_14288bb60

// @f4 0x14288bb90
// BSTArray<BSCullingGroup,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14288bba0 {
class ScrapArray_14288bba0 : public BSScrapArrayAllocator
{
public:
    bool BSTArray_InitialSetup(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void BSTArray_ConstructDefaultItems(ScrapArray_14288bba0* self, uint32_t first, uint32_t count);

bool ScrapArray_14288bba0::BSTArray_InitialSetup(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&base, functor, minCount > count ? minCount : count, 0x170);
    if (ok && count) {
        BSTArray_ConstructDefaultItems(this, 0, count);
        base.size = count;
    }
    return ok;
}
}   // namespace f4m_14288bba0

// @f4 0x142b4e350
// `dynamic initializer for 'BSCubeMapCamera::ms_RTTI''   bscubemapcamera.cpp:26
namespace f4m_142b4e360 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCubeMapCamera_ms_RTTI;
extern TypeInfo NiCamera_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCubeMapCamera type by name.  src: STRING "BSCubeMapCamera"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSCubeMapCamera_ms_RTTI, "BSCubeMapCamera", &NiCamera_ms_RTTI);
}
}   // namespace f4m_142b4e360
