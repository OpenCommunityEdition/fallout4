#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <new>

// @f4 0x141c66130
// NiMeshPSysData::CreateClone   nimeshpsysdata.cpp:183
namespace f4m_141c66140 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence) throw();

public:
    // src: PC_PDB_2019 (the singleton lives in a static buffer built on first use)
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    static char DAT_1438cc980[];       // cbuffer
    static uint32_t DAT_1438cce00;     // uiinitFence
};

class NiCloningProcess;
class NiObject;

// src: PC_PDB_2019 (NiPSysData, 0xb0 bytes)
class __declspec(align(16)) NiPSysData
{
public:
    virtual ~NiPSysData();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* p);

protected:
    NiPSysData() throw();

    char m_baseData[0xa8];   // 08 (NiObject, NiGeometryData and particle fields this function does not touch)
};

class NiAVObject;
class NiNode;
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
template <class T> class NiTObjectArray;

// src: PC_PDB_2019 (NiTArray: a growable array; m_usESize counts the used slots)
template <class T>
class __declspec(novtable) NiTArray
{
public:
    NiTArray(uint16_t maxSize, uint16_t growBy) :
        m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;            // 08
    uint16_t m_usMaxSize;  // 10
    uint16_t m_usSize;     // 12
    uint16_t m_usESize;    // 14
    uint16_t m_usGrowBy;   // 16
};

// src: PC_PDB_2019 (NiTPrimitiveArray: a growable array of plain values)
template <class T>
class NiTPrimitiveArray : public NiTArray<T>
{
public:
    NiTPrimitiveArray(uint16_t maxSize = 0, uint16_t growBy = 1) : NiTArray<T>(maxSize, growBy) {}
    virtual ~NiTPrimitiveArray();
};

// src: PC_PDB_2019 (NiMeshPSysData, Gamebryo/CoreLibs/NiParticle/NiMeshPSysData.h)
class NiMeshPSysData : public NiPSysData
{
public:
    NiMeshPSysData() : m_bFillPoolsOnLoad(false), m_uiDefaultPoolSize(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiMeshPSysData* pkDest, NiCloningProcess& kCloning) throw();

    NiPointer<NiNode> m_spParticleMeshes;                                       // B0
    bool m_bFillPoolsOnLoad;                                                    // B8
    uint32_t m_uiDefaultPoolSize;                                               // BC
    NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> >*> m_kPools;        // C0
};

// src: PC_PDB_2019 0x141c66140
NiObject* NiMeshPSysData::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope scope(0x3e);
    NiMeshPSysData* pkObject = new NiMeshPSysData;
    CopyMembers(pkObject, kCloning);
    return reinterpret_cast<NiObject*>(pkObject);
}
}   // namespace f4m_141c66140

// @f4 0x141c66240
// NiMeshPSysData::CopyMembers   nimeshpsysdata.cpp:187
namespace f4m_141c66250 {
uint64_t NiPSysData_CopyMembers();
class DispatchInterface141c66250_2a {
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
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c66250_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t NiMeshPSysData_CopyMembers(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    NiPSysData_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb0);
    const uint64_t callResult421 = reinterpret_cast<DispatchInterface141c66250_2a*>(value291)->Invoke(arg3);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb0);
    if (!(value481 == callResult421)) {
        if (!(callResult421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult421)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0xb0) = callResult421;
        if (!(value481 == 0)) {
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value481);
                reinterpret_cast<DispatchInterface141c66250_5a*>(value481)->Invoke();
            }
        }
    }
    const uint8_t value931 = *reinterpret_cast<const uint8_t*>(arg1 + 0xb8);
    *reinterpret_cast<uint8_t*>(arg2 + 0xb8) = static_cast<uint8_t>(static_cast<uint32_t>(value931));
    return static_cast<uint32_t>(value931);
}
}   // namespace f4m_141c66250

// @f4 0x141c662c0
// NiMeshPSysData::LoadBinary   nimeshpsysdata.cpp:210
namespace f4m_141c662d0 {
class NiAVObject;
class NiMeshPSysData;
class NiStream;

template <class T>
class NiPointer {
public:
    T* object;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);

class NiMemObject {
public:
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

template <class T>
class NiTArray : public NiMemObject {
public:
    NiTArray(uint32_t initialMaxSize = 0, uint32_t initialGrowBy = 1) {
        maxSize = static_cast<uint16_t>(initialMaxSize);
        size = 0;
        effectiveSize = 0;
        growBy = static_cast<uint16_t>(initialGrowBy);
        base = nullptr;
    }

    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element) {
        if (index >= size) {
            size = static_cast<uint16_t>(index + 1);
            if (element != 0) {
                effectiveSize++;
            }
        } else {
            if (element != 0) {
                if (base[index] == 0) {
                    effectiveSize++;
                }
            } else {
                if (base[index] != 0) {
                    effectiveSize--;
                }
            }
        }
        base[index] = element;
    }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {
public:
    NiTObjectArray(uint32_t initialMaxSize = 0, uint32_t initialGrowBy = 1)
        : NiTArray<T>(initialMaxSize, initialGrowBy) {}

    virtual ~NiTObjectArray();
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual size_t ReadRaw(void* buffer, uint32_t bytes);

    size_t Read(void* buffer, uint32_t bytes) {
        size_t bytesRead = ReadRaw(buffer, bytes);
        absoluteCurrentPos += bytesRead;
        return bytesRead;
    }

    size_t absoluteCurrentPos;
};

class NiStream {
public:
    uint8_t pad000[0x200];
    uint32_t fileVersion;
    uint8_t pad204[0x194];
    NiBinaryStream* inputStream;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& stream, T& value) {
    stream.inputStream->Read(&value, static_cast<uint32_t>(sizeof(T)));
}

extern "C" void NiPSysData_LoadBinary(NiMeshPSysData* data, NiStream& stream);
extern "C" void NiMeshPSysData_SetNumGenerations(NiMeshPSysData* data, uint32_t numGenerations);
extern "C" void NiStream_ReadLinkID(NiStream& stream);
extern "C" void NiTArray_SetSize(void* pools, uint32_t size);
extern "C" void NiTArray_SetSize_2(NiTObjectArray<NiPointer<NiAVObject>>* pool, uint32_t size);

class NiMeshPSysData {
public:
    virtual void LoadBinary(NiStream& stream);

    uint8_t pad08[0x0a];
    uint16_t maxNumParticles;
    uint8_t pad14[0xa4];
    bool fillPoolsOnLoad;
    uint8_t padB9[3];
    uint32_t defaultPoolSize;
    NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*> pools;
};

// src: RTTI, modding community
void NiMeshPSysData::LoadBinary(NiStream& stream) {
    NiPSysData_LoadBinary(this, stream);

    if (stream.fileVersion <= 0x0A010000u) {
        defaultPoolSize = maxNumParticles;
        NiMeshPSysData_SetNumGenerations(this, 1);
    } else {
        NiStreamLoadBinary(stream, defaultPoolSize);

        uint8_t fillPools;
        NiStreamLoadBinary(stream, fillPools);
        fillPoolsOnLoad = (fillPools != 0);

        uint32_t numGenerations;
        NiStreamLoadBinary(stream, numGenerations);
        NiTArray_SetSize(&pools, numGenerations);

        for (uint32_t i = 0; i < numGenerations; ++i) {
            uint32_t poolSize;
            NiStreamLoadBinary(stream, poolSize);
            if (poolSize > 0) {
                NiTObjectArray<NiPointer<NiAVObject>>* pool =
                    new NiTObjectArray<NiPointer<NiAVObject>>();
                NiTArray_SetSize_2(pool, poolSize);
                pools.SetAt(i, pool);
            }
        }
    }

    NiStream_ReadLinkID(stream);
}
}   // namespace f4m_141c662d0

// @f4 0x141c664d0
// NiMeshPSysData::LinkObject   nimeshpsysdata.cpp:259
namespace f4m_141c664e0 {
uint64_t NiPSysData_LinkObject();
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c664e0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiMeshPSysData_LinkObject(uint64_t arg1, uint64_t arg2)
{
    NiPSysData_LinkObject();
    const uint64_t callResult241 = NiStream_GetObjectFromLinkID(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb0);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0xb0) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue621 != 0) {
                return callResult241;
            } else {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult711 = reinterpret_cast<DispatchInterface141c664e0_47*>(value291)->Invoke();
                return callResult711;
            }
        }
    }
}
}   // namespace f4m_141c664e0

// @f4 0x141c66530
// NiMeshPSysData::RegisterStreamables   nimeshpsysdata.cpp:266
namespace f4m_141c66540 {
class BinaryStream;
class GeometryData {
public:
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
    virtual bool RegisterStreamables(BinaryStream* stream);
};

struct MeshParticleData {
    char base[0xb0];
    GeometryData* geometry;
};

extern bool NiPSysData_RegisterStreamables(MeshParticleData* particles, BinaryStream* stream);

bool NiMeshPSysData_RegisterStreamables(MeshParticleData* particles, BinaryStream* stream)
{
    if (!NiPSysData_RegisterStreamables(particles, stream))
        return false;

    particles->geometry->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c66540

// @f4 0x141c66580
// NiMeshPSysData::SaveBinary   nimeshpsysdata.cpp:278
namespace f4m_141c66590 {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t Write(const void* buffer, size_t byteCount);

    size_t bytesWritten;
};

struct NiObject;

struct NiStream {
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
    virtual void SaveLinkID(NiObject* object);

    uint8_t padding_8[0x398];
    NiBinaryStream* binaryStream;

    template <class T> void WriteValue(T value) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(&value, sizeof(T));
    }

    void WriteBytes(const void* buffer, size_t byteCount) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(buffer, byteCount);
    }
};

struct NiMeshPSysData;

void NiPSysData_SaveBinary(NiMeshPSysData* data, NiStream* stream);

struct PoolEntry {
    uint8_t padding_0[0x10];
    uint16_t maxSize;
};

struct NiMeshPSysData {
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
    virtual void Slot29();
    virtual void SaveBinary(NiStream* stream);

    uint8_t base_8[0xa8];
    NiObject* particleMeshes;
    bool fillPoolsOnLoad;
    uint8_t padding_b9[3];
    uint32_t defaultPoolSize;
    uint8_t padding_c0[8];
    PoolEntry** pools;
    uint8_t padding_d0[2];
    uint16_t poolCount;
};

// src: RTTI (NiMeshPSysData, virtual function slot 30); the method name and field names come from the New Vegas twin
void NiMeshPSysData::SaveBinary(NiStream* stream)
{
    NiPSysData_SaveBinary(this, stream);
    stream->WriteBytes(&defaultPoolSize, 4);
    stream->WriteValue(fillPoolsOnLoad);
    stream->WriteValue<uint32_t>(poolCount);
    for (uint32_t i = 0; i < poolCount; ++i) {
        if (pools[i]) {
            stream->WriteValue<uint32_t>(pools[i]->maxSize);
        } else {
            stream->WriteValue<uint32_t>(0);
        }
    }
    stream->SaveLinkID(particleMeshes);
}
}   // namespace f4m_141c66590

// @f4 0x141c666a0
// NiMeshPSysData::IsEqual   nimeshpsysdata.cpp:306
namespace f4m_141c666b0 {
class ParticleGeometry {
public:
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
    virtual void Slot29();
    virtual void Slot30();
    virtual bool IsEqual(const ParticleGeometry* other);
};

struct MeshParticleData {
    char base[0xb0];
    ParticleGeometry* geometry;
};

extern bool NiPSysData_IsEqual(const MeshParticleData*, const MeshParticleData*);

bool NiMeshPSysData_IsEqual(const MeshParticleData* data, const MeshParticleData* other)
{
    if (!NiPSysData_IsEqual(data, other))
        return false;

    return data->geometry->IsEqual(other->geometry) != false;
}
}   // namespace f4m_141c666b0

// @f4 0x141c66cc0
// NiMeshPSysData::ResolveAddedParticles   nimeshpsysdata.cpp:109
namespace f4m_141c66cd0 {
// src: RTTI (.?AVNiAVObject@@); vtable slot 45 takes one bool (reasoned)
class NiAVObject {
public:
    virtual ~NiAVObject();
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
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Slot45(bool value);
};

// src: reasoned layout. The node holding the particle meshes (its child array storage at +0x128, NiNode's).
struct ParticleMeshNode {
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
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;  // 128
};

// src: RTTI (.?AVNiMeshPSysData@@); fields from this function
class NiMeshPSysData {
public:
    virtual ~NiMeshPSysData();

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
    uint16_t addedCount;        // A0
    uint16_t activeCount;       // A2
    uint32_t unkA4;
    void* unkA8;
    ParticleMeshNode* meshes;   // B0
};

void NiPSysData_ResolveAddedParticles(NiMeshPSysData* data);  // the base data's reset

// src: RTTI (slot 45 of NiMeshPSysData's vtable) and a reasoned name. Passes false to every particle mesh beyond the
// active ones, then runs the base data's reset.
void ResetMeshes(NiMeshPSysData* data)
{
    for (uint16_t i = data->activeCount; i < data->addedCount + data->activeCount; ++i) {
        NiAVObject* mesh = data->meshes->children[i];
        if (mesh) {
            mesh->Slot45(false);
        }
    }
    NiPSysData_ResolveAddedParticles(data);
}
}   // namespace f4m_141c66cd0

// @f4 0x141c66d40
// NiMeshPSysData::GetPool   nimeshpsysdata.cpp:170
namespace f4m_141c66d50 {
uint64_t NiMeshPSysData_GetPool(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0xd2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        return value3;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_141c66d50

// @f4 0x141c66e30
// NiMeshPSysData::SetNumGenerations   nimeshpsysdata.cpp:136
namespace f4m_141c66e40 {
class NiAVObject;
class NiNode;
class NiQuaternion;
class NiColorA;
class NiParticleInfo;
template<class T> class NiPointer { T* m_pObject; };
template<class T> class NiTNewInterface;
template<class T> class NiTMallocInterface;

template<class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);
    NiTArray()
    {
        m_usMaxSize = 0;
        m_usGrowBy = 1;
        m_usESize = 0;
        m_usSize = 0;
        m_pBase = 0;
    }

    T RemoveEnd()
    {
        if (!m_usSize)
            return 0;
        --m_usSize;
        T element = m_pBase[m_usSize];
        m_pBase[m_usSize] = 0;
        if (element)
            --m_usESize;
        return element;
    }
    void SetAt(unsigned int i, const T& element)
    {
        if (i >= m_usSize)
        {
            m_usSize = static_cast<unsigned short>(i + 1);
            if (element)
                ++m_usESize;
        }
        else if (element)
        {
            if (!m_pBase[i])
                ++m_usESize;
        }
        else if (m_pBase[i])
            --m_usESize;
        m_pBase[i] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};
template<class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class __declspec(align(16)) NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class NiParticlesData : public NiObject
{
    // Member names guessed from particle serialization; none are used here.
    unsigned char ucUnknown10; // meaning unknown
    unsigned short usVertices;
    unsigned short usActiveVertices;
    NiBound bound;
    NiQuaternion* rotations;
    NiPoint3* vertices;
    NiColorA* colors;
    float* uiUnknown48; // meaning unknown
    float* uiUnknown50; // meaning unknown
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiColorA* subTextureOffsets;
    unsigned char* textureIndices;
    unsigned int numSubTextureOffsets;
    float fUnknown7C; // meaning unknown
    float fUnknown80; // meaning unknown
    float fUnknown84; // meaning unknown
    float fUnknown88; // meaning unknown
    unsigned short usUnknown8C; // meaning unknown
};
class NiPSysData : public NiParticlesData
{
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

typedef NiTObjectArray<NiPointer<NiAVObject> > Pool;
class NiMeshPSysData : public NiPSysData
{
public:
    void SetNumGenerations(unsigned int uiNumGenerations);
    NiPointer<NiNode> m_spParticleMeshes;
    bool m_bFillPoolsOnLoad;
    unsigned int m_uiDefaultPoolSize;
    NiTPrimitiveArray<Pool*> m_kPools;
};

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x141c66e40
void NiMeshPSysData::SetNumGenerations(unsigned int uiNumGenerations)
{
    unsigned int uiOldSize = m_kPools.m_usSize;
    if (uiNumGenerations < uiOldSize)
    {
        while (m_kPools.m_usSize > uiNumGenerations)
        {
            delete m_kPools.RemoveEnd();
        }
    }
    else if (uiNumGenerations > uiOldSize)
    {
        m_kPools.SetSize(uiNumGenerations);
        for (unsigned int i = uiOldSize; i < uiNumGenerations; ++i)
        {
            Pool* pkPool = new Pool;
            pkPool->SetSize(m_uiDefaultPoolSize);
            m_kPools.SetAt(i, pkPool);
        }
    }
}
}   // namespace f4m_141c66e40

// @f4 0x141c66ff0
// NiMeshPSysData::ProcessClone   nimeshpsysdata.cpp:197
namespace f4m_141c67000 {
// src: reasoned name (forwards an event to the graph manager held by the object).

extern "C" void NiObject_ProcessClone(void* self, void* arg);

struct GraphManager
{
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
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Slot0c();
    virtual void Slot0d();
    virtual void Slot0e();
    virtual void Slot0f();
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
    virtual void Slot1a();
    virtual void Slot1b();
    virtual void Slot1c();
    virtual void Slot1d();
    virtual void Slot1e();
    virtual void Slot1f();
    virtual void SendEvent(void* arg);  // 0x100
};

struct GraphHolder
{
    uint8_t m_auPad00[0xb0];
    GraphManager* m_pManager;  // 0xb0
};

void NiMeshPSysData_ProcessClone(GraphHolder* self, void* arg)
{
    NiObject_ProcessClone(self, arg);
    self->m_pManager->SendEvent(arg);
}
}   // namespace f4m_141c67000

// @f4 0x141c67030
// NiMeshPSysData::NiMeshPSysData   nimeshpsysdata.cpp:64
namespace f4m_141c67040 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	volatile unsigned __int64 ub0;
	volatile unsigned char ub8;
	char padb9[0x3];
	volatile unsigned int ubc;
	void** pVtablec0;
	volatile unsigned __int64 uc8;
	volatile unsigned int ud0;
	volatile unsigned int ud4;
};
void NiPSysData_ctor(Object* apThis);
extern void* DAT_142e27c68[];
extern void* DAT_142e27c58[];

Object* NiMeshPSysData_ctor(Object* apThis)
{
	NiPSysData_ctor(apThis);
	apThis->pVtable = DAT_142e27c68;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->ubc = 0;
	apThis->ud0 = 0;
	apThis->pVtablec0 = DAT_142e27c58;
	apThis->ud4 = 0x10000;
	apThis->uc8 = 0;
	return apThis;
}
}   // namespace f4m_141c67040

// @f4 0x141c670a0
// CreateNS_NiMeshPSysData::Create   nimeshpsysdata.cpp:207
namespace f4m_141c670b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiMeshPSysData_CreateObject();

void CreateNS_NiMeshPSysData_Create(void)
{
    NiMeshPSysData_CreateObject();
    return;
}
}   // namespace f4m_141c670b0

// @f4 0x141c670b0
// NiTArray<NiTObjectArray<NiPointer<NiAVObject> > *,NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject> > *> >::NiTArray<NiTObjectArray<NiPointer<NiAVObject> > *,NiTMallocInterface<NiTObjectArray<Ni   nitarray.inl:19
namespace f4m_141c670c0 {
// NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (Gamebryo array of 8-byte NiTObjectArray<NiPointer<NiAVObject>>* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiTObjectArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (src: RTTI)
extern const void* const DAT_142e27c48[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>>(maxSize, growBy)
NiTArray_NiTObjectArray_NiPointer_NiAVObject* ConstructNiTArray_NiTObjectArray_NiPointer_NiAVObject(NiTArray_NiTObjectArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e27c48;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c670c0

// @f4 0x141c67100
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> > *>::NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> > *>   nitarray.inl:471
namespace f4m_141c67110 {
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*>, a NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> base and of NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*> (src: RTTI)
extern const void* const DAT_142e27c48[];
extern const void* const DAT_142e27c58[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject* ConstructNiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject(NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e27c48;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e27c58;
    return array;
}
}   // namespace f4m_141c67110

// @f4 0x141c671a0
// NiTArray<NiTObjectArray<NiPointer<NiAVObject> > *,NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject> > *> >::`scalar deleting destructor'
namespace f4m_141c671b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e27c48;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e27c48;
    NiFree(self->items);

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
}   // namespace f4m_141c671b0

// @f4 0x141c67210
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> > *>::`scalar deleting destructor'
namespace f4m_141c67220 {
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>> *>::`scalar deleting destructor',
// virtual slot 0 of the array vtable // src: PDB 1.10.155 (NiMeshPSysData.obj)

extern const unsigned char DAT_142e27c48[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// _NiFree // src: PDB 1.10.155
void NiFree(void* pMem);
// MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned int* uiinitFence);
// MemoryManager::Deallocate // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* pMem, int a3);

// NiTObjectArray<NiPointer<NiAVObject>>: one block of the mesh particle-system pool // src: PDB 1.10.155
class NiTObjectArray_NiPointerNiAVObject;

// NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<...>>: base of the primitive
// array, holding the data pointer the elements live in // src: PDB 1.10.155
struct NiTPrimitiveArray_NiAVObjectArrayPtrs {
    const unsigned char* __vftable;
    NiTObjectArray_NiPointerNiAVObject** m_pBase;
};

void* NiTPrimitiveArray_scalar_deleting_destructor(NiTPrimitiveArray_NiAVObjectArrayPtrs* pThis, unsigned int a2)
{
    pThis->__vftable = DAT_142e27c48;
    NiFree(pThis->m_pBase);
    if ((a2 & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pThis, 0);
    }
    return pThis;
}
}   // namespace f4m_141c67220

// @f4 0x141c67280
// NiMeshPSysData::`scalar deleting destructor'
namespace f4m_141c67290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiMeshPSysData_dtor(void*, int);

void* NiMeshPSysData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiMeshPSysData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c67290

// @f4 0x141c67370
// NiMeshPSysData::GetRTTI   nimeshpsysdata.h:22
namespace f4m_141c67380 {
struct NiRTTI;
extern const NiRTTI NiMeshPSysData_ms_RTTI;

class NiMeshPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMeshPSysData::GetRTTI() const
{
    return &NiMeshPSysData_ms_RTTI;
}
}   // namespace f4m_141c67380

// @f4 0x141c67380
// NiTArray<NiTObjectArray<NiPointer<NiAVObject> > *,NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject> > *> >::RemoveEnd   nitarray.inl:344
namespace f4m_141c67390 {
// The object pool.  src: reasoned name
struct ObjectPool
{
    unsigned char pad000[8];
    void** base;              // +0x08
    unsigned char pad010[2];
    unsigned short count;     // +0x12
    unsigned short highWater; // +0x14
};

// Pops the last object from the pool.
void* NiTArray_RemoveEnd(ObjectPool* self)
{
    unsigned short n = self->count;
    if (n == 0)
        return 0;

    unsigned short m = n - 1;
    size_t index = m;
    self->count = (unsigned short)index;

    void* p = self->base[index];
    self->base[index] = 0;

    if (p)
        self->highWater += 0xffff;

    return p;
}
}   // namespace f4m_141c67390

// @f4 0x141c673c0
// NiTArray<NiTObjectArray<NiPointer<NiAVObject> > *,NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject> > *> >::SetAt   nitarray.inl:151
namespace f4m_141c673d0 {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void NiTArray_SetAt(SlotArray* array, unsigned int index, void** value)
{
    if (index >= array->size) {
        array->size = (unsigned short)(index + 1);
        if (*value) {
            ++array->occupied;
        }
    } else if (*value) {
        if (!array->slots[index]) {
            ++array->occupied;
        }
    } else if (array->slots[index]) {
        --array->occupied;
    }
    array->slots[index] = *value;
}
}   // namespace f4m_141c673d0

// @f4 0x141c67430
// NiMeshPSysData::SetFillPoolsOnLoad   nimeshpsysdata.inl:135
namespace f4m_141c67440 {
struct Obj {
    char m_pad[0xb8];
    unsigned char m_value;
};

void NiMeshPSysData_SetFillPoolsOnLoad(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141c67440

// @f4 0x141c67440
// NiTArray<NiTObjectArray<NiPointer<NiAVObject> > *,NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject> > *> >::SetSize   nitarray.inl:77
namespace f4m_141c67450 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_141c67450

// @f4 0x142af2c60
// `dynamic initializer for 'NiMeshPSysData::ms_RTTI''   nimeshpsysdata.cpp:20
namespace f4m_142af2c70 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t NiMeshPSysData_ms_RTTI;
extern uint8_t NiPSysData_ms_RTTI;
}

// init_ms_RTTI: register the NiMeshPSysData type.
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiMeshPSysData_ms_RTTI, "NiMeshPSysData", &NiPSysData_ms_RTTI);
}
}   // namespace f4m_142af2c70
