#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bdafd0
// NiTriBasedGeomData::LoadBinary   nitribasedgeomdata.cpp:62
namespace f4m_141bdafe0 {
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

// A record with a 2-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint16_t value;

    void NiTriBasedGeomData_LoadBinary(File* file);
};

void NiGeometryData_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiTriBasedGeomData_LoadBinary(File* file)
{
    NiGeometryData_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141bdafe0

// @f4 0x141bdb020
// NiTriBasedGeomData::LinkObject   nitribasedgeomdata.cpp:69
namespace f4m_141bdb030 {
void NiGeometryData_LinkObject();

void NiTriBasedGeomData_LinkObject(void)
{
    NiGeometryData_LinkObject();
    return;
}
}   // namespace f4m_141bdb030

// @f4 0x141bdb030
// NiTriBasedGeomData::RegisterStreamables   nitribasedgeomdata.cpp:74
namespace f4m_141bdb040 {
void NiGeometryData_RegisterStreamables();

void NiTriBasedGeomData_RegisterStreamables(void)
{
    NiGeometryData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bdb040

// @f4 0x141bdb040
// NiTriBasedGeomData::SaveBinary   nitribasedgeomdata.cpp:79
namespace f4m_141bdb050 {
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

// A record with a 2-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint16_t value;

    void NiTriBasedGeomData_SaveBinary(File* file);
};

void NiGeometryData_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiTriBasedGeomData_SaveBinary(File* file)
{
    NiGeometryData_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141bdb050

// @f4 0x141bdb090
// NiTriBasedGeomData::IsEqual   nitribasedgeomdata.cpp:86
namespace f4m_141bdb0a0 {
extern uint64_t NiGeometryData_IsEqual(void);

uint8_t NiTriBasedGeomData_IsEqual(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = NiGeometryData_IsEqual();
  if ((char)value1 == '\0') {
    return (uint8_t)(value1);
  }
  return (*(short *)(argument1 + 0x70) == *(short *)(argument2 + 0x70));
}
}   // namespace f4m_141bdb0a0

// @f4 0x141bdb0d0
// NiTriBasedGeomData::~NiTriBasedGeomData   nitribasedgeomdata.cpp:40
namespace f4m_141bdb0e0 {
struct DispatchObject141bdb0e0 { const void* dispatch; };
extern const char DAT_142e1bb38[];
void NiGeometryData_dtor(DispatchObject141bdb0e0* self);

void NiTriBasedGeomData_dtor(DispatchObject141bdb0e0* self)
{
    self->dispatch = DAT_142e1bb38;
    NiGeometryData_dtor(self);
}
}   // namespace f4m_141bdb0e0

// @f4 0x141bdb0f0
// NiTriBasedGeomData::GetTriangleIndices   nitribasedgeomdata.cpp:46
namespace f4m_141bdb100 {
class NiTriBasedGeomData;

void NiTriBasedGeomData_GetTriangleIndices(NiTriBasedGeomData*)
{
}
}   // namespace f4m_141bdb100

// @f4 0x141bdb100
// NiTriBasedGeomData::GetStripData   nitribasedgeomdata.cpp:54
namespace f4m_141bdb110 {
class NiTriBasedGeomData;

void NiTriBasedGeomData_GetStripData(NiTriBasedGeomData*)
{
}
}   // namespace f4m_141bdb110

// @f4 0x141bdb110
// NiTriBasedGeomData::NiTriBasedGeomData   nitribasedgeomdata.cpp:30
namespace f4m_141bdb120 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned short u70;
};

extern void* DAT_142e1bb38[];
void NiGeometryData_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned short, unsigned int);

Object* NiTriBasedGeomData_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned short auiArg6, unsigned int auiArg7, unsigned short auiArg8)
{
	NiGeometryData_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, (unsigned short)((unsigned short)auiArg6), (unsigned int)auiArg7);
	apThis->pVtable = DAT_142e1bb38;
	apThis->u70 = (unsigned short)((unsigned short)auiArg8);
	return apThis;
}
}   // namespace f4m_141bdb120

// @f4 0x141bdb170
// NiTriBasedGeomData::NiTriBasedGeomData   nitribasedgeomdata.cpp:35
namespace f4m_141bdb180 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned short u70;
};
extern void* DAT_142e1bb38[];
void NiGeometryData_ctor_2(Object* apThis);

Object* NiTriBasedGeomData_ctor_2(Object* apThis)
{
	NiGeometryData_ctor_2(apThis);
	apThis->pVtable = DAT_142e1bb38;
	apThis->u70 = 0;
	return apThis;
}
}   // namespace f4m_141bdb180

// @f4 0x141bdb1a0
// NiTriBasedGeomData::`scalar deleting destructor'
namespace f4m_141bdb1b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiGeometryData_dtor(void* object);

// src: RTTI (NiTriBasedGeomData, vtable slot 0 is its scalar deleting destructor)
class NiTriBasedGeomData
{
public:
	virtual ~NiTriBasedGeomData() { NiGeometryData_dtor(this); }

	void* NiTriBasedGeomData_scalar_deleting_destructor(unsigned int flags);
};

void* NiTriBasedGeomData::NiTriBasedGeomData_scalar_deleting_destructor(unsigned int flags)
{
	this->NiTriBasedGeomData::~NiTriBasedGeomData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bdb1b0

// @f4 0x141bdb200
// NiTriBasedGeomData::GetRTTI   nitribasedgeomdata.h:29
namespace f4m_141bdb210 {
struct NiRTTI;
extern const NiRTTI NiTriBasedGeomData_ms_RTTI;

class NiTriBasedGeomData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriBasedGeomData::GetRTTI() const
{
    return &NiTriBasedGeomData_ms_RTTI;
}
}   // namespace f4m_141bdb210

// @f4 0x142af0430
// `dynamic initializer for 'NiTriBasedGeomData::ms_RTTI''   nitribasedgeomdata.cpp:21
namespace f4m_142af0440 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriBasedGeomData_ms_RTTI;
extern TypeInfo NiGeometryData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeomData type by name.  src: STRING "NiTriBasedGeomData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriBasedGeomData_ms_RTTI, "NiTriBasedGeomData", &NiGeometryData_ms_RTTI);
}
}   // namespace f4m_142af0440
