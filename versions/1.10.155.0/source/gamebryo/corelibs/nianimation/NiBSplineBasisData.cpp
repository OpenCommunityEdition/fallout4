#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include <string.h>

// @f4 0x141c34d20
// NiBSplineBasisData::LoadBinary   nibsplinebasisdata.cpp:64
namespace f4m_141c34d30 {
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

// A record with a 4-byte field at +0x10.  src: reasoned name
struct Record {
    char unknown000[0x10];
    uint32_t value;

    void NiBSplineBasisData_LoadBinary(File* file);
};

void NiObject_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineBasisData_LoadBinary(File* file)
{
    NiObject_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c34d30

// @f4 0x141c34d70
// NiBSplineBasisData::LinkObject   nibsplinebasisdata.cpp:70
namespace f4m_141c34d80 {
void NiObject_LinkObject();

void NiBSplineBasisData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141c34d80

// @f4 0x141c34d80
// NiBSplineBasisData::RegisterStreamables   nibsplinebasisdata.cpp:75
namespace f4m_141c34d90 {
void NiObject_RegisterStreamables();

void NiBSplineBasisData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141c34d90

// @f4 0x141c34d90
// NiBSplineBasisData::SaveBinary   nibsplinebasisdata.cpp:80
namespace f4m_141c34da0 {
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

// A record with a 4-byte field at +0x10.  src: reasoned name
struct Record {
    char unknown000[0x10];
    uint32_t value;

    void NiBSplineBasisData_SaveBinary(File* file);
};

void NiObject_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineBasisData_SaveBinary(File* file)
{
    NiObject_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c34da0

// @f4 0x141c34de0
// NiBSplineBasisData::IsEqual   nibsplinebasisdata.cpp:86
namespace f4m_141c34df0 {
// IsEqual-style compare: equal when the base data matches and both hold the
// same 32-bit value at +0x10.

struct Obj_141c34df0
{
	char pad00[0x10];
	uint32_t value;  // +0x10
};

bool NiObject_IsEqual(Obj_141c34df0* self, Obj_141c34df0* other);

bool NiBSplineBasisData_IsEqual(Obj_141c34df0* self, Obj_141c34df0* other)
{
	if (!NiObject_IsEqual(self, other))
		return false;
	return other->value == self->value;
}
}   // namespace f4m_141c34df0

// @f4 0x141c34e20
// NiBSplineBasisData::CreateObject   nibsplinebasisdata.cpp:60
namespace f4m_141c34e30 {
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
    kBSplineBasisData = 0x74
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

protected:
    __declspec(nothrow) NiObject();
};

template <class T, unsigned int DIM>
class NiBSplineBasis
{
public:
    NiBSplineBasis() : m_uiPoints(0), m_fMin(T(-1)), m_fMax(T(0)), m_uiColumns(DIM) {}

private:
    unsigned int m_uiPoints;
    char padding[16];
    T m_fMin;
    T m_fMax;
    unsigned int m_uiColumns;
};

class NiBSplineBasisData : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineBasisData();

private:
    NiBSplineBasisData() : m_kBasisDegree3() {}

    NiBSplineBasis<float, 3> m_kBasisDegree3;
};

// src: PC_PDB_2019 0x141c34e30
NiObject* NiBSplineBasisData::CreateObject()
{
    AutoMemContext context(kBSplineBasisData);
    NiBSplineBasisData* object = new NiBSplineBasisData;
    return object;
}
}   // namespace f4m_141c34e30

// @f4 0x141c34ee0
// NiBSplineBasisData::CreateClone   nibsplinebasisdata.cpp:47
namespace f4m_141c34ef0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e20768[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiObject_ctor(void* mem);
void NiObject_CopyMembers(void* self, void* dst, void* arg);
}

extern "C" extern __declspec(thread) uint32_t etMemContextS;

struct TlsGuard_141c34ef0 {
    uint32_t prev;
    TlsGuard_141c34ef0(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~TlsGuard_141c34ef0() { etMemContextS = prev; }
};

struct Basis_141c34ef0 {
    uint32_t uiQuantity;
    float fBasis[4];
    float fLast;
    uint32_t uiMin;
    uint32_t uiMax;
};

struct BaseObj_141c34ef0 {
    void* vtbl;
    uint64_t pad08;
    BaseObj_141c34ef0() { NiObject_ctor(this); }
};

struct Obj_141c34ef0 : public BaseObj_141c34ef0 {
    Basis_141c34ef0 basis;
    Obj_141c34ef0() {
        vtbl = DAT_142e20768;
    }
};

// Clones a NiBSplineBasisData instance under TLS category 0x74 and copies its basis state.
// src: PC_PDB_2019 0x141c34ef0
Obj_141c34ef0* CreateClone_141c34ef0(Obj_141c34ef0* self, void* arg) {
    TlsGuard_141c34ef0 guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, false);
    Obj_141c34ef0* obj = mem ? new (mem) Obj_141c34ef0() : 0;
    if (obj) {
        obj->basis.uiQuantity = 0;
        obj->basis.fLast = -1.0f;
        obj->basis.uiMin = 0;
        obj->basis.uiMax = 3;
    }
    NiObject_CopyMembers(self, obj, arg);
    obj->basis = self->basis;
    return obj;
}
}   // namespace f4m_141c34ef0

// @f4 0x141c35000
// NiBSplineBasisData::CopyMembers   nibsplinebasisdata.cpp:51
namespace f4m_141c35010 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

void NiObject_CopyMembers();

void NiBSplineBasisData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiObject_CopyMembers();
	apArg1->u10 = apThis->u10;
	apArg1->u14 = apThis->u14;
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	apArg1->u24 = apThis->u24;
	apArg1->u28 = apThis->u28;
	unsigned int v0 = apThis->u2c;
	apArg1->u2c = v0;
}
}   // namespace f4m_141c35010

// @f4 0x141c35060
// NiBSplineBasisData::NiBSplineBasisData   nibsplinebasisdata.cpp:24
namespace f4m_141c35070 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x10];
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};
extern void* DAT_142e20768[];
void NiObject_ctor(Object* apThis);

Object* NiBSplineBasisData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e20768;
	apThis->u24 = 0xbf800000;
	apThis->u10 = 0;
	apThis->u28 = 0;
	apThis->u2c = 3;
	return apThis;
}
}   // namespace f4m_141c35070

// @f4 0x141c35100
// NiBSplineBasisData::GetDegree3Basis   nibsplinebasisdata.cpp:41
namespace f4m_141c35110 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* NiBSplineBasisData_GetDegree3Basis(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141c35110

// @f4 0x141c35110
// CreateNS_NiBSplineBasisData::Create   nibsplinebasisdata.cpp:60
namespace f4m_141c35120 {
void NiBSplineBasisData_CreateObject();

void CreateNS_NiBSplineBasisData_Create(void)
{
    NiBSplineBasisData_CreateObject();
    return;
}
}   // namespace f4m_141c35120

// @f4 0x141c35120
// NiBSplineBasis<float,3>::NiBSplineBasis<float,3>   nibsplinebasis.inl:29
namespace f4m_141c35130 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields14And1CAnd0And18(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 20) = 0xbf800000;
    *reinterpret_cast<uint32_t*>(fields + 28) = 0x3;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_141c35130

// @f4 0x141c35140
// NiBSplineBasis<float,3>::~NiBSplineBasis<float,3>   nibsplinebasis.inl:38
namespace f4m_141c35150 {
// Does nothing (an empty override or callback).
void NiBSplineBasis_dtor()
{
}
}   // namespace f4m_141c35150

// @f4 0x141c35150
// NiBSplineBasisData::`scalar deleting destructor'
namespace f4m_141c35160 {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiBSplineBasisData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiBSplineBasisData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141c35160

// @f4 0x141c351b0
// NiBSplineBasisData::GetRTTI   nibsplinebasisdata.h:38
namespace f4m_141c351c0 {
struct NiRTTI;
extern const NiRTTI NiBSplineBasisData_ms_RTTI;

class NiBSplineBasisData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineBasisData::GetRTTI() const
{
    return &NiBSplineBasisData_ms_RTTI;
}
}   // namespace f4m_141c351c0

// @f4 0x141c351c0
// NiBSplineBasis<float,3>::IsEqual   nibsplinebasis.inl:142
namespace f4m_141c351d0 {
// src: REASONED compares the two referenced 32-bit values.
bool MatchReferencedDwords(const uint32_t* left, const uint32_t* right) {
    return *left == *right;
}
}   // namespace f4m_141c351d0

// @f4 0x141c351d0
// NiBSplineBasis<float,3>::LoadBinary   nibsplinebasis.inl:155
namespace f4m_141c351e0 {
struct InputStream;
typedef size_t (*ReadBytes)(InputStream* stream, void* destination, size_t size);

struct InputStreamDispatch
{
    void (*streamOperations[5])();
    ReadBytes read;
};

struct InputStream
{
    const InputStreamDispatch* dispatch;
    size_t bytesRead;
};

struct LoadContext
{
    uint8_t serializationState[0x398];
    InputStream* stream;
};

void NiBSplineBasis_LoadBinary(uint32_t* value, LoadContext* context)
{
    InputStream* stream = context->stream;
    stream->bytesRead += stream->dispatch->read(stream, value, sizeof(*value));
}
}   // namespace f4m_141c351e0

// @f4 0x141c35200
// NiBSplineBasis<float,3>::SaveBinary   nibsplinebasis.inl:149
namespace f4m_141c35210 {
class DispatchInterface141c35210_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBSplineBasis_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c35210_1c*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141c35210

// @f4 0x142af15c0
// `dynamic initializer for 'NiBSplineBasisData::ms_RTTI''   nibsplinebasisdata.cpp:20
namespace f4m_142af15d0 {
struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern NiRTTI NiBSplineBasisData_ms_RTTI;
extern const NiRTTI NiObject_ms_RTTI;
extern void NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* base);

void init_ms_RTTI() {
    NiRTTI_ctor(&NiBSplineBasisData_ms_RTTI, "NiBSplineBasisData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af15d0
