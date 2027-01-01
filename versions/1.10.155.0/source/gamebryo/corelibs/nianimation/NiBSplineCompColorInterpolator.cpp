#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x141c36b90
// NiBSplineCompColorInterpolator::CopyMembers   nibsplinecompcolorinterpolator.cpp:133
namespace f4m_141c36ba0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
};

void NiBSplineColorInterpolator_CopyMembers();

void NiBSplineCompColorInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineColorInterpolator_CopyMembers();
	apArg1->u48 = apThis->u48;
	unsigned int v0 = apThis->u4c;
	apArg1->u4c = v0;
}
}   // namespace f4m_141c36ba0

// @f4 0x141c36bd0
// NiBSplineCompColorInterpolator::LoadBinary   nibsplinecompcolorinterpolator.cpp:150
namespace f4m_141c36be0 {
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

// A record with a 8-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint64_t value;

    void NiBSplineCompColorInterpolator_LoadBinary(File* file);
};

void NiBSplineColorInterpolator_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompColorInterpolator_LoadBinary(File* file)
{
    NiBSplineColorInterpolator_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c36be0

// @f4 0x141c36c20
// NiBSplineCompColorInterpolator::LinkObject   nibsplinecompcolorinterpolator.cpp:156
namespace f4m_141c36c30 {
void NiBSplineColorInterpolator_LinkObject();

void NiBSplineCompColorInterpolator_LinkObject(void)
{
    NiBSplineColorInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c36c30

// @f4 0x141c36c30
// NiBSplineCompColorInterpolator::RegisterStreamables   nibsplinecompcolorinterpolator.cpp:161
namespace f4m_141c36c40 {
unsigned char NiBSplineColorInterpolator_RegisterStreamables();

bool NiBSplineCompColorInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineColorInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c36c40

// @f4 0x141c36c50
// NiBSplineCompColorInterpolator::SaveBinary   nibsplinecompcolorinterpolator.cpp:170
namespace f4m_141c36c60 {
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

// A record with a 8-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint64_t value;

    void NiBSplineCompColorInterpolator_SaveBinary(File* file);
};

void NiBSplineColorInterpolator_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompColorInterpolator_SaveBinary(File* file)
{
    NiBSplineColorInterpolator_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c36c60

// @f4 0x141c36d00
// NiBSplineCompColorInterpolator::CreateObject   nibsplinecompcolorinterpolator.cpp:146
namespace f4m_141c36d10 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = DAT_1438cce00;
        if (fence != 2)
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
    kBSplineCompColorInterpolator = 0x74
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

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    __declspec(nothrow) NiBSplineColorInterpolator(NiBSplineData* data, unsigned int handle, NiBSplineBasisData* basis);

private:
    char colorState[24];
};

class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineCompColorInterpolator();

private:
    NiBSplineCompColorInterpolator()
        : NiBSplineColorInterpolator(nullptr, 0xffff, nullptr)
    {
        for (int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c36d10
NiObject* NiBSplineCompColorInterpolator::CreateObject()
{
    AutoMemContext context(kBSplineCompColorInterpolator);
    return new NiBSplineCompColorInterpolator;
}
}   // namespace f4m_141c36d10

// @f4 0x141c36dc0
// NiBSplineCompColorInterpolator::NiBSplineCompColorInterpolator   nibsplinecompcolorinterpolator.cpp:28
namespace f4m_141c36dd0 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
};
void NiBSplineColorInterpolator_ctor(Object* apThis);
extern void* DAT_142e20c48[];

Object* NiBSplineCompColorInterpolator_ctor(Object* apThis)
{
	NiBSplineColorInterpolator_ctor(apThis);
	apThis->pVtable = DAT_142e20c48;
	apThis->u48 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c36dd0

// @f4 0x141c36e00
// NiBSplineCompColorInterpolator::NiBSplineCompColorInterpolator   nibsplinecompcolorinterpolator.cpp:37
namespace f4m_141c36e10 {
uint64_t NiBSplineColorInterpolator_ctor_2();

extern unsigned char DAT_142e20c48[];

uint64_t NiBSplineCompColorInterpolator_ctor_2(uint64_t arg1)
{
    NiBSplineColorInterpolator_ctor_2();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e20c48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0x7f7fffff7f7fffffULL;
    return arg1;
}
}   // namespace f4m_141c36e10

// @f4 0x141c36fd0
// NiBSplineCompColorInterpolator::UsesCompressedControlPoints   nibsplinecompcolorinterpolator.cpp:120
namespace f4m_141c36fe0 {
class NiBSplineCompColorInterpolator;

bool NiBSplineCompColorInterpolator_UsesCompressedControlPoints(const NiBSplineCompColorInterpolator*)
{
    return true;
}
}   // namespace f4m_141c36fe0

// @f4 0x141c36fe0
// CreateNS_NiBSplineCompColorInterpolator::Create   nibsplinecompcolorinterpolator.cpp:146
namespace f4m_141c36ff0 {
void NiBSplineCompColorInterpolator_CreateObject();

void CreateNS_NiBSplineCompColorInterpolator_Create(void)
{
    NiBSplineCompColorInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c36ff0

// @f4 0x141c36ff0
// NiBSplineCompColorInterpolator::~NiBSplineCompColorInterpolator
namespace f4m_141c37000 {
void NiBSplineInterpolator_dtor();

void NiBSplineCompColorInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace f4m_141c37000

// @f4 0x141c37000
// NiBSplineCompColorInterpolator::`scalar deleting destructor'
namespace f4m_141c37010 {
struct MemoryManager;
struct Object;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiBSplineInterpolator_dtor(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

Object* NiBSplineCompColorInterpolator_scalar_deleting_destructor(Object* object, uint32_t deletionFlags)
{
    NiBSplineInterpolator_dtor(object);
    if (deletionFlags & 1)
        FreeObject(object);
    return object;
}
}   // namespace f4m_141c37010

// @f4 0x141c37060
// NiBSplineCompColorInterpolator::GetRTTI   nibsplinecompcolorinterpolator.h:27
namespace f4m_141c37070 {
struct NiRTTI;
extern const NiRTTI NiBSplineCompColorInterpolator_ms_RTTI;

class NiBSplineCompColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompColorInterpolator::GetRTTI() const
{
    return &NiBSplineCompColorInterpolator_ms_RTTI;
}
}   // namespace f4m_141c37070

// @f4 0x141c37070
// NiBSplineCompColorInterpolator::Update   nibsplinecompcolorinterpolator.h:52
namespace f4m_141c37080 {
void NiInterpolator_Update();

void NiBSplineCompColorInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c37080

// @f4 0x141c37080
// NiBSplineCompColorInterpolator::Update   nibsplinecompcolorinterpolator.h:53
namespace f4m_141c37090 {
void NiInterpolator_Update_2();

void NiBSplineCompColorInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c37090

// @f4 0x141c37090
// NiBSplineCompColorInterpolator::Update   nibsplinecompcolorinterpolator.h:54
namespace f4m_141c370a0 {
void NiInterpolator_Update_3();

void NiBSplineCompColorInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c370a0

// @f4 0x141c370a0
// NiBSplineCompColorInterpolator::Update   nibsplinecompcolorinterpolator.h:55
namespace f4m_141c370b0 {
void NiInterpolator_Update_4();

void NiBSplineCompColorInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c370b0

// @f4 0x141c370b0
// NiBSplineCompColorInterpolator::Update   nibsplinecompcolorinterpolator.h:51
namespace f4m_141c370c0 {
void NiInterpolator_Update_5();

void NiBSplineCompColorInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c370c0

// @f4 0x142af1620
// `dynamic initializer for 'NiBSplineCompColorInterpolator::ms_RTTI''   nibsplinecompcolorinterpolator.cpp:21
namespace f4m_142af1630 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompColorInterpolator_ms_RTTI;
extern TypeInfo NiBSplineColorInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompColorInterpolator type by name.  src: STRING "NiBSplineCompColorInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompColorInterpolator_ms_RTTI, "NiBSplineCompColorInterpolator", &NiBSplineColorInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1630
