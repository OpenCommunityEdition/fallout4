#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x141bae250
// NiGeometryData::LoadBinary   nigeometrydata.cpp:535
namespace f4m_141bae260 {
struct NiStream;

struct NiBinaryStream
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual uint64_t Read(void*, uint64_t);

    uint64_t m_uiRead;
};

struct NiBound
{
    float m_x;
    float m_y;
    float m_z;
    float m_radius;
};

class NiGeometryData
{
public:
    template <class T> class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation() : Ptr(0) {}
        TConstPtrAllocation(T* apPtr) : Ptr(apPtr) {}
        operator T*() const { return Ptr; }
        T* Ptr;
    };
    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation() {}
        TPtrAllocation(T* apPtr) : TConstPtrAllocation<T>(apPtr) {}
    };
    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount, unsigned int auiAlign, bool abClear)
    {
        unsigned int uiSize = auiCount * sizeof(NiPoint3);
        TPtrAllocation<NiPoint3> kAlloc((NiPoint3*)MemoryManager::Instance().Allocate(uiSize, auiAlign, true));
        if (abClear && kAlloc.Ptr && uiSize)
            memset(kAlloc.Ptr, 0, uiSize);
        return kAlloc;
    }
    TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount) const { return AllocateVertices(auiCount, 16, false); }
    void* m_vtable;
    uint64_t m_base;
    uint16_t m_usVertices;
    uint16_t m_usID;
    uint16_t m_usDirtyFlags;
    uint16_t m_usDataFlags;
    uint64_t m_unknown18;
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    void* NormalA;
    void* ColorA;
    void* TextureA;
    uint64_t VBLock;
    uint32_t m_uiMaterialCRC;
    void* m_spAdditionalGeomData;
    uint8_t m_ucKeepFlags;
    uint8_t m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;

    unsigned short GetTextureSets() const { return m_usDataFlags & 1; }
    void NiGeometryData_LoadBinary(NiStream& kStream);
};

void NiObject_LoadBinary(void*, void*);
void NiStream_GetGroupFromID(NiStream*, uint32_t);
void NiBound_LoadBinary(void*, NiStream*);
void NiColorA_LoadBinary(NiStream*, void*, uint32_t);
void NiStream_ReadLinkID(void*);

struct NiStream
{
};

void NiGeometryData::NiGeometryData_LoadBinary(NiStream& kStream)
{
    unsigned int uiID;
    unsigned char bHasVertex;
    unsigned char bHasNormal;
    unsigned char bHasColor;

    NiObject_LoadBinary(this, &kStream);

    NiBinaryStream* stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    uint64_t read = stream->Read(&uiID, 4);
    stream->m_uiRead += read;
    NiStream_GetGroupFromID(&kStream, uiID);

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x10, 2);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x68, 1);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x69, 1);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasVertex, 1);
    stream->m_uiRead += read;

    if (bHasVertex != 0)
    {
        this->VertexA = AllocateVertices(this->m_usVertices);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read((NiPoint3*)this->VertexA, ((uint64_t)((unsigned int)this->m_usVertices * 3)) << 2);
            stream->m_uiRead += read;
        }
        else
        {
            memset(this->VertexA, 0, sizeof(NiPoint3) * this->m_usVertices);
        }
    }

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    unsigned int vertexCount = this->m_usVertices;
    read = stream->Read((uint8_t*)this + 0x16, 2);
    stream->m_uiRead += read;

    if ((this->m_usDataFlags & 0xf000) != 0)
        vertexCount *= 3;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x58, 4);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasNormal, 1);
    stream->m_uiRead += read;

    if (bHasNormal != 0)
    {
        unsigned int normalSize = vertexCount * 3;
        normalSize <<= 2;
        this->NormalA = MemoryManager::Instance().Allocate(normalSize, 4, true);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read(this->NormalA, ((uint64_t)(vertexCount * 3)) << 2);
            stream->m_uiRead += read;
        }
    }

    NiBound_LoadBinary(&this->m_kBound, &kStream);

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasColor, 1);
    stream->m_uiRead += read;

    if (bHasColor != 0)
    {
        unsigned int colorSize = (unsigned int)this->m_usVertices << 4;
        void* color = MemoryManager::Instance().Allocate(colorSize, 4, true);
        if (color != 0 && colorSize != 0)
            memset(color, 0, colorSize);
        this->ColorA = color;

        if (this->m_bSaveVertexData)
            NiColorA_LoadBinary(&kStream, color, this->m_usVertices);
    }

    if (GetTextureSets() > 0)
    {
        unsigned int textureSize = (unsigned int)this->m_usVertices << 3;
        this->TextureA = MemoryManager::Instance().Allocate(textureSize, 4, true);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read(this->TextureA, ((uint64_t)((unsigned int)this->m_usVertices * 2)) << 2);
            stream->m_uiRead += read;
        }
    }

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x14, 2);
    stream->m_uiRead += read;
    NiStream_ReadLinkID(&kStream);
}
}   // namespace f4m_141bae260

// @f4 0x141bae5e0
// NiGeometryData::LinkObject   nigeometrydata.cpp:694
namespace f4m_141bae5f0 {
uint64_t NiObject_LinkObject();
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141bae5f0_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiGeometryData_LinkObject(uint64_t arg1, uint64_t arg2)
{
    NiObject_LinkObject();
    const uint64_t callResult241 = NiStream_GetObjectFromLinkID(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue561 != 0) {
                return callResult241;
            } else {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult651 = reinterpret_cast<DispatchInterface141bae5f0_41*>(value291)->Invoke();
                return callResult651;
            }
        }
    }
}
}   // namespace f4m_141bae5f0

// @f4 0x141bae640
// NiGeometryData::RegisterStreamables   nigeometrydata.cpp:701
namespace f4m_141bae650 {
struct NiStream;

struct GeometryDataAttachment_141bae650 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool RegisterStreamables(NiStream* stream);
};

struct NiGeometryData {
    char unknown[0x60];
    GeometryDataAttachment_141bae650* attachment;

    bool NiGeometryData_RegisterStreamables(NiStream* stream);
};

bool NiObject_RegisterStreamables(NiGeometryData* geometry, NiStream* stream);

bool NiGeometryData::NiGeometryData_RegisterStreamables(NiStream* stream)
{
    if (!NiObject_RegisterStreamables(this, stream)) {
        return false;
    }
    if (attachment && !attachment->RegisterStreamables(stream)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141bae650

// @f4 0x141bae6a0
// NiGeometryData::SaveBinary   nigeometrydata.cpp:713
namespace f4m_141bae6b0 {
class NiBound;
class NiColorA;
class NiGeometryData;
class NiObject;
class NiStream;
class NiBound {
public:
    void SaveBinary(NiStream &);
};
class NiColorA {
public:
    static void SaveBinary(NiStream &, NiColorA *, unsigned int);
};
class NiGeometryData {
public:
    virtual void SaveBinary(NiStream & kStream);
};
class NiObject {
public:
    virtual void SaveBinary(NiStream &);
};

// src: PC_PDB_2019 0x141bae6b0
void NiGeometryData::SaveBinary(NiStream & kStream)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kStream;
    int64_t *v1;
    int64_t v2;
    int64_t v3;
    uint32_t v4;
    char home_8;
    char home_10;
    char home_18;
    uint16_t home_20;
    uint32_t  s48;

    ((NiObject *)((uint8_t *)self))->NiObject::SaveBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x3a0);
    s48 = 0;
    v2 = (*(int64_t (**)(int64_t *, uint32_t *, uint64_t))(*v1 + 0x30))(v1,&s48,4);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x10,2);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x68,1);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x69,1);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_8 = *(int64_t *)(self + 0x30) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&home_8,1);
    v1[1] = v1[1] + v2;
    if ((home_8 != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v2 = (*(int64_t (**)(int64_t *, uint64_t, uint32_t))(*v1 + 0x30))(v1,*(uint64_t *)(self + 0x30), ((uint32_t)*(uint16_t *)(self + 0x10) + (uint32_t)*(uint16_t *)(self + 0x10) * 2) * 4);
        v1[1] = v1[1] + v2;
    }
    if (*(int64_t *)(self + 0x48) == 0) {
        *(uint16_t *)(self + 0x16) = *(uint16_t *)(self + 0x16) & 0xfffe;
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x16,2);
    v1[1] = v1[1] + v2;
    v4 = (uint32_t)*(uint16_t *)(self + 0x10);
    if ((*(uint16_t *)(self + 0x16) & 0xf000) != 0) {
        v4 = v4 * 3;
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x58,4);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_10 = *(int64_t *)(self + 0x38) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&home_10,1);
    v1[1] = v1[1] + v2;
    if ((home_10 != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v1[1] += (*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x30))(v1, *(uint64_t *)(self + 0x38), (uint64_t)(uint32_t)(v4 * 12));
    }
    ((NiBound *)((uint8_t *)(self + 0x20)))->SaveBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_18 = *(int64_t *)(self + 0x40) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&home_18,1);
    v1[1] = v1[1] + v2;
    if ((home_18 != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        NiColorA::SaveBinary(*(NiStream *)(a1), (NiColorA *)(*(uint8_t **)(self + 0x40)), (uint32_t)*(uint16_t *)(self + 0x10));
    }
    v3 = (*(uint16_t *)(self + 0x16) & 1) * (uint32_t)*(uint16_t *)(self + 0x10);
    if (((v3 != 0) && (*(int64_t *)(self + 0x48) != 0)) && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v1[1] += (*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x30))(v1, *(uint64_t *)(self + 0x48), (uint64_t)(uint32_t)(v3 * 8));
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_20 = *(uint16_t *)(self + 0x14) & 0x7000;
    v2 = (*(int64_t (**)(int64_t *, uint16_t *, uint64_t))(*v1 + 0x30))(v1,&home_20,2);
    v1[1] = v1[1] + v2;
    (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)a1 + 0x58))(a1,*(uint64_t *)(self + 0x60));
    return;
}
}   // namespace f4m_141bae6b0

// @f4 0x141baec50
// NiGeometryData::~NiGeometryData   nigeometrydata.cpp:103
namespace f4m_141baec60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x10];
    Object2* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e16038[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* NiGeometryData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e16038;
    if (apArg1->m60 != 0)
    {
        Object2* value = apArg1->m60;
        apArg1->m60 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    void* value5 = apArg1->m30;
    if (DAT_1438cce00 != 2)
    {
        void* value3 = apArg1->m30;
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value5 = value3;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value5, 1);
    apArg1->m30 = 0;
    void* value9 = (&apArg1->m38)[0];
    if (DAT_1438cce00 != 2)
    {
        void* value7 = (&apArg1->m38)[0];
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value9 = value7;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value9, 1);
    (&apArg1->m38)[0] = 0;
    void* value13 = apArg1->m40;
    if (DAT_1438cce00 != 2)
    {
        void* value11 = apArg1->m40;
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value13 = value11;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value13, 1);
    apArg1->m40 = 0;
    void* value17 = (&apArg1->m48)[0];
    if (DAT_1438cce00 != 2)
    {
        void* value15 = (&apArg1->m48)[0];
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value17 = value15;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value17, 1);
    (&apArg1->m48)[0] = 0;
    if (apArg1->m60 != 0)
    {
        Object2* value19 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value19->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return DAT_142c4cc38;
}
}   // namespace f4m_141baec60

// @f4 0x141baedb0
// NiGeometryData::CreateVertices   nigeometrydata.cpp:144
namespace f4m_141baedc0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* memset_f(void* dst, int val, uint64_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baedc0 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[0x1e];
    void* unk30;
};

extern "C" void NiGeometryData_CreateVertices(Cls_141baedc0* self, uint8_t flag)
{
    if (self->unk30 == nullptr) {
        uint32_t size = static_cast<uint32_t>(self->unk10) * 12;
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->unk30 = MemoryManager_Allocate(&DAT_1438cc980, size, 0x10, true);
    }
    if (flag != 0) {
        uint64_t size = static_cast<uint64_t>(self->unk10) * 12;
        memset_f(self->unk30, 0, size);
    }
}
}   // namespace f4m_141baedc0

// @f4 0x141baee50
// NiGeometryData::CreateNormals   nigeometrydata.cpp:161
namespace f4m_141baee60 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* memset_f(void* dst, int value, uint64_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baee60 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[4];
    uint16_t unk16;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" void NiGeometryData_CreateNormals(Cls_141baee60* self, uint8_t clear)
{
    uint32_t stride = 1;
    if ((self->unk16 & 0xf000U) != 0) {
        stride = 3;
    }
    if (self->unk38 == nullptr) {
        uint32_t count = self->unk10;
        uint32_t size = count * stride;
        size = size * 3;
        size = size << 2;
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->unk38 = MemoryManager_Allocate(&DAT_1438cc980, size, 4, true);
    }
    if (clear != 0) {
        uint64_t count = self->unk10;
        uint64_t size = count * stride;
        size = size * 3;
        size = size << 2;
        memset_f(self->unk38, 0, size);
    }
}
}   // namespace f4m_141baee60

// @f4 0x141baf050
// NiGeometryData::ClearNormals   nigeometrydata.cpp:934
namespace f4m_141baf060 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baf060 {
    uint8_t unk00[0x38];
    void* ptr38;
};

extern "C" void NiGeometryData_ClearNormals(Cls_141baf060* self)
{
    void* p = self->ptr38;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, true);
    self->ptr38 = nullptr;
}
}   // namespace f4m_141baf060

// @f4 0x141baf0b0
// NiGeometryData::ClearColors   nigeometrydata.cpp:940
namespace f4m_141baf0c0 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void NiGeometryData_ClearColors(Object* apThis)
{
	unsigned __int64 v0 = apThis->u40;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, true);
	apThis->u40 = 0;
}
}   // namespace f4m_141baf0c0

// @f4 0x141baf110
// NiGeometryData::CreateColors   nigeometrydata.cpp:210
namespace f4m_141baf120 {
class NiColorA {
public:
    float r, g, b, a;
};

extern "C" const NiColorA NiColorA_BLACK;

class NiGeometryData {
public:
    template <class T> struct TPtrAllocation {
        T* ptr;
    };
    char niObjectStorage[16];
    unsigned short m_usVertices, m_usID, m_usDirtyFlags, m_usDataFlags;
    char boundAndArrays[40];
    TPtrAllocation<NiColorA> ColorA;

    void CreateColors(bool bInitialize);
};

// src: PC_PDB_2019 0x141baf120
void NiGeometryData::CreateColors(bool bInitialize)
{
    if (!ColorA.ptr) {
        const unsigned int bytes = m_usVertices * sizeof(NiColorA);
        NiColorA* colors = static_cast<NiColorA*>(
            MemoryManager::Instance().Allocate(bytes, __alignof(NiColorA), true));
        if (colors && bytes)
            memset(colors, 0, bytes);
        ColorA.ptr = colors;
    }
    if (bInitialize) {
        const TPtrAllocation<NiColorA> allocation = ColorA;
        for (unsigned short i = 0; i < m_usVertices; ++i) {
            allocation.ptr[i] = NiColorA_BLACK;
        }
    }
}
}   // namespace f4m_141baf120

// @f4 0x141baf210
// NiGeometryData::CreateTextures   nigeometrydata.cpp:225
namespace f4m_141baf220 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct SlotBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t count;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t flags;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void** slots;
};

// Allocates the slot table on first use (marking it owned) and optionally clears it.
void NiGeometryData_CreateTextures(SlotBlock* block, bool clear) {
    if (!block->slots) {
        uint32_t size = block->count * 8;
        block->slots = static_cast<void**>(GetMemoryManager().Allocate(size, 4, true));
        block->flags |= 1;
    }
    if (clear) {
        memset(block->slots, 0, block->count * sizeof(void*));
    }
}
}   // namespace f4m_141baf220

// @f4 0x141baf2b0
// NiGeometryData::AppendTextureSet   nigeometrydata.cpp:244
namespace f4m_141baf2c0 {
struct NiPoint2 {
    float x;
    float y;
};

struct NiGeometryData {
    uint8_t pad00[0x10];
    uint16_t m_usVertices;
    uint16_t m_usID;
    uint16_t m_usDirtyFlags;
    uint16_t m_usDataFlags;
    uint8_t pad18[0x30];
    NiPoint2* TextureA;
    uint8_t pad50[0x20];

    void AppendTextureSet(NiPoint2* pkSet);
};

extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    extern void MemoryManager_UpdateInitState(void* initState, int* state);
    extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool clear);
}

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);

// src: PC_PDB_2019 0x141baf2c0
void NiGeometryData::AppendTextureSet(NiPoint2* pkSet)
{
    if (TextureA == nullptr) {
        uint32_t byteCount = (uint32_t)m_usVertices << 3;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        NiPoint2* textureSet = (NiPoint2*)MemoryManager_Allocate(&DAT_1438cc980, byteCount, 4, true);
        uint64_t copySize = (uint64_t)m_usVertices << 3;
        m_usDataFlags |= 1;
        TextureA = textureSet;
        memcpy_s(textureSet, copySize, pkSet, copySize);
    }
}
}   // namespace f4m_141baf2c0

// @f4 0x141baf340
// NiGeometryData::Replace   nigeometrydata.cpp:267
namespace f4m_141baf350 {
class NiPoint3;
class NiPoint2;
class NiColorA;

class NiBound {
public:
    void ComputeFromData(int count, const NiPoint3* points);

private:
    float center[3];
    float radius;
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void* allocation, bool aligned);

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

inline void NiFree(void* allocation)
{
    MemoryManager::Instance().Deallocate(allocation, true);
}

class NiObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();

private:
    unsigned int refCount;
};

class NiGeometryData : public NiObject {
public:
    enum DataFlags { TextureSetMask = 1, PreservedDataFlags = 0xffe };

    template <class T>
    class TPtrAllocation {
    public:
        T* data;
    };

    virtual unsigned short GetVertexCount() const;

    void Replace(unsigned short count, TPtrAllocation<NiPoint3> vertices,
        TPtrAllocation<NiPoint3> normals, TPtrAllocation<NiColorA> colors,
        TPtrAllocation<NiPoint2> texCoords, unsigned short textureSets, DataFlags flags);

private:
    template <class T>
    static void DeallocateArray(TPtrAllocation<T>& allocation)
    {
        NiFree(allocation.data);
        allocation.data = 0;
    }

    unsigned short vertexCount;
    unsigned short streamState[2];
    unsigned short dataFlags;
    unsigned char geometryState[8];
    NiBound bound;
    TPtrAllocation<NiPoint3> vertexAllocation;
    TPtrAllocation<NiPoint3> normalAllocation;
    TPtrAllocation<NiColorA> colorAllocation;
    TPtrAllocation<NiPoint2> textureAllocation;
};

// src: PC_PDB_2019 0x141baf350
void NiGeometryData::Replace(unsigned short count, TPtrAllocation<NiPoint3> vertices,
    TPtrAllocation<NiPoint3> normals, TPtrAllocation<NiColorA> colors,
    TPtrAllocation<NiPoint2> texCoords, unsigned short textureSets, DataFlags flags)
{
    if (vertices.data != vertexAllocation.data) {
        DeallocateArray(vertexAllocation);
        vertexAllocation = vertices;
    }
    if (normals.data != normalAllocation.data) {
        DeallocateArray(normalAllocation);
        normalAllocation = normals;
    }
    if (colors.data != colorAllocation.data) {
        DeallocateArray(colorAllocation);
        colorAllocation = colors;
    }
    if (texCoords.data != textureAllocation.data) {
        DeallocateArray(textureAllocation);
        textureAllocation = texCoords;
    }

    vertexCount = count;
    dataFlags &= PreservedDataFlags;
    dataFlags |= static_cast<unsigned short>((textureSets & TextureSetMask) | flags);

    const unsigned short boundCount = GetVertexCount();
    if (boundCount != 0 && vertexAllocation.data)
        bound.ComputeFromData(boundCount, vertexAllocation.data);
}
}   // namespace f4m_141baf350

// @f4 0x141baf4e0
// NiGeometryData::SetConsistency   nigeometrydata.cpp:116
namespace f4m_141baf4f0 {
// src: reasoned; the linked record keeps a lock byte at +0x17
struct Record_141baf4f0 {
    char unk00[0x17];
    bool locked;  // 17
};

struct Object_141baf4f0 {
    char unk00[0x14];
    unsigned short flags;      // 14
    char unk16[0x4a];
    Record_141baf4f0* record;  // 60
};

// src: reasoned; replaces bits 12-14 of the flags unless the linked record is locked. Name unknown.
void NiGeometryData_SetConsistency(Object_141baf4f0* object, unsigned short bits)
{
    Record_141baf4f0* record = object->record;
    if (!record || !record->locked) {
        object->flags &= 0x8fff;
        object->flags |= bits;
    }
}
}   // namespace f4m_141baf4f0

// @f4 0x141baf510
// NiGeometryData::MarkAsChanged   nigeometrydata.cpp:129
namespace f4m_141baf520 {
// Shared state; a non-zero byte at 0x17 locks the dirty flags.
struct SharedState
{
    uint8_t unknown00[0x17];
    bool locked;  // 0x17
};

struct DirtyTracked
{
    uint8_t unknown00[0x14];
    uint16_t dirtyFlags;  // 0x14
    uint8_t unknown16[0x4a];
    SharedState* shared;  // 0x60

    void NiGeometryData_MarkAsChanged(uint16_t flags);
};

// Marks the given flags (low twelve bits) dirty unless the shared state is locked.
void DirtyTracked::NiGeometryData_MarkAsChanged(uint16_t flags)
{
    if (!shared || !shared->locked)
        dirtyFlags |= flags & 0xFFF;
}
}   // namespace f4m_141baf520

// @f4 0x141baf540
// NiGeometryData::SetAdditionalGeometryData   nigeometrydata.cpp:336
namespace f4m_141baf550 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x60.  src: reasoned name
struct Holder {
    char unknown000[0x60];
    RefObject* object;

    void NiGeometryData_SetAdditionalGeometryData(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::NiGeometryData_SetAdditionalGeometryData(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141baf550

// @f4 0x141baf580
// NiGeometryData::SetData   nigeometrydata.cpp:306
namespace f4m_141baf590 {
// src: PDB 1.10.155
struct NiPoint2 {
    float x;
    float y;
};

// src: PDB 1.10.155
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155
struct NiBound {
    NiPoint3 center;
    float radius;
};

// src: PDB 1.10.155
template <typename T>
struct TPtrAllocation {
    T *Ptr;
};

// src: PDB 1.10.155
struct NiAdditionalGeometryData;

// src: PDB 1.10.155
struct NiObject {
    void **vtbl;
    void *refData; // pad to 0x10
};

// src: PDB 1.10.155
class NiGeometryData : public NiObject {
public:
    unsigned short m_usVertices;            // 0x10
    unsigned short m_usID;                  // 0x12
    unsigned short m_usDirtyFlags;          // 0x14
    unsigned short m_usDataFlags;           // 0x16
    char _pad18[0x8];                       // 0x18
    NiBound m_kBound;                       // 0x20
    TPtrAllocation<NiPoint3> VertexA;      // 0x30
    TPtrAllocation<NiPoint3> NormalA;       // 0x38
    TPtrAllocation<NiColorA> ColorA;        // 0x40
    TPtrAllocation<NiPoint2> TextureA;      // 0x48
    char _pad50[0x18];                      // 0x50 - BSReadWriteLock etc., not used here

    typedef unsigned short DataFlags;
};

void NiBound_ComputeFromData(NiBound *bound, unsigned short count, NiPoint3 *vertices);

// src: PDB 1.10.155 NiGeometryData::SetData
void NiGeometryData_SetData(
    NiGeometryData *self,
    unsigned short usVertices,
    TPtrAllocation<NiPoint3> pkVertex,
    TPtrAllocation<NiPoint3> pkNormal,
    TPtrAllocation<NiColorA> pkColor,
    TPtrAllocation<NiPoint2> pkTexture,
    unsigned short usNumTextureSets,
    NiGeometryData::DataFlags eNBTMethod)
{
    unsigned short v9;
    NiPoint3 *Ptr;

    self->m_usVertices = usVertices;
    self->ColorA = pkColor;
    self->VertexA = pkVertex;
    self->TextureA = pkTexture;
    self->NormalA = pkNormal;
    self->m_usDataFlags &= 0xFFEu;
    self->m_usDataFlags |= (unsigned short)eNBTMethod | (usNumTextureSets & 1);
    v9 = ((unsigned short (__fastcall *)(NiGeometryData *))(*(void ***)self)[0x148 / 8])(self);
    if (v9 != 0) {
        Ptr = self->VertexA.Ptr;
        if (Ptr != 0) {
            NiBound_ComputeFromData(&self->m_kBound, v9, Ptr);
        }
    }
}
}   // namespace f4m_141baf590

// @f4 0x141baf640
// NiGeometryData::IndexSort   nigeometrydata.cpp:345
namespace f4m_141baf650 {
extern "C" void* NiMalloc(uint64_t size);
extern "C" void NiGeometryData_IndexQSort(void* self, void* a, uint32_t b, uint32_t c, uint64_t d, uint64_t e, uint64_t f, uint64_t g);

struct Cls_141baf650 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[0x1e];
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" void NiGeometryData_IndexSort(Cls_141baf650* self, void** out1, void** out2, uint8_t flags)
{
    uint32_t count = self->unk10;
    uint64_t size = static_cast<uint64_t>(count) * 2;
    void* p1 = NiMalloc(size);
    *out1 = p1;
    void* p2 = NiMalloc(size);
    *out2 = p2;

    uint16_t i = 0;
    if (static_cast<int32_t>(count) > 0) {
        do {
            uint16_t* arr = static_cast<uint16_t*>(*out1);
            arr[i] = i;
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(count));
    }

    uint64_t a = 0;
    uint64_t b = 0;
    uint64_t c = 0;
    uint64_t d = 0;
    if (flags & 1) {
        a = self->unk30;
    }
    if (flags & 2) {
        b = self->unk38;
    }
    if (flags & 4) {
        c = self->unk40;
    }
    if (flags & 8) {
        d = self->unk48;
    }

    NiGeometryData_IndexQSort(self, *out1, 0, count - 1, a, b, c, d);

    uint16_t j = 0;
    if (static_cast<int32_t>(count) > 0) {
        do {
            uint16_t* arr1 = static_cast<uint16_t*>(*out1);
            uint16_t v = arr1[j];
            uint16_t* arr2 = static_cast<uint16_t*>(*out2);
            arr2[v] = j;
            ++j;
        } while (static_cast<int32_t>(j) < static_cast<int32_t>(count));
    }
}
}   // namespace f4m_141baf650

// @f4 0x141baf740
// NiGeometryData::VertexCompare   nigeometrydata.cpp:492
namespace f4m_141baf750 {
struct F3_141baf750 { float x, y, z; };
struct F4_141baf750 { float r, g, b, a; };
struct F2_141baf750 { float x, y; };

// src: PC_PDB_2019 0x141baf750
int NiGeometryData_VertexCompare(void* self, uint16_t v0, uint16_t v1,
                  const F3_141baf750* a0, const F3_141baf750* a1,
                  const F4_141baf750* a2, const F2_141baf750* a3)
{
    if (a0) {
        const float* p1 = &a0[v1].x;
        const float* p0 = &a0[v0].x;
        for (uint32_t i = 0; i < 3; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (a1) {
        const float* p1 = &a1[v1].x;
        const float* p0 = &a1[v0].x;
        for (uint32_t i = 0; i < 3; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (a2) {
        const float* p1 = &a2[v1].r;
        const float* p0 = &a2[v0].r;
        for (uint32_t i = 0; i < 4; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (a3) {
        const float* p1 = &a3[v1].x;
        const float* p0 = &a3[v0].x;
        for (uint32_t i = 0; i < 2; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141baf750

// @f4 0x141baf8b0
// NiGeometryData::AllocateVertices   nigeometrydata.cpp:1021
namespace f4m_141baf8c0 {
// src: PDB 1.10.155
struct NiGeometryData
{
  template <class T>
  struct TPtrAllocation
  {
    T* Ptr;
  };

  static TPtrAllocation<NiPoint3>* AllocateVertices(TPtrAllocation<NiPoint3>* result, unsigned int auiCount, unsigned int auiAlign, bool __formal);
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uiinitFence);
void* MemoryManager_Allocate(unsigned char* cbuffer, unsigned __int64 uiBytes, unsigned int uiAlign, bool abClear);

// src: PDB 1.10.155
NiGeometryData::TPtrAllocation<NiPoint3>* NiGeometryData::AllocateVertices(
        TPtrAllocation<NiPoint3>* result,
        unsigned int auiCount,
        unsigned int auiAlign,
        bool __formal)
{
  unsigned int uiBytes = sizeof(NiPoint3) * auiCount;

  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

  result->Ptr = (NiPoint3*)MemoryManager_Allocate(DAT_1438cc980, uiBytes, auiAlign, true);
  return result;
}
}   // namespace f4m_141baf8c0

// @f4 0x141baf920
// NiGeometryData::AllocateNormals   nigeometrydata.cpp:1028
namespace f4m_141baf930 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baf930 {
    void* data;
};

extern "C" Cls_141baf930* NiGeometryData_AllocateNormals(Cls_141baf930* self, uint32_t count, uint32_t align)
{
    uint32_t size = count * 3 * 4;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    self->data = MemoryManager_Allocate(&DAT_1438cc980, size, align, true);
    return self;
}
}   // namespace f4m_141baf930

// @f4 0x141baf990
// NiGeometryData::AllocateColors   nigeometrydata.cpp:1035
namespace f4m_141baf9a0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* memset_f(void* dst, int val, uint64_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baf9a0 {
    void* data;
};

extern "C" Cls_141baf9a0* NiGeometryData_AllocateColors(Cls_141baf9a0* self, uint32_t count, uint32_t align)
{
    uint32_t size = count << 4;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, size, align, true);
    void* result = mem;
    if (mem != nullptr && size != 0) {
        memset_f(mem, 0, size);
        self->data = result;
    } else {
        self->data = result;
    }
    return self;
}
}   // namespace f4m_141baf9a0

// @f4 0x141bafa20
// NiGeometryData::AllocateTextures   nigeometrydata.cpp:1043
namespace f4m_141bafa30 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141bafa30 {
    void* data;
};

extern "C" Cls_141bafa30* NiGeometryData_AllocateTextures(Cls_141bafa30* self, uint32_t count, uint32_t align)
{
    uint32_t size = count * 8;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    self->data = MemoryManager_Allocate(&DAT_1438cc980, size, align, true);
    return self;
}
}   // namespace f4m_141bafa30

// @f4 0x141bafa90
// NiGeometryData::DeallocateVertices   nigeometrydata.cpp:1050
namespace f4m_141bafaa0 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateVertices(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafaa0

// @f4 0x141bafaf0
// NiGeometryData::DeallocateNormals   nigeometrydata.cpp:1057
namespace f4m_141bafb00 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateNormals(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafb00

// @f4 0x141bafb50
// NiGeometryData::DeallocateColors   nigeometrydata.cpp:1064
namespace f4m_141bafb60 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateColors(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafb60

// @f4 0x141bafbb0
// NiGeometryData::DeallocateTextures   nigeometrydata.cpp:1071
namespace f4m_141bafbc0 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateTextures(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafbc0

// @f4 0x141bafdd0
// NiGeometryData::IndexQSort   nigeometrydata.cpp:386
namespace f4m_141bafde0 {
int NiGeometryData_VertexCompare(void* owner, uint16_t first, uint16_t second, const float* positions, const float* normals, const float* tangents, const float* coords);
int NiGeometryData_ChoosePivot(void* owner, uint16_t* items, int left, int right, const float* positions, const float* normals, const float* tangents, const float* coords);

// Sorts the 16-bit indices in items[left..right] with a quicksort whose ordering compares float
// attribute arrays (positions, normals, tangents, texture coordinates).
void NiGeometryData_IndexQSort(void* owner, uint16_t* items, int left, int right, const float* positions, const float* normals, const float* tangents, const float* coords)
{
    if (right > left) {
        int low = left - 1;
        int high = right + 1;
        int pivot = NiGeometryData_ChoosePivot(owner, items, left, right, positions, normals, tangents, coords);
        for (;;) {
            do {
                --high;
            } while (NiGeometryData_VertexCompare(owner, pivot, items[high], positions, normals, tangents, coords) < 0);
            do {
                ++low;
            } while (NiGeometryData_VertexCompare(owner, items[low], pivot, positions, normals, tangents, coords) < 0);
            if (low >= high) {
                break;
            }
            uint16_t temp = items[low];
            items[low] = items[high];
            items[high] = temp;
        }
        if (high == right) {
            NiGeometryData_IndexQSort(owner, items, left, high - 1, positions, normals, tangents, coords);
        }
        NiGeometryData_IndexQSort(owner, items, left, high, positions, normals, tangents, coords);
        NiGeometryData_IndexQSort(owner, items, high + 1, right, positions, normals, tangents, coords);
    }
}
}   // namespace f4m_141bafde0

// @f4 0x141bb0030
// NiGeometryData::ChoosePivot   nigeometrydata.cpp:435
namespace f4m_141bb0040 {
class NiColorA;
class NiPoint2;

// src: PC_PDB_2019 0x141bb0040
class NiGeometryData
{
public:
    // src: PC_PDB_2019 0x141baf750
    int VertexCompare(unsigned short first, unsigned short second, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;

protected:
    int ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;
};

// src: PC_PDB_2019 0x141bb0040
int NiGeometryData::ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
    const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const
{
    const size_t middlePosition = (l + r) >> 1;
    const unsigned short middle = pusIndex[middlePosition];
    const unsigned short left = pusIndex[l];

    if (VertexCompare(left, middle, apVertices, apNormals, apColors, apTextures) < 0)
    {
        const unsigned short right = pusIndex[r];
        if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
            return middle;
        if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
            return right;
        return left;
    }

    const unsigned short right = pusIndex[r];
    if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
        return left;
    if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
        return right;
    return middle;
}
}   // namespace f4m_141bb0040

// @f4 0x141bb02d0
// NiPointer<NiAdditionalGeometryData>::operator=   nismartpointer.h:155
namespace f4m_141bb02e0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bb02e0

// @f4 0x141bb0420
// NiPointer<NiAdditionalGeometryData>::operator NiAdditionalGeometryData *   nismartpointer.h:125
namespace f4m_141bb0430 {
__int64 NiPointer_op_convert(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0430

// @f4 0x141bb0430
// NiGeometryData::TConstPtrAccessor<NiColorA>::operator NiColorA const *   nigeometrydata.h:183
namespace f4m_141bb0440 {
__int64 NiGeometryData_TConstPtrAccessor_op_convert(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0440

// @f4 0x141bb0440
// NiGeometryData::TConstPtrAccessor<NiPoint2>::operator NiPoint2 const *   nigeometrydata.h:183
namespace f4m_141bb0450 {
__int64 NiGeometryData_TConstPtrAccessor_op_convert_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0450

// @f4 0x141bb0450
// NiGeometryData::TConstPtrAccessor<NiPoint3>::operator NiPoint3 const *   nigeometrydata.h:183
namespace f4m_141bb0460 {
__int64 NiGeometryData_TConstPtrAccessor_op_convert_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0460

// @f4 0x141bb0460
// NiGeometryData::TConstPtrAllocation<NiColorA>::operator bool   nigeometrydata.h:136
namespace f4m_141bb0470 {
class NiObject {
public:
    bool NiGeometryData_TConstPtrAllocation_op_convert();

    void* vtable;
};

bool NiObject::NiGeometryData_TConstPtrAllocation_op_convert()
{
    return vtable != 0;
}
}   // namespace f4m_141bb0470

// @f4 0x141bb0470
// NiGeometryData::TConstPtrAllocation<NiPoint2>::operator bool   nigeometrydata.h:136
namespace f4m_141bb0480 {
class NiObject {
public:
    bool NiGeometryData_TConstPtrAllocation_op_convert_2();

    void* vtable;
};

bool NiObject::NiGeometryData_TConstPtrAllocation_op_convert_2()
{
    return vtable != 0;
}
}   // namespace f4m_141bb0480

// @f4 0x141bb0480
// NiGeometryData::TConstPtrAllocation<NiPoint3>::operator bool   nigeometrydata.h:136
namespace f4m_141bb0490 {
class NiObject {
public:
    bool NiGeometryData_TConstPtrAllocation_op_convert_3();

    void* vtable;
};

bool NiObject::NiGeometryData_TConstPtrAllocation_op_convert_3()
{
    return vtable != 0;
}
}   // namespace f4m_141bb0490

// @f4 0x141bb0490
// NiPointer<NiAdditionalGeometryData>::operator->   nismartpointer.h:137
namespace f4m_141bb04a0 {
__int64 NiPointer_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb04a0

// @f4 0x141bb04a0
// NiGeometryData::`scalar deleting destructor'
namespace f4m_141bb04b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiGeometryData;

void NiGeometryData_dtor(NiGeometryData* object);  // NiGeometryData's destructor

// src: RTTI (slot 0 of NiGeometryData's vtable, .?AVNiGeometryData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiGeometryData* object, unsigned int flags)
{
    NiGeometryData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bb04b0

// @f4 0x141bb0510
// NiGeometryData::AllocateColors   nigeometrydata.h:441
namespace f4m_141bb0520 {
void NiGeometryData_AllocateColors(void*, int, int, unsigned char);

void* NiGeometryData_AllocateColors_2(void* apArg1, void* apArg2, int apArg3)
{
    NiGeometryData_AllocateColors(apArg2, apArg3, 4, 1);
    return apArg2;
}
}   // namespace f4m_141bb0520

// @f4 0x141bb0540
// NiGeometryData::AllocateNormals   nigeometrydata.h:436
namespace f4m_141bb0550 {
class HeapManager;

void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

class ElementBuffer
{
public:
    ElementBuffer(Element* elements) : data(elements) {}

    Element* data;
};

struct ElementAllocator
{
    ElementBuffer NiGeometryData_AllocateNormals_2(uint32_t count);
};

// Allocates a 4-byte-aligned block from the game heap for the given number of 12-byte elements.
ElementBuffer ElementAllocator::NiGeometryData_AllocateNormals_2(uint32_t count)
{
    uint32_t size = count * sizeof(Element);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ElementBuffer(static_cast<Element*>(MemoryManager_Allocate(&DAT_1438cc980, size, 4, true)));
}
}   // namespace f4m_141bb0550

// @f4 0x141bb05a0
// NiGeometryData::AllocateTextures   nigeometrydata.h:446
namespace f4m_141bb05b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* NiGeometryData_AllocateTextures_2(void* self, void** out, uint32_t count)
{
    uint32_t size = count * 8;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, size, 4, true);
    *out = mem;
    return out;
}
}   // namespace f4m_141bb05b0

// @f4 0x141bb0600
// NiGeometryData::AllocateVertices   nigeometrydata.h:431
namespace f4m_141bb0610 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* NiGeometryData_AllocateVertices(void* self, void** out, uint32_t count)
{
    uint32_t size = count * 3 * 4;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, size, 0x10, true);
    *out = mem;
    return out;
}
}   // namespace f4m_141bb0610

// @f4 0x141bb0660
// NiGeometryData::GetActiveVertexCount   nigeometrydata.inl:112
namespace f4m_141bb0670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int NiGeometryData_GetActiveVertexCount(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141bb0670

// @f4 0x141bb0670
// NiGeometryData::GetAdditionalGeometryData   nigeometrydata.inl:117
namespace f4m_141bb0680 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

void* NiGeometryData_GetAdditionalGeometryData(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_141bb0680

// @f4 0x141bb0680
// NiGeometryData::GetCompressFlags   nigeometrydata.inl:87
namespace f4m_141bb0690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    uint8_t unk68;
    uint8_t unk69;
};

unsigned int NiGeometryData_GetCompressFlags(UnkObject* self) {
    return self->unk69;
}
}   // namespace f4m_141bb0690

// @f4 0x141bb0690
// NiGeometryData::GetDataAlignment   nigeometrydata.h:418
namespace f4m_141bb06a0 {
// Fixed result: always reports four.
int NiGeometryData_GetDataAlignment()
{
    return 4;
}
}   // namespace f4m_141bb06a0

// @f4 0x141bb06a0
// NiGeometryData::GetKeepFlags   nigeometrydata.inl:77
namespace f4m_141bb06b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    uint8_t unk68;
};

unsigned int NiGeometryData_GetKeepFlags(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_141bb06b0

// @f4 0x141bb06b0
// NiGeometryData::GetNormalBinormalTangentMethod   nigeometrydata.inl:24
namespace f4m_141bb06c0 {
struct Object;

struct Object
{
	char pad00[0x16];
	unsigned short u16;
};



unsigned int NiGeometryData_GetNormalBinormalTangentMethod(Object* apThis)
{

	return apThis->u16 & 0xf000;
}
}   // namespace f4m_141bb06c0

// @f4 0x141bb06c0
// NiGeometryData::GetRTTI   nigeometrydata.h:65
namespace f4m_141bb06d0 {
struct NiRTTI;
extern const NiRTTI NiGeometryData_ms_RTTI;

class NiGeometryData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiGeometryData::GetRTTI() const
{
    return &NiGeometryData_ms_RTTI;
}
}   // namespace f4m_141bb06d0

// @f4 0x141bb06d0
// NiGeometryData::GetTextureSets   nigeometrydata.inl:52
namespace f4m_141bb06e0 {
// src: unknown (stand-in type; address 0x141bb06e0)

struct UnkClass_141bb06e0 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    uint16_t unk14;
    uint16_t unk16;
    int NiGeometryData_GetTextureSets();
};

int UnkClass_141bb06e0::NiGeometryData_GetTextureSets() {
    return unk16 & 1;
}
}   // namespace f4m_141bb06e0

// @f4 0x141bb06e0
// NiAdditionalGeometryData::GetVBReady   niadditionalgeometrydata.h:111
namespace f4m_141bb06f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint8_t unk16;
    uint8_t unk17;
};

unsigned int NiAdditionalGeometryData_GetVBReady(UnkObject* self) {
    return self->unk17;
}
}   // namespace f4m_141bb06f0

// @f4 0x141bb06f0
// NiGeometryData::GetVertexCount   nigeometrydata.inl:18
namespace f4m_141bb0700 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int NiGeometryData_GetVertexCount(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141bb0700

// @f4 0x141bb0700
// NiGeometryData::HasColors   nigeometrydata.h:261
namespace f4m_141bb0710 {
// NiGeometryData_HasColors: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct Object_141bb0710 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    value;  // 40

    bool NiGeometryData_HasColors();
};

bool Object_141bb0710::NiGeometryData_HasColors()
{
    return value != 0;
}
}   // namespace f4m_141bb0710

// @f4 0x141bb0710
// NiGeometryData::HasNormals   nigeometrydata.h:229
namespace f4m_141bb0720 {
// NiGeometryData_HasNormals: whether the pointer at +0x38 is set.
// src: reasoned (name unknown)
struct Object_141bb0720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    bool NiGeometryData_HasNormals();
};

bool Object_141bb0720::NiGeometryData_HasNormals()
{
    return value != 0;
}
}   // namespace f4m_141bb0720

// @f4 0x141bb0720
// NiGeometryData::HasTextures   nigeometrydata.h:268
namespace f4m_141bb0730 {
// NiGeometryData_HasTextures: whether the pointer at +0x48 is set.
// src: reasoned (name unknown)
struct Object_141bb0730 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void*    value;  // 48

    bool NiGeometryData_HasTextures();
};

bool Object_141bb0730::NiGeometryData_HasTextures()
{
    return value != 0;
}
}   // namespace f4m_141bb0730

// @f4 0x141bb0730
// NiGeometryData::HasVertices   nigeometrydata.h:221
namespace f4m_141bb0740 {
// NiGeometryData_HasVertices: whether the pointer at +0x30 is set.
// src: reasoned (name unknown)
struct Object_141bb0740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    bool NiGeometryData_HasVertices();
};

bool Object_141bb0740::NiGeometryData_HasVertices()
{
    return value != 0;
}
}   // namespace f4m_141bb0740

// @f4 0x141bb0740
// NiGeometryData::IsTriShapeData   nigeometrydata.h:280
namespace f4m_141bb0750 {
class NiGeometryData;

int NiGeometryData_IsTriShapeData(const NiGeometryData*)
{
    return 0;
}
}   // namespace f4m_141bb0750

// @f4 0x141bb0750
// NiGeometryData::IsTriStripsData   nigeometrydata.h:279
namespace f4m_141bb0760 {
class NiGeometryData;

int NiGeometryData_IsTriStripsData(const NiGeometryData*)
{
    return 0;
}
}   // namespace f4m_141bb0760

// @f4 0x141bb0760
// NiPoint2::LoadBinary   nipoint2.inl:174
namespace f4m_141bb0770 {
// A separately allocated target owned by the holder; its first virtual slot is
// an allocation-style call that returns the number of bytes it consumed.
struct TaskTarget
{
    void**   m_pVtable;     // +0x00
    uint64_t m_uiOffset;    // +0x08
};

// An engine object that owns the target at +0x398.
struct Holder
{
    uint8_t     m_auGap000[0x398];
    TaskTarget* m_pTarget;  // +0x398
};

// Enqueues a run of count double-word records.  src: reasoned name
void NiPoint2_LoadBinary(Holder* self, uint32_t uiFlags, uint32_t uiCount)
{
    TaskTarget* pTarget = self->m_pTarget;
    uint64_t uiBytes = (uint64_t)(uiCount * 2) * sizeof(uint32_t);
    uint64_t uiWritten =
        ((uint64_t (__fastcall*)(TaskTarget*, uint32_t, uint64_t))pTarget->m_pVtable[5])(
            pTarget, uiFlags, uiBytes);
    pTarget->m_uiOffset += uiWritten;
}
}   // namespace f4m_141bb0770

// @f4 0x141bb0790
// NiPoint3::LoadBinary   nipoint3.h:696
namespace f4m_141bb07a0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t context, uint64_t byteCount);

    uint64_t totalSize;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void NiPoint3_LoadBinary(Object* object, uint64_t context, uint32_t count)
{
    SubObject* child = object->unknown398;
    child->totalSize += child->unknown028(context, (uint64_t)(count * 3) * 4);
}
}   // namespace f4m_141bb07a0

// @f4 0x141bb07e0
// NiPoint2::SaveBinary   nipoint2.inl:180
namespace f4m_141bb07f0 {
class NiBinaryStream {
public:
    virtual void fn0() = 0;
    virtual void fn1() = 0;
    virtual void fn2() = 0;
    virtual void fn3() = 0;
    virtual void fn4() = 0;
    virtual void fn5() = 0;
    virtual uint64_t Write(uint64_t, uint64_t) = 0;
    uint64_t bytesWritten;
};

void NiPoint2_SaveBinary(int64_t argument1, uint64_t argument2, uint32_t argument3)
{
    NiBinaryStream* stream = *(NiBinaryStream**)(argument1 + 0x3a0);
    uint64_t written = stream->Write(argument2, (uint64_t)(argument3 * 8));
    stream->bytesWritten = stream->bytesWritten + written;
}
}   // namespace f4m_141bb07f0

// @f4 0x141bb0810
// NiPoint3::SaveBinary   nipoint3.h:702
namespace f4m_141bb0820 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

void NiPoint3_SaveBinary(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t *value1;
  uint64_t value2;

  value1 = *(int64_t **)(argument1 + 0x3a0);
  value2 = ((Callback3R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3 * 0xc));
  value1[1] = value1[1] + value2;
  return;
}
}   // namespace f4m_141bb0820

// @f4 0x141bb0840
// NiGeometryData::SetActiveVertexCount   nigeometrydata.inl:107
namespace f4m_141bb0850 {
class NiGeometryData;

void NiGeometryData_SetActiveVertexCount(NiGeometryData*)
{
}
}   // namespace f4m_141bb0850

// @f4 0x141bb0850
// NiGeometryData::SetNormalBinormalTangentMethod   nigeometrydata.inl:30
namespace f4m_141bb0860 {
struct Object;

struct Object
{
	char pad00[0x16];
	unsigned short u16;
};



void NiGeometryData_SetNormalBinormalTangentMethod(Object* apThis, unsigned short auiArg1)
{
	apThis->u16 = apThis->u16 & 0xfff;
	apThis->u16 = apThis->u16 | (unsigned short)auiArg1;
}
}   // namespace f4m_141bb0860

// @f4 0x141bb0860
// NiGeometryData::SetNumTextureSets   nigeometrydata.inl:98
namespace f4m_141bb0870 {
// Reasoned: sets bit 0 of the 16-bit flags at 0x16 from the argument's bit 0.
struct FUN_141bb0870_Object
{
    void NiGeometryData_SetNumTextureSets(uint16_t value);

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

void FUN_141bb0870_Object::NiGeometryData_SetNumTextureSets(uint16_t value)
{
    flags = (flags & 0xFFFE) | (value & 1);
}
}   // namespace f4m_141bb0870

// @f4 0x142aef0a0
// `dynamic initializer for 'NiGeometryData::ms_RTTI''   nigeometrydata.cpp:31
namespace f4m_142aef0b0 {
struct TypeInfo;

extern TypeInfo NiObject_ms_RTTI;
extern TypeInfo NiGeometryData_ms_RTTI;

void NiRTTI_ctor(TypeInfo* type, const char* name, const TypeInfo* parent);

void init_ms_RTTI()
{
    NiRTTI_ctor(&NiGeometryData_ms_RTTI, "NiGeometryData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aef0b0
