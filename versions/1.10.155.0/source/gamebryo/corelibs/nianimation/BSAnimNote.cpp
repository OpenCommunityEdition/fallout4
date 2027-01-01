#include "f4_common.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141c47c70
// BSAnimNote::LoadBinary   bsanimnote.cpp:66
namespace f4m_141c47c80 {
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

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNoteView {
    void* vtable;
    void* unk08;
    uint32_t value10;  // 10
    uint32_t value14;  // 14
};

void NiObject_LoadBinary(BSAnimNoteView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void LoadBinary(BSAnimNoteView* object, PairStream& stream)
{
    NiObject_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value10);
    PairLoadBinary(stream, object->value14);
}
}   // namespace f4m_141c47c80

// @f4 0x141c47ce0
// BSAnimNote::LinkObject   bsanimnote.cpp:78
namespace f4m_141c47cf0 {
void NiObject_LinkObject();

void BSAnimNote_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141c47cf0

// @f4 0x141c47cf0
// BSAnimNote::RegisterStreamables   bsanimnote.cpp:90
namespace f4m_141c47d00 {
unsigned char NiObject_RegisterStreamables();

bool BSAnimNote_RegisterStreamables()
{
    unsigned char result = NiObject_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c47d00

// @f4 0x141c47d10
// BSAnimNote::SaveBinary   bsanimnote.cpp:104
namespace f4m_141c47d20 {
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

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNoteView {
    void* vtable;
    void* unk08;
    uint32_t value10;  // 10
    uint32_t value14;  // 14
};

void NiObject_SaveBinary(BSAnimNoteView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void SaveBinary(BSAnimNoteView* object, PairStream& stream)
{
    NiObject_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value10);
    PairSaveBinary(stream, object->value14);
}
}   // namespace f4m_141c47d20

// @f4 0x141c47dd0
// BSAnimNote::CreateClone   bsanimnote.cpp:40
namespace f4m_141c47de0 {
class BSAnimNote;

BSAnimNote* BSAnimNote_CreateClone(BSAnimNote* self)
{
    return self;
}
}   // namespace f4m_141c47de0

// @f4 0x141c47de0
// BSAnimNote::CopyMembers   bsanimnote.cpp:50
namespace f4m_141c47df0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void NiObject_CopyMembers();

void BSAnimNote_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiObject_CopyMembers();
	apArg1->u10 = apThis->u10;
	unsigned int v0 = apThis->u14;
	apArg1->u14 = v0;
}
}   // namespace f4m_141c47df0

// @f4 0x141c47e20
// BSAnimNote::~BSAnimNote   bsanimnote.cpp:30
namespace f4m_141c47e30 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void BSAnimNote_dtor(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace f4m_141c47e30

// @f4 0x141c47e40
// BSAnimNote::ParseTextKey   bsanimnote.cpp:155
namespace f4m_141c47e50 {
// BSAnimNote is not in the shared headers yet; only the fields this
// function touches are declared here.
class BSAnimNote
{
public:
    bool BSAnimNote_ParseTextKey(uint32_t* value);

    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

static_assert(offsetof(BSAnimNote, unk14) == 0x14, "field offset");

// Copies a 32-bit value from the caller's buffer into the note and
// reports success.
bool BSAnimNote::BSAnimNote_ParseTextKey(uint32_t* value)
{
    unk14 = *value;
    return true;
}
}   // namespace f4m_141c47e50

// @f4 0x141c47e50
// BSAnimNotes::LoadBinary   bsanimnote.cpp:219
namespace f4m_141c47e60 {
class Stream_141c44600;

class StreamReader_141c47e60
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint32_t size);

    uint64_t field08;
};

class Stream_141c47e60
{
public:
    uint64_t unk000[115];
    StreamReader_141c47e60* reader;   // 398
};

struct Holder_141c47e60
{
    uint8_t field00[0x10];
    void** items;       // 10
    uint16_t count;     // 18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void NiObject_LoadBinary(void*,Stream_141c44600*);
void NiStream_ReadLinkID(Stream_141c47e60* stream);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem_141c47e60
{
    void* value;
    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
};

static inline void ReadBytes_141c47e60(Stream_141c47e60* stream, void* buffer, uint32_t size)
{
    StreamReader_141c47e60* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

void BSAnimNotes_LoadBinary(Holder_141c47e60* self, Stream_141c47e60* stream)
{
    NiObject_LoadBinary(self, (Stream_141c44600*)stream);
    ReadBytes_141c47e60(stream, &self->count, 2);
    if (self->count != 0)
        self->items = (void**)new ArrayItem_141c47e60[self->count];
    for (int i = 0; i < self->count; ++i)
        NiStream_ReadLinkID(stream);
}
}   // namespace f4m_141c47e60

// @f4 0x141c47f20
// BSAnimNotes::LinkObject   bsanimnote.cpp:238
namespace f4m_141c47f30 {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) and the modding community (NiRefObject: reference count at +0x08)
class BSAnimNote {
public:
    virtual ~BSAnimNote();

    volatile long refCount;  // 08
};

BSAnimNote* NiStream_GetObjectFromLinkID(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSAnimNotes@@); fields from this function
class BSAnimNotes {
public:
    virtual ~BSAnimNotes();

    void* unk08;
    BSAnimNote** notes;   // 10
    uint16_t noteCount;   // 18
};

void NiObject_LinkObject(BSAnimNotes* notes, NiStream& stream);  // NiObject::LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSAnimNotes) and RTTI. Resolves every note
// from the stream and takes a reference on it.
void LinkObject(BSAnimNotes* notes, NiStream& stream)
{
    NiObject_LinkObject(notes, stream);
    for (int i = 0; i < notes->noteCount; ++i) {
        notes->notes[i] = NiStream_GetObjectFromLinkID(stream);
        _InterlockedIncrement(&notes->notes[i]->refCount);
    }
}
}   // namespace f4m_141c47f30

// @f4 0x141c47fa0
// BSAnimNotes::RegisterStreamables   bsanimnote.cpp:258
namespace f4m_141c47fb0 {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) seen through NiObject's RegisterStreamables (vtable slot 29); a separate stand-in name
// because another function of this file declares BSAnimNote without its virtual functions.
class StreamableAnimNote {
public:
    virtual ~StreamableAnimNote();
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
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: RTTI (.?AVBSAnimNotes@@), the same layout another function of this file declares as BSAnimNotes
struct StreamableAnimNotes {
    void* vtable;
    void* unk08;
    StreamableAnimNote** notes;  // 10
    uint16_t noteCount;          // 18
};

bool NiObject_RegisterStreamables(StreamableAnimNotes* notes, NiStream& stream);  // NiObject::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSAnimNotes) and RTTI. Registers the
// base object, then each note while every registration so far has succeeded.
bool RegisterStreamables(StreamableAnimNotes* notes, NiStream& stream)
{
    bool result = true;
    if (!NiObject_RegisterStreamables(notes, stream)) {
        result = false;
    }
    for (int i = 0; i < notes->noteCount && result; ++i) {
        result = notes->notes[i]->RegisterStreamables(stream);
    }
    return result;
}
}   // namespace f4m_141c47fb0

// @f4 0x141c48020
// BSAnimNotes::SaveBinary   bsanimnote.cpp:276
namespace f4m_141c48030 {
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

class NiObject;

// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class AnimNotesStream {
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

// src: RTTI (.?AVBSAnimNotes@@, a NiObject); fields from this function
struct AnimNotesSaveView {
    void* vtable;
    void* unk08;
    NiObject** notes;      // 10
    uint16_t noteCount;    // 18
};

void NiObject_SaveBinary(AnimNotesSaveView* notes, AnimNotesStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNotes) and RTTI. Saves the base part,
// the note count, and a link to each note.
void SaveBinary(AnimNotesSaveView* notes, AnimNotesStream& stream)
{
    NiObject_SaveBinary(notes, stream);
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&notes->noteCount, sizeof(notes->noteCount));
    for (unsigned int i = 0; i < notes->noteCount; ++i) {
        stream.SaveLinkID(notes->notes[i]);
    }
}
}   // namespace f4m_141c48030

// @f4 0x141c480b0
// BSAnimNotes::IsEqual   bsanimnote.cpp:292
namespace f4m_141c480c0 {
void NiObject_IsEqual();

void BSAnimNotes_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_141c480c0

// @f4 0x141c480c0
// BSAnimNotes::CreateObject   bsanimnote.cpp:165
namespace f4m_141c480d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141c480d0
{
    explicit ScopedMemoryContext_141c480d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141c480d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiObject_FUN_141b94ee0
{
public:
    NiObject_FUN_141b94ee0() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class BSAnimNote;

class NiObject : public NiObject_FUN_141b94ee0 {};

class BSAnimNotes : public NiObject
{
public:
    BSAnimNotes() throw() : NoteA(0), usNumNotes(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    BSAnimNote** NoteA;         // 0x10
    uint16_t usNumNotes;        // 0x18
};

// src: PC_PDB_2019 0x141c480d0
NiObject* BSAnimNotes::CreateObject()
{
    ScopedMemoryContext_141c480d0 context(0x74);
    return new BSAnimNotes;
}
}   // namespace f4m_141c480d0

// @f4 0x141c48180
// BSAnimNotes::CreateClone   bsanimnote.cpp:196
namespace f4m_141c48190 {
class BSAnimNotes;

BSAnimNotes* BSAnimNotes_CreateClone(BSAnimNotes* self)
{
    return self;
}
}   // namespace f4m_141c48190

// @f4 0x141c48190
// BSAnimNotes::CopyMembers   bsanimnote.cpp:206
namespace f4m_141c481a0 {
class NiCloningProcess;
class BSAnimNote;

// src: PC_PDB_2019 0x141c481a0
class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject* pDest, NiCloningProcess& arCloneData);
};

class BSAnimNotes : public NiObject
{
public:
    void CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData);

    BSAnimNote** NoteA;
    unsigned short usNumNotes;
};

// src: PC_PDB_2019 0x141c481a0
void BSAnimNotes::CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData)
{
    NiObject::CopyMembers(pDest, arCloneData);
}
}   // namespace f4m_141c481a0

// @f4 0x141c481a0
// BSAnimNotes::BSAnimNotes   bsanimnote.cpp:173
namespace f4m_141c481b0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned short u18;
};
extern void* DAT_142e242d8[];
void NiObject_ctor(Object* apThis);

Object* BSAnimNotes_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e242d8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141c481b0

// @f4 0x141c481e0
// BSAnimNotes::~BSAnimNotes   bsanimnote.cpp:179
namespace f4m_141c481f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

class BSAnimNote
{
public:
    virtual ~BSAnimNote() throw();
};

// src: RTTI
class BSAnimNotes : public NiRefObject
{
public:
    virtual ~BSAnimNotes() throw();

    BSAnimNote** notes;   // 0x10
    uint16_t count;       // 0x18
};

BSAnimNotes::~BSAnimNotes() throw()
{
    for (uint32_t i = 0; i < count; ++i)
    {
        BSAnimNote* note = notes[i];
        if (note)
            delete note;
    }
    BSAnimNote** data = notes;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(data, false);
}
}   // namespace f4m_141c481f0

// @f4 0x141c482b0
// CreateNS_BSAnimNotes::Create   bsanimnote.cpp:165
namespace f4m_141c482c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSAnimNotes_CreateObject();

void CreateNS_BSAnimNotes_Create(void)
{
    BSAnimNotes_CreateObject();
    return;
}
}   // namespace f4m_141c482c0

// @f4 0x141c482c0
// NiBinaryStreamLoad<enum BSAnimNote::AnimNoteType>   nibinaryloadsave.h:36
namespace f4m_141c482d0 {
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
}   // namespace f4m_141c482d0

// @f4 0x141c482e0
// NiBinaryStreamSave<enum BSAnimNote::AnimNoteType>   nibinaryloadsave.h:92
namespace f4m_141c482f0 {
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
}   // namespace f4m_141c482f0

// @f4 0x141c48310
// NiStreamLoadBinary<enum BSAnimNote::AnimNoteType>   nistream.inl:22
namespace f4m_141c48320 {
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
}   // namespace f4m_141c48320

// @f4 0x141c48340
// NiStreamSaveBinary<enum BSAnimNote::AnimNoteType>   nistream.inl:48
namespace f4m_141c48350 {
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
}   // namespace f4m_141c48350

// @f4 0x141c48370
// BSAnimNotes::`scalar deleting destructor'
namespace f4m_141c48380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNotes_dtor(void*, int);

void* BSAnimNotes_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSAnimNotes_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c48380

// @f4 0x141c483d0
// BSAnimNotes::GetRTTI   bsanimnote.h:84
namespace f4m_141c483e0 {
struct NiRTTI;
extern const NiRTTI BSAnimNotes_ms_RTTI;

class BSAnimNotes {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSAnimNotes::GetRTTI() const
{
    return &BSAnimNotes_ms_RTTI;
}
}   // namespace f4m_141c483e0

// @f4 0x142af1d40
// `dynamic initializer for 'BSAnimNote::ms_RTTI''   bsanimnote.cpp:28
namespace f4m_142af1d50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNote_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNote type by name.  src: STRING "BSAnimNote"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSAnimNote_ms_RTTI, "BSAnimNote", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1d50

// @f4 0x142af1d60
// `dynamic initializer for 'BSAnimNotes::ms_RTTI''   bsanimnote.cpp:163
namespace f4m_142af1d70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNotes_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNotes type by name.  src: STRING "BSAnimNotes"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&BSAnimNotes_ms_RTTI, "BSAnimNotes", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1d70
