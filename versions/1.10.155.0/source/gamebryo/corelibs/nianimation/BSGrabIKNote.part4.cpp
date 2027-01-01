#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c483e0
// BSGrabIKNote::LoadBinary   bsgrabiknote.cpp:88
namespace f4m_141c483f0 {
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

// src: RTTI (.?AVBSGrabIKNote@@); the fields this function streams
struct BSGrabIKNoteStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
    uint32_t value20;  // 20
};

void BSAnimNote_LoadBinary(BSGrabIKNoteStreamView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSGrabIKNote) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void LoadBinary(BSGrabIKNoteStreamView* object, PairStream& stream)
{
    BSAnimNote_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value18);
    PairLoadBinary(stream, object->value1C);
    PairLoadBinary(stream, object->value20);
}
}   // namespace f4m_141c483f0

// @f4 0x141c48470
// BSGrabIKNote::LinkObject   bsgrabiknote.cpp:101
namespace f4m_141c48480 {
void BSAnimNote_LinkObject();

void BSGrabIKNote_LinkObject(void)
{
    BSAnimNote_LinkObject();
    return;
}
}   // namespace f4m_141c48480

// @f4 0x141c48480
// BSGrabIKNote::RegisterStreamables   bsgrabiknote.cpp:113
namespace f4m_141c48490 {
unsigned char BSAnimNote_RegisterStreamables();

bool BSGrabIKNote_RegisterStreamables()
{
    unsigned char result = BSAnimNote_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c48490

// @f4 0x141c484a0
// BSGrabIKNote::SaveBinary   bsgrabiknote.cpp:127
namespace f4m_141c484b0 {
// Binary input/output stream the object loader reads from.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoRead(void* buffer, size_t bytes);

    uint64_t absoluteCurrentPos;
};

// The engine's object stream; only the input stream is named.  src: RTTI
struct NiStreamInput {
    char unknown000[0x3a0];
    NiBinaryStream* input;
};

// An object that loads three 32-bit values after its base class data.  src: reasoned name
struct StreamedTripleObject {
    char base[0x18];
    uint32_t values[3];
};

void BSAnimNote_SaveBinary(StreamedTripleObject* object, NiStreamInput* stream);

// LoadBinary: reads the base class data, then three 32-bit values.  src: reasoned name
void BSGrabIKNote_SaveBinary(StreamedTripleObject* object, NiStreamInput* stream)
{
    BSAnimNote_SaveBinary(object, stream);
    NiBinaryStream* input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[0], 4);
    input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[1], 4);
    input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[2], 4);
}
}   // namespace f4m_141c484b0

// @f4 0x141c48650
// BSGrabIKNote::CreateClone   bsgrabiknote.cpp:59
namespace f4m_141c48660 {
// src: PC_PDB_2019 0x141c48660
// NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData) (Gamebryo/CoreLibs/NiAnimation/BSGrabIKNote.cpp):
// makes a new note and copies this note's settings into it.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiCloningProcess;

// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

protected:
    NiObject() throw();
};

// src: PC_PDB_2019 (BSAnimNote)
class BSAnimNote : public NiObject
{
public:
    enum ANIM_NOTE_TYPE
    {
        ANT_INVALID = 0,
        ANT_GRABIK = 1,
        ANT_LOOKIK = 2
    };

    BSAnimNote(ANIM_NOTE_TYPE aeType) : eType(aeType), fTime(0.0f) {}

    void CopyMembers(BSAnimNote* apDest, NiCloningProcess& arCloneData);

    ANIM_NOTE_TYPE eType;   // 10
    float fTime;            // 14
};

// src: PC_PDB_2019 (BSGrabIKNote)
class BSGrabIKNote : public BSAnimNote
{
public:
    enum GRABIK_ARM
    {
        GRABIK_LEFT = 0,
        GRABIK_RIGHT = 1
    };

    enum GRABIK_STATE
    {
        GRABIK_OFF = 0,
        GRABIK_ON = 1
    };

    BSGrabIKNote() : BSAnimNote(ANT_GRABIK), eArm(GRABIK_LEFT), fGain(0.0f), eState(GRABIK_OFF) {}

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void CopyMembers(BSGrabIKNote* apDest, NiCloningProcess& arCloneData)
    {
        BSAnimNote::CopyMembers(apDest, arCloneData);
        apDest->eArm = eArm;
        apDest->fGain = fGain;
        apDest->eState = eState;
    }

    GRABIK_ARM eArm;        // 18
    float fGain;            // 1c
    GRABIK_STATE eState;    // 20
};

NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData)
{
    BSGrabIKNote* pClone = new BSGrabIKNote;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace f4m_141c48660

// @f4 0x141c48700
// BSGrabIKNote::CopyMembers   bsgrabiknote.cpp:71
namespace f4m_141c48710 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void BSAnimNote_CopyMembers();

void BSGrabIKNote_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSAnimNote_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg1->u20 = v0;
}
}   // namespace f4m_141c48710

// @f4 0x141c48740
// BSGrabIKNote::BSGrabIKNote   bsgrabiknote.cpp:36
namespace f4m_141c48750 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	unsigned int u18;
	float f1c;
	unsigned int u20;
};

extern void* DAT_142e24588[];
void NiObject_ctor();

Object* BSGrabIKNote_ctor(Object* apThis, float afArg1, unsigned int auiArg2, float afArg3, unsigned int auiArg4)
{
	NiObject_ctor();
	apThis->f14 = afArg1;
	apThis->pVtable = DAT_142e24588;
	apThis->f1c = afArg3;
	apThis->u18 = (unsigned int)auiArg2;
	apThis->u20 = (unsigned int)auiArg4;
	apThis->u10 = 1;
	return apThis;
}
}   // namespace f4m_141c48750

// @f4 0x141c487b0
// BSGrabIKNote::BSGrabIKNote   bsgrabiknote.cpp:41
namespace f4m_141c487c0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	unsigned __int64 u18;
	unsigned int u20;
};

extern void* DAT_142e24588[];
void NiObject_ctor();

Object* BSGrabIKNote_ctor_2(Object* apThis, float afArg1)
{
	NiObject_ctor();
	apThis->u10 = 1;
	apThis->f14 = afArg1;
	apThis->pVtable = DAT_142e24588;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141c487c0

// @f4 0x141c48800
// BSGrabIKNote::BSGrabIKNote   bsgrabiknote.cpp:46
namespace f4m_141c48810 {
struct BSGrabIKNote;

struct BSGrabIKNote
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    __int64 m10; // +0x10
    void* m18; // +0x18
    unsigned int m20; // +0x20
    BSGrabIKNote() throw();
};

extern uint8_t DAT_142e24588[];
void NiObject_ctor(void*);

BSGrabIKNote::BSGrabIKNote()
{
    NiObject_ctor(this);
    (&this->m18)[0] = 0;
    (&this->m0)[0] = DAT_142e24588;
    (&this->m10)[0] = 1;
    this->m20 = 0;
}
}   // namespace f4m_141c48810

// @f4 0x141c489a0
// CreateNS_BSGrabIKNote::Create   bsgrabiknote.cpp:51
namespace f4m_141c489b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSGrabIKNote_CreateObject();

void CreateNS_BSGrabIKNote_Create(void)
{
    BSGrabIKNote_CreateObject();
    return;
}
}   // namespace f4m_141c489b0

// @f4 0x141c48b10
// BSAnimNote::BSAnimNote   bsanimnote.h:67
namespace f4m_141c48b20 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
};

extern void* DAT_142e24438[];
void NiObject_ctor();

Object* BSAnimNote_ctor(Object* apThis, unsigned int auiArg1, float afArg2)
{
	NiObject_ctor();
	apThis->f14 = afArg2;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142e24438;
	return apThis;
}
}   // namespace f4m_141c48b20

// @f4 0x141c48b70
// BSGrabIKNote::`scalar deleting destructor'
namespace f4m_141c48b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNote_dtor(void*, int);

void* BSGrabIKNote_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSAnimNote_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c48b80

// @f4 0x142af1d80
// `dynamic initializer for 'BSGrabIKNote::ms_RTTI''   bsgrabiknote.cpp:29
namespace f4m_142af1d90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGrabIKNote_ms_RTTI;
extern TypeInfo BSAnimNote_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrabIKNote type by name.  src: STRING "BSGrabIKNote"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSGrabIKNote_ms_RTTI, "BSGrabIKNote", &BSAnimNote_ms_RTTI);
}
}   // namespace f4m_142af1d90
