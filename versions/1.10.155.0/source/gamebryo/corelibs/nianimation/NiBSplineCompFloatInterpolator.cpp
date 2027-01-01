#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>

// @f4 0x141c371b0
// NiBSplineCompFloatInterpolator::CopyMembers   nibsplinecompfloatinterpolator.cpp:130
namespace f4m_141c371c0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

void NiBSplineFloatInterpolator_CopyMembers();

void NiBSplineCompFloatInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineFloatInterpolator_CopyMembers();
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace f4m_141c371c0

// @f4 0x141c371f0
// NiBSplineCompFloatInterpolator::LoadBinary   nibsplinecompfloatinterpolator.cpp:147
namespace f4m_141c37200 {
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

// A record with a 8-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint64_t value;

    void NiBSplineCompFloatInterpolator_LoadBinary(File* file);
};

void NiBSplineFloatInterpolator_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompFloatInterpolator_LoadBinary(File* file)
{
    NiBSplineFloatInterpolator_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c37200

// @f4 0x141c37240
// NiBSplineCompFloatInterpolator::LinkObject   nibsplinecompfloatinterpolator.cpp:153
namespace f4m_141c37250 {
void NiBSplineFloatInterpolator_LinkObject();

void NiBSplineCompFloatInterpolator_LinkObject(void)
{
    NiBSplineFloatInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c37250

// @f4 0x141c37250
// NiBSplineCompFloatInterpolator::RegisterStreamables   nibsplinecompfloatinterpolator.cpp:158
namespace f4m_141c37260 {
unsigned char NiBSplineFloatInterpolator_RegisterStreamables();

bool NiBSplineCompFloatInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineFloatInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c37260

// @f4 0x141c37270
// NiBSplineCompFloatInterpolator::SaveBinary   nibsplinecompfloatinterpolator.cpp:167
namespace f4m_141c37280 {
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

// A record with a 8-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint64_t value;

    void NiBSplineCompFloatInterpolator_SaveBinary(File* file);
};

void NiBSplineFloatInterpolator_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompFloatInterpolator_SaveBinary(File* file)
{
    NiBSplineFloatInterpolator_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c37280

// @f4 0x141c373e0
// NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator   nibsplinecompfloatinterpolator.cpp:28
namespace f4m_141c373f0 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void NiBSplineFloatInterpolator_ctor(Object* apThis);
extern void* DAT_142e20e88[];

Object* NiBSplineCompFloatInterpolator_ctor(Object* apThis)
{
	NiBSplineFloatInterpolator_ctor(apThis);
	apThis->pVtable = DAT_142e20e88;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c373f0

// @f4 0x141c37420
// NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator   nibsplinecompfloatinterpolator.cpp:37
namespace f4m_141c37430 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void NiBSplineFloatInterpolator_ctor_2(Object* apThis);
extern void* DAT_142e20e88[];

Object* NiBSplineCompFloatInterpolator_ctor_2(Object* apThis)
{
	NiBSplineFloatInterpolator_ctor_2(apThis);
	apThis->pVtable = DAT_142e20e88;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c37430

// @f4 0x141c37590
// NiBSplineCompFloatInterpolator::UsesCompressedControlPoints   nibsplinecompfloatinterpolator.cpp:117
namespace f4m_141c375a0 {
class NiBSplineCompFloatInterpolator;

bool NiBSplineCompFloatInterpolator_UsesCompressedControlPoints(const NiBSplineCompFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c375a0

// @f4 0x141c375a0
// CreateNS_NiBSplineCompFloatInterpolator::Create   nibsplinecompfloatinterpolator.cpp:143
namespace f4m_141c375b0 {
void NiBSplineCompFloatInterpolator_CreateObject();

void CreateNS_NiBSplineCompFloatInterpolator_Create(void)
{
    NiBSplineCompFloatInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c375b0

// @f4 0x141c375b0
// NiBSplineCompFloatInterpolator::~NiBSplineCompFloatInterpolator
namespace f4m_141c375c0 {
void NiBSplineInterpolator_dtor();

void NiBSplineCompFloatInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace f4m_141c375c0

// @f4 0x141c375c0
// NiBSplineFloatInterpolator::~NiBSplineFloatInterpolator
namespace f4m_141c375d0 {
void NiBSplineInterpolator_dtor();

void NiBSplineFloatInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace f4m_141c375d0

// @f4 0x141c375d0
// NiBSplineCompFloatInterpolator::`scalar deleting destructor'
namespace f4m_141c375e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Object141c375e0;

void NiBSplineInterpolator_dtor(Object141c375e0* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object141c375e0* NiBSplineCompFloatInterpolator_scalar_deleting_destructor(Object141c375e0* object, uint32_t flags)
{
    NiBSplineInterpolator_dtor(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}
}   // namespace f4m_141c375e0

// @f4 0x141c37630
// NiBSplineCompFloatInterpolator::GetRTTI   nibsplinecompfloatinterpolator.h:24
namespace f4m_141c37640 {
struct NiRTTI;
extern const NiRTTI NiBSplineCompFloatInterpolator_ms_RTTI;

class NiBSplineCompFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompFloatInterpolator::GetRTTI() const
{
    return &NiBSplineCompFloatInterpolator_ms_RTTI;
}
}   // namespace f4m_141c37640

// @f4 0x141c37640
// NiBSplineCompFloatInterpolator::Update   nibsplinecompfloatinterpolator.h:51
namespace f4m_141c37650 {
void NiInterpolator_Update();

void NiBSplineCompFloatInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c37650

// @f4 0x141c37650
// NiBSplineCompFloatInterpolator::Update   nibsplinecompfloatinterpolator.h:50
namespace f4m_141c37660 {
// src: PC_PDB_2019 0x141c37660
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

class NiBSplineFloatInterpolator : public NiInterpolator
{
};

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue) override;
};

// src: PC_PDB_2019 0x141c37660
bool NiBSplineCompFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
}
}   // namespace f4m_141c37660

// @f4 0x141c37660
// NiBSplineCompFloatInterpolator::Update   nibsplinecompfloatinterpolator.h:49
namespace f4m_141c37670 {
void NiInterpolator_Update_2();

void NiBSplineCompFloatInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c37670

// @f4 0x141c37670
// NiBSplineCompFloatInterpolator::Update   nibsplinecompfloatinterpolator.h:52
namespace f4m_141c37680 {
void NiInterpolator_Update_3();

void NiBSplineCompFloatInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c37680

// @f4 0x141c37680
// NiBSplineCompFloatInterpolator::Update   nibsplinecompfloatinterpolator.h:48
namespace f4m_141c37690 {
void NiInterpolator_Update_4();

void NiBSplineCompFloatInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c37690

// @f4 0x142af1640
// `dynamic initializer for 'NiBSplineCompFloatInterpolator::ms_RTTI''   nibsplinecompfloatinterpolator.cpp:21
namespace f4m_142af1650 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompFloatInterpolator_ms_RTTI;
extern TypeInfo NiBSplineFloatInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompFloatInterpolator type by name.  src: STRING "NiBSplineCompFloatInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompFloatInterpolator_ms_RTTI, "NiBSplineCompFloatInterpolator", &NiBSplineFloatInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1650
