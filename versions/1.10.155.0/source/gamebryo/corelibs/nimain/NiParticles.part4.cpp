#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include "NiRefObject.h"
#include "NiObject.h"
#include <xmmintrin.h>

// @f4 0x141bb6ab0
// NiParticles::LoadBinary   niparticles.cpp:89
namespace f4m_141bb6ac0 {
struct Object_141bb6ac0;

struct RefObject_141bb6ac0 {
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
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140(Object_141bb6ac0* object) = 0;
    uint32_t refCount;
    Object_141bb6ac0* owner;
};

struct Stream_141bb6ac0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t unk28(void* destination, size_t count) = 0;
    uint64_t position;
};

struct Object_141bb6ac0 {
    uint8_t unk00[0x100];
    RefObject_141bb6ac0* unk100;
    void* unk108;
    uint8_t unk110[0x58];
    uint16_t unk168;
    uint16_t unk16a;
    uint16_t unk16c;
    uint16_t unk16e;
};

struct SaveData_141bb6ac0 {
    uint8_t unk00[8];
    uint32_t version;
    uint8_t unk0c[0x38c];
    Stream_141bb6ac0* stream;
};

struct StreamData_141bb6ac0 {
    uint8_t unk00[0xf0];
    RefObject_141bb6ac0* unkF0;
    void* unkF8;
    uint8_t unk100[0x40];
};

struct Temp_141bb6ac0 {
    uint8_t unk00[0x10];
    StreamData_141bb6ac0 sub;
};

void NiGeometry_ctor(Temp_141bb6ac0* temp);
void NiGeometry_LoadBinary(Temp_141bb6ac0* temp, SaveData_141bb6ac0* data);
void NiGeometry_dtor(Temp_141bb6ac0* temp);
void NiAVObject_CopyTransforms(Object_141bb6ac0* object, Temp_141bb6ac0* temp);
void NiObjectNET_SetName(Object_141bb6ac0* object, void* out);
void BSGeometry_LoadBinary(Object_141bb6ac0* object, SaveData_141bb6ac0* data);
void NiStream_ReadLinkID(SaveData_141bb6ac0* data);

void NiParticles_LoadBinary(Object_141bb6ac0* object, SaveData_141bb6ac0* data)
{
    if (data->version < 0x64) {
        Temp_141bb6ac0 temp;
        NiGeometry_ctor(&temp);
        NiGeometry_LoadBinary(&temp, data);
        NiAVObject_CopyTransforms(object, &temp);
        NiObjectNET_SetName(object, &temp.sub);

        RefObject_141bb6ac0* incoming = temp.sub.unkF0;
        RefObject_141bb6ac0* previous = object->unk100;
        if (previous != incoming) {
            if (incoming)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));

            object->unk100 = incoming;

            if (previous) {
                long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
                if (remaining == 0)
                    previous->unk08();
            }
        }

        RefObject_141bb6ac0* current = object->unk100;
        if (current && current->owner != object)
            current->unk140(object);

        object->unk108 = temp.sub.unkF8;
        NiGeometry_dtor(&temp);
    } else {
        BSGeometry_LoadBinary(object, data);
    }

    if (data->version >= 0x49) {
        Stream_141bb6ac0* stream = data->stream;
        stream->position += stream->unk28(&object->unk168, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16a, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16c, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16e, 2);
    }

    if (data->version >= 0x65)
        NiStream_ReadLinkID(data);
}
}   // namespace f4m_141bb6ac0

// @f4 0x141bb6c40
// NiParticles::LinkObject   niparticles.cpp:118
namespace f4m_141bb6c50 {
// src: PC_PDB_2019 0x141bb6c50

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }
    unsigned int m_uiRefCount;
};

template <class T> class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject {};
class NiParticlesData : public NiObject {};
class NiShadeProperty;

struct BSStreamHeader {
    unsigned int uiVersion;
};

class NiStream {
public:
    virtual ~NiStream();
    unsigned int GetVersion() const { return m_BSStreamHeader.uiVersion; }
    NiObject* GetObjectFromLinkID();
    BSStreamHeader m_BSStreamHeader;
};

class NiAVObject : public NiObject {
public:
    virtual void VirtualSlot02(); virtual void VirtualSlot03(); virtual void VirtualSlot04();
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22();
    virtual void VirtualSlot23(); virtual void VirtualSlot24(); virtual void VirtualSlot25();
    virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void LinkObject(NiStream& stream);
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual void VirtualSlot35(); virtual void VirtualSlot36(); virtual void VirtualSlot37();
    virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42(NiObject* pObject);
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
};

class BSGeometry : public NiAVObject {
public:
    virtual void LinkObject(NiStream& stream);
    void AttachProperty(NiShadeProperty* pProperty);
};

class NiParticles : public BSGeometry {
public:
    virtual void LinkObject(NiStream& stream);
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

void NiParticles::LinkObject(NiStream& stream)
{
    if (stream.GetVersion() < 0x64) {
        NiAVObject::LinkObject(stream);
        m_spModelData = static_cast<NiParticlesData*>(stream.GetObjectFromLinkID());
        stream.GetObjectFromLinkID();
        if (stream.GetVersion() >= 0x44) {
            AttachProperty(reinterpret_cast<NiShadeProperty*>(stream.GetObjectFromLinkID()));
            VirtualSlot42(stream.GetObjectFromLinkID());
        }
    } else {
        BSGeometry::LinkObject(stream);
        m_spModelData = static_cast<NiParticlesData*>(stream.GetObjectFromLinkID());
    }
}
}   // namespace f4m_141bb6c50

// @f4 0x141bb6e50
// NiParticles::CreateObject   niparticles.cpp:86
namespace f4m_141bb6e60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" void BSGeometry_SetVertexDesc(void* obj, unsigned __int64 desc);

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
    kParticles = 0x3b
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
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

    unsigned char m_pad[0xf8];
    unsigned __int64 m_flags;
    unsigned char m_pad2[0x48];
    unsigned char m_flagByte;
    unsigned char m_pad3[7];
};

class NiParticlesData;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_ptr(nullptr) {}

private:
    T* m_ptr;
};

class NiParticles : public BSGeometry
{
public:
    static NiObject* CreateObject();
    virtual ~NiParticles();

private:
    __forceinline NiParticles()
        : m_spModelData(), sFarFadeBegin(0), sFarFadeEnd(0), sNearFadeBegin(0), sNearFadeEnd(0)
    {
        m_flags |= 0x400000000ULL;
        m_flagByte = 1;
        BSGeometry_SetVertexDesc(this, 0x840200002000031ULL);
    }

    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

// src: PC_PDB_2019 0x141bb6e60
NiObject* NiParticles::CreateObject()
{
    AutoMemContext context(kParticles);
    return new NiParticles;
}
}   // namespace f4m_141bb6e60

// @f4 0x141bb7060
// NiParticles::ShouldSort   niparticles.cpp:180
namespace f4m_141bb7070 {
struct FUN_141bb7070_Data
{
    uint8_t  unk00[0x28];
    union
    {
        uint16_t flags; // 0x28
        struct
        {
            uint8_t enabled : 1;
            uint8_t unkBits : 7;
        };
    };
};

// Reasoned: whether the data (0x130) is enabled (bit 0) and has any of the mode bits 0x1e0.
struct FUN_141bb7070_Object
{
    bool NiParticles_ShouldSort() const;

    uint8_t             unk00[0x130];
    FUN_141bb7070_Data* data; // 0x130
};

bool FUN_141bb7070_Object::NiParticles_ShouldSort() const
{
    return data && data->enabled && (data->flags & 0x1e0);
}
}   // namespace f4m_141bb7070

// @f4 0x142aef320
// `dynamic initializer for 'NiParticles::ms_RTTI''   niparticles.cpp:23
namespace f4m_142aef330 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticles_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticles type by name.  src: STRING "NiParticles"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiParticles_ms_RTTI, "NiParticles", &BSGeometry_ms_RTTI);
}
}   // namespace f4m_142aef330
