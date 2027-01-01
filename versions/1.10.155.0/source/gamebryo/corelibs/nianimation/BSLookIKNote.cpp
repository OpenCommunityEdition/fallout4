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

// @f4 0x141c49150
// NiBinaryStreamLoad<enum BSLookIKNote::LOOKIK_STATE>   nibinaryloadsave.h:36
namespace f4m_141c49160 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void NiBinaryStreamLoad_f(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_141c49160

// @f4 0x141c49170
// NiBinaryStreamSave<enum BSLookIKNote::LOOKIK_STATE>   nibinaryloadsave.h:92
namespace f4m_141c49180 {
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.

// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
void NiBinaryStreamSave_f(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c49180

// @f4 0x141c491a0
// NiStreamLoadBinary<enum BSLookIKNote::LOOKIK_STATE>   nistream.inl:22
namespace f4m_141c491b0 {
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

void NiStreamLoadBinary_f(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c491b0

// @f4 0x141c491d0
// NiStreamSaveBinary<enum BSLookIKNote::LOOKIK_STATE>   nistream.inl:48
namespace f4m_141c491e0 {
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

void NiStreamSaveBinary_f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c491e0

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

// @f4 0x141c49270
// BSLookIKNote::GetRTTI   bslookiknote.h:32
namespace f4m_141c49280 {
struct NiRTTI;
extern const NiRTTI BSLookIKNote_ms_RTTI;

class BSLookIKNote {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLookIKNote::GetRTTI() const
{
    return &BSLookIKNote_ms_RTTI;
}
}   // namespace f4m_141c49280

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
