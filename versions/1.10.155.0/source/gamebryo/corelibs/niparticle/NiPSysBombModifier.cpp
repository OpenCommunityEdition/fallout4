#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <type_traits>

// @f4 0x141c6a780
// NiPSysBombModifier::CopyMembers   nipsysbombmodifier.cpp:152
namespace f4m_141c6a790 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
};

void NiPSysModifier_CopyMembers();

void NiPSysBombModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	unsigned int v0 = apThis->u50;
	apArg1->u50 = v0;
}
}   // namespace f4m_141c6a790

// @f4 0x141c6a7d0
// NiPSysBombModifier::LoadBinary   nipsysbombmodifier.cpp:189
namespace f4m_141c6a7e0 {
// NiPSysBombModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the bomb object link, the axis, decay, delta-v and decay/symmetry types.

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
struct NiPSysBombModifier
{
	char pad00[0x38];
	NiPoint3 bombAxis;      // +0x38
	float decay;            // +0x44
	float deltaV;           // +0x48
	uint32_t decayType;     // +0x4C
	uint32_t symmetryType;  // +0x50
};

void NiPSysModifier_LoadBinary(NiPSysBombModifier* self, NiStream* stream);

void NiPSysBombModifier_LoadBinary(NiPSysBombModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	NiPoint3_LoadBinary(&self->bombAxis, stream);
	StreamRead(stream, &self->decay, 4);
	StreamRead(stream, &self->deltaV, 4);
	StreamRead(stream, &self->decayType, 4);
	StreamRead(stream, &self->symmetryType, 4);
}
}   // namespace f4m_141c6a7e0

// @f4 0x141c6a890
// NiPSysBombModifier::LinkObject   nipsysbombmodifier.cpp:201
namespace f4m_141c6a8a0 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned __int64 NiPSysModifier_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysBombModifier_LinkObject(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = NiPSysModifier_LinkObject();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = NiStream_GetObjectFromLinkID(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u30 = v1;
}
}   // namespace f4m_141c6a8a0

// @f4 0x141c6a8d0
// NiPSysBombModifier::RegisterStreamables   nipsysbombmodifier.cpp:208
namespace f4m_141c6a8e0 {
void NiPSysModifier_RegisterStreamables();

void NiPSysBombModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c6a8e0

// @f4 0x141c6a8e0
// NiPSysBombModifier::SaveBinary   nipsysbombmodifier.cpp:213
namespace f4m_141c6a8f0 {
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface141c6a8f0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t NiPoint3_SaveBinary(uint64_t, uint64_t);
class DispatchInterface141c6a8f0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6a8f0_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6a8f0_86 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6a8f0_a4 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysBombModifier_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<DispatchInterface141c6a8f0_24*>(arg2)->Invoke(value3);
    NiPoint3_SaveBinary(arg1 + 0x38, arg2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c6a8f0_4a*>(value6)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult4);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c6a8f0_68*>(value10)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult5);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c6a8f0_86*>(value14)->Invoke(arg1 + 0x4c, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult6);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141c6a8f0_a4*>(value18)->Invoke(arg1 + 0x50, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult7);
    return callResult7;
}
}   // namespace f4m_141c6a8f0

// @f4 0x141c6ab50
// NiPSysBombModifier::NiPSysBombModifier   nipsysbombmodifier.cpp:30
namespace f4m_141c6ab60 {
class NiAVObject;
class NiPSysModifier;

BSFixedString* BSFixedString_ctor(BSFixedString* str, const char* text);
void BSFixedString_dtor(BSFixedString* str) throw();
void NiPSysModifier_ctor(NiPSysModifier* modifier, const BSFixedString& name, uint32_t order) throw();

struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// The abstract particle-system modifier base; its constructor is out of line.
class __declspec(novtable) NiPSysModifier
{
public:
    NiPSysModifier(const char* name, uint32_t order)
    {
        BSFixedString fixedName;
        NiPSysModifier_ctor(this, *BSFixedString_ctor(&fixedName, name), order);
        BSFixedString_dtor(&fixedName);
    }
    virtual ~NiPSysModifier();
    char modifierData[0x28];
};

class NiPSysBombModifier : public NiPSysModifier
{
public:
    enum DecayType {
        NONE,
        LINEAR,
        EXPONENTIAL
    };
    enum SymmType {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR
    };

    NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay, float deltaV,
                       DecayType decayType, SymmType symmType);
    virtual ~NiPSysBombModifier();

    NiAVObject* bombObject;
    NiPoint3 bombAxis;
    float decay;
    float deltaV;
    DecayType decayType;
    SymmType symmType;
};

// src: RTTI (NiPSysBombModifier vtable); Gamebryo's ORDER_FORCE is 4000
NiPSysBombModifier::NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay,
                                       float deltaV, DecayType decayType, SymmType symmType)
    : NiPSysModifier(name, 4000), bombObject(bombObject), bombAxis(bombAxis), decay(decay), deltaV(deltaV),
      decayType(decayType), symmType(symmType)
{
}
}   // namespace f4m_141c6ab60

// @f4 0x141c6b200
// NiPSysBombModifier::ProcessClone   nipsysbombmodifier.cpp:163
namespace f4m_141c6b210 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.


void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct Owner_141c6b210 {
    char pad00[0x30];
    NiObject* field;   // +0x30
};

void NiPSysBombModifier_ProcessClone(Owner_141c6b210* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c6b210* dest = (Owner_141c6b210*)clone;
    NiObject* fieldClone;
    bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
    dest->field = cloned ? fieldClone : self->field;
}
}   // namespace f4m_141c6b210

// @f4 0x141c6b310
// NiPSysBombModifier::NiPSysBombModifier   nipsysbombmodifier.cpp:36
namespace f4m_141c6b320 {
// The engine modifier constructor this type derives from.  src: reasoned name
extern "C" void NiPSysModifier_ctor_2(void* self);

// The vtable of NiPSysBombModifier.  src: RTTI
extern "C" char DAT_142e289a8[];

// The unit-X components.  src: reasoned name
extern "C" const float NiPoint3_UNIT_X[];

// A particle-system bomb modifier.  src: reasoned name
struct NiPSysBombModifier {
    void* vtable;       // +0x00
    char pad08[0x28];   // +0x08
    void* target;       // +0x30
    float positionX;    // +0x38
    float positionY;    // +0x3c
    float positionZ;    // +0x40
    float radius;       // +0x44
    float strength;     // +0x48
    int32_t decayType;  // +0x4c
    int32_t symmType;   // +0x50
};

// Builds a bomb modifier with its default position and no target.  src: reasoned name
NiPSysBombModifier* BuildBombModifier(NiPSysBombModifier* self)
{
    NiPSysModifier_ctor_2(self);
    self->vtable = DAT_142e289a8;
    self->target = NULL;
    float* position = &self->positionX;
    position[0] = NiPoint3_UNIT_X[0];
    position[1] = NiPoint3_UNIT_X[1];
    position[2] = NiPoint3_UNIT_X[2];
    self->radius = 0.0f;
    self->strength = 0.0f;
    self->decayType = 0;
    self->symmType = 0;
    return self;
}
}   // namespace f4m_141c6b320

// @f4 0x141c6b370
// CreateNS_NiPSysBombModifier::Create   nipsysbombmodifier.cpp:186
namespace f4m_141c6b380 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysBombModifier_CreateObject();

void CreateNS_NiPSysBombModifier_Create(void)
{
    NiPSysBombModifier_CreateObject();
    return;
}
}   // namespace f4m_141c6b380

// @f4 0x141c6b380
// NiBinaryStreamLoadEnum<enum NiPSysBombModifier::DecayType>   nibinaryloadsave.h:77
namespace f4m_141c6b390 {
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
}   // namespace f4m_141c6b390

// @f4 0x141c6b3a0
// NiBinaryStreamLoadEnum<enum NiPSysBombModifier::SymmType>   nibinaryloadsave.h:77
namespace f4m_141c6b3b0 {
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

void NiBinaryStreamLoadEnum_2(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c6b3b0

// @f4 0x141c6b3c0
// NiBinaryStreamSaveEnum<enum NiPSysBombModifier::DecayType>   nibinaryloadsave.h:130
namespace f4m_141c6b3d0 {
struct PositionTrackingStream141c6b3d0 {
    typedef size_t (*Transfer)(PositionTrackingStream141c6b3d0*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c6b3d0(PositionTrackingStream141c6b3d0* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c6b3d0

// @f4 0x141c6b3e0
// NiBinaryStreamSaveEnum<enum NiPSysBombModifier::SymmType>   nibinaryloadsave.h:130
namespace f4m_141c6b3f0 {
struct PositionTrackingStream141c6b3f0 {
    typedef size_t (*Transfer)(PositionTrackingStream141c6b3f0*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c6b3f0(PositionTrackingStream141c6b3f0* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c6b3f0

// @f4 0x141c6b400
// NiStreamLoadEnum<enum NiPSysBombModifier::DecayType>   nistream.inl:42
namespace f4m_141c6b410 {
struct DataStream {
    virtual ~DataStream();
    virtual bool IsOpen() const;
    virtual bool Seek(size_t position);
    virtual size_t GetLength() const;
    virtual void Flush();
    virtual size_t Read(void* buffer, uint32_t bytes);

    size_t position;
};

struct DataReader {
    std::aligned_storage<0x398, 8>::type readerState;
    DataStream* stream;

    void NiStreamLoadEnum_f(uint32_t* value);
};

void DataReader::NiStreamLoadEnum_f(uint32_t* value)
{
    DataStream* input = stream;
    input->position += input->Read(value, sizeof(*value));
}
}   // namespace f4m_141c6b410

// @f4 0x141c6b430
// NiStreamLoadEnum<enum NiPSysBombModifier::SymmType>   nistream.inl:42
namespace f4m_141c6b440 {
// A data stream that reads through a virtual function and tracks its position.
struct Stream141c6b440 {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t position;
};

struct Reader141c6b440 {
    uint8_t unk000[0x398];
    Stream141c6b440* stream;

    void NiStreamLoadEnum_2(void* value);
};

// Reads a 4-byte value from the stream and advances its position by the amount read.
void Reader141c6b440::NiStreamLoadEnum_2(void* value)
{
    Stream141c6b440* source = stream;
    source->position += source->Read(value, 4);
}
}   // namespace f4m_141c6b440

// @f4 0x141c6b460
// NiStreamSaveEnum<enum NiPSysBombModifier::DecayType>   nistream.inl:69
namespace f4m_141c6b470 {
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
}   // namespace f4m_141c6b470

// @f4 0x141c6b490
// NiStreamSaveEnum<enum NiPSysBombModifier::SymmType>   nistream.inl:69
namespace f4m_141c6b4a0 {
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
}   // namespace f4m_141c6b4a0

// @f4 0x141c6b4d0
// NiPSysBombModifier::`scalar deleting destructor'
namespace f4m_141c6b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysBombModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c6b4e0

// @f4 0x141c6b530
// NiPSysBombModifier::GetRTTI   nipsysbombmodifier.h:26
namespace f4m_141c6b540 {
struct NiRTTI;
extern const NiRTTI NiPSysBombModifier_ms_RTTI;

class NiPSysBombModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBombModifier::GetRTTI() const
{
    return &NiPSysBombModifier_ms_RTTI;
}
}   // namespace f4m_141c6b540

// @f4 0x142af2f70
// `dynamic initializer for 'NiPSysBombModifier::ms_RTTI''   nipsysbombmodifier.cpp:21
namespace f4m_142af2f80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBombModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBombModifier type by name.  src: STRING "NiPSysBombModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBombModifier_ms_RTTI, "NiPSysBombModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2f80
