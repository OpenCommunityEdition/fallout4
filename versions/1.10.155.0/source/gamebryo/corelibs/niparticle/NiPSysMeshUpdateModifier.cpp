#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c65320
// NiPSysMeshUpdateModifier::CreateClone   nipsysmeshupdatemodifier.cpp:110
namespace f4m_141c65330 {
struct NiAVObject;
struct NiCloningProcess;
struct MemoryManager;

extern const void* const DAT_142e14800[];

struct MeshArray
{
    const void* const* dispatchTable;
    NiAVObject** meshes;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t count;
    uint16_t growth;

    MeshArray()
    {
        count = 0;
        growth = 1;
        capacity = 0;
        endIndex = 0;
        meshes = 0;
        dispatchTable = DAT_142e14800;
    }
};

struct NiPSysMeshUpdateModifier
{
    NiPSysMeshUpdateModifier() {}
    virtual ~NiPSysMeshUpdateModifier();
    unsigned char modifierState[0x28];
    MeshArray meshes;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiPSysModifier_ctor(NiPSysMeshUpdateModifier* modifier);
void NiPSysMeshUpdateModifier_CopyMembers(const NiPSysMeshUpdateModifier* source, NiPSysMeshUpdateModifier* clone,
                   NiCloningProcess& process);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

inline NiPSysMeshUpdateModifier* InitializeMeshModifier(NiPSysMeshUpdateModifier* modifier)
{
    NiPSysModifier_ctor(modifier);
    modifier->NiPSysMeshUpdateModifier::NiPSysMeshUpdateModifier();
    return modifier;
}

NiPSysMeshUpdateModifier* NiPSysMeshUpdateModifier_CreateClone(const NiPSysMeshUpdateModifier* source, NiCloningProcess& process)
{
    AllocationContext context;
    context.Enter(0x3e);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    NiPSysMeshUpdateModifier* allocation = static_cast<NiPSysMeshUpdateModifier*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysMeshUpdateModifier), 0, false));
    NiPSysMeshUpdateModifier* clone = allocation ? InitializeMeshModifier(allocation) : 0;
    NiPSysMeshUpdateModifier_CopyMembers(source, clone, process);

    context.Leave();
    return clone;
}
}   // namespace f4m_141c65330

// @f4 0x141c654b0
// NiPSysMeshUpdateModifier::LoadBinary   nipsysmeshupdatemodifier.cpp:153
namespace f4m_141c654c0 {
// NiPSysMeshUpdateModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, sets the update order, then reads the mesh link array.

struct NiStream;

struct NiPSysMeshUpdateModifier
{
	char pad00[0x18];
	uint32_t order;  // +0x18
};

void NiPSysModifier_LoadBinary(NiPSysMeshUpdateModifier* self, NiStream* stream);
void NiStream_ReadMultipleLinkIDs(NiStream* stream);

void NiPSysMeshUpdateModifier_LoadBinary(NiPSysMeshUpdateModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	self->order = 0x1964;
	NiStream_ReadMultipleLinkIDs(stream);
}
}   // namespace f4m_141c654c0

// @f4 0x141c65630
// NiPSysMeshUpdateModifier::RegisterStreamables   nipsysmeshupdatemodifier.cpp:176
namespace f4m_141c65640 {
// src: modding community (Gamebryo NiObject: vtable slot 29, here the per-mesh step the modifier forwards)
class NiAVObjectMesh {
public:
    virtual ~NiAVObjectMesh();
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
    virtual bool Slot29(void* argument);
};

// src: RTTI (.?AVNiPSysMeshUpdateModifier@@); fields from this function
class NiPSysMeshUpdateModifier {
public:
    virtual ~NiPSysMeshUpdateModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiAVObjectMesh** meshes;  // 38 (array storage)
    uint16_t unk40;
    uint16_t meshCount;       // 42
};

bool NiPSysModifier_RegisterStreamables(NiPSysMeshUpdateModifier* modifier, void* argument);  // the base slot 29

// src: RTTI (slot 29 of NiPSysMeshUpdateModifier's vtable) and a reasoned name. Runs the base step, then forwards the
// same step to every mesh the modifier updates.
bool Slot29(NiPSysMeshUpdateModifier* modifier, void* argument)
{
    if (!NiPSysModifier_RegisterStreamables(modifier, argument)) {
        return false;
    }
    for (uint32_t i = 0; i < modifier->meshCount; ++i) {
        if (modifier->meshes[i]) {
            modifier->meshes[i]->Slot29(argument);
        }
    }
    return true;
}
}   // namespace f4m_141c65640

// @f4 0x141c656a0
// NiPSysMeshUpdateModifier::SaveBinary   nipsysmeshupdatemodifier.cpp:195
namespace f4m_141c656b0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}


// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class MeshUpdateStream {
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
    virtual void SaveLinkID(NiObject* object);  // slot 11

    uint8_t unk008[0x3a0 - 8];
    PairBinaryStream* output;  // 3A0
};

// src: RTTI (.?AVNiPSysMeshUpdateModifier@@, a NiPSysModifier); fields from this function, names from the modding
// community (Gamebryo NiTObjectArray of meshes: storage at +0x38, size at +0x42)
struct MeshUpdateModifierSaveView {
    uint8_t unk00[0x38];
    NiObject** meshes;      // 38
    uint16_t maxSize;       // 40
    uint16_t meshCount;     // 42
};

void NiPSysModifier_SaveBinary(MeshUpdateModifierSaveView* modifier, MeshUpdateStream& stream);  // NiPSysModifier::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPSysMeshUpdateModifier) and RTTI. Saves the
// base modifier, the mesh count, and a link to each mesh.
void SaveBinary(MeshUpdateModifierSaveView* modifier, MeshUpdateStream& stream)
{
    NiPSysModifier_SaveBinary(modifier, stream);
    unsigned int count = modifier->meshCount;
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&count, sizeof(count));
    for (unsigned int i = 0; i < count; ++i) {
        stream.SaveLinkID(modifier->meshes[i]);
    }
}
}   // namespace f4m_141c656b0

// @f4 0x141c65720
// NiPSysMeshUpdateModifier::IsEqual   nipsysmeshupdatemodifier.cpp:208
namespace f4m_141c65730 {
// NiPSysMeshUpdateModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both hold the same number of equal meshes.
struct NiMeshArray
{
	void* vtbl;           // +0x00
	NiObject** data;      // +0x08
	uint16_t capacity;    // +0x10
	uint16_t size;        // +0x12

	uint16_t GetSize() const { return size; }
	NiObject* GetAt(unsigned int i) const { return i < size ? data[i] : 0; }
};

struct NiPSysMeshUpdateModifier
{
	char pad00[0x30];
	NiMeshArray meshes;   // +0x30
};

bool NiPSysModifier_IsEqual(NiPSysMeshUpdateModifier* self, NiPSysMeshUpdateModifier* other);

bool NiPSysMeshUpdateModifier_IsEqual(NiPSysMeshUpdateModifier* self, NiPSysMeshUpdateModifier* other)
{
	if (!NiPSysModifier_IsEqual(self, other))
		return false;
	if (self->meshes.GetSize() != other->meshes.GetSize())
		return false;
	for (unsigned int i = 0; i < self->meshes.GetSize(); ++i) {
		NiObject* mine = self->meshes.data[i];
		NiObject* theirs = other->meshes.GetAt(i);
		if (mine) {
			if (!theirs || !mine->IsEqual(theirs))
				return false;
		} else if (theirs)
			return false;
	}
	return true;
}
}   // namespace f4m_141c65730

// @f4 0x141c65cf0
// NiPSysMeshUpdateModifier::ProcessClone   nipsysmeshupdatemodifier.cpp:132
namespace f4m_141c65d00 {
uint64_t NiPSysModifier_ProcessClone();
class DispatchInterface141c65d00_35 {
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
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void NiPSysMeshUpdateModifier_ProcessClone(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = NiPSysModifier_ProcessClone();
    const uint16_t value281 = *reinterpret_cast<const uint16_t*>(arg1 + 0x42);
    uint64_t loopValue1 = callResult211;
    uint32_t loopValue2 = 0;
    if (!(static_cast<uint16_t>(0) >= value281)) {
        for (;;) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
            loopValue1 = value341;
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1 + (static_cast<uint64_t>(loopValue2) * 8));
            if (!(value381 == 0)) {
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
                loopValue1 = value471;
                const uint64_t callResult531 = reinterpret_cast<DispatchInterface141c65d00_35*>(value381)->Invoke(arg2);
                loopValue1 = callResult531;
            }
            const uint16_t value591 = *reinterpret_cast<const uint16_t*>(arg1 + 0x42);
            loopValue1 = static_cast<uint64_t>(static_cast<uint32_t>(value591));
            loopValue2 = (loopValue2 + 1);
            if (!(loopValue2 < static_cast<uint32_t>(loopValue1))) {
                break;
            }
        }
    }
}
}   // namespace f4m_141c65d00

// @f4 0x141c65d50
// NiPSysMeshUpdateModifier::PostLinkObject   nipsysmeshupdatemodifier.cpp:236
namespace f4m_141c65d60 {
// src: modding community (Gamebryo NiObject: vtable slot 29, here the per-mesh step the modifier forwards)
class NiAVObjectMesh {
public:
    virtual ~NiAVObjectMesh();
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
    virtual bool Slot29(void* argument);
};

// src: RTTI (.?AVNiPSysMeshUpdateModifier@@); fields from this function
class NiPSysMeshUpdateModifier {
public:
    virtual ~NiPSysMeshUpdateModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiAVObjectMesh** meshes;  // 38 (array storage)
    uint16_t unk40;
    uint16_t meshCount;       // 42
};

class NiStream;

// src: reasoned layout. The particle data of the modifier's system: whether it uses meshes (+0xB8) and how many
// particles it holds (+0xD2).
struct MeshParticleData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    bool usesMeshes;          // B8
    uint8_t unkB9;
    uint8_t unkBA;
    uint8_t unkBB;
    uint8_t unkBC;
    uint8_t unkBD;
    uint8_t unkBE;
    uint8_t unkBF;
    uint8_t unkC0;
    uint8_t unkC1;
    uint8_t unkC2;
    uint8_t unkC3;
    uint8_t unkC4;
    uint8_t unkC5;
    uint8_t unkC6;
    uint8_t unkC7;
    uint8_t unkC8;
    uint8_t unkC9;
    uint8_t unkCA;
    uint8_t unkCB;
    uint8_t unkCC;
    uint8_t unkCD;
    uint8_t unkCE;
    uint8_t unkCF;
    uint8_t unkD0;
    uint8_t unkD1;
    uint16_t particleCount;   // D2
};

// src: reasoned layout. The particle system the modifier targets (its data at +0x160).
struct MeshParticleSystem {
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
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    MeshParticleData* data;   // 160
};

void NiObject_PostLinkObject(NiPSysMeshUpdateModifier* modifier, NiStream& stream);  // NiPSysModifier::PostLinkObject
void NiMeshPSysData_FillPool(MeshParticleData* data, uint32_t index, NiAVObjectMesh* mesh);  // sets the mesh of a particle

// src: modding community (NiObject::PostLinkObject, slot 33, overridden by NiPSysMeshUpdateModifier) and RTTI. Once
// linked, gives every particle of a mesh-using system the matching mesh of the modifier.
void PostLinkObject(NiPSysMeshUpdateModifier* modifier, NiStream& stream)
{
    NiObject_PostLinkObject(modifier, stream);
    MeshParticleData* data = ((MeshParticleSystem*)modifier->unk20)->data;
    if (data->usesMeshes) {
        for (uint32_t i = 0; i < data->particleCount; ++i) {
            if (i < modifier->unk40 && modifier->meshes[i]) {
                NiMeshPSysData_FillPool(data, i, modifier->meshes[i]);
            }
        }
    }
}
}   // namespace f4m_141c65d60

// @f4 0x141c65dd0
// NiPSysMeshUpdateModifier::NiPSysMeshUpdateModifier   nipsysmeshupdatemodifier.cpp:31
namespace f4m_141c65de0 {
// The modifier's vtable.  src: RTTI (??_7NiPSysMeshUpdateModifier@@6B@)
extern "C" char DAT_142e27ab8[];

// The object-array vtable.  src: RTTI
// (??_7?$NiTObjectArray@V?$NiPointer@VNiAVObject@@@@@@6B@)
extern "C" char DAT_142e14800[];

// Constructs the particle-system base modifier.  src: reasoned name
extern "C" void NiPSysModifier_ctor(void* self);

// A mesh-update modifier with an array of object pointers.  src: reasoned name
struct NiPSysMeshUpdateModifier {
    void* vtable;        // +0x00
    char pad08[0x28];    // +0x08
    void* arrayVtable;   // +0x30
    void* arrayData;     // +0x38
    uint32_t arraySize;  // +0x40
    uint32_t arrayCap;   // +0x44
};

// Builds a mesh-update modifier.  src: reasoned name
NiPSysMeshUpdateModifier* BuildMeshUpdateModifier(NiPSysMeshUpdateModifier* self)
{
    NiPSysModifier_ctor(self);

    self->vtable = DAT_142e27ab8;
    self->arraySize = 0;
    self->arrayVtable = DAT_142e14800;
    self->arrayCap = 0x10000;
    self->arrayData = NULL;

    return self;
}
}   // namespace f4m_141c65de0

// @f4 0x141c65e20
// CreateNS_NiPSysMeshUpdateModifier::Create   nipsysmeshupdatemodifier.cpp:150
namespace f4m_141c65e30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysMeshUpdateModifier_CreateObject();

void CreateNS_NiPSysMeshUpdateModifier_Create(void)
{
    NiPSysMeshUpdateModifier_CreateObject();
    return;
}
}   // namespace f4m_141c65e30

// @f4 0x141c65e30
// NiPSysMeshUpdateModifier::`scalar deleting destructor'
namespace f4m_141c65e40 {
struct NiAVObject;
struct MemoryManager;

struct ModifierObjectArray
{
    const void* vtable;
    NiAVObject** objects;
    uint16_t capacity;
    uint16_t size;
    uint16_t occupied;
    uint16_t growBy;
};

struct ParticleModifier
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    uint32_t updateOrder;
    void* particleSystem;
    bool active;
};

struct ParticleObjectModifier : ParticleModifier
{
    ModifierObjectArray targets;
};

extern const void* const DAT_142e147f0[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiTNewInterface_Deallocate(NiAVObject** objects);
void NiPSysModifier_dtor(ParticleModifier* modifier);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ParticleObjectModifier* NiPSysMeshUpdateModifier_scalar_deleting_destructor(ParticleObjectModifier* modifier, uint32_t deletionFlags)
{
    modifier->targets.vtable = DAT_142e147f0;
    NiTNewInterface_Deallocate(modifier->targets.objects);
    NiPSysModifier_dtor(modifier);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, modifier, false);
    }
    return modifier;
}
}   // namespace f4m_141c65e40

// @f4 0x141c65ea0
// NiMeshPSysData::FillPool   nimeshpsysdata.inl:75
namespace f4m_141c65eb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    uint8_t padd0[0x2];
    unsigned short md2; // +0xd2
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


Object3* NiObject_Clone(void*);
void* NiTArray_SetAt(Object2*, int, void*);

void NiMeshPSysData_FillPool(Object* apArg1, int apArg2, void* apArg3)
{
    void* tmp;
    if ((unsigned int)apArg2 < (unsigned int)apArg1->md2)
    {
        Object2* value8 = (Object2*)(((void**)apArg1->mc8)[(unsigned int)apArg2]);
        if ((((void**)apArg1->mc8)[(unsigned int)apArg2]) != 0)
        {
            Object2* sub = (Object2*)(((void**)apArg1->mc8)[(unsigned int)apArg2]);
            int value7 = 0;
            if (0 < sub->m10)
            {
                int cur = 0;
                Object3* result;
                do
                {
                    result = (Object3*)NiObject_Clone(apArg3);
                    tmp = result;
                    if (result != 0)
                    {
                        _InterlockedIncrement((long*)&result->m8);
                    }
                    NiTArray_SetAt(sub, cur, &tmp);
                    if (result != 0)
                    {
                        long count0 = _InterlockedDecrement((long*)&result->m8);
                        if (count0 == 0)
                        {
                            result->vf1();
                        }
                    }
                    cur = cur + 1;
                } while (((unsigned int)(cur)) < (unsigned int)sub->m10);
                value7 = cur;
            }
            value8 = sub;
        }
    }
}
}   // namespace f4m_141c65eb0

// @f4 0x141c65f70
// NiPSysMeshUpdateModifier::GetRTTI   nipsysmeshupdatemodifier.h:26
namespace f4m_141c65f80 {
struct NiRTTI;
extern const NiRTTI NiPSysMeshUpdateModifier_ms_RTTI;

class NiPSysMeshUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysMeshUpdateModifier::GetRTTI() const
{
    return &NiPSysMeshUpdateModifier_ms_RTTI;
}
}   // namespace f4m_141c65f80

// @f4 0x141c65f80
// NiParticlesData::GetRotationAngles   niparticlesdata.inl:48
namespace f4m_141c65f90 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    void* unk58;
};

void* NiParticlesData_GetRotationAngles(C* self)
{
    return self->unk58;
}
}   // namespace f4m_141c65f90

// @f4 0x141c65f90
// NiTArray<NiTObjectArray<NiPointer<NiAVObject> > *,NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject> > *> >::GetSize   nitarray.inl:53
namespace f4m_141c65fa0 {
struct C {
    long long unk00;
    long long unk08;
    unsigned char pad10;
    unsigned char pad11;
    unsigned short unk12;
};

unsigned short NiTArray_GetSize(C* self)
{
    return self->unk12;
}
}   // namespace f4m_141c65fa0

// @f4 0x141c65fa0
// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >::RemoveEnd   nitarray.inl:344
namespace f4m_141c65fb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Object_141c65fb0
{
public:
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Ptr_141c65fb0
{
    Object_141c65fb0* p;
};

struct Stack_141c65fb0
{
    char pad00[8];
    Object_141c65fb0** data;    // 0x08
    uint16_t pad10;
    uint16_t size;              // 0x12
    uint16_t count;             // 0x14
};

Ptr_141c65fb0* NiTArray_RemoveEnd(Stack_141c65fb0* self, Ptr_141c65fb0* out, void* unused1, void* unused2)
{
    if (self->size == 0)
    {
        out->p = 0;
        return out;
    }
    Object_141c65fb0* top = self->data[--self->size];
    if (top)
        _InterlockedIncrement(&top->refCount);
    Object_141c65fb0** slot = &self->data[self->size];
    Object_141c65fb0* old = *slot;
    if (old)
    {
        *slot = 0;
        if (AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    if (top)
        self->count = self->count - 1;
    out->p = top;
    if (top)
        _InterlockedIncrement(&top->refCount);
    out->p = top;
    if (top && AtomicDecrement(&top->refCount) == 0)
        top->Destroy();
    return out;
}
}   // namespace f4m_141c65fb0

// @f4 0x142af2bf0
// `dynamic initializer for 'NiPSysMeshUpdateModifier::ms_RTTI''   nipsysmeshupdatemodifier.cpp:22
namespace f4m_142af2c00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysMeshUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysMeshUpdateModifier type by name.  src: STRING "NiPSysMeshUpdateModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysMeshUpdateModifier_ms_RTTI, "NiPSysMeshUpdateModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2c00
