#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

// @f4 0x141bc69b0
// NiGeometry::CopyMembers   nigeometry.cpp:284
namespace f4m_141bc69c0 {
// src: PC_PDB_2019 0x141bc69c0 (declaration types; members are read and written at byte offsets)

uint8_t* NiObject_CreateSharedClone(uint8_t*, uint8_t*);
void NiAVObject_CopyMembers(uint8_t*, uint8_t*, uint8_t*);

void NiGeometry_CopyMembers(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* r6;
    ((void (*)(uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x1e0))(a1, *(uint64_t*)(self + 0x130));
    NiAVObject_CopyMembers(self, a1, a2);
    t0 = *(uint64_t*)(self + 0x128);
    if ((t0 != (uint64_t)0)) {
        r1 = NiObject_CreateSharedClone((uint8_t*)t0, a2);
        t2 = *(uint64_t*)(a1 + 0x128);
        if ((t2 != (uint64_t)r1)) {
            if (((uint64_t)r1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)(r1 + 0x8));
                v0 = r1;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(a1 + 0x128) = (uint64_t)v0;
            if ((t2 != (uint64_t)0)) {
                r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
                if ((r3 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
                }
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x120);
    if ((t4 != (uint64_t)0)) {
        t5 = *(uint64_t*)(a1);
        r6 = NiObject_CreateSharedClone((uint8_t*)t4, a2);
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x150))(a1, r6);
        v1 = (uint8_t*)t5;
    } else {
        v1 = self;
    }
}
}   // namespace f4m_141bc69c0

// @f4 0x141bc6a70
// NiGeometry::LoadBinary   nigeometry.cpp:365
namespace f4m_141bc6a80 {
// src: PC_PDB_2019 0x141bc6a80 (declaration types; members are read and written at byte offsets)

void BSFixedString_ctor(uint8_t*);
void BSFixedString_dtor(uint8_t*);
void NiAVObject_LoadBinary(uint8_t*, uint8_t*);
void NiStream_LoadFixedString(uint8_t*, uint8_t*);
void NiStream_ReadLinkID(uint8_t*);

void NiGeometry_LoadBinary(uint8_t* self, uint8_t* a1)
{
    uint8_t l28[4];
    uint64_t l20[1];
    uint8_t h10;
    uint32_t h18;
    uint8_t h20[4];
    uint64_t v0;
    uint64_t v1;
    uint32_t v2;
    uint64_t v3;
    uint32_t v4;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    uint64_t t8;
    uint64_t r9;
    uint64_t t10;
    uint64_t t11;
    uint64_t r12;
    NiAVObject_LoadBinary(self, a1);
    NiStream_ReadLinkID(a1);
    NiStream_ReadLinkID(a1);
    t0 = *(uint64_t*)(a1 + 0x398);
    h18 = 0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (uint8_t*)&h18, (0 + 4));
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    if ((h18 > 0)) {
        v0 = r2;
        v1 = t0;
        v2 = 0;
        do {
            BSFixedString_ctor(((uint8_t*)l20));
            NiStream_LoadFixedString(a1, ((uint8_t*)l20));
            t4 = *(uint64_t*)(a1 + 0x398);
            t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t4);
            r6 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x28))(t4, ((uint8_t*)h20), 4);
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) + r6);
            BSFixedString_dtor(((uint8_t*)l20));
            v1 = t4;
            v2 = (v2 + 1);
        } while ((v2 < h18));
        v3 = v1;
        v4 = v2;
    } else {
        v3 = t0;
        v4 = 0;
    }
    t7 = *(uint64_t*)(a1 + 0x398);
    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)t7);
    r9 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0x28))(t7, ((uint8_t*)l28), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x8) + r9);
    t10 = *(uint64_t*)(a1 + 0x398);
    h10 = (uint8_t)0x0;
    t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
    r12 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t11 + 0x28))(t10, (uint8_t*)&h10, 1);
    *(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x8) + r12);
    NiStream_ReadLinkID(a1);
    NiStream_ReadLinkID(a1);
}
}   // namespace f4m_141bc6a80

// @f4 0x141bc6b70
// NiGeometry::LinkObject   nigeometry.cpp:399
namespace f4m_141bc6b80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object6* m0; // +0x0
    uint8_t pad8[0x120];
    Object5* m128; // +0x128
    Object3* m130; // +0x130
    Object4* m138; // +0x138
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
};


void* NiAVObject_LinkObject(void*, void*);
Object2* NiStream_GetObjectFromLinkID(void*);

void NiGeometry_LinkObject(Object* apArg1, void* apArg2)
{
    NiAVObject_LinkObject(apArg1, apArg2);
    Object2* result2 = (Object2*)NiStream_GetObjectFromLinkID(apArg2);
    if ((void*)apArg1->m130 != (void*)result2)
    {
        Object3* value4 = apArg1->m130;
        if (result2 != 0)
        {
            void* value3 = apArg1->m130;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (Object3*)value3;
        }
        apArg1->m130 = (Object3*)result2;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                value4->vf1();
            }
        }
    }
    Object2* result4 = (Object2*)NiStream_GetObjectFromLinkID(apArg2);
    if ((void*)apArg1->m138 != (void*)result4)
    {
        Object4* value8 = apArg1->m138;
        if (result4 != 0)
        {
            void* value7 = apArg1->m138;
            _InterlockedIncrement((long*)&result4->m8);
            value8 = (Object4*)value7;
        }
        apArg1->m138 = (Object4*)result4;
        if (value8 != 0)
        {
            if (_InterlockedDecrement((long*)&value8->m8) == 0)
            {
                value8->vf1();
            }
        }
    }
    Object2* result6 = (Object2*)NiStream_GetObjectFromLinkID(apArg2);
    if ((void*)apArg1->m128 != (void*)result6)
    {
        Object5* value12 = apArg1->m128;
        if (result6 != 0)
        {
            void* value11 = apArg1->m128;
            _InterlockedIncrement((long*)&result6->m8);
            value12 = (Object5*)value11;
        }
        apArg1->m128 = (Object5*)result6;
        if (value12 != 0)
        {
            if (_InterlockedDecrement((long*)&value12->m8) == 0)
            {
                value12->vf1();
            }
        }
    }
    Object6* value14 = apArg1->m0;
    Object2* result8 = (Object2*)NiStream_GetObjectFromLinkID(apArg2);
    ((void (*)(void*, Object2*))value14->m150)(apArg1, result8);
}
}   // namespace f4m_141bc6b80

// @f4 0x141bc6c60
// NiGeometry::RegisterStreamables   nigeometry.cpp:418
namespace f4m_141bc6c70 {
// Registers the geometry and then its skin instance, geometry data, effect state and property state with the
// stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// The base class's own registration (NiAVObject::RegisterStreamables).
class NiAVObject : public NiObject
{
public:
    bool NiAVObject_RegisterStreamables(NiStream& stream);
};

// src: RTTI (NiGeometry); its four object fields named by their RTTI types or roles.
class NiGeometry : public NiAVObject
{
public:
    bool NiGeometry_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x110];
    NiObject* propertyState;
    NiObject* effectState;
    NiObject* skinInstance;
    NiObject* geometryData;
};

bool NiGeometry::NiGeometry_RegisterStreamables(NiStream& stream)
{
    if (!NiAVObject::NiAVObject_RegisterStreamables(stream))
        return false;
    skinInstance->RegisterStreamables(stream);
    if (geometryData)
        geometryData->RegisterStreamables(stream);
    if (effectState)
        effectState->RegisterStreamables(stream);
    if (propertyState)
        propertyState->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141bc6c70

// @f4 0x141bc6d00
// NiGeometry::SaveBinary   nigeometry.cpp:442
namespace f4m_141bc6d10 {
struct BinaryOutput {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiObject;

class NiStream {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void SaveLinkID(const NiObject* pkObject);   // slot 11

    uint8_t unknown08[0x3a0 - 8];
    BinaryOutput* output;
};

class NiAVObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void SaveBinary(NiStream& kStream);
    uint8_t pad08[0x120 - 8];
};

template <class T>
inline void NiStreamSaveBinary(NiStream& kStream, const T& value)
{
    kStream.output->Write(&value, sizeof(T));
}

class NiGeometry : public NiAVObject {
public:
    virtual void SaveBinary(NiStream& kStream);

    NiObject* spProperties[2];   // 0x120
    NiObject* m_spModelData;     // 0x130
    NiObject* m_spSkinInstance;  // 0x138
};

// src: PC_PDB_2019 0x141bc6d10
void NiGeometry::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);
    kStream.SaveLinkID(m_spModelData);
    kStream.SaveLinkID(m_spSkinInstance);
    unsigned int uiNumMaterials = 0;
    NiStreamSaveBinary(kStream, uiNumMaterials);
    NiStreamSaveBinary(kStream, 0u);
    bool bDefaultMaterialDirtyFlag = false;
    NiStreamSaveBinary(kStream, bDefaultMaterialDirtyFlag);
    kStream.SaveLinkID(spProperties[1]);
    kStream.SaveLinkID(spProperties[0]);
}
}   // namespace f4m_141bc6d10

// @f4 0x141bc6de0
// NiGeometry::IsEqual   nigeometry.cpp:461
namespace f4m_141bc6df0 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiGeometryPart {
public:
    virtual ~NiGeometryPart();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiGeometryPart* other);
};

// src: RTTI (.?AVNiGeometry@@); fields from this function, names from the modding community (Gamebryo)
class NiGeometry {
public:
    virtual ~NiGeometry();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    NiGeometryPart* modelData;     // 130
    NiGeometryPart* skinInstance;  // 138
};

bool NiAVObject_IsEqual(NiGeometry* geometry, NiGeometry* other);  // NiAVObject::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiGeometry) and RTTI. Equal when the object base is
// equal, both or neither are skinned (with equal skins), and the model data is equal.
bool IsEqual(NiGeometry* geometry, NiGeometry* other)
{
    if (!NiAVObject_IsEqual(geometry, other)) {
        return false;
    }
    NiGeometryPart* otherSkin = other->skinInstance;
    NiGeometryPart* skin = geometry->skinInstance;
    bool otherUnskinned = otherSkin == 0;
    bool unskinned = skin == 0;
    if (unskinned != otherUnskinned) {
        return false;
    }
    if (geometry->skinInstance && !geometry->skinInstance->IsEqual(other->skinInstance)) {
        return false;
    }
    return geometry->modelData->IsEqual(other->modelData);
}
}   // namespace f4m_141bc6df0

// @f4 0x141bc6e70
// NiGeometry::~NiGeometry   nigeometry.cpp:93
namespace f4m_141bc6e80 {
extern "C" void NiAVObject_dtor(void* self);
extern "C" void* DAT_142e18778;

struct RefCounted_141bc6e80 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_141bc6e80 {
    uint8_t unk00[0x130];
    void* unk130;
    void* unk138;
};

static inline void DecRef_141bc6e80(void* ptr)
{
    if (ptr != nullptr) {
        RefCounted_141bc6e80* rc = reinterpret_cast<RefCounted_141bc6e80*>(ptr);
        long old = _InterlockedDecrement(&rc->refCount);
        if (old == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(ptr);
        }
    }
}

extern "C" void NiGeometry_dtor(Cls_141bc6e80* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142e18778;
    void** slot = &self->unk130;
    void* p = *slot;
    if (p != nullptr) {
        *slot = nullptr;
        DecRef_141bc6e80(p);
    }
    DecRef_141bc6e80(self->unk138);
    DecRef_141bc6e80(*slot);
    int i = 1;
    do {
        slot -= 1;
        DecRef_141bc6e80(*slot);
        --i;
    } while (i >= 0);
    NiAVObject_dtor(self);
}
}   // namespace f4m_141bc6e80

// @f4 0x141bc6f20
// NiGeometry::UpdateDownwardPass   nigeometry.cpp:684
namespace f4m_141bc6f30 {
// Updates the geometry downward as any object does, then refreshes it when bit 0 of the update data's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiUpdateData); the flags field is named by its offset
class NiUpdateData
{
public:
    unsigned char unknown000[0x10];
    uint32_t unknown010;   // 010
};

// src: RTTI (NiAVObject)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void NiAVObject_UpdateDownwardPass(NiUpdateData& data, uint32_t flags);   // NiAVObject's UpdateDownwardPass (src: CommonLibF4 NiAVObject.h, slot 30)
};

// src: RTTI (NiGeometry)
class NiGeometry : public NiAVObject
{
public:
    void NiGeometry_UpdateDownwardPass(NiUpdateData& data, uint32_t flags);   // NiGeometry's UpdateDownwardPass
    void NiGeometry_UpdatePropertyControllers(NiUpdateData& data);                   // refreshes the geometry for the update
};

void NiGeometry::NiGeometry_UpdateDownwardPass(NiUpdateData& data, uint32_t flags)
{
    NiAVObject::NiAVObject_UpdateDownwardPass(data, flags);
    if (data.unknown010 & 1)
        NiGeometry_UpdatePropertyControllers(data);
}
}   // namespace f4m_141bc6f30

// @f4 0x141bc6f60
// NiGeometry::UpdateSelectedDownwardPass   nigeometry.cpp:691
namespace f4m_141bc6f70 {
// Updates a geometry in a selective downward pass: its base class's update, then, when flag bit 3 is set, its own
// follow-up step.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiUpdateData;

class NiAVObject
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    void NiAVObject_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t mode);   // NiAVObject::UpdateSelectedDownwardPass

    unsigned char unknown000[0x108];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

// src: RTTI (NiGeometry)
class NiGeometry : public NiAVObject
{
public:
    void NiGeometry_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t mode);
    void NiGeometry_UpdatePropertyControllers(NiUpdateData& data);
};

void NiGeometry::NiGeometry_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t mode)
{
    NiAVObject::NiAVObject_UpdateSelectedDownwardPass(data, mode);
    if (TestFlag(3))
        NiGeometry_UpdatePropertyControllers(data);
}
}   // namespace f4m_141bc6f70

// @f4 0x141bc6fa0
// NiGeometry::UpdateRigidDownwardPass   nigeometry.cpp:698
namespace f4m_141bc6fb0 {
struct NiStream;
struct NiGeometry {
    char base[0x108];
    unsigned char flags;
};

void NiAVObject_UpdateSelectedDownwardPass(NiGeometry* geometry, NiStream* stream);
unsigned char NiGeometry_UpdatePropertyControllers(NiGeometry* geometry, NiStream* stream);

unsigned char NiGeometry_UpdateRigidDownwardPass(NiGeometry* geometry, NiStream* stream) {
    NiAVObject_UpdateSelectedDownwardPass(geometry, stream);
    const unsigned char dataFlags = geometry->flags >> 3;
    if (dataFlags & 1) {
        return NiGeometry_UpdatePropertyControllers(geometry, stream);
    }
    return dataFlags;
}
}   // namespace f4m_141bc6fb0

// @f4 0x141bc6fe0
// NiGeometry::UpdatePropertyControllers   nigeometry.cpp:705
namespace f4m_141bc6ff0 {
struct Object;
class Type1_128;
class Type2_120;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
	char pad110[0x10];
	Type2_120* p120;
	Type1_128* p128;
};

class Type1_128
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	char pad08[0x10];
	unsigned __int64 u18;
};

class Type2_120
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41(unsigned __int64);
	char pad08[0x10];
	unsigned __int64 u18;
};



void NiGeometry_UpdatePropertyControllers(Object* apThis, unsigned __int64 auiArg1)
{
	if (((unsigned char)(apThis->u108 >> 0x2e) & 1))
	{
	Type1_128* v0 = apThis->p128;
	if (v0)
	{
	if (v0->u18)
	{
	v0->V41();
	}
	}
	Type2_120* v1 = apThis->p120;
	if (v1)
	{
	if (v1->u18)
	{
	v1->V41(auiArg1);
	}
	}
	}
}
}   // namespace f4m_141bc6ff0

// @f4 0x141bc7050
// NiGeometry::GetRenderableTris   nigeometry.cpp:729
namespace f4m_141bc7060 {
class NiGeometry;

int NiGeometry_GetRenderableTris(const NiGeometry*)
{
    return 0;
}
}   // namespace f4m_141bc7060

// @f4 0x141bc7060
// NiGeometry::SetModelData   nigeometry.cpp:109
namespace f4m_141bc7070 {
// src: modding community (Gamebryo NiUpdateData: time, culler, flags)
struct GeometryUpdateData {
    float time;        // 00
    uint32_t unk04;
    void* culler;      // 08
    uint64_t flags;    // 10
    uint32_t unk18;    // 18
};

// src: reasoned. The object at +0x100 that is told about the new data; vtable slot 41 takes an update record.
class GeometryDataListener {
public:
    virtual ~GeometryDataListener();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Update(GeometryUpdateData& data);
};

// src: modding community (Gamebryo NiGeometryData: reference counted, DeleteThis is vtable slot 1)
class NiGeometryData {
public:
    virtual ~NiGeometryData();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiGeometry@@) seen through the members this function sets; a separate stand-in name because another
// function of this file declares NiGeometry for its comparison.
struct NiGeometryModelView {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    GeometryDataListener* listener;  // 100
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    NiGeometryData* modelData;       // 130
};

// src: modding community (NiGeometry::SetModelData, slot 60) and RTTI. Takes the new model data: refreshes the
// listener first, then holds a reference on the data and drops the old one.
void SetModelData(NiGeometryModelView* geometry, NiGeometryData* data)
{
    if (!data) {
        return;
    }
    if (geometry->listener) {
        GeometryUpdateData update;
        update.time = 0.0f;
        update.culler = 0;
        update.flags = 0;
        update.unk18 = 0;
        geometry->listener->Update(update);
    }
    NiGeometryData* old = geometry->modelData;
    if (old != data) {
        _InterlockedIncrement(&data->refCount);
        geometry->modelData = data;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_141bc7070

// @f4 0x141bc77e0
// NiGeometry::CalculateNormals   nigeometry.cpp:126
namespace f4m_141bc77f0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void target();
};
struct Obj {
    char m_pad[0x130];
    Base* m_obj;
};

void NiGeometry_CalculateNormals(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_141bc77f0

// @f4 0x141bc7800
// NiGeometry::CalculateConsistency   nigeometry.cpp:256
namespace f4m_141bc7810 {
class EntryBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual bool unknown168();
};

struct Entry : EntryBase
{
    uint8_t unknown008[0x38];
    Entry* next;
};

struct Object
{
    uint8_t unknown000[0x18];
    Entry* entry;
    uint8_t unknown020[0x110];
    void* target;
};

void NiGeometryData_SetConsistency(void* target, int value);

void NiGeometry_CalculateConsistency(Object* object)
{
    int value = 0x4000;
    Entry* current = object->entry;
    while (current)
    {
        if (current->unknown168())
        {
            value = 0;
            break;
        }
        current = current->next;
    }
    NiGeometryData_SetConsistency(object->target, value);
}
}   // namespace f4m_141bc7810

// @f4 0x141bc7860
// NiGeometry::ProcessClone   nigeometry.cpp:298
namespace f4m_141bc7870 {
class NiCloningProcess;
class NiObject;
class NiAVObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
};

extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void NiAVObject_ProcessClone(NiAVObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiAVObject : public NiObject {
  char sceneState[272];
};
class NiSkinInstance : public NiObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  void operator=(T *value) {
    T *old = m_pObject;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->m_uiRefCount);
      m_pObject = value;
      if (old && !_InterlockedDecrement(&old->m_uiRefCount))
        old->DeleteThis();
    }
  }
};

class NiGeometry : public NiAVObject {
public:
  NiPointer<class NiProperty> spProperties[2];
  NiPointer<class NiGeometryData> m_spModelData;
  NiPointer<NiSkinInstance> m_spSkinInstance;
  void *pRendererData;
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141bc7870
void NiGeometry::ProcessClone(NiCloningProcess &kCloning) {
  NiAVObject_ProcessClone(this, kCloning);
  NiObject *pkClone = 0;
  kCloning.Lookup(this, pkClone);
  NiGeometry *pkGeom = static_cast<NiGeometry *>(pkClone);
  if (m_spSkinInstance.m_pObject) {
    if (kCloning.Lookup(m_spSkinInstance.m_pObject, pkClone))
      pkGeom->m_spSkinInstance = static_cast<NiSkinInstance *>(pkClone);
    else {
      pkGeom->m_spSkinInstance = static_cast<NiSkinInstance *>(
          m_spSkinInstance.m_pObject->CreateClone(kCloning));
      m_spSkinInstance.m_pObject->ProcessClone(kCloning);
    }
  }
}
}   // namespace f4m_141bc7870

// @f4 0x141bc79f0
// NiGeometry::PostLinkObject   nigeometry.cpp:329
namespace f4m_141bc7a00 {
struct GeometryProperty {
    char base[0x18];
    void* reference;
};

struct Geometry {
    char base[0x108];
    uint64_t flags;
    char reserved[0x10];
    GeometryProperty* primaryProperty;
    GeometryProperty* secondaryProperty;
};

struct BinaryStream;
extern void NiObjectNET_PostLinkObject(Geometry*, BinaryStream*);

void NiGeometry_PostLinkObject(Geometry* geometry, BinaryStream* stream)
{
    NiObjectNET_PostLinkObject(geometry, stream);

    const uint64_t propertyFlag = UINT64_C(1) << 46;
    if (geometry->secondaryProperty && geometry->secondaryProperty->reference)
        geometry->flags |= propertyFlag;
    if (geometry->primaryProperty && geometry->primaryProperty->reference)
        geometry->flags |= propertyFlag;
}
}   // namespace f4m_141bc7a00

// @f4 0x141bc7a50
// NiGeometry::SetSelectiveUpdateFlags   nigeometry.cpp:237
namespace f4m_141bc7a60 {
// Sets the selective-update flags of a geometry: its base class's part, then, when it has geometry data, sets
// flag bits 2 and 1 and reports an update that is not rigid.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiAVObject
{
public:
    void NiAVObject_SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid);   // NiAVObject::SetSelectiveUpdateFlags

    unsigned char unknown000[0x108];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

class NiObject;

// src: RTTI (NiGeometry); geometryData named by its RTTI type (NiGeometryData).
class NiGeometry : public NiAVObject
{
public:
    void NiGeometry_SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid);

    unsigned char unknown110[0x28];
    NiObject* geometryData;
};

void NiGeometry::NiGeometry_SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid)
{
    NiAVObject::NiAVObject_SetSelectiveUpdateFlags(update, transforms, rigid);
    if (geometryData)
    {
        flags |= 4;
        update = true;
        flags |= 2;
        rigid = false;
    }
}
}   // namespace f4m_141bc7a60

// @f4 0x141bc85d0
// NiGeometry::CreateWorldNormals   nigeometry.cpp:666
namespace f4m_141bc85e0 {
// src: PC_PDB_2019 0x141bc85e0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void NiMatrix3_TransformVectors(uint8_t*, uint16_t, uint8_t*, uint8_t*);

struct Point3Slot {
    float x, y, z;
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
};

uint8_t* NiGeometry_CreateWorldNormals(uint8_t* self)
{
    uint16_t n = *(uint16_t*)(*(uint8_t**)(self + 0x130) + 0x10);
    if (n == 0)
        return 0;
    Point3Slot* p = new Point3Slot[n];
    uint8_t* d = *(uint8_t**)(self + 0x130);
    NiMatrix3_TransformVectors(self + 0x70, *(uint16_t*)(d + 0x10), *(uint8_t**)(d + 0x38), (uint8_t*)p);
    return (uint8_t*)p;
}
}   // namespace f4m_141bc85e0

// @f4 0x141bc8680
// NiGeometry::NiGeometry   nigeometry.cpp:73
namespace f4m_141bc8690 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject) _InterlockedIncrement((long*)&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && AtomicDecrement(&pOld->m_uiRefCount) == 0) pOld->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

class NiProperty : public NiRefObject {};
class NiGeometryData : public NiRefObject {};
class NiSkinInstance : public NiRefObject {};

class NiAVObject_FUN_141ba4850
{
public:
    virtual ~NiAVObject_FUN_141ba4850();
    char pad[0x118];
    NiAVObject_FUN_141ba4850() throw();
};

// src: PC_PDB_2019 0x141bc8690
class NiGeometry : public NiAVObject_FUN_141ba4850
{
public:
    NiGeometry() throw();
    NiPointer<NiProperty> spProperties[2];   // 0x120
    NiPointer<NiGeometryData> m_spModelData; // 0x130
    NiPointer<NiSkinInstance> m_spSkinInstance; // 0x138
    void* pRendererData;                     // 0x140
};

NiGeometry::NiGeometry() throw() : pRendererData(0)
{
    spProperties[1] = 0;
    spProperties[0] = 0;
}
}   // namespace f4m_141bc8690

// @f4 0x141bc90f0
// NiGeometry::`scalar deleting destructor'
namespace f4m_141bc9100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiGeometry_dtor(void*, int);

void* NiGeometry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiGeometry_dtor(apArg1, apArg2);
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
}   // namespace f4m_141bc9100

// @f4 0x141bc9570
// NiGeometry::GetVertexCount   nigeometry.inl:24
namespace f4m_141bc9580 {
struct Inner_141bc9580 {
    char unk00[0x10];
    unsigned short value;  // 10
};

struct Object_141bc9580 {
    char unk000[0x130];
    Inner_141bc9580* inner;  // 130
};

// src: reasoned; the inner 16-bit value. Name unknown.
unsigned short NiGeometry_GetVertexCount(const Object_141bc9580* object)
{
    return object->inner->value;
}
}   // namespace f4m_141bc9580

// @f4 0x141bc9580
// NiGeometry::GetVertices   nigeometry.inl:29
namespace f4m_141bc9590 {
// NiGeometry_GetVertices: returns the address of the part at +0x30 of the object held at +0x130.
// src: reasoned (name unknown)
struct Part_141bc9590 {
    uint64_t unk00;  // 00
};

struct Inner_141bc9590 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    Part_141bc9590 part;  // 30
};

struct Object_141bc9590 {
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
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    Inner_141bc9590* inner;  // 130

    Part_141bc9590* NiGeometry_GetVertices();
};

Part_141bc9590* Object_141bc9590::NiGeometry_GetVertices()
{
    return &inner->part;
}
}   // namespace f4m_141bc9590

// @f4 0x141bc9620
// NiGeometry::QAlphaProperty   nigeometry.h:141
namespace f4m_141bc9630 {
void *NiGeometry_QAlphaProperty(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x120);
}
}   // namespace f4m_141bc9630

// @f4 0x141bc9650
// NiGeometry::QNiShadeProperty   nigeometry.h:139
namespace f4m_141bc9660 {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* NiGeometry_QNiShadeProperty(Obj* self) { return self->m_value; }
}   // namespace f4m_141bc9660

// @f4 0x142aefa50
// `dynamic initializer for 'NiGeometry::ms_RTTI''   nigeometry.cpp:40
namespace f4m_142aefa60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiGeometry_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiGeometry type by name.  src: STRING "NiGeometry"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiGeometry_ms_RTTI, "NiGeometry", &NiAVObject_ms_RTTI);
}
}   // namespace f4m_142aefa60
