#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141ccb540
// BSBehaviorGraphExtraData::CreateClone   bsbehaviorgraphextradata.cpp:39
namespace f4m_141ccb550 {
class BSBehaviorGraphExtraData;

BSBehaviorGraphExtraData* BSBehaviorGraphExtraData_CreateClone(BSBehaviorGraphExtraData* self)
{
    return self;
}
}   // namespace f4m_141ccb550

// @f4 0x141ccb550
// BSBehaviorGraphExtraData::CopyMembers   bsbehaviorgraphextradata.cpp:47
namespace f4m_141ccb560 {
// Does nothing (an empty override or callback).
void BSBehaviorGraphExtraData_CopyMembers()
{
}
}   // namespace f4m_141ccb560

// @f4 0x141ccb560
// BSBehaviorGraphExtraData::LoadBinary   bsbehaviorgraphextradata.cpp:57
namespace f4m_141ccb570 {
extern "C" void NiExtraData_LoadBinary(void* self);
extern "C" void NiStream_LoadFixedString(void* self, void* out);

struct Cls_141ccb570 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint64_t unk20;
};

struct Cls_141ccb570_arg {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void BSBehaviorGraphExtraData_LoadBinary(Cls_141ccb570* self, Cls_141ccb570_arg* arg)
{
    NiExtraData_LoadBinary(self);
    NiStream_LoadFixedString(arg, &self->unk18);
    void* p = arg->unk398;
    void** vtbl = *reinterpret_cast<void***>(p);
    uint64_t r = reinterpret_cast<uint64_t(__fastcall*)(void*, void*, uint32_t)>(vtbl[5])(p, &self->unk20, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) += r;
}
}   // namespace f4m_141ccb570

// @f4 0x141ccb5b0
// BSBehaviorGraphExtraData::LinkObject   bsbehaviorgraphextradata.cpp:68
namespace f4m_141ccb5c0 {
void NiExtraData_LinkObject();

void BSBehaviorGraphExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141ccb5c0

// @f4 0x141ccb5c0
// BSBehaviorGraphExtraData::RegisterStreamables   bsbehaviorgraphextradata.cpp:78
namespace f4m_141ccb5d0 {
// The engine's object stream; only the slot used here is named.
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool RegisterFixedString(const void* str);
};

bool NiExtraData_RegisterStreamables(void* object, NiStream* stream);   // the base class's RegisterStreamables

// RegisterStreamables of an object that keeps a second fixed string at +0x18: registers the base class's
// streamables, then the string.
bool BSBehaviorGraphExtraData_RegisterStreamables(void** object, NiStream* stream)
{
    bool registered = NiExtraData_RegisterStreamables(object, stream);
    if (registered) {
        stream->RegisterFixedString(object + 3);
    }
    return registered;
}
}   // namespace f4m_141ccb5d0

// @f4 0x141ccb610
// BSBehaviorGraphExtraData::SaveBinary   bsbehaviorgraphextradata.cpp:90
namespace f4m_141ccb620 {
// src: modding community (NiBinaryStream: Write in slot 6, absolute position at 0x08)
class NiBinaryStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Unk02();
    virtual void     Unk03();
    virtual void     Unk04();
    virtual void     Unk05();
    virtual uint64_t Write(const void* buffer, uint32_t bytes); // slot 6

    uint64_t absolutePosition; // 0x08
};

// Writes one value and advances the stream's position.
template <class T>
inline void SaveBinary(NiBinaryStream* stream, const T& value)
{
    stream->absolutePosition += stream->Write(&value, sizeof(T));
}

// src: modding community (NiStream: the output stream at 0x3A0)
struct NiStream
{
    uint8_t         unk000[0x3A0];
    NiBinaryStream* output; // 0x3A0
};

// src: RTTI
class BSBehaviorGraphExtraData
{
public:
    void SaveBinary_141ccb620(NiStream* stream);

    uint8_t unk00[0x18];
    uint8_t behaviorGraphFile[8]; // 0x18
    bool    controlsBaseSkeleton; // 0x20
};

void NiExtraData_SaveBinary(BSBehaviorGraphExtraData* data, NiStream* stream); // NiExtraData::SaveBinary
void NiStream_SaveFixedString(NiStream* stream, void* str);                     // saves a fixed string

// Virtual slot 30 (SaveBinary): the base part, the graph file name and the skeleton flag.
void BSBehaviorGraphExtraData::SaveBinary_141ccb620(NiStream* stream)
{
    NiExtraData_SaveBinary(this, stream);
    NiStream_SaveFixedString(stream, behaviorGraphFile);
    SaveBinary(stream->output, controlsBaseSkeleton);
}
}   // namespace f4m_141ccb620

// @f4 0x141ccb660
// BSBehaviorGraphExtraData::IsEqual   bsbehaviorgraphextradata.cpp:101
namespace f4m_141ccb670 {
// src: PC_PDB_2019 0x141ccb670
class NiObject;

class NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject) override;
};

// src: PC_PDB_2019 0x141ccb670
bool BSBehaviorGraphExtraData::IsEqual(NiObject* apObject)
{
    return NiExtraData::IsEqual(apObject);
}
}   // namespace f4m_141ccb670

// @f4 0x141ccb670
// BSBehaviorGraphExtraData::CreateObject   bsbehaviorgraphextradata.cpp:111
namespace f4m_141ccb680 {
struct MemoryManager;
struct BehaviorGraph;
struct FixedString
{
    const char* entry;
};

struct BehaviorGraphExtraData
{
    const void* dispatch;
    uint32_t references;
    FixedString name;
    FixedString graphName;
    BehaviorGraph* graph;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e30f98[];
extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
void NiExtraData_ctor(BehaviorGraphExtraData* data);
void NiExtraData_SetName(BehaviorGraphExtraData* data, const FixedString& name);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_ctor_2(FixedString* name, const char* text);

inline BehaviorGraphExtraData* InitializeGraphData(BehaviorGraphExtraData* data)
{
    NiExtraData_ctor(data);
    data->dispatch = DAT_142e30f98;
    BSFixedString_ctor(&data->graphName);
    return data;
}

BehaviorGraphExtraData* BSBehaviorGraphExtraData_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    BehaviorGraphExtraData* memory = static_cast<BehaviorGraphExtraData*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BehaviorGraphExtraData), 0, false));
    BehaviorGraphExtraData* data = memory ? InitializeGraphData(memory) : 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(data, DAT_1458d4170);
    return data;
}
}   // namespace f4m_141ccb680

// @f4 0x141ccb720
// BSBehaviorGraphExtraData::~BSBehaviorGraphExtraData   bsbehaviorgraphextradata.cpp:31
namespace f4m_141ccb730 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// Stand-in for BSExtraData; its destructor is NiExtraData_dtor.
class ExtraDataBase_FUN_141b96670
{
public:
    virtual ~ExtraDataBase_FUN_141b96670() throw();

    char pad08[0x18 - 8];
};

// src: RTTI (class name)
class BSBehaviorGraphExtraData : public ExtraDataBase_FUN_141b96670
{
public:
    virtual ~BSBehaviorGraphExtraData() throw();

    BSFixedString behaviorGraphName;    // 0x18
};

BSBehaviorGraphExtraData::~BSBehaviorGraphExtraData() throw()
{
}
}   // namespace f4m_141ccb730

// @f4 0x141ccb770
// CreateNS_BSBehaviorGraphExtraData::Create   bsbehaviorgraphextradata.cpp:119
namespace f4m_141ccb780 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBehaviorGraphExtraData_CreateObject();

void CreateNS_BSBehaviorGraphExtraData_Create(void)
{
    BSBehaviorGraphExtraData_CreateObject();
    return;
}
}   // namespace f4m_141ccb780

// @f4 0x141ccb780
// BSBehaviorGraphExtraData::BSBehaviorGraphExtraData   bsbehaviorgraphextradata.h:62
namespace f4m_141ccb790 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void NiExtraData_ctor(Object* apThis);
extern void* DAT_142e30f98[];
void BSFixedString_ctor(void* apThis);

Object* BSBehaviorGraphExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = DAT_142e30f98;
	BSFixedString_ctor(&apThis->k18);
	return apThis;
}
}   // namespace f4m_141ccb790

// @f4 0x141ccb7b0
// BSBehaviorGraphExtraData::`scalar deleting destructor'
namespace f4m_141ccb7c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e30f98[];
void BSFixedString_dtor(void* ptr);
void NiExtraData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSBehaviorGraphExtraData_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e30f98;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 24);
    NiExtraData_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ccb7c0

// @f4 0x141ccb820
// BSBehaviorGraphExtraData::GetRTTI   bsbehaviorgraphextradata.h:39
namespace f4m_141ccb830 {
struct NiRTTI;
extern const NiRTTI BSBehaviorGraphExtraData_ms_RTTI;

class BSBehaviorGraphExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBehaviorGraphExtraData::GetRTTI() const
{
    return &BSBehaviorGraphExtraData_ms_RTTI;
}
}   // namespace f4m_141ccb830

// @f4 0x141ccb830
// BSBehaviorGraphExtraData::KeepForExport   bsbehaviorgraphextradata.h:58
namespace f4m_141ccb840 {
class BSBehaviorGraphExtraData;

bool BSBehaviorGraphExtraData_KeepForExport(const BSBehaviorGraphExtraData*)
{
    return true;
}
}   // namespace f4m_141ccb840

// @f4 0x142af4c00
// `dynamic initializer for 'BSBehaviorGraphExtraData::TagS''   bsbehaviorgraphextradata.cpp:27
namespace f4m_142af4c10 {
class BSFixedString;

extern BSFixedString BSBehaviorGraphExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBGEDFixedString()
{
    BSFixedString_ctor_2(&BSBehaviorGraphExtraData_TagS, "BGED");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4c10

// @f4 0x142af4c30
// `dynamic initializer for 'BSBehaviorGraphExtraData::ms_RTTI''   bsbehaviorgraphextradata.cpp:24
namespace f4m_142af4c40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBehaviorGraphExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBehaviorGraphExtraData type by name.  src: STRING "BSBehaviorGraphExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBehaviorGraphExtraData_ms_RTTI, "BSBehaviorGraphExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af4c40

// @f4 0x142bfe690
// `dynamic atexit destructor for 'BSBehaviorGraphExtraData::TagS''
namespace f4m_142bfe6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBehaviorGraphExtraData_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSBehaviorGraphExtraData_TagS); }
}   // namespace f4m_142bfe6a0
