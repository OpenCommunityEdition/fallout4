#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c48bf0
// BSLookIKNote::LoadBinary   bslookiknote.cpp:87
namespace f4m_141c48c00 {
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

// src: RTTI (.?AVBSLookIKNote@@); the two fields this function streams
struct BSLookIKNoteView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
};

void BSAnimNote_LoadBinary(BSLookIKNoteView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void LoadBinary(BSLookIKNoteView* object, PairStream& stream)
{
    BSAnimNote_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value18);
    PairLoadBinary(stream, object->value1C);
}
}   // namespace f4m_141c48c00

// @f4 0x141c48c60
// BSLookIKNote::LinkObject   bslookiknote.cpp:99
namespace f4m_141c48c70 {
void BSAnimNote_LinkObject();

void BSLookIKNote_LinkObject(void)
{
    BSAnimNote_LinkObject();
    return;
}
}   // namespace f4m_141c48c70

// @f4 0x141c48c70
// BSLookIKNote::RegisterStreamables   bslookiknote.cpp:111
namespace f4m_141c48c80 {
unsigned char BSAnimNote_RegisterStreamables();

bool BSLookIKNote_RegisterStreamables()
{
    unsigned char result = BSAnimNote_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c48c80

// @f4 0x141c48c90
// BSLookIKNote::SaveBinary   bslookiknote.cpp:125
namespace f4m_141c48ca0 {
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

// src: RTTI (.?AVBSLookIKNote@@); the two fields this function streams
struct BSLookIKNoteView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
};

void BSAnimNote_SaveBinary(BSLookIKNoteView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void SaveBinary(BSLookIKNoteView* object, PairStream& stream)
{
    BSAnimNote_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value18);
    PairSaveBinary(stream, object->value1C);
}
}   // namespace f4m_141c48ca0

// @f4 0x141c48e10
// BSLookIKNote::CreateClone   bslookiknote.cpp:59
namespace f4m_141c48e20 {
class NiCloningProcess;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: reasoned name for the allocator stored in the initialization buffer
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x141b94ee0
class NiObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

protected:
    NiObject() throw();

private:
    unsigned int refCount; // src: modding community
};

// src: PC_PDB_2019 0x141c47df0
class BSAnimNote : public NiObject
{
public:
    void CopyMembers(BSAnimNote* clone, NiCloningProcess& arCloneData);

protected:
    enum AnimNoteType
    {
        kLookIK = 2
    };

    explicit BSAnimNote(AnimNoteType type) : eType(type), fTime(0.0f) {}

private:
    AnimNoteType eType; // src: reasoned name from the note type passed to construction
    float fTime; // src: reasoned name for an animation note timestamp
};

// src: PC_PDB_2019 0x141c48e20
class BSLookIKNote : public BSAnimNote
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    BSLookIKNote() : BSAnimNote(kLookIK), fGain(0.0f), eState(kInactive) {}

private:
    enum LOOKIK_STATE
    {
        kInactive = 0 // src: reasoned name for the initial state
    };

    float fGain;
    LOOKIK_STATE eState;
};

// src: PC_PDB_2019 0x141c48e20
NiObject* BSLookIKNote::CreateClone(NiCloningProcess& arCloneData)
{
    BSLookIKNote* clone = new BSLookIKNote;
    BSAnimNote::CopyMembers(clone, arCloneData);
    clone->fGain = fGain;
    clone->eState = eState;
    return clone;
}
}   // namespace f4m_141c48e20

// @f4 0x141c48ec0
// BSLookIKNote::CopyMembers   bslookiknote.cpp:71
namespace f4m_141c48ed0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
};

void BSAnimNote_CopyMembers();

void BSLookIKNote_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSAnimNote_CopyMembers();
	apArg1->u18 = apThis->u18;
	unsigned int v0 = apThis->u1c;
	apArg1->u1c = v0;
}
}   // namespace f4m_141c48ed0

// @f4 0x141c48f00
// BSLookIKNote::BSLookIKNote   bslookiknote.cpp:36
namespace f4m_141c48f10 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	float f18;
	unsigned int u1c;
};

extern void* DAT_142e246e8[];
void NiObject_ctor();

Object* BSLookIKNote_ctor(Object* apThis, float afArg1, float afArg2, unsigned int auiArg3)
{
	NiObject_ctor();
	apThis->f14 = afArg1;
	apThis->pVtable = DAT_142e246e8;
	apThis->f18 = afArg2;
	apThis->u10 = 2;
	apThis->u1c = (unsigned int)auiArg3;
	return apThis;
}
}   // namespace f4m_141c48f10

// @f4 0x141c48f70
// BSLookIKNote::BSLookIKNote   bslookiknote.cpp:41
namespace f4m_141c48f80 {
// The engine object base: a vftable pointer, a reference count, then padding.
// Its constructor is external; the decorated name binds to the game's base ctor.
class NiObject {
public:
    virtual void LinkObject(void* stream);
    virtual bool IsEqual(const NiObject* other);

protected:
    NiObject();

    unsigned int m_uiRefCount;
};

// src: RTTI (vftable ??_7BSLookIKNote@@6B@ and the constructor's own decorated name).
// A look-at animation note; the enum selects the note type, the float its duration.
class BSLookIKNote : public NiObject {
public:
    BSLookIKNote(float duration);

    virtual bool ParseTextKey(const void* textKey);
    virtual void LinkObject(void* stream);
    virtual bool IsEqual(const NiObject* other);

    unsigned int m_noteType;
    float m_duration;
    unsigned int m_targetIndex;
    unsigned int m_flags;
};

BSLookIKNote::BSLookIKNote(float duration)
    : m_noteType(2), m_duration(duration), m_targetIndex(0), m_flags(0)
{
}
}   // namespace f4m_141c48f80

// @f4 0x141c48fc0
// BSLookIKNote::BSLookIKNote   bslookiknote.cpp:46
namespace f4m_141c48fd0 {
class NiObject
{
protected:
    NiObject();
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;      // 0x08
};

class BSAnimNote : public NiObject
{
public:
    enum AnimNoteType { ANT_DEFAULT = 0, ANT_GRABIK = 1, ANT_LOOKIK = 2 };

    BSAnimNote(AnimNoteType aeType = ANT_DEFAULT) : eType(aeType), fTime(0.0f) {}

    AnimNoteType eType;         // 0x10
    float fTime;                // 0x14
};

class BSLookIKNote : public BSAnimNote
{
public:
    enum LOOKIK_STATE { LOOKIK_STATE_0 = 0 };

    BSLookIKNote();
    virtual ~BSLookIKNote();

    float fGain;                // 0x18
    LOOKIK_STATE eState;        // 0x1c
};

// src: PC_PDB_2019 0x141c48fd0
BSLookIKNote::BSLookIKNote() : BSAnimNote(ANT_LOOKIK), fGain(0.0f), eState(LOOKIK_STATE_0)
{
}
}   // namespace f4m_141c48fd0

// @f4 0x141c49140
// CreateNS_BSLookIKNote::Create   bslookiknote.cpp:51
namespace f4m_141c49150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSLookIKNote_CreateObject();

void CreateNS_BSLookIKNote_Create(void)
{
    BSLookIKNote_CreateObject();
    return;
}
}   // namespace f4m_141c49150

// @f4 0x141c49210
// BSLookIKNote::`scalar deleting destructor'
namespace f4m_141c49220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNote_dtor(void*, int);

void* BSLookIKNote_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c49220

// @f4 0x142af1da0
// `dynamic initializer for 'BSLookIKNote::ms_RTTI''   bslookiknote.cpp:29
namespace f4m_142af1db0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLookIKNote_ms_RTTI;
extern TypeInfo BSAnimNote_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLookIKNote type by name.  src: STRING "BSLookIKNote"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLookIKNote_ms_RTTI, "BSLookIKNote", &BSAnimNote_ms_RTTI);
}
}   // namespace f4m_142af1db0
