#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3c1f0
// NiLightColorController::CopyMembers   nilightcolorcontroller.cpp:136
namespace f4m_141c3c200 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned short u50;
};

struct Arg1
{
	char pad00[0x50];
	unsigned short u50;
};

void NiPoint3InterpController_CopyMembers();

void NiLightColorController_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPoint3InterpController_CopyMembers();
	unsigned short v0 = apThis->u50;
	apArg1->u50 = (unsigned short)v0;
}
}   // namespace f4m_141c3c200

// @f4 0x141c3c220
// NiLightColorController::LoadBinary   nilightcolorcontroller.cpp:148
namespace f4m_141c3c230 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 2-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint16_t value;

    void NiLightColorController_LoadBinary(File* file);
};

void NiPoint3InterpController_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiLightColorController_LoadBinary(File* file)
{
    NiPoint3InterpController_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141c3c230

// @f4 0x141c3c270
// NiLightColorController::LinkObject   nilightcolorcontroller.cpp:155
namespace f4m_141c3c280 {
void NiPoint3InterpController_LinkObject();

void NiLightColorController_LinkObject(void)
{
    NiPoint3InterpController_LinkObject();
    return;
}
}   // namespace f4m_141c3c280

// @f4 0x141c3c280
// NiLightColorController::RegisterStreamables   nilightcolorcontroller.cpp:160
namespace f4m_141c3c290 {
unsigned char NiPoint3InterpController_RegisterStreamables();

bool NiLightColorController_RegisterStreamables()
{
    unsigned char result = NiPoint3InterpController_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c3c290

// @f4 0x141c3c2a0
// NiLightColorController::SaveBinary   nilightcolorcontroller.cpp:168
namespace f4m_141c3c2b0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 2-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint16_t value;

    void NiLightColorController_SaveBinary(File* file);
};

void NiPoint3InterpController_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiLightColorController_SaveBinary(File* file)
{
    NiPoint3InterpController_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141c3c2b0

// @f4 0x141c3c2f0
// NiLightColorController::IsEqual   nilightcolorcontroller.cpp:175
namespace f4m_141c3c300 {
class NiLightColorController;
bool NiPoint3InterpController_IsEqual(NiLightColorController* self, NiLightColorController* other);

class NiLightColorController
{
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
    virtual void v30();
    virtual bool NiLightColorController_IsEqual(NiLightColorController* other);

    bool GetAmbient() const { return (flags & 1) != 0; }

    char pad08[0x50 - 0x8];
    uint8_t flags;   // 0x50
};

bool NiLightColorController::NiLightColorController_IsEqual(NiLightColorController* other)
{
    if (!NiPoint3InterpController_IsEqual(this, other))
        return false;
    if (GetAmbient() != other->GetAmbient())
        return false;
    return true;
}
}   // namespace f4m_141c3c300

// @f4 0x141c3c330
// NiLightColorController::CreateObject   nilightcolorcontroller.cpp:145
namespace f4m_141c3c340 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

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
    kLightColorController = 0x74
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
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiPoint3InterpController : public NiObject
{
protected:
    __declspec(nothrow) NiPoint3InterpController();

private:
    char controllerState[64];
};

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : flags(0) {}

private:
    T flags;
};

class NiLightColorController : public NiPoint3InterpController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLightColorController();

private:
    NiLightColorController() : m_uFlags() {}

    NiTFlags<unsigned short, NiLightColorController> m_uFlags;
};

// src: PC_PDB_2019 0x141c3c340
NiObject* NiLightColorController::CreateObject()
{
    AutoMemContext context(kLightColorController);
    return new NiLightColorController;
}
}   // namespace f4m_141c3c340

// @f4 0x141c3c3f0
// NiLightColorController::NiLightColorController   nilightcolorcontroller.cpp:26
namespace f4m_141c3c400 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned short u50;
};
extern void* DAT_142e22548[];
void NiPoint3InterpController_ctor(Object* apThis);

Object* NiLightColorController_ctor(Object* apThis)
{
	NiPoint3InterpController_ctor(apThis);
	apThis->pVtable = DAT_142e22548;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_141c3c400

// @f4 0x141c3c420
// NiLightColorController::~NiLightColorController   nilightcolorcontroller.cpp:33
namespace f4m_141c3c430 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e22548[];
void NiTimeController_dtor(Object* apThis);

void NiLightColorController_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e22548;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c3c430

// @f4 0x141c3c600
// NiLightColorController::GetCtlrID   nilightcolorcontroller.cpp:120
namespace f4m_141c3c610 {
extern unsigned char DAT_142e22750[];
extern unsigned char DAT_142e22758[];

uint64_t NiLightColorController_GetCtlrID(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x50);
    if ((value1 & 1) != 0) {
        return reinterpret_cast<uintptr_t>(DAT_142e22750);
    }
    return reinterpret_cast<uintptr_t>(DAT_142e22758);
}
}   // namespace f4m_141c3c610

// @f4 0x141c3c620
// NiLightColorController::InterpTargetIsCorrectType   nilightcolorcontroller.cpp:38
namespace f4m_141c3c630 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo NiLight_ms_RTTI;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool NiLightColorController_InterpTargetIsCorrectType(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::NiLightColorController_InterpTargetIsCorrectType(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&NiLight_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_141c3c630

// @f4 0x141c3c670
// NiLightColorController::GetTargetPoint3Value   nilightcolorcontroller.cpp:99
namespace f4m_141c3c680 {
class NiLightColorData
{
public:
    char pad00[0x120];
    float target0[3];
    float target1[3];
};

class NiLightColorController
{
public:
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

private:
    char pad00[0x30];
    NiLightColorData* data;
    char pad40[0x10];
    unsigned short flags;
};

// src: PC_PDB_2019 0x141c3c680
void NiLightColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    NiLightColorData* lightData = data;
    if (lightData != 0)
    {
        if ((flags & 1) != 0)
        {
            NiPoint3 value;
            value.x = lightData->target0[0];
            value.y = lightData->target0[1];
            value.z = lightData->target0[2];
            kValue = value;
        }
        else
        {
            NiPoint3 value;
            value.x = lightData->target1[0];
            value.y = lightData->target1[1];
            value.z = lightData->target1[2];
            kValue = value;
        }
    }
}
}   // namespace f4m_141c3c680

// @f4 0x141c3c6e0
// CreateNS_NiLightColorController::Create   nilightcolorcontroller.cpp:145
namespace f4m_141c3c6f0 {
void NiLightColorController_CreateObject();

void CreateNS_NiLightColorController_Create(void)
{
    NiLightColorController_CreateObject();
    return;
}
}   // namespace f4m_141c3c6f0

// @f4 0x141c3c6f0
// NiBinaryStreamLoad<NiTFlags<unsigned short,NiLightColorController> >   nibinaryloadsave.h:36
namespace f4m_141c3c700 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_f(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c3c700

// @f4 0x141c3c710
// NiBinaryStreamSave<NiTFlags<unsigned short,NiLightColorController> >   nibinaryloadsave.h:92
namespace f4m_141c3c720 {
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

// src: RTTI (class key)
class NiLightColorController;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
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
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiLightColorController>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiLightColorController>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiLightColorController>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c3c720

// @f4 0x141c3c730
// NiStreamLoadBinary<NiTFlags<unsigned short,NiLightColorController> >   nistream.inl:22
namespace f4m_141c3c740 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadBinary_f(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_f(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3c740

// @f4 0x141c3c760
// NiStreamSaveBinary<NiTFlags<unsigned short,NiLightColorController> >   nistream.inl:48
namespace f4m_141c3c770 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_f(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_f(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3c770

// @f4 0x141c3c7a0
// NiPoint3InterpController::~NiPoint3InterpController
namespace f4m_141c3c7b0 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void NiTimeController_dtor(void* param);

void NiPoint3InterpController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_141c3c7b0

// @f4 0x141c3c7e0
// NiLightColorController::`scalar deleting destructor'
namespace f4m_141c3c7f0 {
extern const unsigned char DAT_142e22548[]; // NiLightColorController vftable
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);
void NiTimeController_dtor(void* self); // NiTimeController::~NiTimeController // src: PDB 1.10.155

// NiInterpolator intrusive-refcount base. // src: PDB 1.10.155
struct NiInterpolator
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // +0x08
};

// NiLightColorController, only the fields this destructor touches. // src: PDB 1.10.155
struct NiLightColorController
{
    const unsigned char* vftable;      // +0x00
    char pad[0x40];                    // +0x08..+0x47
    NiInterpolator* m_spInterpolator;  // +0x48
};

// NiLightColorController::`scalar deleting destructor' // src: PDB 1.10.155
NiLightColorController* NiLightColorController_scalar_deleting_destructor(NiLightColorController* thisObj, int flags)
{
    thisObj->vftable = DAT_142e22548;

    NiInterpolator* interpolator = thisObj->m_spInterpolator;
    if (interpolator != nullptr && _InterlockedDecrement(&interpolator->m_uiRefCount) == 0)
        interpolator->DeleteThis();

    NiTimeController_dtor(thisObj);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisObj, false);
    }

    return thisObj;
}
}   // namespace f4m_141c3c7f0

// @f4 0x141c3c8a0
// NiLightColorController::GetRTTI   nilightcolorcontroller.h:27
namespace f4m_141c3c8b0 {
struct NiRTTI;
extern const NiRTTI NiLightColorController_ms_RTTI;

class NiLightColorController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightColorController::GetRTTI() const
{
    return &NiLightColorController_ms_RTTI;
}
}   // namespace f4m_141c3c8b0

// @f4 0x141c3c8b0
// NiLightColorController::SetAmbient   nilightcolorcontroller.inl:17
namespace f4m_141c3c8c0 {
// An object with 16-bit flags at +0x50.  src: reasoned name
struct Flags {
    char unknown000[0x50];
    uint16_t bits;

    void NiLightColorController_SetAmbient(bool on);
};

// Turns flag 0x1 on or off.
void Flags::NiLightColorController_SetAmbient(bool on)
{
    if (on)
        bits |= 0x1;
    else
        bits &= ~0x1;
}
}   // namespace f4m_141c3c8c0

// @f4 0x141c3c8d0
// NiTFlags<unsigned short,NiLightColorController>::SetBit   niflags.h:43
namespace f4m_141c3c8e0 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt0_141c3c8e0(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}
}   // namespace f4m_141c3c8e0

// @f4 0x141c3c8f0
// NiLightColorController::SetBit   nilightcolorcontroller.h:31
namespace f4m_141c3c900 {
// An object carrying a word of option bits.  src: reasoned name
struct FlaggedObject {
    unsigned char unknown00[0x50];
    uint16_t flags;  // +0x50
};

// Sets or clears the given bits.  src: reasoned name
void FlaggedObject_SetBits(FlaggedObject* self, bool aSet, uint16_t aBits)
{
    if (aSet)
        self->flags |= aBits;
    else
        self->flags &= ~aBits;
}
}   // namespace f4m_141c3c900

// @f4 0x142af1870
// `dynamic initializer for 'NiLightColorController::ms_RTTI''   nilightcolorcontroller.cpp:22
namespace f4m_142af1880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLightColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightColorController type by name.  src: STRING "NiLightColorController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLightColorController_ms_RTTI, "NiLightColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace f4m_142af1880
