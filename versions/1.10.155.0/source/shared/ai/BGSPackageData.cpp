#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include "TESForm.h"

// @f4 0x1406a93c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a93d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a93d0

// @f4 0x1406a9410
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a9420 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a9420

// @f4 0x1406a9470
// <lambda_799b7a452b9037e1ea5b8d49699ce11f>::operator()   aiprocess.h:1380
namespace f4m_1406a9480 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_799b7a45_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406a9480

// @f4 0x1406a94a0
// <lambda_83efdad92c986962334bbd2a00477e24>::operator()   aiprocess.h:1395
namespace f4m_1406a94b0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_83efdad9_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406a94b0

// @f4 0x1406a94c0
// BGSPackageDataValidationContext::BGSPackageDataValidationContext   bgspackagedata.cpp:60
namespace f4m_1406a94d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSPackageDataValidationContext_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406a94d0

// @f4 0x1406a94e0
// BGSPackageDataBool::GetDescription   bgspackagedata.cpp:647
namespace f4m_1406a94f0 {
// The string the caller hands in. This only passes it on; nothing here looks inside it.
struct StringBuffer;

// Writes text into target, replacing whatever it held. A length of 0 means the helper takes the
// length from the terminator itself.
extern bool BSStringT_Set(StringBuffer* target, const char* text, unsigned __int64 length);

// A package data value holding a single boolean. The vpointer takes the first eight bytes, so the
// state byte below sits where this function reads it.
struct BGSPackageDataBool {
    virtual bool GetValueAsString(StringBuffer* target);

    unsigned char field_8;  // +0x08: bit 1 is the stored value
};

// Renders the stored value as the game's own "True" / "False" text.
// src: reasoned name
bool BGSPackageDataBool::GetValueAsString(StringBuffer* target)
{
    unsigned char value = field_8 >> 1;

    return BSStringT_Set(target, (value & 1) ? "True" : "False", 0);
}
}   // namespace f4m_1406a94f0

// @f4 0x1406a9510
// BGSPackageDataBool::Copy   bgspackagedata.cpp:653
namespace f4m_1406a9520 {
// src: RTTI (BGSPackageDataBool : IPackageData). Virtual slot 3: copies the boolean (bit 1 of the data word at +8)
// from another package data object when it is also a BGSPackageDataBool.

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void CopyFrom(IPackageData* other);   // slot 3
};

// src: RTTI (BGSPackageDataBool)
class BGSPackageDataBool : public IPackageData
{
public:
    virtual void CopyFrom(IPackageData* other);

    bool GetValue() const { return value; }
    void SetValue(bool newValue) { raw = newValue ? (raw | 2) : (raw & ~(uint64_t)2); }

    union
    {
        uint64_t raw;   // 08
        struct
        {
            uint64_t unk08 : 1;
            uint64_t value : 1;
            uint64_t unk08High : 62;
        };
    };
};

void BGSPackageDataBool::CopyFrom(IPackageData* other)
{
    BGSPackageDataBool* source = dynamic_cast<BGSPackageDataBool*>(other);
    if (source)
        SetValue(source->GetValue());
}
}   // namespace f4m_1406a9520

// @f4 0x1406a9580
// BGSPackageDataBool::Compare   bgspackagedata.cpp:664
namespace f4m_1406a9590 {
class IPackageData {
public:
    virtual bool Compare(const IPackageData* apCompare) const = 0;
};

template <class T>
class BGSNamedPackageData : public T {
protected:
    uint64_t reserved : 1;
    uint64_t value : 1;
    uint64_t name : 62;

public:
    virtual bool Compare(const IPackageData* apCompare) const {
        const BGSNamedPackageData* other = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        // Q14: Keep the named-data result separate from the derived value comparison.
        bool different;
        if (other && other->name == name)
            different = false;
        else
            different = true;
        return different;
    }
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return value != 0; }
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 0x1406a9590
bool BGSPackageDataBool::Compare(const IPackageData* apCompare) const {
    bool different = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    if (!different) {
        const BGSPackageDataBool* other = dynamic_cast<const BGSPackageDataBool*>(apCompare);
        different = !other || other->GetValue() != GetValue();
    }
    return different;
}
}   // namespace f4m_1406a9590

// @f4 0x1406a9630
// BGSPackageDataBool::Load   bgspackagedata.cpp:239
namespace f4m_1406a9640 {
enum CHUNK_ID { CHUNK_CNAM = 0x4d414e43 };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class IPackageData
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Load(TESFile* apFile);     // slot 2
    uint64_t flags;                         // 0x08
    void SetFlag(uint64_t mask, bool on) { uint64_t f = flags; if (on) f |= mask; else f &= ~mask; flags = f; }
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual void Load(TESFile* apFile);
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    // src: PC_PDB_2019 0x1406a9640
    virtual void Load(TESFile* apFile);
};

void BGSPackageDataBool::Load(TESFile* apFile)
{
    BGSNamedPackageData<IPackageData>::Load(apFile);
    if (apFile->GetTESChunk() == CHUNK_CNAM)
    {
        struct DataStruct { bool bValue; };
        DataStruct dataStruct = DataStruct();
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        SetFlag(2, dataStruct.bValue);
    }
}
}   // namespace f4m_1406a9640

// @f4 0x1406a96b0
// BGSPackageDataBool::Validate   bgspackagedata.cpp:676
namespace f4m_1406a96c0 {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool BGSPackageDataBool_Validate();  // vtable slot 5
    virtual void BGSPackageDataBool_InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataBool::BGSPackageDataBool_Validate()
{
    return true;
}
}   // namespace f4m_1406a96c0

// @f4 0x1406a96c0
// BGSPackageDataBool::QType   bgspackagedata.cpp:682
namespace f4m_1406a96d0 {
class BSFixedString;
extern BSFixedString kPackageDataBoolTypeName_f;

class BGSPackageDataBool {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataBool::GetTypeName() const
{
    return kPackageDataBoolTypeName_f;
}
}   // namespace f4m_1406a96d0

// @f4 0x1406a96d0
// BGSPackageDataBool::SaveGame   bgspackagedata.cpp:690
namespace f4m_1406a96e0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const unsigned char* source, unsigned int count, unsigned int elementCount = 1)
    {
        if (count != 1) {
            SaveDataEndian(source, count, 1, elementCount);
            return;
        }
        const unsigned char value = *source;
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadFormBuffer;
class TESFile;
class TESForm;
class BGSPackageDataValidationContext;

class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm* owner);
    virtual void Load(TESFile* file);
    virtual void CopyFrom(IPackageData* source);
    virtual bool Compare(const IPackageData* other) const;
    virtual bool Validate(BGSPackageDataValidationContext& context) const;
    virtual bool InitializeRuntimeData();
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

template <class Base>
class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

// src: PC_PDB_2019 0x1406a96e0
void BGSPackageDataBool::SaveGame(BGSSaveFormBuffer* buffer) const
{
    const bool value = GetValue();
    buffer->SaveData(reinterpret_cast<const unsigned char*>(&value), sizeof(value));
}
}   // namespace f4m_1406a96e0

// @f4 0x1406a9730
// BGSPackageDataBool::LoadGame   bgspackagedata.cpp:698
namespace f4m_1406a9740 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);

struct Obj_1406a9740 {
    uint64_t unk00;
    uint64_t flags;
};

extern "C" void BGSPackageDataBool_LoadGame(Obj_1406a9740* self, void* arg)
{
    uint8_t v = static_cast<uint8_t>((self->flags >> 1) & 1);
    BGSLoadGameBuffer_LoadDataEndian(arg, &v, 1, 1);
    if (v != 0) {
        self->flags |= 2;
    } else {
        self->flags &= 0xFFFFFFFFFFFFFFFDULL;
    }
}
}   // namespace f4m_1406a9740

// @f4 0x1406a9790
// BGSPackageDataBool::InitLoadGame   bgspackagedata.cpp:707
namespace f4m_1406a97a0 {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool BGSPackageDataBool_Validate();  // vtable slot 5
    virtual void BGSPackageDataBool_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataBool::BGSPackageDataBool_InitLoadGame()
{
}
}   // namespace f4m_1406a97a0

// @f4 0x1406a97a0
// BGSPackageDataFloat::GetDescription   bgspackagedata.cpp:589
namespace f4m_1406a97b0 {
// name: vtable BGSPackageDataFloat slot 10, format "%f"

class BSString;

extern const char DAT_142c4c190[];

int FormatBSString(BSString* str, const char* format, ...);

// src: reasoned name (forwards a float field to the string formatter with a fixed format)
int BGSPackageDataFloat_GetDataAsString(void* obj, BSString* str)
{
    float value = *(float*)((char*)obj + 0x10);
    return FormatBSString(str, DAT_142c4c190, (double)value);
}
}   // namespace f4m_1406a97b0

// @f4 0x1406a97d0
// BGSPackageDataFloat::SaveGame   bgspackagedata.cpp:597
namespace f4m_1406a97e0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Container_1406a97e0 {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSPackageDataFloat_SaveGame(void* src, Container_1406a97e0* dst)
{
    uint32_t newSize = dst->size + 4;
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(src) + 0x10);
    if (newSize > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, newSize);
    }
    uint32_t idx = dst->size;
    uint8_t* data = static_cast<uint8_t*>(dst->data);
    *reinterpret_cast<float*>(data + idx) = value;
    dst->size = newSize;
}
}   // namespace f4m_1406a97e0

// @f4 0x1406a9830
// BGSPackageDataFloat::LoadGame   bgspackagedata.cpp:604
namespace f4m_1406a9840 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void BGSPackageDataFloat_LoadGame(void* rcx, void* rdx) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = rdx;

    BGSLoadGameBuffer_LoadDataEndian(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace f4m_1406a9840

// @f4 0x1406a9850
// BGSPackageDataFloat::InitLoadGame   bgspackagedata.cpp:611
namespace f4m_1406a9860 {
// src: RTTI .?AVBGSPackageDataFloat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataFloat {
public:
    virtual void BGSPackageDataFloat_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataFloat::BGSPackageDataFloat_InitLoadGame()
{
}
}   // namespace f4m_1406a9860

// @f4 0x1406a9860
// BGSPackageDataInt::GetDescription   bgspackagedata.cpp:618
namespace f4m_1406a9870 {
class BSString;
int FormatBSString(BSString* out, const char* format, ...); // src: the import's mangled name

extern const char DAT_142c4c18c[]; // the format

// Reasoned: formats the value at 0x10 into a string.
struct FUN_1406a9870_Object
{
    int BGSPackageDataInt_GetDescription(BSString* out) const;

    uint8_t  unk00[0x10];
    uint32_t value; // 0x10
};

int FUN_1406a9870_Object::BGSPackageDataInt_GetDescription(BSString* out) const
{
    return FormatBSString(out, DAT_142c4c18c, value);
}
}   // namespace f4m_1406a9870

// @f4 0x1406a9880
// BGSPackageDataInt::SaveGame   bgspackagedata.cpp:626
namespace f4m_1406a9890 {
struct ByteBuffer_1406a9890 {
    void* vtable;        
    char* data;          
    uint32_t size;       
    uint32_t position;   
};

struct ValueSource_1406a9890 {
    uint8_t unk00[0x10];
    uint32_t value;      
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer_1406a9890* buffer, uint32_t newSize);

void BGSPackageDataInt_SaveGame(ValueSource_1406a9890* source, ByteBuffer_1406a9890* buffer)
{
    uint32_t value = source->value;
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace f4m_1406a9890

// @f4 0x1406a98d0
// BGSPackageDataInt::LoadGame   bgspackagedata.cpp:633
namespace f4m_1406a98e0 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void BGSPackageDataInt_LoadGame(void* rcx, void* rdx) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = rdx;

    BGSLoadGameBuffer_LoadDataEndian(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace f4m_1406a98e0

// @f4 0x1406a98f0
// BGSPackageDataInt::InitLoadGame   bgspackagedata.cpp:640
namespace f4m_1406a9900 {
// src: RTTI .?AVBGSPackageDataInt@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataInt {
public:
    virtual void BGSPackageDataInt_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataInt::BGSPackageDataInt_InitLoadGame()
{
}
}   // namespace f4m_1406a9900

// @f4 0x1406a9900
// BGSPackageDataRefOLD::InitItem   bgspackagedata.cpp:161
namespace f4m_1406a9910 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out, void* obj);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_1406a9910 {
    uint8_t unk00[0x10];
    uint32_t field10;
};

extern "C" void BGSPackageDataRefOLD_InitItem(Cls_1406a9910* self)
{
    void* obj = TESForm_GetFormByNumericID(self->field10);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void* (__fastcall *Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtable[0x198 / 8])(obj);
        if (result != nullptr) {
            if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x28) & 0x3FF) != 0) {
                uint32_t out;
                BSPointerHandleManagerInterface_CreateHandle(&out, result);
                self->field10 = out;
                return;
            }
        }
    }
    self->field10 = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1406a9910

// @f4 0x1406a9a20
// BGSPackageDataRefOLD::GetRefOrContainer   bgspackagedata.cpp:78
namespace f4m_1406a9a30 {
// BGSPackageDataRefOLD_GetRefOrContainer: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406a9a30 {
    Handle_1406a9a30(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406a9a30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406a9a30 BGSPackageDataRefOLD_GetRefOrContainer();
};

Handle_1406a9a30 Object_1406a9a30::BGSPackageDataRefOLD_GetRefOrContainer()
{
    return Handle_1406a9a30(handle);
}
}   // namespace f4m_1406a9a30

// @f4 0x1406a9a30
// BGSPackageDataRefOLD::GetObjectA   bgspackagedata.cpp:83
namespace f4m_1406a9a40 {
struct Tag {};
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xbf];
    void* me0; // +0xe0
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    int m8; // +0x8
};

void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

void* BGSPackageDataRefOLD_GetObjectA(Object* apArg1, Tag)
{
    int handleIndex = (&apArg1->m18)[0];
    Object2* spRef;
    spRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handleIndex, &spRef);
    void* object = 0;
    if (spRef != 0)
    {
        Object3* sub = (Object3*)&spRef->m20;
        void* value = (&spRef->me0)[0];
        long previous = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((previous - 1) & 0x3ff) == 0)
        {
            sub->vf0();
        }
        object = value;
    }
    return object;
}
}   // namespace f4m_1406a9a40

// @f4 0x1406a9aa0
// BGSPackageDataRefOLD::GetAcquireType   bgspackagedata.cpp:94
namespace f4m_1406a9ab0 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::BGSPackageDataRefOLD_GetAcquireType()
{
    return 1;
}
}   // namespace f4m_1406a9ab0

// @f4 0x1406a9b20
// BGSPackageDataRefOLD::GetHasFurtherTargets   bgspackagedata.cpp:105
namespace f4m_1406a9b30 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRefOLD::BGSPackageDataRefOLD_GetHasFurtherTargets()
{
    return false;
}
}   // namespace f4m_1406a9b30

// @f4 0x1406a9b30
// BGSPackageDataRefOLD::AdvanceToNextTarget   bgspackagedata.cpp:110
namespace f4m_1406a9b40 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Does nothing in this class.
void BGSPackageDataRefOLD::BGSPackageDataRefOLD_AdvanceToNextTarget()
{
}
}   // namespace f4m_1406a9b40

// @f4 0x1406a9b40
// BGSPackageDataRefOLD::GetCount   bgspackagedata.cpp:117
namespace f4m_1406a9b50 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::BGSPackageDataRefOLD_GetCount()
{
    return 1;
}
}   // namespace f4m_1406a9b50

// @f4 0x1406a9b50
// BGSPackageDataRefOLD::GetDescription   bgspackagedata.cpp:565
namespace f4m_1406a9b60 {
class BSString;
class HandleManager;
class TESObjectREFR;

template <class T, int N> class DynamicMemoryManagementPol {};

template <class T, int N, template <class, int> class P> class BSStringT {
public:
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
	bool Set(const char* src, unsigned long long len);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSStringDyn;

int FormatBSString(BSString* buf, const char* fmt, ...);

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
	unsigned int handle;
};

template <class T, class U> class BSPointerHandle : public U {};

template <class T> class NiPointer {
public:
	T* p;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();
	long refCount;
	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESForm {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual void Slot22();
	virtual void Slot23();
	virtual void Slot24();
	virtual void Slot25();
	virtual void Slot26();
	virtual void Slot27();
	virtual void Slot28();
	virtual void Slot29();
	virtual void Slot30();
	virtual void Slot31();
	virtual void Slot32();
	virtual void Slot33();
	virtual void Slot34();
	virtual void Slot35();
	virtual void Slot36();
	virtual void Slot37();
	virtual void Slot38();
	virtual void Slot39();
	virtual void Slot40();
	virtual void Slot41();
	virtual void Slot42();
	virtual void Slot43();
	virtual void Slot44();
	virtual void Slot45();
	virtual void Slot46();
	virtual void Slot47();
	virtual void Slot48();
	virtual void Slot49();
	virtual void Slot50();
	virtual void Slot51();
	virtual void Slot52();
	virtual void Slot53();
	virtual void Slot54();
	virtual void Slot55();
	virtual void Slot56();
	virtual void Slot57();
	virtual const char* GetName() const;
	unsigned long long reserved8;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned long long reserved18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
	char reserved30[0x88];
	TESForm* pExtra;
};

class BGSPackageDataRefOLD {
public:
	unsigned long long reserved8;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void GetDescription(BSStringDyn& arBuf, TESForm*) const;
};

// src: PC_PDB_2019 0x1406a9b60
void BGSPackageDataRefOLD::GetDescription(BSStringDyn& arBuf, TESForm*) const
{
	NiPointer<TESObjectREFR> spref;
	spref.p = 0;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href(handle);
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
	TESObjectREFR* ref = spref.p;
	if (ref) {
		TESForm* extra = ref->pExtra;
		if (extra) {
			unsigned int refID = ref->iFormID;
			unsigned int extraID = extra->iFormID;
			const char* extraName = extra->GetName();
			FormatBSString((BSString*)&arBuf, "%s (%08X) in %s (%08X)", ref->GetName(), refID, extraName, extraID);
		} else {
			unsigned int refID = ref->iFormID;
			FormatBSString((BSString*)&arBuf, "%s (%08X)", ref->GetName(), refID);
		}
		ref->DecRef();
	} else {
		arBuf.Set("(none)", 0);
	}
}
}   // namespace f4m_1406a9b60

// @f4 0x1406a9c60
// BGSPackageDataRefOLD::InternalLoad   bgspackagedata.cpp:136
namespace f4m_1406a9c70 {
enum CHUNK_ID { kCNAM = 'MANC' };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* data, unsigned int size);
    bool NextChunk();
};

class BGSPackageDataRefOLD
{
    virtual void InternalLoad(TESFile* file);

    char precedingFormID[0x18 - sizeof(void*)];
    uint32_t formID;
};

// src: PC_PDB_2019 0x1406a9c70
void BGSPackageDataRefOLD::InternalLoad(TESFile* file)
{
    if (file->GetTESChunk() == kCNAM) {
        uint32_t referenceID;
        memset(&referenceID, 0, sizeof(referenceID));
        file->GetChunkData(&referenceID, sizeof(referenceID));
        file->NextChunk();
        formID = referenceID;
    }
}
}   // namespace f4m_1406a9c70

// @f4 0x1406a9cc0
// BGSPackageDataLocation::GetDescription   bgspackagedata.cpp:714
namespace f4m_1406a9cd0 {
struct Part;
void PackageLocation_GetDescription(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataLocation_GetDescription();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataLocation_GetDescription()
{
    if (part)
        PackageLocation_GetDescription(part);
}
}   // namespace f4m_1406a9cd0

// @f4 0x1406a9ce0
// BGSPackageDataLocation::AllocateLocation   bgspackagedata.cpp:298
namespace f4m_1406a9cf0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void* Get() = 0;  // vtable +0x8
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* BGSPackageDataLocation_AllocateLocation();
};

// The part's value, or null when there is no part.
void* Owner::BGSPackageDataLocation_AllocateLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406a9cf0

// @f4 0x1406a9d00
// BGSPackageDataLocation::GetAsPackageLocation   bgspackagedata.cpp:304
namespace f4m_1406a9d10 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* BGSPackageDataLocation_GetAsPackageLocation();
};

// The part's value, or null when there is no part.
void* Owner::BGSPackageDataLocation_GetAsPackageLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406a9d10

// @f4 0x1406a9d20
// BGSPackageDataLocation::IsRefAtLocation   bgspackagedata.cpp:311
namespace f4m_1406a9d30 {
class Inner_1406a9d30
{
public:
    virtual bool Slot0(void* a, void* b);
    virtual bool Slot1(void* a, void* b);
    virtual bool Slot2(void* a, void* b);
    virtual bool Slot3(void* a, void* b);
};

class Provider_1406a9d30
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual Inner_1406a9d30* GetInner();
};

class Owner_1406a9d30
{
public:
    char pad[0x18];
    Provider_1406a9d30* provider; // 0x18
    bool BGSPackageDataLocation_IsRefAtLocation(void* a, void* b);
};

bool Owner_1406a9d30::BGSPackageDataLocation_IsRefAtLocation(void* a, void* b)
{
    bool result = false;
    if (provider)
    {
        Inner_1406a9d30* inner = provider->GetInner();
        if (inner)
            result = inner->Slot3(a, b);
    }
    return result;
}
}   // namespace f4m_1406a9d30

// @f4 0x1406a9e20
// BGSPackageDataLocation::QIsCurrLoc   bgspackagedata.cpp:343
namespace f4m_1406a9e30 {
extern "C" {
    uint32_t PackageLocation_GetLocType(void* param);
}

struct FUN_1406a9e30_Param {
    uint8_t unk00[0x10];
    void* target;
};

bool BGSPackageDataLocation_QIsCurrLoc(FUN_1406a9e30_Param* self) {
    uint32_t result = PackageLocation_GetLocType(self->target);
    return (result == 2);
}
}   // namespace f4m_1406a9e30

// @f4 0x1406a9e40
// BGSPackageDataLocation::SaveGame   bgspackagedata.cpp:723
namespace f4m_1406a9e50 {
// BGSPackageDataLocation_SaveGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406a9e50 {
    uint64_t unk00;  // 00

    void PackageLocation_SaveGame();
};

struct Object_1406a9e50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406a9e50* inner;  // 10

    void BGSPackageDataLocation_SaveGame();
};

void Object_1406a9e50::BGSPackageDataLocation_SaveGame()
{
    inner->PackageLocation_SaveGame();
}
}   // namespace f4m_1406a9e50

// @f4 0x1406a9e50
// BGSPackageDataLocation::LoadGame   bgspackagedata.cpp:730
namespace f4m_1406a9e60 {
// BGSPackageDataLocation_LoadGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406a9e60 {
    uint64_t unk00;  // 00

    void PackageLocation_LoadGame();
};

struct Object_1406a9e60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406a9e60* inner;  // 10

    void BGSPackageDataLocation_LoadGame();
};

void Object_1406a9e60::BGSPackageDataLocation_LoadGame()
{
    inner->PackageLocation_LoadGame();
}
}   // namespace f4m_1406a9e60

// @f4 0x1406a9e60
// BGSPackageDataLocation::InitLoadGame   bgspackagedata.cpp:737
namespace f4m_1406a9e70 {
// src: RTTI .?AVBGSPackageDataLocation@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocation {
public:
    virtual void BGSPackageDataLocation_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocation::BGSPackageDataLocation_InitLoadGame()
{
}
}   // namespace f4m_1406a9e70

// @f4 0x1406a9e70
// BGSPackageDataLocation::InternalLoad   bgspackagedata.cpp:272
namespace f4m_1406a9e80 {
enum CHUNK_ID { CHUNK_PLDT = 0x54444c50 };
struct PACK_LOC_FILE { uint64_t a; uint64_t b; };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class PackageLocation
{
public:
    explicit PackageLocation(PACK_LOC_FILE* apData);
    virtual ~PackageLocation();

    PackageLocation& operator=(const PackageLocation& o)
    {
        type = o.type;
        radius = o.radius;
        unk10 = o.unk10;
        u.pData = o.u.pData;
        u.handle = o.u.handle;
        u.value = o.u.value;
        u.pData2 = o.u.pData2;
        u.pData3 = o.u.pData3;
        u.handle2 = o.u.handle2;
        u.value2 = o.u.value2;
        u.index = o.u.index;
        return *this;
    }

    uint8_t type;     // 08
    uint32_t radius;  // 0C
    uint32_t unk10;   // 10
    union {
        void* pData;
        uint32_t handle;
        uint32_t value;
        void* pData2;
        void* pData3;
        uint32_t handle2;
        uint32_t value2;
        uint8_t index;
    } u;              // 18
};

class IPackageDataAIWorldLocationHandle { };

class BGSPackageDataLocation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void InternalLoad(TESFile* apFile);
    uint8_t pad[0x10];
    PackageLocation* pData;  // 0x18
};

// src: PC_PDB_2019 0x1406a9e80
void BGSPackageDataLocation::InternalLoad(TESFile* apFile)
{
    if (apFile->GetTESChunk() == CHUNK_PLDT) {
        PACK_LOC_FILE PLData = { 0, 0 };
        apFile->GetChunkData(&PLData, 16);
        apFile->NextChunk();
        *pData = PackageLocation(&PLData);
    }
}
}   // namespace f4m_1406a9e80

// @f4 0x1406a9f70
// BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper   bgspackagedata.cpp:359
namespace f4m_1406a9f80 {
struct Object;

struct Object
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
};

extern void* DAT_142ceeab8[];
extern void* DAT_142ceeae8[];

Object* BGSPackageDataLocationWrapper_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142ceeab8;
	apThis->pVtable8 = DAT_142ceeae8;
	return apThis;
}
}   // namespace f4m_1406a9f80

// @f4 0x1406a9fa0
// BGSPackageDataLocationWrapper::~BGSPackageDataLocationWrapper   bgspackagedata.cpp:363
namespace f4m_1406a9fb0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t DAT_142cee048[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142ceeab8[];
extern uint8_t DAT_142ceeae8[];
uint64_t BSTSingletonImplicit_QInstance();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);

void BGSPackageDataLocationWrapper_dtor(uint64_t *argument1)

{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  value1 = (int64_t *)argument1[2];
  *argument1 = (uint64_t)DAT_142ceeab8;
  argument1[1] = (uint64_t)DAT_142ceeae8;
  if (value1 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));
    value3 = BSTSingletonImplicit_QInstance();
    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));
    if (value4 != (int64_t *)0x0) {
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));
    }
  }
  argument1[1] = (uint64_t)DAT_142cee048;
  *argument1 = (uint64_t)DAT_142cee0b8;
  return;
}
}   // namespace f4m_1406a9fb0

// @f4 0x1406aa030
// BGSPackageDataLocationWrapper::InitItem   bgspackagedata.cpp:368
namespace f4m_1406aa040 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_InitItem()
{
}
}   // namespace f4m_1406aa040

// @f4 0x1406aa040
// BGSPackageDataLocationWrapper::Load   bgspackagedata.cpp:376
namespace f4m_1406aa050 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_Load()
{
}
}   // namespace f4m_1406aa050

// @f4 0x1406aa050
// BGSPackageDataLocationWrapper::Copy   bgspackagedata.cpp:380
namespace f4m_1406aa060 {
// Forward declarations for callee functions
extern "C" void* BSTSingletonImplicit_QInstance();  // BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance
extern "C" void* __fastcall BSTFactoryManager_GetFactory(void* manager, void* type_name);  // BSTFactoryManager::GetFactory

// IPackageData: base interface
struct IPackageData
{
    void** vtable;
};

// IAIWorldLocation: interface for AI world locations
struct IAIWorldLocation
{
    void** vtable;
};

// IBSTCreator: factory interface
struct IBSTCreator
{
    void** vtable;
};

// BGSPackageDataLocationWrapper: wraps an IAIWorldLocation pointer
struct BGSPackageDataLocationWrapper
{
    void** vtable;
    IAIWorldLocation* pLocation;  // src: PDB 1.10.155
};

// BGSPackageDataLocationWrapper::Copy  // src: PDB 1.10.155
void __fastcall BGSPackageDataLocationWrapper_Copy(BGSPackageDataLocationWrapper* thisPtr, const IPackageData* apSource)
{
    void** vtblThis = thisPtr->vtable;
    void* qTypeThis = ((void*(__fastcall*)(BGSPackageDataLocationWrapper*))vtblThis[11])(thisPtr);

    void** vtblSource = apSource->vtable;
    void* qTypeSource = ((void*(__fastcall*)(const IPackageData*))vtblSource[11])(apSource);

    if (*(void**)qTypeSource == *(void**)qTypeThis)
    {
        IAIWorldLocation* pLocation = thisPtr->pLocation;

        if (pLocation != nullptr)
        {
            void** vtblLoc = pLocation->vtable;
            void* typeName = ((void*(__fastcall*)(IAIWorldLocation*))vtblLoc[23])(pLocation);
            void* manager = BSTSingletonImplicit_QInstance();
            void* factory = BSTFactoryManager_GetFactory(manager, typeName);

            if (factory != nullptr)
            {
                IBSTCreator* creator = (IBSTCreator*)factory;
                ((void(__fastcall*)(IBSTCreator*, IAIWorldLocation*))creator->vtable[2])(creator, pLocation);
            }
        }

        IAIWorldLocation* sourceLocation = ((const BGSPackageDataLocationWrapper*)apSource)->pLocation;
        thisPtr->pLocation = ((IAIWorldLocation*(__fastcall*)(IAIWorldLocation*))sourceLocation->vtable[1])(sourceLocation);
    }
}
}   // namespace f4m_1406aa060

// @f4 0x1406aa0f0
// BGSPackageDataLocationWrapper::Compare   bgspackagedata.cpp:393
namespace f4m_1406aa100 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_Compare()
{
    return true;
}
}   // namespace f4m_1406aa100

// @f4 0x1406aa100
// BGSPackageDataLocationWrapper::Validate   bgspackagedata.cpp:399
namespace f4m_1406aa110 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_Validate()
{
    return true;
}
}   // namespace f4m_1406aa110

// @f4 0x1406aa110
// BGSPackageDataLocationWrapper::RemapInterruptData   bgspackagedata.cpp:406
namespace f4m_1406aa120 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_RemapInterruptData()
{
}
}   // namespace f4m_1406aa120

// @f4 0x1406aa120
// BGSPackageDataLocationWrapper::SaveGame   bgspackagedata.cpp:410
namespace f4m_1406aa130 {
class PinnedArrayAllocator;
void BGSAIWorldLocation_SaveLocation(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BGSPackageDataLocationWrapper_SaveGame();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BGSPackageDataLocationWrapper_SaveGame()
{
    BGSAIWorldLocation_SaveLocation(allocator);
}
}   // namespace f4m_1406aa130

// @f4 0x1406aa130
// BGSPackageDataLocationWrapper::LoadGame   bgspackagedata.cpp:416
namespace f4m_1406aa140 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

unsigned __int64 BGSAIWorldLocation_LoadLocation(unsigned __int64);

void BGSPackageDataLocationWrapper_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BGSAIWorldLocation_LoadLocation(auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u8 = v0;
}
}   // namespace f4m_1406aa140

// @f4 0x1406aa160
// BGSPackageDataLocationWrapper::InitLoadGame   bgspackagedata.cpp:422
namespace f4m_1406aa170 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_InitLoadGame()
{
}
}   // namespace f4m_1406aa170

// @f4 0x1406aa170
// BGSPackageDataLocationWrapper::GetDescription   bgspackagedata.cpp:441
namespace f4m_1406aa180 {
extern "C" int BSStringT_SPrintF(void* bsString, const char* format, ...);
extern "C" const char* BSFixedString_QString(void* self);
extern "C" const char DAT_142ceec70[];

struct Obj_1406aa180 {
    uint64_t unk00;
    void* inner;
};

extern "C" int BGSPackageDataLocationWrapper_GetDescription(Obj_1406aa180* self, void* bsString)
{
    void* inner = self->inner;
    void** vtbl = *reinterpret_cast<void***>(inner);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xB8 / 8])(inner);
    const char* resolved = BSFixedString_QString(const_cast<char*>(name));
    return BSStringT_SPrintF(bsString, DAT_142ceec70, resolved);
}
}   // namespace f4m_1406aa180

// @f4 0x1406aa1b0
// BGSPackageDataLocationWrapper::QType   bgspackagedata.cpp:447
namespace f4m_1406aa1c0 {
class BSFixedString;
extern BSFixedString kPackageDataLocationWrapperTypeName_f;

class BGSPackageDataLocationWrapper {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataLocationWrapper::GetTypeName() const
{
    return kPackageDataLocationWrapperTypeName_f;
}
}   // namespace f4m_1406aa1c0

// @f4 0x1406aa1c0
// BGSPackageDataLocationWrapper::AllocateLocation   bgspackagedata.cpp:456
namespace f4m_1406aa1d0 {
// BGSPackageDataLocationWrapper_AllocateLocation: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1406aa1d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1406aa1d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406aa1d0* inner;  // 10

    void BGSPackageDataLocationWrapper_AllocateLocation();
};

void Object_1406aa1d0::BGSPackageDataLocationWrapper_AllocateLocation()
{
    inner->Unk01();
}
}   // namespace f4m_1406aa1d0

// @f4 0x1406aa1e0
// BGSPackageDataLocationWrapper::GetAsPackageLocation   bgspackagedata.cpp:474
namespace f4m_1406aa1f0 {
class BGSPackageDataLocationWrapper;

int BGSPackageDataLocationWrapper_GetAsPackageLocation(const BGSPackageDataLocationWrapper*)
{
    return 0;
}
}   // namespace f4m_1406aa1f0

// @f4 0x1406aa1f0
// BGSPackageDataLocationWrapper::IsRefAtLocation   bgspackagedata.cpp:462
namespace f4m_1406aa200 {
class FUN_1406aa200_Handler
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual bool Handle(void* value); // 0x28
};

// Reasoned: asks the handler at 0x10 (false without one; the first argument is not used).
struct FUN_1406aa200_Owner
{
    bool BGSPackageDataLocationWrapper_IsRefAtLocation(void* unused, void* value);

    uint8_t                 unk00[0x10];
    FUN_1406aa200_Handler* handler; // 0x10
};

bool FUN_1406aa200_Owner::BGSPackageDataLocationWrapper_IsRefAtLocation(void* unused, void* value)
{
    if (handler)
        return handler->Handle(value);
    return false;
}
}   // namespace f4m_1406aa200

// @f4 0x1406aa210
// BGSPackageDataLocationWrapper::QTypeS   bgspackagedata.cpp:480
namespace f4m_1406aa220 {
extern void* kPackageDataLocationWrapperTypeName_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fd8.
void* BGSPackageDataLocationWrapper_QTypeS()
{
    return &kPackageDataLocationWrapperTypeName_f;
}
}   // namespace f4m_1406aa220

// @f4 0x1406aa220
// BGSPackageDataTargetSelector::GetDescription   bgspackagedata.cpp:744
namespace f4m_1406aa230 {
void PackageTarget_GetDescription(void* selector);

// src: RTTI (BGSPackageDataTargetSelector, virtual slot 10)
class BGSPackageDataTargetSelector
{
public:
    char pad00[0x10];
    void* selector;   // 0x10

    void BGSPackageDataTargetSelector_GetDescription();
};

// Forwards to PackageTarget_GetDescription for the selector, when there is one.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_GetDescription()
{
    if (selector)
        PackageTarget_GetDescription(selector);
}
}   // namespace f4m_1406aa230

// @f4 0x1406aa240
// BGSPackageDataTargetSelector::SaveGame   bgspackagedata.cpp:753
namespace f4m_1406aa250 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void BGSPackageDataTargetSelector_SaveGame();  // vtable slot 7
    virtual void BGSPackageDataTargetSelector_LoadGame();  // vtable slot 8
    virtual void BGSPackageDataTargetSelector_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_SaveGame()
{
}
}   // namespace f4m_1406aa250

// @f4 0x1406aa250
// BGSPackageDataTargetSelector::LoadGame   bgspackagedata.cpp:760
namespace f4m_1406aa260 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void BGSPackageDataTargetSelector_SaveGame();  // vtable slot 7
    virtual void BGSPackageDataTargetSelector_LoadGame();  // vtable slot 8
    virtual void BGSPackageDataTargetSelector_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_LoadGame()
{
}
}   // namespace f4m_1406aa260

// @f4 0x1406aa260
// BGSPackageDataTargetSelector::InitLoadGame   bgspackagedata.cpp:767
namespace f4m_1406aa270 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void BGSPackageDataTargetSelector_SaveGame();  // vtable slot 7
    virtual void BGSPackageDataTargetSelector_LoadGame();  // vtable slot 8
    virtual void BGSPackageDataTargetSelector_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_InitLoadGame()
{
}
}   // namespace f4m_1406aa270

// @f4 0x1406aa270
// BGSPackageDataTargetSelector::InternalLoad   bgspackagedata.cpp:496
namespace f4m_1406aa280 {
class TESFile;

struct PACK_TARG_FILE_ALT
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
};

struct PACK_TARG_FILE
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiField0C;
};

struct PackageTarget
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
};

extern "C" uint32_t TESFile_GetTESChunk(TESFile* apFile);
extern "C" bool TESFile_NextChunk(TESFile* apFile);
extern "C" bool TESFile_GetChunkData(TESFile* apFile, void* apData, uint32_t auiSize);
extern "C" PackageTarget* PackageTarget_ctor(PackageTarget* apTarget, PACK_TARG_FILE* apData);
extern "C" PackageTarget* PackageTarget_ctor_2(PackageTarget* apTarget, PACK_TARG_FILE_ALT* apData);
extern "C" void PackageTarget_dtor(PackageTarget* apTarget);

class BGSPackageDataTargetSelector
{
public:
    virtual void InternalLoad(TESFile* apFile);

    void* pReserved08;
    PackageTarget* pTarget;
};

// src: PC_PDB_2019 0x1406aa280
void BGSPackageDataTargetSelector::InternalLoad(TESFile* apFile)
{
    uint32_t eChunk = TESFile_GetTESChunk(apFile);
    if (eChunk == 0x41445450)
    {
        PACK_TARG_FILE_ALT kData;
        memset(&kData, 0, sizeof(kData));
        TESFile_GetChunkData(apFile, &kData, sizeof(kData));
        TESFile_NextChunk(apFile);
        PackageTarget kTemp;
        *pTarget = *PackageTarget_ctor_2(&kTemp, &kData);
        PackageTarget_dtor(&kTemp);
    }
    else if (eChunk == 0x54445450)
    {
        PACK_TARG_FILE kData;
        memset(&kData, 0, sizeof(kData));
        TESFile_GetChunkData(apFile, &kData, sizeof(kData));
        TESFile_NextChunk(apFile);
        PackageTarget kTemp;
        *pTarget = *PackageTarget_ctor(&kTemp, &kData);
        PackageTarget_dtor(&kTemp);
    }
}
}   // namespace f4m_1406aa280

// @f4 0x1406aa340
// UnitTestBGSPackageDataFactory   bgspackagedata.cpp:544
namespace f4m_1406aa350 {
struct ValueInterface {
  void *methods;
};
struct ReferenceBase {
  void *methods;
};
struct ReferenceValue : ReferenceBase, ValueInterface {};
struct Factory {
  virtual void destroy() = 0;
  virtual ValueInterface *getValue() = 0;
};
struct Binding {
  const char *key;
  Factory *factory;
  Binding *next;
};
extern void BSCRC32_GenerateCRC(unsigned *, const char *, unsigned);
struct Registry {
  void *allocator;
  unsigned state, capacity, freeCount, nextFree;
  Binding *sentinel;
  Binding localBuckets[256];
  Binding *entries;
  Binding *find(const char *const &key) {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    if (entries) {
      Binding *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry || entry == sentinel)
            return 0;
        }
        return entry;
      }
    }
    return 0;
  }
  bool locate(const char *const &key, Binding *&result) {
    result = find(key);
    return result != 0;
  }
  void lookup(const char *const &key, ValueInterface *&result) {
    Binding *entry = 0;
    locate(key, entry);
    if (entry && entry->factory)
      result = entry->factory->getValue();
  }
};
extern Registry *BSTSingletonImplicit_QInstance_2();
extern const char *kPackageDataRefTypeName_f, *kPackageDataIntTypeName_f, *kPackageDataFloatTypeName_f,
    *kPackageDataBoolTypeName_f;
struct ValueList {
  void *state[4];
  void BGSPackageDataList_ctor();
  void BGSPackageDataList_dtor();
  void BGSPackageDataList_Add(void *, unsigned char);
  void BGSPackageDataList_DeleteData();
};
void UnitTestBGSPackageDataFactory() {
  ValueList list;
  list.BGSPackageDataList_ctor();
  ValueInterface *value = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataRefTypeName_f, value);
  ReferenceValue *reference = static_cast<ReferenceValue *>(value);
  list.BGSPackageDataList_Add(static_cast<ValueInterface *>(reference), 255);
  ValueInterface *integer = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataIntTypeName_f, integer);
  list.BGSPackageDataList_Add(integer, 255);
  ValueInterface *number = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataFloatTypeName_f, number);
  list.BGSPackageDataList_Add(number, 255);
  ValueInterface *boolean = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataBoolTypeName_f, boolean);
  list.BGSPackageDataList_Add(boolean, 255);
  list.BGSPackageDataList_DeleteData();
  list.BGSPackageDataList_dtor();
}
}   // namespace f4m_1406aa350

// @f4 0x1406aa5f0
// <lambda_ab0418bf8f018c0182175bd83ff90201>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406aa600 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ab0418bf_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406aa600

// @f4 0x1406aa670
// <lambda_7d4d007a422633b5a2e72a841c213770>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406aa680 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7d4d007a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406aa680

// @f4 0x1406aa720
// <lambda_d1926287e9bff77933e08bbbd2c0a97b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406aa730 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_d1926287_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406aa730

// @f4 0x1406aa770
// <lambda_d1926287e9bff77933e08bbbd2c0a97b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406aa780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1926287(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406aa780

// @f4 0x1406aa7f0
// <lambda_3afa466a32cbc75092a3ae7ac4f553b5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406aa800 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3afa466a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406aa800

// @f4 0x1406aa810
// <lambda_3afa466a32cbc75092a3ae7ac4f553b5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406aa820 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3afa466a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406aa820

// @f4 0x1406aa8a0
// <lambda_e0539b55c3d6584b3251c2792a926a48>::operator()   aiprocess.h:1441
namespace f4m_1406aa8b0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406aa8b0 {
    TESForm* form;
};

struct FormTypeCollector1406aa8b0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1406aa8b0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406aa8b0(FormTypeCollector1406aa8b0* collector, const FormEntry1406aa8b0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406aa8b0

// @f4 0x1406aa8e0
// <lambda_8502e2d737769d46a8bf1f97ec27612d>::operator()   aiprocess.h:1453
namespace f4m_1406aa8f0 {
void BSTArray_Add_2(void* object);

struct Holder_1406aa8f0
{
    void* object; // 0x00
};

struct Visitor_1406aa8f0
{
    uint32_t lambda_8502e2d7_op_call();

    Holder_1406aa8f0* holder; // 0x00
};

// Processes the held object; always asks to continue.
uint32_t Visitor_1406aa8f0::lambda_8502e2d7_op_call()
{
    BSTArray_Add_2(holder->object);
    return 1;
}
}   // namespace f4m_1406aa8f0

// @f4 0x1406aa920
// <lambda_79b180f17d8742dfe820df36091aa169>::operator()   aiprocess.h:1441
namespace f4m_1406aa930 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_79b180f1_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406aa930

// @f4 0x1406aa980
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:438
namespace f4m_1406aa990 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406aa990
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406aa990* m_next;     // 10

	ScatterEntry_1406aa990(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406aa990* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1406aa990* a_entry, ScatterEntry_1406aa990* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406aa990
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406aa990* m_eolPtr;   // 10

	ScatterEntry_1406aa990* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1406aa990* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406aa990* Find(ScatterEntry_1406aa990* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406aa990* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1406aa990* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406aa990::BSTScatterTableKernel_SetAt(ScatterEntry_1406aa990* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406aa990* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406aa990(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406aa990* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406aa990* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406aa990* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406aa990* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406aa990), entry, sizeof(ScatterEntry_1406aa990));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406aa990

// @f4 0x1406aaaf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:1058
namespace f4m_1406aab00 {
// BSTScatterTableBase_SetAtImpl: inserts a string key and its value into a scatter table that keeps its entries in a fixed block
// inside the table, growing the table until the insertion succeeds. The key is hashed by its string pointer.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const BSFixedString& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.pData, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator (field names after CommonLibF4); a private stand-in until
// include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        BSFixedString key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const BSFixedString& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl(const BSFixedString& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0x1818];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl(const BSFixedString& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_1406aab00

// @f4 0x1406aab90
// AutoRegisterCreator<BGSPackageDataBool,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataBool,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >   bstcreatefactory.h:124
namespace f4m_1406aaba0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceeeb0;
// vtable of AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceeed0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataBool(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceeeb0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142ceeed0;
    return creator;
}
}   // namespace f4m_1406aaba0

// @f4 0x1406aabe0
// AutoRegisterCreator<BGSPackageDataFloat,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataFloat,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >   bstcreatefactory.h:124
namespace f4m_1406aabf0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceedf0;
// vtable of AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee10;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataFloat(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceedf0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142ceee10;
    return creator;
}
}   // namespace f4m_1406aabf0

// @f4 0x1406aac30
// AutoRegisterCreator<BGSPackageDataInt,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataInt,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >   bstcreatefactory.h:124
namespace f4m_1406aac40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee50;
// vtable of AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee70;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataInt(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceee50;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142ceee70;
    return creator;
}
}   // namespace f4m_1406aac40

// @f4 0x1406aac80
// AutoRegisterCreator<BGSPackageDataLocation,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataLocation,BSTCreateFactoryManager<BSFixedString,IPackageData,256>   bstcreatefactory.h:124
namespace f4m_1406aac90 {
struct FixedString;
struct Creator
{
    const void* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

extern const void* DAT_142ceecd0;
extern const void* DAT_142ceecf0;
FactoryManager* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(CreatorTable* table, const FixedString* name, Creator* const* creator);

Creator* AutoRegisterCreator_ctor(Creator* creator, const FixedString* name)
{
    creator->dispatch = &DAT_142ceecd0;
    Creator* registration = creator;
    FactoryManager* manager = BSTSingletonImplicit_QInstance_2();
    BSTScatterTableBase_SetAtImpl_2(manager->Table(), name, &registration);
    creator->dispatch = &DAT_142ceecf0;
    return creator;
}
}   // namespace f4m_1406aac90

// @f4 0x1406aacd0
// AutoRegisterCreator<BGSPackageDataLocationWrapper,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataLocationWrapper,BSTCreateFactoryManager<BSFixedString,IPa   bstcreatefactory.h:124
namespace f4m_1406aace0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceef10;
// vtable of AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceef30;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataLocationWrapper(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceef10;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142ceef30;
    return creator;
}
}   // namespace f4m_1406aace0

// @f4 0x1406aad20
// AutoRegisterCreator<BGSPackageDataRefOLD,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataRefOLD,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >   bstcreatefactory.h:124
namespace f4m_1406aad30 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed90;
// vtable of AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceedb0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataRefOLD(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed90;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142ceedb0;
    return creator;
}
}   // namespace f4m_1406aad30

// @f4 0x1406aad70
// AutoRegisterCreator<BGSPackageDataTargetSelector,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataTargetSelector,BSTCreateFactoryManager<BSFixedString,IPack   bstcreatefactory.h:124
namespace f4m_1406aad80 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed30;
// vtable of AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed50;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataTargetSelector(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed30;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142ceed50;
    return creator;
}
}   // namespace f4m_1406aad80

// @f4 0x1406aadc0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool,IPackageData>   bstfactory.h:205
namespace f4m_1406aadd0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceeeb0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataBool(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceeeb0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aadd0

// @f4 0x1406aae10
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat,IPackageDat   bstfactory.h:205
namespace f4m_1406aae20 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceedf0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataFloat(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceedf0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aae20

// @f4 0x1406aae60
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt,IPackageData>,B   bstfactory.h:205
namespace f4m_1406aae70 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceee50;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataInt(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceee50;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aae70

// @f4 0x1406aaeb0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation,IPack   bstfactory.h:205
namespace f4m_1406aaec0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceecd0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataLocation(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceecd0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aaec0

// @f4 0x1406aaf00
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocatio   bstfactory.h:205
namespace f4m_1406aaf10 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceef10;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataLocationWrapper(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceef10;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aaf10

// @f4 0x1406aaf50
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD,IPackageD   bstfactory.h:205
namespace f4m_1406aaf60 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed90;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataRefOLD(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed90;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aaf60

// @f4 0x1406aafa0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSe   bstfactory.h:205
namespace f4m_1406aafb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142ceed30;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataTargetSelector(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ceed30;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406aafb0

// @f4 0x1406aaff0
// BGSNamedPackageData<IAITarget>::BGSNamedPackageData<IAITarget>   bgsnamedpackagedata.h:214
namespace f4m_1406ab000 {
extern unsigned char DAT_142cee638[];
extern unsigned char DAT_142cee6a8[];

struct BGSNamedPackageData
{
    void* unknown000;
    void* unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor(uint64_t* field);

BGSNamedPackageData* BGSNamedPackageData_ctor(BGSNamedPackageData* object)
{
    object->unknown000 = DAT_142cee638;
    object->unknown008 = DAT_142cee6a8;
    object->unknown010 = 1;
    if (&object->unknown010)
        BSFixedString_ctor(&object->unknown010);
    return object;
}
}   // namespace f4m_1406ab000

// @f4 0x1406ab030
// BGSNamedPackageData<IPackageData>::BGSNamedPackageData<IPackageData>   bgsnamedpackagedata.h:214
namespace f4m_1406ab040 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];

uint64_t BGSNamedPackageData_ctor_2(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    return arg1;
}
}   // namespace f4m_1406ab040

// @f4 0x1406ab060
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::BGSNamedPackageData<IPackageDataAIWorldLocationHandle>   bgsnamedpackagedata.h:214
namespace f4m_1406ab070 {
extern unsigned char DAT_142cee8d8[];
extern unsigned char DAT_142cee908[];

struct BGSNamedPackageData
{
    void* unknown000;
    void* unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor(uint64_t* field);

BGSNamedPackageData* BGSNamedPackageData_ctor_3(BGSNamedPackageData* object)
{
    object->unknown000 = DAT_142cee8d8;
    object->unknown008 = DAT_142cee908;
    object->unknown010 = 1;
    if (&object->unknown010)
        BSFixedString_ctor(&object->unknown010);
    return object;
}
}   // namespace f4m_1406ab070

// @f4 0x1406ab0a0
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUnt   bgsnamedpackagedata.h:332
namespace f4m_1406ab0b0 {
extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee718[];
extern const void* const DAT_142cee788[];

struct Part_1406ab0b0
{
    uint64_t initialized;
};

struct Object_1406ab0b0
{
    const void* const* primary;
    const void* const* secondary;
    Part_1406ab0b0 part;
    uint32_t state;
};

extern "C" void BSFixedString_ctor(void* part);

// src: PC_PDB_2019 0x1406ab0b0
// BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR>, kPackageDataRefTypeName, 0>
// constructor (Shared/AI/BGSPackageData.cpp)
template <class TTarget, class TRefHandle, class TName, int N>
struct BGSPackageDataBasicTemplate
{
    BGSPackageDataBasicTemplate();
};

template <class TTarget, class TRefHandle, class TName, int N>
BGSPackageDataBasicTemplate<TTarget, TRefHandle, TName, N>::BGSPackageDataBasicTemplate()
{
    Object_1406ab0b0* object = (Object_1406ab0b0*)this;
    const void* const* first = DAT_142cee638;
    uintptr_t baseAddr = (uintptr_t)object + 0x10;
    Part_1406ab0b0* base = (Part_1406ab0b0*)baseAddr;
    ((Object_1406ab0b0*)((uintptr_t)base - 0x10))->primary = first;
    base->initialized = 1;
    ((Object_1406ab0b0*)((uintptr_t)base - 0x10))->secondary = DAT_142cee6a8;
    void* pv = (void*)((char*)object + 0x10);
    if (pv)
        BSFixedString_ctor((Part_1406ab0b0*)pv);
    object->primary = DAT_142cee718;
    (&object->secondary)[0] = DAT_142cee788;
    object->state = 0;
}

template struct BGSPackageDataBasicTemplate<void, void, void, 0>;
}   // namespace f4m_1406ab0b0

// @f4 0x1406ab100
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>   bgsnamedpackagedata.h:332
namespace f4m_1406ab110 {
// src: RTTI - constructor of BGSPackageDataBasicTemplate<IPackageData, int,
// kPackageDataIntTypeName, iPackageDataIntDefault>.  The named base installs
// its vtable and reference first, then the derived template installs its own
// vtable and zero-initializes the integer value.

extern "C" char  DAT_142cee258[];   // vtable: BGSNamedPackageData<IPackageData>
extern "C" char  DAT_142cee4b8[];   // vtable: BGSPackageDataBasicTemplate<...>
extern "C" void  BSFixedString_ctor(void* reference);

struct IntPackageData
{
    void*    vtable;     // 0x00
    uint64_t reference;  // 0x08 - bound by the shared reference initializer
    uint32_t value;      // 0x10 - the package's integer value
};

// src: reasoned name from the RTTI vtable the function installs.
IntPackageData* ConstructIntPackageData(IntPackageData* self)
{
    self->vtable = DAT_142cee258;
    self->reference = 1;
    uint64_t* reference = &self->reference;
    if (reference)
        BSFixedString_ctor(reference);
    self->value = 0;
    self->vtable = DAT_142cee4b8;
    return self;
}
}   // namespace f4m_1406ab110

// @f4 0x1406ab140
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>   bgsnamedpackagedata.h:332
namespace f4m_1406ab150 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee338[];

uint64_t BGSPackageDataBasicTemplate_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee338);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee338);
    return arg1;
}
}   // namespace f4m_1406ab150

// @f4 0x1406ab180
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>   bgsnamedpackagedata.h:462
namespace f4m_1406ab190 {
class MemoryManager;
unsigned char * InitializeFields0And8And10(unsigned char *);
uint8_t * BGSPackageDataPointerTemplate_ctor(uint8_t *self);
class MemoryManager {
    friend uint8_t * BGSPackageDataPointerTemplate_ctor(uint8_t *self);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142cee258;
extern uint8_t DAT_142ceeb58;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

uint8_t BSFixedString_ctor(uint8_t *);

uint8_t * BGSPackageDataPointerTemplate_ctor(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *this_00;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142cee258);
    this_00 = (uint8_t *)(self + 8);
    *(uint64_t *)this_00 = 1;
    if (this_00 > 0) {
        BSFixedString_ctor(this_00);
    }
    *(uint64_t *)(self + 0x10) = 0;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ceeb58);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v1 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
    if (v1 != (uint8_t *)0x0) {
        v1 = InitializeFields0And8And10(v1);
        *(uint8_t **)(self + 0x10) = v1;
        return self;
    }
    *(uint64_t *)(self + 0x10) = 0;
    return self;
}
}   // namespace f4m_1406ab190

// @f4 0x1406ab2d0
// BGSPackageDataSaveableTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::BGSPackageDataSaveableTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>
namespace f4m_1406ab2e0 {
// Constructor of BGSPackageDataSaveableTemplate<IPackageData, int, ...> (src: RTTI vtable names).

class BSFixedString
{
public:
    void* data;
};

void BSFixedString_ctor(BSFixedString* a_name) throw();

// Registers a name in place; its storage already holds the initial flag bit.
class PackageName : public BSFixedString
{
public:
    PackageName() { BSFixedString_ctor(this); }
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;

class IPackageData
{
public:
    virtual ~IPackageData() {}
    virtual void ResetValue();
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    // The name starts out with only its flag bit set and is then registered.
    BGSNamedPackageData()
    {
        packageName.data = reinterpret_cast<void*>(static_cast<unsigned __int64>(1));
        new (&packageName) PackageName();
    }

    virtual void ResetValue();

    BSFixedString packageName;
};

template <class T, class V, const BSFixedString& TypeName, const int* Default>
class BGSPackageDataSaveableTemplate : public BGSNamedPackageData<T>
{
public:
    BGSPackageDataSaveableTemplate() :
        value(0)
    {
    }

    virtual void ResetValue();

    V value;
};

template BGSPackageDataSaveableTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::BGSPackageDataSaveableTemplate();
}   // namespace f4m_1406ab2e0

// @f4 0x1406ab310
// BGSPackageDataSaveableTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::BGSPackageDataSaveableTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDe
namespace f4m_1406ab320 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee3b8[];

uint64_t BGSPackageDataSaveableTemplate_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee3b8);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee3b8);
    return arg1;
}
}   // namespace f4m_1406ab320

// @f4 0x1406ab3c0
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IPackageData> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IPackageData> const *>   bstscattertable.h:1611
namespace f4m_1406ab3d0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406ab3d0

// @f4 0x1406ab3f0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStor   bstscattertable.h:70
namespace f4m_1406ab400 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406ab400

// @f4 0x1406ab440
// BGSPackageDataBool::BGSPackageDataBool
namespace f4m_1406ab450 {
extern "C" void* DAT_142cee258;
extern "C" void* DAT_142cee2c8;
extern "C" void BSFixedString_ctor(void* self);

extern "C" void* BGSPackageDataBool_ctor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142cee258;
    *reinterpret_cast<uint64_t*>(p + 8) = 1;
    if (p + 8 != nullptr) {
        BSFixedString_ctor(p + 8);
    }
    *reinterpret_cast<void**>(p) = &DAT_142cee2c8;
    return self;
}
}   // namespace f4m_1406ab450

// @f4 0x1406ab480
// BGSPackageDataFloat::BGSPackageDataFloat
namespace f4m_1406ab490 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee438[];

uint64_t BGSPackageDataFloat_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee438);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee438);
    return arg1;
}
}   // namespace f4m_1406ab490

// @f4 0x1406ab4c0
// BGSPackageDataInt::BGSPackageDataInt
namespace f4m_1406ab4d0 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee5b8[];

uint64_t BGSPackageDataInt_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee5b8);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee5b8);
    return arg1;
}
}   // namespace f4m_1406ab4d0

// @f4 0x1406ab500
// BGSPackageDataLocation::BGSPackageDataLocation
namespace f4m_1406ab510 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_142ceea18[];
void BGSPackageDataPointerTemplate_ctor_2(Object* apThis);
extern void* DAT_142ceea48[];

Object* BGSPackageDataLocation_ctor(Object* apThis)
{
	BGSPackageDataPointerTemplate_ctor_2(apThis);
	apThis->pVtable = DAT_142ceea18;
	apThis->pVtable8 = DAT_142ceea48;
	return apThis;
}
}   // namespace f4m_1406ab510

// @f4 0x1406ab530
// BGSPackageDataRefOLD::BGSPackageDataRefOLD
namespace f4m_1406ab540 {
extern "C" {
extern const unsigned char DAT_142cee638[];
extern const unsigned char DAT_142cee6a8[];
extern const unsigned char DAT_142cee7f8[];
extern const unsigned char DAT_142cee868[];
extern "C" void BSFixedString_ctor(void* name);
}

class BGSPackageDataRefOLD
{
public:
    const void* vftableWorld;
    const void* vftablePackage;
    uint64_t nameAndFlags;
    uint32_t iBits;

    // src: PC_PDB_2019 0x1406ab540
    BGSPackageDataRefOLD();
};

// src: PC_PDB_2019 0x1406ab540
BGSPackageDataRefOLD::BGSPackageDataRefOLD()
{
    uint64_t* name = &this->nameAndFlags;
    char* base = reinterpret_cast<char*>(name);
    *reinterpret_cast<const void**>(base - 0x10) = DAT_142cee638;
    *name = 1;
    *reinterpret_cast<const void**>(base - 8) = DAT_142cee6a8;
    void* pv = (void*)((char*)this + 0x10);
    if (pv)
        BSFixedString_ctor(pv);
    this->vftableWorld = DAT_142cee7f8;
    this->iBits = 0;
    this->vftablePackage = DAT_142cee868;
}
}   // namespace f4m_1406ab540

// @f4 0x1406ab590
// BGSPackageDataTargetSelector::BGSPackageDataTargetSelector
namespace f4m_1406ab5a0 {
struct BGSPackageDataTargetSelector {
    const void* const* dispatch;
    BGSPackageDataTargetSelector* BGSPackageDataPointerTemplate_ctor();
    BGSPackageDataTargetSelector* BGSPackageDataTargetSelector_ctor();
};

extern const void* const DAT_142ceebd8[];

BGSPackageDataTargetSelector* BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_ctor()
{
    BGSPackageDataPointerTemplate_ctor();
    dispatch = DAT_142ceebd8;
    return this;
}
}   // namespace f4m_1406ab5a0

// @f4 0x1406ab700
// BGSNamedPackageData<IAITarget>::~BGSNamedPackageData<IAITarget>   bgsnamedpackagedata.h:221
namespace f4m_1406ab710 {
// The vftable symbols in the target name the class and both of its bases.
// src: RTTI (??_7?$BGSNamedPackageData@VIAITarget@@@@, ??_7IPackageData@@6B@,
//             ??_7IAIWorldLocationHandle@@6B@)
class IAITarget
{
};

// src: RTTI (??1BSFixedString@@QEAA@XZ in the target's call)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    uintptr_t data;
};

class IAIWorldLocationHandle
{
public:
    ~IAIWorldLocationHandle() {}

    virtual void Unused0();
};

class IPackageData
{
public:
    ~IPackageData() {}

    virtual void Unused1();
};

template <class T>
class BGSNamedPackageData : public IAIWorldLocationHandle, public IPackageData
{
public:
    ~BGSNamedPackageData()
    {
        name.data &= ~static_cast<uintptr_t>(3);
    }

private:
    BSFixedString name;  // 0x10
};

typedef BGSNamedPackageData<IAITarget> NamedPackageData;

// BGSNamedPackageData_dtor: 71 bytes.
void BGSNamedPackageData_dtor(NamedPackageData* self)
{
    self->~NamedPackageData();
}
}   // namespace f4m_1406ab710

// @f4 0x1406ab790
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::~BGSNamedPackageData<IPackageDataAIWorldLocationHandle>   bgsnamedpackagedata.h:221
namespace f4m_1406ab7a0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    uint64_t bits;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle() {}
};

class IPackageData
{
public:
    virtual ~IPackageData() {}
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

template <class Base>
class BGSNamedPackageData : public Base
{
public:
    virtual ~BGSNamedPackageData() throw();
    void BGSNamedPackageData_dtor_2() { this->BGSNamedPackageData::~BGSNamedPackageData(); }

    BSFixedString name;         // 0x10
};

template <class Base>
BGSNamedPackageData<Base>::~BGSNamedPackageData() throw()
{
    name.bits &= 0xfffffffffffffffcULL;
}

template class BGSNamedPackageData<IPackageDataAIWorldLocationHandle>;
}   // namespace f4m_1406ab7a0

// @f4 0x1406ab870
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::~BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault   bgsnamedpackagedata.h:341
namespace f4m_1406ab880 {
// Destructor of the named package data wrapper: clears the tag bits of the name, which then releases itself, and
// falls back to the base interface.

class IPackageData
{
public:
	virtual ~IPackageData() {}
};

struct PackageDataName
{
	~PackageDataName() { BSFixedString_dtor(); }

	void BSFixedString_dtor() throw();

	uint64_t bits;  // 00
};

template <class T>
class BGSNamedPackageData : public T
{
public:
	virtual ~BGSNamedPackageData();

	PackageDataName name;  // 08
};

// src: RTTI (BGSNamedPackageData<IPackageData> vtable)
template <>
BGSNamedPackageData<IPackageData>::~BGSNamedPackageData()
{
	name.bits &= ~static_cast<uint64_t>(3);
}
}   // namespace f4m_1406ab880

// @f4 0x1406ab8b0
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::~BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>   bgsnamedpackagedata.h:465
namespace f4m_1406ab8c0 {
extern uint8_t DAT_142cee048[];
extern uint8_t DAT_142cee258[];
extern uint8_t DAT_142ceeb58[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void PackageTarget_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSPackageDataPointerTemplate_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  value1 = argument1[2];
  *argument1 = (uint64_t)DAT_142ceeb58;
  if (value1 != 0) {
    PackageTarget_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  argument1[1] = argument1[1] & 0xfffffffffffffffc;
  *argument1 = (uint64_t)DAT_142cee258;
  BSFixedString_dtor((uint64_t)(argument1 + 1));
  *argument1 = (uint64_t)DAT_142cee048;
  return;
}
}   // namespace f4m_1406ab8c0

// @f4 0x1406ab940
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::~BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackage   bgsnamedpackagedata.h:465
namespace f4m_1406ab950 {
uint64_t BSFixedString_dtor(uint64_t);
class DispatchInterface1406ab950_2f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cee978[];
extern unsigned char DAT_142cee9a8[];
extern unsigned char DAT_142cee8d8[];
extern unsigned char DAT_142cee908[];
extern unsigned char DAT_142cee048[];
extern unsigned char DAT_142cee0b8[];

uint64_t BGSPackageDataPointerTemplate_dtor_2(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee978);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee9a8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) & 0xfffffffffffffffcULL);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee8d8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee908);
        const uint64_t callResult1 = BSFixedString_dtor(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee048);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee0b8);
        return reinterpret_cast<uintptr_t>(DAT_142cee0b8);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1406ab950_2f*>(value3)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) & 0xfffffffffffffffcULL);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee8d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee908);
    BSFixedString_dtor(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee048);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee0b8);
    return reinterpret_cast<uintptr_t>(DAT_142cee0b8);
}
}   // namespace f4m_1406ab950

// @f4 0x1406abb80
// BGSPackageDataRefOLD::~BGSPackageDataRefOLD
namespace f4m_1406abb90 {
// The vftable symbols in the target name the class and both of its bases.
// src: RTTI (??_7?$BGSNamedPackageData@VIAITarget@@@@, ??_7IPackageData@@6B@,
//             ??_7IAIWorldLocationHandle@@6B@)
class IAITarget
{
};

// src: RTTI (??1BSFixedString@@QEAA@XZ in the target's call)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    uintptr_t data;
};

class IAIWorldLocationHandle
{
public:
    ~IAIWorldLocationHandle() {}

    virtual void Unused0();
};

class IPackageData
{
public:
    ~IPackageData() {}

    virtual void Unused1();
};

template <class T>
class BGSNamedPackageData : public IAIWorldLocationHandle, public IPackageData
{
public:
    ~BGSNamedPackageData()
    {
        name.data &= ~static_cast<uintptr_t>(3);
    }

private:
    BSFixedString name;  // 0x10
};

typedef BGSNamedPackageData<IAITarget> NamedPackageData;

// BGSPackageDataRefOLD_dtor: 71 bytes.
void BGSPackageDataRefOLD_dtor(NamedPackageData* self)
{
    self->~NamedPackageData();
}
}   // namespace f4m_1406abb90

// @f4 0x1406abd20
// AutoRegisterCreator<BGSPackageDataBool,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abd30 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataBool_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abd30

// @f4 0x1406abd70
// AutoRegisterCreator<BGSPackageDataFloat,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abd80 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataFloat_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abd80

// @f4 0x1406abdc0
// AutoRegisterCreator<BGSPackageDataInt,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abdd0 {
class IPackageData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataInt_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406abdd0

// @f4 0x1406abe10
// AutoRegisterCreator<BGSPackageDataLocation,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abe20 {
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate // src: PDB 1.10.155

extern void *DAT_142ceec90;  // IBSTCreator<IPackageData> vtable
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

// Deleting destructor for AutoRegisterCreator<BGSPackageDataLocation,
// BSTCreateFactoryManager<BSFixedString, IPackageData, 256>> (virtual slot 0).
// src: PDB 1.10.155
void *AutoRegisterCreator_scalar_deleting_destructor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &DAT_142ceec90;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace f4m_1406abe20

// @f4 0x1406abe60
// AutoRegisterCreator<BGSPackageDataLocationWrapper,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abe70 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataLocationWrapper_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abe70

// @f4 0x1406abeb0
// AutoRegisterCreator<BGSPackageDataRefOLD,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abec0 {
class IPackageData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataRefOLD_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406abec0

// @f4 0x1406abf00
// AutoRegisterCreator<BGSPackageDataTargetSelector,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abf10 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataTargetSelector_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abf10

// @f4 0x1406abf50
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abf60 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataBool_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abf60

// @f4 0x1406abfa0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406abfb0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class IPackageData;

// Creator interface of a factory.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Auto-registering creator of BGSPackageDataFloat.
class PackageDataFloatFactory : public IBSTCreator<IPackageData>
{
public:
    PackageDataFloatFactory* AutoRegisterFactory_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
PackageDataFloatFactory* PackageDataFloatFactory::AutoRegisterFactory_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406abfb0

// @f4 0x1406abff0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406ac000 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataInt_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac000

// @f4 0x1406ac040
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406ac050 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataLocation_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac050

// @f4 0x1406ac090
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406ac0a0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataLocationWrapper_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac0a0

// @f4 0x1406ac0e0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406ac0f0 {
struct MemoryManager;
class IPackageData;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Creator interface for a record type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
IBSTCreator<IPackageData>* AutoRegisterFactory_scalar_deleting_destructor_2(IBSTCreator<IPackageData>* creator, uint8_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(creator);
    }
    return creator;
}
}   // namespace f4m_1406ac0f0

// @f4 0x1406ac130
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406ac140 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataTargetSelector_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac140

// @f4 0x1406ac180
// BGSNamedPackageData<IAITarget>::`scalar deleting destructor'
namespace f4m_1406ac190 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee048[];
extern const void* const DAT_142cee0b8[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void BSFixedString_dtor(PackageName* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = DAT_142cee6a8;
        BSFixedString_dtor(&name);
        vtable = DAT_142cee048;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* BGSNamedPackageData_scalar_deleting_destructor(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::BGSNamedPackageData_scalar_deleting_destructor(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = DAT_142cee638;
    package.Release();
    targetVtable = DAT_142cee0b8;

    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ac190

// @f4 0x1406ac210
// BGSNamedPackageData<IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac220 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSNamedPackageData_scalar_deleting_destructor_2(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSNamedPackageData_scalar_deleting_destructor_2(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac220

// @f4 0x1406ac290
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::`scalar deleting destructor'
namespace f4m_1406ac2a0 {
// src: PC_PDB_2019 0x1406ac2a0
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::`scalar deleting destructor'

class BSFixedString { public: ~BSFixedString() throw(); };
class MemoryManager {
public: void Deallocate(void*, bool) throw();
protected: static void UpdateInitState(char*, unsigned int*) throw();
friend void* BGSNamedPackageData_scalar_deleting_destructor_3(void*, unsigned int);
};
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern "C" char DAT_142cee8d8[];
extern "C" char DAT_142cee908[];
extern "C" char DAT_142cee048[];
extern "C" char DAT_142cee0b8[];

// src: PC_PDB_2019 0x1406ac2a0
void* BGSNamedPackageData_scalar_deleting_destructor_3(void* p, unsigned int flags)
{
    *(void**)p = DAT_142cee8d8;
    *(void**)((char*)p + 8) = DAT_142cee908;
    *(unsigned __int64*)((char*)p + 0x10) &= 0xfffffffffffffffcULL;
    ((BSFixedString*)((char*)p + 0x10))->~BSFixedString();
    *(void**)((char*)p + 8) = DAT_142cee048;
    *(void**)p = DAT_142cee0b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
    return p;
}
}   // namespace f4m_1406ac2a0

// @f4 0x1406ac320
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::`scalar deleting destructor'
namespace f4m_1406ac330 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee048[];
extern const void* const DAT_142cee0b8[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void BSFixedString_dtor(PackageName* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = DAT_142cee6a8;
        BSFixedString_dtor(&name);
        vtable = DAT_142cee048;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* BGSPackageDataBasicTemplate_scalar_deleting_destructor(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::BGSPackageDataBasicTemplate_scalar_deleting_destructor(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = DAT_142cee638;
    package.Release();
    targetVtable = DAT_142cee0b8;

    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ac330

// @f4 0x1406ac3b0
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::`scalar deleting destructor'
namespace f4m_1406ac3c0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataBasicTemplate_scalar_deleting_destructor_2(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataBasicTemplate_scalar_deleting_destructor_2(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac3c0

// @f4 0x1406ac430
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::`scalar deleting destructor'
namespace f4m_1406ac440 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataBasicTemplate_scalar_deleting_destructor_3(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataBasicTemplate_scalar_deleting_destructor_3(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac440

// @f4 0x1406ac4b0
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::`scalar deleting destructor'
namespace f4m_1406ac4c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataPointerTemplate_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataPointerTemplate_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ac4c0

// @f4 0x1406ac510
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::`scalar deleting destructor'
namespace f4m_1406ac520 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataPointerTemplate_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataPointerTemplate_scalar_deleting_destructor_2(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_2(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ac520

// @f4 0x1406ac570
// BGSPackageDataSaveableTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::`scalar deleting destructor'
namespace f4m_1406ac580 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataSaveableTemplate_scalar_deleting_destructor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataSaveableTemplate_scalar_deleting_destructor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac580

// @f4 0x1406ac5f0
// BGSPackageDataSaveableTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::`scalar deleting destructor'
namespace f4m_1406ac600 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataSaveableTemplate_scalar_deleting_destructor_2(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataSaveableTemplate_scalar_deleting_destructor_2(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac600

// @f4 0x1406ac670
// BSTDerivedCreator<BGSPackageDataBool,IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac680 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataBool, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataBool_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac680

// @f4 0x1406ac6c0
// BSTDerivedCreator<BGSPackageDataFloat,IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac6d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
}

class IPackageData;

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Product* Create() = 0;

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor(uint32_t flags);
};

template<>
IBSTCreator<IPackageData>* IBSTCreator<IPackageData>::BSTDerivedCreator_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace f4m_1406ac6d0

// @f4 0x1406ac710
// BSTDerivedCreator<BGSPackageDataInt,IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac720 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
}

class IPackageData;

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Product* Create() = 0;

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor_2(uint32_t flags);
};

template<>
IBSTCreator<IPackageData>* IBSTCreator<IPackageData>::BSTDerivedCreator_scalar_deleting_destructor_2(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace f4m_1406ac720

// @f4 0x1406ac760
// BSTDerivedCreator<BGSPackageDataLocation,IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac770 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataLocation, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataLocation_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac770

// @f4 0x1406ac7b0
// BSTDerivedCreator<BGSPackageDataLocationWrapper,IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac7c0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataLocationWrapper_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac7c0

// @f4 0x1406ac800
// BSTDerivedCreator<BGSPackageDataRefOLD,IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac810 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataRefOLD_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac810

// @f4 0x1406ac850
// BSTDerivedCreator<BGSPackageDataTargetSelector,IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac860 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataTargetSelector_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac860

// @f4 0x1406ac8a0
// IBSTCreator<IPackageData>::`scalar deleting destructor'
namespace f4m_1406ac8b0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<IPackageData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IPackageData>* IBSTCreator_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ac8b0

// @f4 0x1406ac8f0
// BGSPackageDataBool::`scalar deleting destructor'
namespace f4m_1406ac900 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataBool_scalar_deleting_destructor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataBool_scalar_deleting_destructor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac900

// @f4 0x1406ac970
// BGSPackageDataFloat::`scalar deleting destructor'
namespace f4m_1406ac980 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataFloat_scalar_deleting_destructor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataFloat_scalar_deleting_destructor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac980

// @f4 0x1406ac9f0
// BGSPackageDataInt::`scalar deleting destructor'
namespace f4m_1406aca00 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataInt_scalar_deleting_destructor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataInt_scalar_deleting_destructor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406aca00

// @f4 0x1406aca70
// BGSPackageDataLocation::`scalar deleting destructor'
namespace f4m_1406aca80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataPointerTemplate_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataLocation_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_2(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406aca80

// @f4 0x1406acad0
// BGSPackageDataLocationWrapper::`scalar deleting destructor'
namespace f4m_1406acae0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataLocationWrapper_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataLocationWrapper_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataLocationWrapper_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406acae0

// @f4 0x1406acb30
// BGSPackageDataRefOLD::`scalar deleting destructor'
namespace f4m_1406acb40 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee048[];
extern const void* const DAT_142cee0b8[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void BSFixedString_dtor(PackageName* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = DAT_142cee6a8;
        BSFixedString_dtor(&name);
        vtable = DAT_142cee048;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* BGSPackageDataRefOLD_scalar_deleting_destructor(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::BGSPackageDataRefOLD_scalar_deleting_destructor(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = DAT_142cee638;
    package.Release();
    targetVtable = DAT_142cee0b8;

    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406acb40

// @f4 0x1406acbc0
// BGSPackageDataTargetSelector::`scalar deleting destructor'
namespace f4m_1406acbd0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataPointerTemplate_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataTargetSelector_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406acbd0

// @f4 0x1406acc20
// IAITarget::`scalar deleting destructor'
namespace f4m_1406acc30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142cee048[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* IAITarget_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = DAT_142cee048;
    self[0] = DAT_142cee0b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406acc30

// @f4 0x1406acc80
// IAIWorldLocationHandle::`scalar deleting destructor'
namespace f4m_1406acc90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cee0b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAIWorldLocationHandle_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cee0b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406acc90

// @f4 0x1406accd0
// IPackageData::`scalar deleting destructor'
namespace f4m_1406acce0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142cee048;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VMovementMessage@@@@6B@ - restores the creator vtable, then frees the
    // block through the shared pool when the low bit of the flag asks for it.
    void *IPackageData_scalar_deleting_destructor(unsigned char flag);
};

void *CreatorStub::IPackageData_scalar_deleting_destructor(unsigned char flag)
{
    *(void **)this = &DAT_142cee048;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_1406acce0

// @f4 0x1406acd20
// IPackageDataAIWorldLocationHandle::`scalar deleting destructor'
namespace f4m_1406acd30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142cee048[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* IPackageDataAIWorldLocationHandle_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = DAT_142cee048;
    self[0] = DAT_142cee0b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406acd30

// @f4 0x1406acd80
// PackageTarget::`scalar deleting destructor'
namespace f4m_1406acd90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void PackageTarget_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* PackageTarget_scalar_deleting_destructor(void* object, uint32_t flags)
{
    PackageTarget_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406acd90

// @f4 0x1406acdf0
// BGSNamedPackageData<IAITarget>::Compare   bgsnamedpackagedata.h:232
namespace f4m_1406ace00 {
extern "C" void* DAT_143735100;
extern "C" void* DAT_143734e60;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);

struct Cls_1406ace00 {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" bool BGSNamedPackageData_Compare(Cls_1406ace00* self, void* obj)
{
    void* result = RTDynamicCast(obj, nullptr, &DAT_143734e60, &DAT_143735100, 0);
    if (result != nullptr) {
        uint64_t v = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(result) + 0x10);
        v ^= self->unk08;
        if ((v & ~0x3ULL) == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1406ace00

// @f4 0x1406ace50
// BGSNamedPackageData<IPackageData>::Compare   bgsnamedpackagedata.h:232
namespace f4m_1406ace60 {
// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData();
};

// src: RTTI
template <class Base>
class BGSNamedPackageData : public Base
{
public:
    bool BGSNamedPackageData_Compare_2(IPackageData* other) const;

    uintptr_t name; // 0x08, low two bits are flags
};

// True unless the other data is a named package data with the same name.
template <>
bool BGSNamedPackageData<IPackageData>::BGSNamedPackageData_Compare_2(IPackageData* other) const
{
    BGSNamedPackageData* named = dynamic_cast<BGSNamedPackageData*>(other);
    if (named && ((named->name ^ name) & ~static_cast<uintptr_t>(3)) == 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1406ace60

// @f4 0x1406aceb0
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Compare   bgsnamedpackagedata.h:232
namespace f4m_1406acec0 {
extern "C" void* DAT_1437351e0;
extern "C" void* DAT_143734e60;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);

struct Cls_1406acec0 {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" bool BGSNamedPackageData_Compare_3(Cls_1406acec0* self, void* obj)
{
    int flags = 0;
    void* result = RTDynamicCast(obj, nullptr, &DAT_143734e60, &DAT_1437351e0, flags);
    if (result != nullptr) {
        uint64_t v = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(result) + 0x10);
        v ^= self->unk08;
        if ((v & ~0x3ULL) == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1406acec0

// @f4 0x1406acf10
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::Compare   bgsnamedpackagedata.h:356
namespace f4m_1406acf20 {
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735040[];
extern unsigned char DAT_143735100[];

// Runtime helper used by dynamic_cast; returns a pointer to the requested subobject.
extern "C" struct PackageView* RTDynamicCast(const void* object, int vfOffset,
                                             const unsigned char* fromType,
                                             const unsigned char* toType,
                                             int isReference);

// Layout of a package datum: AI-world-location and package vtables, name/flags word, value.
struct PackageView {
    void*    locationVftable;  // 0x00
    void*    packageVftable;   // 0x08
    uint64_t nameAndFlags;     // 0x10
    uint32_t data;             // 0x18
};

// Local holder that keeps the comparison result in a register across the branch.
struct CompareResult {
    bool value;
};

// src: PDB 1.10.155  BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,kPackageDataRefTypeName,0>::Compare
struct BGSPackageDataBasicTemplate {
    bool Compare(const void* apCompare);
};

bool BGSPackageDataBasicTemplate::Compare(const void* apCompare)
{
    PackageView* thisView = (PackageView*)this;
    PackageView* named = RTDynamicCast(apCompare, 0, DAT_143734e60, DAT_143735100, 0);
    CompareResult holder;
    holder.value = (named == nullptr) ||
        (((named->nameAndFlags ^ (uint64_t)thisView->packageVftable) & ~3ULL) != 0);
    bool result = holder.value;
    if (!result)
    {
        PackageView* typed = RTDynamicCast(apCompare, 0, DAT_143734e60, DAT_143735040, 0);
        result = (typed == nullptr) || ((uint32_t)thisView->nameAndFlags != typed->data);
    }
    return result;
}
}   // namespace f4m_1406acf20

// @f4 0x1406acfb0
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::Compare   bgsnamedpackagedata.h:356
namespace f4m_1406acfc0 {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;

// src: PC_PDB_2019 (BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>: the value at 0x10)
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    DataT Data;
};

// Whether the other package data differs from this one (in name, type or value).
// src: PC_PDB_2019 0x1406acfc0
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
bool BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<T>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataBasicTemplate* pOther = dynamic_cast<const BGSPackageDataBasicTemplate*>(apCompare);
        bDiffers = !pOther || Data != pOther->Data;
    }
    return bDiffers;
}

template class BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>;
}   // namespace f4m_1406acfc0

// @f4 0x1406ad0f0
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::Compare   bgsnamedpackagedata.h:488
namespace f4m_1406ad100 {
// src: PC_PDB_2019 0x1406ad100

// The interface every piece of package data implements.
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// A resolved package target: what the package acts on.
class PackageTarget
{
public:
    bool Compare(PackageTarget* apTarget);
};

// The name of the package-data type this selector stores.
extern const BSFixedString kPackageDataTargetSelectorTypeName;

// Package data that carries a name; the low two bits of the name are flags.
template <class T>
class BGSNamedPackageData : public T
{
public:
    uintptr_t m_name;   // 0x08
};

// Package data holding a pointer to a package target.
template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<Base>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    Target* m_pPointer;   // 0x10
};

// Tells whether this package data differs from apCompare: another name, or another target.
template <class Base, class Target, const BSFixedString& TypeName>
bool BGSPackageDataPointerTemplate<Base, Target, TypeName>::Compare(const IPackageData* apCompare) const
{
    const BGSNamedPackageData<Base>* pNamed =
        dynamic_cast<const BGSNamedPackageData<Base>*>(apCompare);
    bool bDiffers = pNamed == 0 || ((pNamed->m_name ^ this->m_name) & ~(uintptr_t)3) != 0;
    if (bDiffers << 1)
        return bDiffers;

    const BGSPackageDataPointerTemplate* pOther =
        dynamic_cast<const BGSPackageDataPointerTemplate*>(apCompare);
    if (pOther == 0 || this->m_pPointer->Compare(pOther->m_pPointer))
        return true;
    return false;
}

template class BGSPackageDataPointerTemplate<IPackageData, PackageTarget,
                                             kPackageDataTargetSelectorTypeName>;
}   // namespace f4m_1406ad100

// @f4 0x1406ad190
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::Compare   bgsnamedpackagedata.h:488
namespace f4m_1406ad1a0 {
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735140[];
extern unsigned char DAT_1437351e0[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
bool PackageLocation_Compare(__int64, __int64);

struct IPackageData;
struct IPackageDataAIWorldLocationHandle;
struct PackageLocation;
struct BSFixedString;

// src: PDB 1.10.155  kPackageDataLocationTypeName
extern const BSFixedString kPackageDataLocationTypeName;

template <class T, class U, const BSFixedString& Name>
struct BGSPackageDataPointerTemplate
{
    bool Compare(const IPackageData* apCompare) const;
};

// src: PDB 1.10.155  BGSNamedPackageData<IPackageDataAIWorldLocationHandle>
struct PackageDataLocation
{
    unsigned char reserved[8];
    const void* vftable;
    PackageLocation* nameAndFlags;
};

// src: PDB 1.10.155  BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>
struct NamedPackageData
{
    unsigned char reserved[0x10];
    const void* vftable;
    PackageLocation* location;
};

// src: PC_PDB_2019 0x1406ad1a0
bool BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::Compare(const IPackageData* apCompare) const
{
    const PackageDataLocation* self = (const PackageDataLocation*)this;
    NamedPackageData* named = (NamedPackageData*)RTDynamicCast(
        (__int64)apCompare, 0, (__int64)DAT_143734e60, (__int64)DAT_1437351e0, 0);
    bool result = named == nullptr
        || (((__int64)named->vftable ^ (__int64)self->vftable) & ~(__int64)3) != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (!result)
    {
        NamedPackageData* casted = (NamedPackageData*)RTDynamicCast(
            (__int64)apCompare, 0, (__int64)DAT_143734e60, (__int64)DAT_143735140, 0);
        if (casted != nullptr)
        {
            if (PackageLocation_Compare((__int64)self->nameAndFlags, (__int64)casted->location))
                return true;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            return false;
        }
        return true;
    }
    return result;
}
}   // namespace f4m_1406ad1a0

// @f4 0x1406ad230
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:209
namespace f4m_1406ad240 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1406ad240

// @f4 0x1406ad280
// BGSNamedPackageData<IAITarget>::Copy   bgsnamedpackagedata.h:229
namespace f4m_1406ad290 {
// Does nothing (an empty override or callback).
void BGSNamedPackageData_Copy()
{
}
}   // namespace f4m_1406ad290

// @f4 0x1406ad290
// BGSNamedPackageData<IPackageData>::Copy   bgsnamedpackagedata.h:229
namespace f4m_1406ad2a0 {
// Does nothing (an empty override or callback).
void BGSNamedPackageData_Copy_2()
{
}
}   // namespace f4m_1406ad2a0

// @f4 0x1406ad2a0
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Copy   bgsnamedpackagedata.h:229
namespace f4m_1406ad2b0 {
// Does nothing (an empty override or callback).
void BGSNamedPackageData_Copy_3()
{
}
}   // namespace f4m_1406ad2b0

// @f4 0x1406ad2b0
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::Copy   bgsnamedpackagedata.h:345
namespace f4m_1406ad2c0 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143735040[];
extern unsigned char DAT_143734e60[];

void BGSPackageDataBasicTemplate_Copy(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_143734e60), reinterpret_cast<uintptr_t>(DAT_143735040), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return;
}
}   // namespace f4m_1406ad2c0

// @f4 0x1406ad2f0
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::Copy   bgsnamedpackagedata.h:345
namespace f4m_1406ad300 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143734fa0[];
extern unsigned char DAT_143734e60[];

void BGSPackageDataBasicTemplate_Copy_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_143734e60), reinterpret_cast<uintptr_t>(DAT_143734fa0), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return;
}
}   // namespace f4m_1406ad300

// @f4 0x1406ad330
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::Copy   bgsnamedpackagedata.h:345
namespace f4m_1406ad340 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143734f00[];
extern unsigned char DAT_143734e60[];

void BGSPackageDataBasicTemplate_Copy_3(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_143734e60), reinterpret_cast<uintptr_t>(DAT_143734f00), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return;
}
}   // namespace f4m_1406ad340

// @f4 0x1406ad370
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::Copy   bgsnamedpackagedata.h:471
namespace f4m_1406ad380 {
extern "C" void* DAT_143735240;
extern "C" void* DAT_143734e60;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void PackageTarget_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* PackageTarget_ctor_3(void* self);
extern "C" void PackageTarget_Copy(void* self, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1406ad380 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void BGSPackageDataPointerTemplate_Copy(Cls_1406ad380* self, void* obj)
{
    void* casted = RTDynamicCast(obj, nullptr, &DAT_143734e60, &DAT_143735240, 0);
    if (casted == nullptr) {
        return;
    }
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(casted) + 0x10);
    if (rsi == nullptr) {
        return;
    }
    void* rdi = self->ptr10;
    if (rdi != nullptr) {
        PackageTarget_dtor(rdi);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* rax = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
    void* rbx = nullptr;
    if (rax != nullptr) {
        rbx = PackageTarget_ctor_3(rax);
    }
    self->ptr10 = rbx;
    PackageTarget_Copy(rbx, rsi);
}
}   // namespace f4m_1406ad380

// @f4 0x1406ad470
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::Copy   bgsnamedpackagedata.h:471
namespace f4m_1406ad480 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735140[];
extern unsigned char DAT_1438cc980[];
void* PackageLocation_ctor(void*);
void PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void BGSPackageDataPointerTemplate_Copy_2(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(RTDynamicCast(apArg2, 0, DAT_143734e60, DAT_143735140, 0));
    void* value12 = 0;
    if (result != 0)
    {
        void* value10 = 0;
        void* value11 = result->m18;
        if (value11 != 0)
        {
            void* value4 = value11;
            if (apArg1->m10 != 0)
            {
                void* value2 = value11;
                apArg1->m10->vf0(0 + 1);
                value4 = value2;
            }
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value8 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value8 = result5;
            }
            apArg1->m10 = (Object3*)value8;
            PackageLocation_Copy(value8, value4, 0);
            value10 = value8;
            value11 = value4;
        }
        value12 = value10;
    }
}
}   // namespace f4m_1406ad480

// @f4 0x1406ad530
// BSTDerivedCreator<BGSPackageDataBool,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad540 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    virtual ~BGSPackageDataBool();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad540
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataBool, IPackageData>::Create() const;
}   // namespace f4m_1406ad540

// @f4 0x1406ad5b0
// BSTDerivedCreator<BGSPackageDataFloat,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad5c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataFloat() : value(0.0f) {}
    virtual ~BGSPackageDataFloat();
private:
    float value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad5c0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataFloat, IPackageData>::Create() const;
}   // namespace f4m_1406ad5c0

// @f4 0x1406ad630
// BSTDerivedCreator<BGSPackageDataInt,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad640 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataInt() : value(0) {}
    virtual ~BGSPackageDataInt();
private:
    int value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad640
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataInt, IPackageData>::Create() const;
}   // namespace f4m_1406ad640

// @f4 0x1406ad6b0
// BSTDerivedCreator<BGSPackageDataLocation,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad6c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSPackageDataLocation@@6B@
extern const void* const DAT_142ceea18[];
// src: RTTI vtable ??_7BGSPackageDataLocation@@6BIPackageData@@@
extern const void* const DAT_142ceea48[];

// BGSPackageDataLocation (src: RTTI), 0x20 bytes
struct BGSPackageDataLocation {
    const void* const* vtable;
    const void* const* vtableIPackageData;
    char unknown10[0x10];
};

// base class constructor
void BGSPackageDataPointerTemplate_ctor_2(BGSPackageDataLocation* object);

// src: RTTI (allocates and constructs a BGSPackageDataLocation)
void* CreateBGSPackageDataLocation()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    BGSPackageDataLocation* object = static_cast<BGSPackageDataLocation*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(BGSPackageDataLocation), 0, false));
    if (object) {
        BGSPackageDataPointerTemplate_ctor_2(object);
        object->vtable = DAT_142ceea18;
        object->vtableIPackageData = DAT_142ceea48;
        return &object->vtableIPackageData;
    }
    return 0;
}
}   // namespace f4m_1406ad6c0

// @f4 0x1406ad720
// BSTDerivedCreator<BGSPackageDataLocationWrapper,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad730 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class PackageLocation;

class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    BGSPackageDataLocationWrapper() : location(0) {}
    virtual ~BGSPackageDataLocationWrapper();
    PackageLocation* location;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1406ad730
IPackageData* BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::Create() const
{
    return new BGSPackageDataLocationWrapper;
}
}   // namespace f4m_1406ad730

// @f4 0x1406ad790
// BSTDerivedCreator<BGSPackageDataRefOLD,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad7a0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};
class IAITarget : public IAIWorldLocationHandle, public IPackageData {};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataRefOLD : public BGSNamedPackageData<IAITarget> {
public:
    BGSPackageDataRefOLD() : value(0) {}
    virtual ~BGSPackageDataRefOLD();
private:
    unsigned value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad7a0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>::Create() const;
}   // namespace f4m_1406ad7a0

// @f4 0x1406ad830
// BSTDerivedCreator<BGSPackageDataTargetSelector,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad840 {
struct MemoryManager;

struct PackageTargetSelector
{
    const void* dispatchTable;
    void* target;
    uint32_t targetType;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142ceebd8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BGSPackageDataPointerTemplate_ctor(PackageTargetSelector* selector);

PackageTargetSelector* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    PackageTargetSelector* selector = static_cast<PackageTargetSelector*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(PackageTargetSelector), 0, false));
    if (selector)
    {
        BGSPackageDataPointerTemplate_ctor(selector);
        selector->dispatchTable = DAT_142ceebd8;
        return selector;
    }
    return 0;
}
}   // namespace f4m_1406ad840

// @f4 0x1406ad8a0
// BSTCreateFactoryManager<BSFixedString,IAIWorldLocation,16>::Destroy   bstcreatefactory.h:92
namespace f4m_1406ad8b0 {
struct BSFixedString;
struct IAIWorldLocation;

// Factory creator for world locations; Destroy is the third virtual slot.
struct WorldLocationCreator {
    virtual void ReserveSlot0() = 0;
    virtual void ReserveSlot1() = 0;
    virtual void Destroy(const IAIWorldLocation* aCreatedObject) = 0;
};

void* BSTSingletonImplicit_QInstance(void);
WorldLocationCreator* BSTFactoryManager_GetFactory(void* aManager, const BSFixedString* aIdentifier);

// BSTCreateFactoryManager<BSFixedString,IAIWorldLocation,16>::Destroy  // src: PDB 1.10.155
void BSTCreateFactoryManager_Destroy(const BSFixedString* arIdentifier, const IAIWorldLocation* apCreatedObject)
{
    void* manager = BSTSingletonImplicit_QInstance();
    WorldLocationCreator* factory = BSTFactoryManager_GetFactory(manager, arIdentifier);
    if (factory)
        factory->Destroy(apCreatedObject);
}
}   // namespace f4m_1406ad8b0

// @f4 0x1406ad8e0
// BSTDerivedCreator<BGSPackageDataBool,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad8f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad8f0
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad900
// BSTDerivedCreator<BGSPackageDataFloat,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad910 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad910
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad920
// BSTDerivedCreator<BGSPackageDataInt,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad930 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad930
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad940
// BSTDerivedCreator<BGSPackageDataLocation,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad950 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad950
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad960
// BSTDerivedCreator<BGSPackageDataLocationWrapper,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad970 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy_5(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad970
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad980
// BSTDerivedCreator<BGSPackageDataRefOLD,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad990 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy_6(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad990
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad9a0
// BSTDerivedCreator<BGSPackageDataTargetSelector,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad9b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy_7(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad9b0
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad9c0
// BGSAIWorldLocationFactory::DestroySafe   iaiworldlocation.h:148
namespace f4m_1406ad9d0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* BSTFactoryManager_GetFactory(void* a, void* b);

extern "C" void BGSAIWorldLocationFactory_DestroySafe(void* self)
{
    if (self == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *FnB8)(void*);
    void* r = reinterpret_cast<FnB8>(vtable[0xb8 / 8])(self);
    void* a = BSTSingletonImplicit_QInstance();
    void* obj = BSTFactoryManager_GetFactory(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn10)(void*, void*);
        reinterpret_cast<Fn10>(vt[0x10 / 8])(obj, self);
    }
}
}   // namespace f4m_1406ad9d0

// @f4 0x1406ada10
// IAIWorldLocationHandle::GetAsPackageLocation   iaiworldlocation.h:130
namespace f4m_1406ada20 {
// Returns zero.
int IAIWorldLocationHandle_GetAsPackageLocation() { return 0; }
}   // namespace f4m_1406ada20

// @f4 0x1406ada20
// IAITarget::GetIterInterface   iaitarget.h:92
namespace f4m_1406ada30 {
// Returns zero.
int IAITarget_GetIterInterface() { return 0; }
}   // namespace f4m_1406ada30

// @f4 0x1406ada30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:236
namespace f4m_1406ada40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1406ada40

// @f4 0x1406adab0
// BGSNamedPackageData<IAITarget>::InitItem   bgsnamedpackagedata.h:226
namespace f4m_1406adac0 {
// Does nothing (an empty override or callback).
void BGSNamedPackageData_InitItem()
{
}
}   // namespace f4m_1406adac0

// @f4 0x1406adac0
// BGSNamedPackageData<IPackageData>::InitItem   bgsnamedpackagedata.h:226
namespace f4m_1406adad0 {
// Does nothing (an empty override or callback).
void BGSNamedPackageData_InitItem_2()
{
}
}   // namespace f4m_1406adad0

// @f4 0x1406adad0
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::InitItem   bgsnamedpackagedata.h:226
namespace f4m_1406adae0 {
// Does nothing (an empty override or callback).
void BGSNamedPackageData_InitItem_3()
{
}
}   // namespace f4m_1406adae0

// @f4 0x1406adae0
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::InitItem   bgsnamedpackagedata.h:532
namespace f4m_1406adaf0 {
struct Part;
void PackageTarget_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataPointerTemplate_InitItem();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataPointerTemplate_InitItem()
{
    if (part)
        PackageTarget_InitItem(part);
}
}   // namespace f4m_1406adaf0

// @f4 0x1406adaf0
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::InitItem   bgsnamedpackagedata.h:532
namespace f4m_1406adb00 {
struct Part;
void PackageLocation_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataPointerTemplate_InitItem_2();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataPointerTemplate_InitItem_2()
{
    if (part)
        PackageLocation_InitItem(part);
}
}   // namespace f4m_1406adb00

// @f4 0x1406adb00
// IPackageData::InitLoadGame   ipackagedata.h:74
namespace f4m_1406adb10 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_InitLoadGame()
{
}
}   // namespace f4m_1406adb10

// @f4 0x1406adb10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:701
namespace f4m_1406adb20 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1406adb20

// @f4 0x1406adb30
// BGSPackageDataSaveableTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::InternalLoad   bgsnamedpackagedata.h:431
namespace f4m_1406adb40 {
enum CHUNK_ID {
    CHUNK_CNAM = 0x4d414e43
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, uint32_t aiSize);
    bool NextChunk();
};

class PackageDataInt {
public:
    void* vftable;
    uint64_t unk08;
    int32_t data;

    void BGSPackageDataSaveableTemplate_InternalLoad(TESFile* apFile);
};

// src: reasoned
void PackageDataInt::BGSPackageDataSaveableTemplate_InternalLoad(TESFile* apFile) {
    if (apFile->GetTESChunk() == CHUNK_CNAM) {
        struct DataStruct {
            int32_t data;
        } dataStruct;
        memset(&dataStruct, 0, sizeof(dataStruct));
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        this->data = dataStruct.data;
    }
}
}   // namespace f4m_1406adb40

// @f4 0x1406adb80
// BGSPackageDataSaveableTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::InternalLoad   bgsnamedpackagedata.h:431
namespace f4m_1406adb90 {
// src: RTTI BGSPackageDataSaveableTemplate<IPackageData, float, ...>, virtual slot 13
class BGSPackageDataFloatTemplate {
public:
    void* unk00;
    void* unk08;
    float unk10;

    void BGSPackageDataSaveableTemplate_InternalLoad_2(void* stream);
};

int TESFile_GetTESChunk(void* stream);
void TESFile_NextChunk(void* stream);
void TESFile_GetChunkData(void* stream, void* dst, unsigned int size);

// Loads the float value from a 'CNAM' sub-record when the stream is positioned on one.
void BGSPackageDataFloatTemplate::BGSPackageDataSaveableTemplate_InternalLoad_2(void* stream)
{
    if (TESFile_GetTESChunk(stream) == 0x4d414e43) {
        float value;
        memset(&value, 0, sizeof(value));
        TESFile_GetChunkData(stream, &value, sizeof(value));
        TESFile_NextChunk(stream);
        unk10 = value;
    }
}
}   // namespace f4m_1406adb90

// @f4 0x1406adbe0
// BGSPackageDataRefOLD::IsRefAtLocation   bgspackagedata.h:168
namespace f4m_1406adbf0 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRefOLD::BGSPackageDataRefOLD_IsRefAtLocation()
{
    return false;
}
}   // namespace f4m_1406adbf0

// @f4 0x1406adbf0
// BGSNamedPackageData<IAITarget>::Load   bgsnamedpackagedata.h:246
namespace f4m_1406adc00 {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void BSFixedString_op_shift_left(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void TESFile_NextChunk(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void BGSNamedPackageData_Load(NamedPackageRecord* record, TESFile* file) {
    if (TESFile_GetTESChunk(file) == 0x4d414e42) {
        char text[0x104];
        TESFile_GetChunkData(file, text, 0x104);
        TESFile_NextChunk(file);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        BSFixedString_op_shift_left(&name, text);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (TESFile_GetTESChunk(file) == 0x4d414e50) {
        uint32_t enabled = 0;
        TESFile_GetChunkData(file, &enabled, 4);
        TESFile_NextChunk(file);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace f4m_1406adc00

// @f4 0x1406adcd0
// BGSNamedPackageData<IPackageData>::Load   bgsnamedpackagedata.h:246
namespace f4m_1406adce0 {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void BSFixedString_op_shift_left(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void TESFile_NextChunk(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void BGSNamedPackageData_Load_2(NamedPackageRecord* record, TESFile* file) {
    if (TESFile_GetTESChunk(file) == 0x4d414e42) {
        char text[0x104];
        TESFile_GetChunkData(file, text, 0x104);
        TESFile_NextChunk(file);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        BSFixedString_op_shift_left(&name, text);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (TESFile_GetTESChunk(file) == 0x4d414e50) {
        uint32_t enabled = 0;
        TESFile_GetChunkData(file, &enabled, 4);
        TESFile_NextChunk(file);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace f4m_1406adce0

// @f4 0x1406addb0
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Load   bgsnamedpackagedata.h:246
namespace f4m_1406addc0 {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void BSFixedString_op_shift_left(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void TESFile_NextChunk(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void BGSNamedPackageData_Load_3(NamedPackageRecord* record, TESFile* file) {
    if (TESFile_GetTESChunk(file) == 0x4d414e42) {
        char text[0x104];
        TESFile_GetChunkData(file, text, 0x104);
        TESFile_NextChunk(file);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        BSFixedString_op_shift_left(&name, text);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (TESFile_GetTESChunk(file) == 0x4d414e50) {
        uint32_t enabled = 0;
        TESFile_GetChunkData(file, &enabled, 4);
        TESFile_NextChunk(file);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace f4m_1406addc0

// @f4 0x1406ade90
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::Load   bgsnamedpackagedata.h:375
namespace f4m_1406adea0 {
extern "C" {
    void BGSNamedPackageData_Load(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataBasicTemplate_Load(void* param_rcx, void* param_rdx) {
    BGSNamedPackageData_Load(param_rcx);

    void* rbx = param_rcx;
    void* rdi = param_rdx;

    void* vtable_ptr_addr = (uint8_t*)rbx - 8;
    void* vtable_ptr = *(void**)vtable_ptr_addr;

    typedef void (*VirtualFuncPtr)(void*, void*);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(*(void**)((uintptr_t)vtable_ptr + 0x60));

    func(vtable_ptr_addr, rdi);
}
}   // namespace f4m_1406adea0

// @f4 0x1406adec0
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::Load   bgsnamedpackagedata.h:375
namespace f4m_1406aded0 {
extern "C" {
    void BGSNamedPackageData_Load_2(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataBasicTemplate_Load_2(void* param_rcx, void* param_rdx) {
    BGSNamedPackageData_Load_2(param_rcx);

    const void* vtable = *(const void**)((uint8_t*)param_rcx);
    void* param_rbx = param_rdx;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(param_rcx, param_rbx);
}
}   // namespace f4m_1406aded0

// @f4 0x1406adef0
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::Load   bgsnamedpackagedata.h:375
namespace f4m_1406adf00 {
extern "C" {
    void BGSNamedPackageData_Load_2(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataBasicTemplate_Load_3(void* param_rcx, void* param_rdx) {
    BGSNamedPackageData_Load_2(param_rcx);

    const void* vtable = *(const void**)((uint8_t*)param_rcx);
    void* param_rbx = param_rdx;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(param_rcx, param_rbx);
}
}   // namespace f4m_1406adf00

// @f4 0x1406adf20
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::Load   bgsnamedpackagedata.h:546
namespace f4m_1406adf30 {
extern "C" {
    void BGSNamedPackageData_Load_2(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataPointerTemplate_Load(void* param_rcx, void* param_rdx) {
    BGSNamedPackageData_Load_2(param_rcx);

    const void* vtable = *(const void**)((uint8_t*)param_rcx);
    void* param_rbx = param_rdx;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(param_rcx, param_rbx);
}
}   // namespace f4m_1406adf30

// @f4 0x1406adf50
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::Load   bgsnamedpackagedata.h:546
namespace f4m_1406adf60 {
// The sub-object's vtable: slot 4 takes the argument.  src: reasoned name
struct SubVtbl {
    void* m_pad00[4];
    void (*slot4)(void* self, void* pArg);   // +0x20
};

// The sub-object located just before the function's receiver.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVTable;   // +0x00
};

// Prepares the receiver for the update.  src: traced callee
extern "C" void BGSNamedPackageData_Load_3(void* self, void* pArg);

// Runs the update on the owning object.
// src: RTTI (BGSPackageDataPointerTemplate, virtual function slot 2)
void BGSPackageDataPointerTemplate_Load_2(void* self, void* pArg)
{
    BGSNamedPackageData_Load_3(self, pArg);

    SubObject* pSub = (SubObject*)((char*)self - 8);
    pSub->m_pVTable->slot4(pSub, pArg);
}
}   // namespace f4m_1406adf60

// @f4 0x1406adf80
// IPackageData::LoadGame   ipackagedata.h:73
namespace f4m_1406adf90 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_LoadGame()
{
}
}   // namespace f4m_1406adf90

// @f4 0x1406adf90
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::QData   bgsnamedpackagedata.h:387
namespace f4m_1406adfa0 {
// BGSPackageDataBasicTemplate_QData: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406adfa0 {
    Handle_1406adfa0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406adfa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406adfa0 BGSPackageDataBasicTemplate_QData();
};

Handle_1406adfa0 Object_1406adfa0::BGSPackageDataBasicTemplate_QData()
{
    return Handle_1406adfa0(handle);
}
}   // namespace f4m_1406adfa0

// @f4 0x1406adfa0
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::QData   bgsnamedpackagedata.h:558
namespace f4m_1406adfb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSPackageDataPointerTemplate_QData(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406adfb0

// @f4 0x1406adfb0
// IPackageData::QIsCurrLoc   ipackagedata.h:88
namespace f4m_1406adfc0 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Always answers false for this class.
bool IPackageData::IPackageData_QIsCurrLoc()
{
    return false;
}
}   // namespace f4m_1406adfc0

// @f4 0x1406adfc0
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::QType   bgsnamedpackagedata.h:382
namespace f4m_1406adfd0 {
class BSFixedString;
extern const BSFixedString kPackageDataRefTypeName_f;

class IAITarget;
class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle;

template <class Object, class Handle>
class BSPointerHandle;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, kPackageDataRefTypeName_f, nullptr> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, kPackageDataRefTypeName_f, nullptr>::GetTypeName() const
{
    return kPackageDataRefTypeName_f;
}
}   // namespace f4m_1406adfd0

// @f4 0x1406adfd0
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::QType   bgsnamedpackagedata.h:382
namespace f4m_1406adfe0 {
class BSFixedString;
extern const BSFixedString kPackageDataIntTypeName_f;

class IPackageData;
extern const int iPackageDataIntDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName_f, &iPackageDataIntDefault> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName_f, &iPackageDataIntDefault>::GetTypeName() const
{
    return kPackageDataIntTypeName_f;
}
}   // namespace f4m_1406adfe0

// @f4 0x1406adfe0
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::QType   bgsnamedpackagedata.h:382
namespace f4m_1406adff0 {
class BSFixedString;
extern const BSFixedString kPackageDataFloatTypeName_f;

class IPackageData;
extern const float fPackageDataFloatDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName_f, &fPackageDataFloatDefault> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName_f, &fPackageDataFloatDefault>::GetTypeName() const
{
    return kPackageDataFloatTypeName_f;
}
}   // namespace f4m_1406adff0

// @f4 0x1406adff0
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::QType   bgsnamedpackagedata.h:553
namespace f4m_1406ae000 {
class BSFixedString;
extern const BSFixedString kPackageDataTargetSelectorTypeName_f;

class IPackageData;
class PackageTarget;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName_f> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName_f>::GetTypeName() const
{
    return kPackageDataTargetSelectorTypeName_f;
}
}   // namespace f4m_1406ae000

// @f4 0x1406ae000
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::QType   bgsnamedpackagedata.h:553
namespace f4m_1406ae010 {
class BSFixedString;
extern const BSFixedString kPackageDataLocationTypeName_f;

class IPackageDataAIWorldLocationHandle;
class PackageLocation;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName_f> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName_f>::GetTypeName() const
{
    return kPackageDataLocationTypeName_f;
}
}   // namespace f4m_1406ae010

// @f4 0x1406ae010
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::QTypeS   bgsnamedpackagedata.h:383
namespace f4m_1406ae020 {
extern void* kPackageDataRefTypeName_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fa8.
void* BGSPackageDataBasicTemplate_QTypeS()
{
    return &kPackageDataRefTypeName_f;
}
}   // namespace f4m_1406ae020

// @f4 0x1406ae020
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::QTypeS   bgsnamedpackagedata.h:554
namespace f4m_1406ae030 {
extern void* kPackageDataLocationTypeName_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fc8.
void* BGSPackageDataPointerTemplate_QTypeS()
{
    return &kPackageDataLocationTypeName_f;
}
}   // namespace f4m_1406ae030

// @f4 0x1406ae030
// BSTFactoryManager<BSFixedString,IBSTCreator<IPackageData>,256,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1406ae040 {
struct Obj { void* f0; void* f8; };
void BSTScatterTableBase_SetAtImpl_2(void* slot, void* b, void* pc);
// Forwards the slot and the by-reference argument to the handler.
bool BSTFactoryManager_RegisterFactory(Obj* a, void* b, void* c)
{
    BSTScatterTableBase_SetAtImpl_2(&a->f8, b, &c);
    return true;
}
}   // namespace f4m_1406ae040

// @f4 0x1406ae050
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:916
namespace f4m_1406ae060 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406ae060

// @f4 0x1406ae100
// IPackageData::RemapInterruptData   ipackagedata.h:63
namespace f4m_1406ae110 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_RemapInterruptData()
{
}
}   // namespace f4m_1406ae110

// @f4 0x1406ae110
// IPackageData::SaveGame   ipackagedata.h:72
namespace f4m_1406ae120 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_SaveGame()
{
}
}   // namespace f4m_1406ae120

// @f4 0x1406ae120
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IPackageData> const *,256,BSTScatterTableDefaultHashPolicy>::ScatterTable   bsthashmap.h:182
namespace f4m_1406ae130 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_1406ae130

// @f4 0x1406ae130
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:370
namespace f4m_1406ae140 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406ae140

// @f4 0x1406ae280
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:1077
namespace f4m_1406ae290 {
// Hash table with 256 entries of inline storage; each entry is key, value, next.
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(FixedScatterTable* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void BSTScatterTableBase_Rehash(FixedScatterTable* table);

// Inserts key/value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(FixedScatterTable* table, void** key, void* value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, &result))
    {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1406ae290

// @f4 0x1406ae360
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::Validate   bgsnamedpackagedata.h:380
namespace f4m_1406ae370 {
class IAITarget;
class TESObjectREFR;
class BSFixedString;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle;

template <class Object, class Handle>
class BSPointerHandle;

template <class Interface, class Value, const BSFixedString& TypeName, unsigned Flags>
class BGSPackageDataBasicTemplate;

extern const BSFixedString kPackageDataRefTypeName;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
typedef BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, kPackageDataRefTypeName, 0> ReferencePackageData;

bool BGSPackageDataBasicTemplate_Validate(const ReferencePackageData*)
{
    return true;
}
}   // namespace f4m_1406ae370

// @f4 0x1406ae370
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::Validate   bgsnamedpackagedata.h:380
namespace f4m_1406ae380 {
bool BGSPackageDataBasicTemplate_Validate_2(const void* /*packageData*/)
{
    return true;
}
}   // namespace f4m_1406ae380

// @f4 0x1406ae380
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::Validate   bgsnamedpackagedata.h:380
namespace f4m_1406ae390 {
class IPackageData;
class BSFixedString;
extern const BSFixedString kPackageDataFloatTypeName;
extern const float fPackageDataFloatDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

typedef BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName,
                                    &fPackageDataFloatDefault> BGSPackageDataFloat;

bool BGSPackageDataBasicTemplate_Validate_3(const BGSPackageDataFloat*)
{
    return true;
}
}   // namespace f4m_1406ae390

// @f4 0x1406ae390
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::Validate   bgsnamedpackagedata.h:551
namespace f4m_1406ae3a0 {
class BSFixedString;
class IPackageData;
class PackageTarget;
extern const BSFixedString kPackageDataTargetSelectorTypeName;

template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName> {
public:
    virtual bool BGSPackageDataPointerTemplate_Validate() const;
};

bool BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::BGSPackageDataPointerTemplate_Validate() const
{
    return true;
}
}   // namespace f4m_1406ae3a0

// @f4 0x1406ae3a0
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::Validate   bgsnamedpackagedata.h:551
namespace f4m_1406ae3b0 {
// Always true (a trivial override).
bool BGSPackageDataPointerTemplate_Validate_2()
{
    return true;
}
}   // namespace f4m_1406ae3b0

// @f4 0x142a56090
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a560a0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a560a0

// @f4 0x142a560c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a560d0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a560d0

// @f4 0x142a560d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a560e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a560e0

// @f4 0x142a560e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a560f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a560f0

// @f4 0x142a560f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a56100 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a56100

// @f4 0x142a56100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a56110 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a56110

// @f4 0x142a56110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a56120 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a56120

// @f4 0x142a56120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a56130 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a56130

// @f4 0x142a56130
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a56140 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a56140

// @f4 0x142a56150
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a56160 {
extern float DEG_1_f;
extern float DEG_15_f;

// Static initialiser: derives the scaled setting from its base value.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a56160

// @f4 0x142a56170
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a56180 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a56180

// @f4 0x142a56190
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a561a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a561a0

// @f4 0x142a561a0
// `dynamic initializer for 'autoRegBGSPackageDataBool''   bgspackagedata.cpp:532
namespace f4m_142a561b0 {
struct BSTScatterTable_142a561b0 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a561b0 {
    uint64_t pad;
    BSTScatterTable_142a561b0 table;
};

struct NoOpPreviousValueFunctor_142a561b0 {};

extern "C" {
    extern void* autoRegBGSPackageDataBool_f;
    extern uint64_t kPackageDataBoolTypeName_f;
    extern const void* DAT_142ceeed0[];
    void destroy_autoRegBGSPackageDataBool();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a561b0& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a561b0* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a561b0& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a561b0* tbl);
}

static inline void InsertEntry_142a561b0(BSTScatterTable_142a561b0* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a561b0 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a561b0
int InitCreator_142a561b0() {
    {
        void* creator = &autoRegBGSPackageDataBool_f;
        BSTFactoryManager_142a561b0& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a561b0(&mgr.table, kPackageDataBoolTypeName_f, creator);
        autoRegBGSPackageDataBool_f = const_cast<void*>(static_cast<const void*>(DAT_142ceeed0));
    }
    return atexit(destroy_autoRegBGSPackageDataBool);
}
}   // namespace f4m_142a561b0

// @f4 0x142a56270
// `dynamic initializer for 'autoRegBGSPackageDataFloat''   bgspackagedata.cpp:530
namespace f4m_142a56280 {
struct BSTScatterTable_142a56280 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56280 {
    uint64_t pad;
    BSTScatterTable_142a56280 table;
};

struct NoOpPreviousValueFunctor_142a56280 {};

extern "C" {
    extern void* autoRegBGSPackageDataFloat_f;
    extern uint64_t kPackageDataFloatTypeName_f;
    extern const void* DAT_142ceee10[];
    void destroy_autoRegBGSPackageDataFloat();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56280& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56280* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56280& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56280* tbl);
}

static inline void InsertEntry_142a56280(BSTScatterTable_142a56280* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56280 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56280
int InitCreator_142a56280() {
    {
        void* creator = &autoRegBGSPackageDataFloat_f;
        BSTFactoryManager_142a56280& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56280(&mgr.table, kPackageDataFloatTypeName_f, creator);
        autoRegBGSPackageDataFloat_f = const_cast<void*>(static_cast<const void*>(DAT_142ceee10));
    }
    return atexit(destroy_autoRegBGSPackageDataFloat);
}
}   // namespace f4m_142a56280

// @f4 0x142a56340
// `dynamic initializer for 'autoRegBGSPackageDataInt''   bgspackagedata.cpp:531
namespace f4m_142a56350 {
struct BSTScatterTable_142a56350 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56350 {
    uint64_t pad;
    BSTScatterTable_142a56350 table;
};

struct NoOpPreviousValueFunctor_142a56350 {};

extern "C" {
    extern void* autoRegBGSPackageDataInt_f;
    extern uint64_t kPackageDataIntTypeName_f;
    extern const void* DAT_142ceee70[];
    void destroy_autoRegBGSPackageDataInt();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56350& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56350* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56350& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56350* tbl);
}

static inline void InsertEntry_142a56350(BSTScatterTable_142a56350* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56350 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56350
int InitCreator_142a56350() {
    {
        void* creator = &autoRegBGSPackageDataInt_f;
        BSTFactoryManager_142a56350& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56350(&mgr.table, kPackageDataIntTypeName_f, creator);
        autoRegBGSPackageDataInt_f = const_cast<void*>(static_cast<const void*>(DAT_142ceee70));
    }
    return atexit(destroy_autoRegBGSPackageDataInt);
}
}   // namespace f4m_142a56350

// @f4 0x142a56410
// `dynamic initializer for 'autoRegBGSPackageDataLocation''   bgspackagedata.cpp:527
namespace f4m_142a56420 {
struct BSTScatterTable_142a56420 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56420 {
    uint64_t pad;
    BSTScatterTable_142a56420 table;
};

struct NoOpPreviousValueFunctor_142a56420 {};

extern "C" {
    extern void* autoRegBGSPackageDataLocation_f;
    extern uint64_t kPackageDataLocationTypeName_f;
    extern const void* DAT_142ceecf0[];
    void destroy_autoRegBGSPackageDataLocation();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56420& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56420* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56420& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56420* tbl);
}

static inline void InsertEntry_142a56420(BSTScatterTable_142a56420* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56420 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56420
int InitCreator_142a56420() {
    {
        void* creator = &autoRegBGSPackageDataLocation_f;
        BSTFactoryManager_142a56420& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56420(&mgr.table, kPackageDataLocationTypeName_f, creator);
        autoRegBGSPackageDataLocation_f = const_cast<void*>(static_cast<const void*>(DAT_142ceecf0));
    }
    return atexit(destroy_autoRegBGSPackageDataLocation);
}
}   // namespace f4m_142a56420

// @f4 0x142a564e0
// `dynamic initializer for 'autoRegBGSPackageDataLocationSelector''   bgspackagedata.cpp:539
namespace f4m_142a564f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142ceecd0[];
extern unsigned char DAT_142ceecf0[];
extern void* autoRegBGSPackageDataLocationSelector_f;
Object* BSTSingletonImplicit_QInstance_2();
void* BSTScatterTableBase_SetAtImpl_2(void*, void*, void*);
void* BSFixedString_ctor_3(void*, const char*);
void* BSFixedString_dtor(void*);
void atexit_f(void (*)());
void destroy_autoRegBGSPackageDataLocationSelector();

void init_autoRegBGSPackageDataLocationSelector()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = BSFixedString_ctor_3(&tmp, "LocationSelector");
        autoRegBGSPackageDataLocationSelector_f = DAT_142ceecd0;
        tmp2 = &autoRegBGSPackageDataLocationSelector_f;
        Object* result2 = (Object*)BSTSingletonImplicit_QInstance_2();
        BSTScatterTableBase_SetAtImpl_2(&result2->m8, result, &tmp2);
        autoRegBGSPackageDataLocationSelector_f = DAT_142ceecf0;
        BSFixedString_dtor(&tmp);
    }
    atexit_f(destroy_autoRegBGSPackageDataLocationSelector);
}
}   // namespace f4m_142a564f0

// @f4 0x142a56560
// `dynamic initializer for 'autoRegBGSPackageDataLocationWrapper''   bgspackagedata.cpp:534
namespace f4m_142a56570 {
struct BSTScatterTable_142a56570 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56570 {
    uint64_t pad;
    BSTScatterTable_142a56570 table;
};

struct NoOpPreviousValueFunctor_142a56570 {};

extern "C" {
    extern void* autoRegBGSPackageDataLocationWrapper_f;
    extern uint64_t kPackageDataLocationWrapperTypeName_f;
    extern const void* DAT_142ceef30[];
    void destroy_autoRegBGSPackageDataLocationWrapper();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56570& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56570* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56570& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56570* tbl);
}

static inline void InsertEntry_142a56570(BSTScatterTable_142a56570* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56570 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56570
int InitCreator_142a56570() {
    {
        void* creator = &autoRegBGSPackageDataLocationWrapper_f;
        BSTFactoryManager_142a56570& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56570(&mgr.table, kPackageDataLocationWrapperTypeName_f, creator);
        autoRegBGSPackageDataLocationWrapper_f = const_cast<void*>(static_cast<const void*>(DAT_142ceef30));
    }
    return atexit(destroy_autoRegBGSPackageDataLocationWrapper);
}
}   // namespace f4m_142a56570

// @f4 0x142a56630
// `dynamic initializer for 'autoRegBGSPackageDataRefOLD''   bgspackagedata.cpp:529
namespace f4m_142a56640 {
struct BSTScatterTable_142a56640 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56640 {
    uint64_t pad;
    BSTScatterTable_142a56640 table;
};

struct NoOpPreviousValueFunctor_142a56640 {};

extern "C" {
    extern void* autoRegBGSPackageDataRefOLD_f;
    extern uint64_t kPackageDataRefTypeName_f;
    extern const void* DAT_142ceedb0[];
    void destroy_autoRegBGSPackageDataRefOLD();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56640& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56640* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56640& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56640* tbl);
}

static inline void InsertEntry_142a56640(BSTScatterTable_142a56640* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56640 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56640
int InitCreator_142a56640() {
    {
        void* creator = &autoRegBGSPackageDataRefOLD_f;
        BSTFactoryManager_142a56640& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56640(&mgr.table, kPackageDataRefTypeName_f, creator);
        autoRegBGSPackageDataRefOLD_f = const_cast<void*>(static_cast<const void*>(DAT_142ceedb0));
    }
    return atexit(destroy_autoRegBGSPackageDataRefOLD);
}
}   // namespace f4m_142a56640

// @f4 0x142a56700
// `dynamic initializer for 'autoRegBGSPackageDataTargetSelector''   bgspackagedata.cpp:528
namespace f4m_142a56710 {
struct BSTScatterTable_142a56710 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56710 {
    uint64_t pad;
    BSTScatterTable_142a56710 table;
};

struct NoOpPreviousValueFunctor_142a56710 {};

extern "C" {
    extern void* autoRegBGSPackageDataTargetSelector_f;
    extern uint64_t kPackageDataTargetSelectorTypeName_f;
    extern const void* DAT_142ceed50[];
    void destroy_autoRegBGSPackageDataTargetSelector();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56710& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56710* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56710& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56710* tbl);
}

static inline void InsertEntry_142a56710(BSTScatterTable_142a56710* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56710 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56710
int InitCreator_142a56710() {
    {
        void* creator = &autoRegBGSPackageDataTargetSelector_f;
        BSTFactoryManager_142a56710& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56710(&mgr.table, kPackageDataTargetSelectorTypeName_f, creator);
        autoRegBGSPackageDataTargetSelector_f = const_cast<void*>(static_cast<const void*>(DAT_142ceed50));
    }
    return atexit(destroy_autoRegBGSPackageDataTargetSelector);
}
}   // namespace f4m_142a56710

// @f4 0x142a567d0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a567e0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a567e0

// @f4 0x142a567f0
// `dynamic initializer for 'kPackageDataBoolTypeName''   bgspackagedata.cpp:47
namespace f4m_142a56800 {
class BSFixedString;

extern BSFixedString kPackageDataBoolTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataBoolTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataBoolTypeName()
{
    BSFixedString_ctor_3(&kPackageDataBoolTypeName_f, "Bool");
    atexit_f(destroy_kPackageDataBoolTypeName);
}
}   // namespace f4m_142a56800

// @f4 0x142a56820
// `dynamic initializer for 'kPackageDataFloatTypeName''   bgspackagedata.cpp:46
namespace f4m_142a56830 {
class BSFixedString;

extern BSFixedString kPackageDataFloatTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataFloatTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataFloatTypeName()
{
    BSFixedString_ctor_3(&kPackageDataFloatTypeName_f, "Float");
    atexit_f(destroy_kPackageDataFloatTypeName);
}
}   // namespace f4m_142a56830

// @f4 0x142a56850
// `dynamic initializer for 'kPackageDataIntTypeName''   bgspackagedata.cpp:48
namespace f4m_142a56860 {
extern unsigned char kPackageDataIntTypeName_f[];
void BSFixedString_ctor_3(void*, const char*);
void atexit_f(void (*)());
void destroy_kPackageDataIntTypeName();

void init_kPackageDataIntTypeName()
{
    BSFixedString_ctor_3(kPackageDataIntTypeName_f, "Int");
    atexit_f(destroy_kPackageDataIntTypeName);
}
}   // namespace f4m_142a56860

// @f4 0x142a56880
// `dynamic initializer for 'kPackageDataLocationTypeName''   bgspackagedata.cpp:49
namespace f4m_142a56890 {
class BSFixedString;

extern BSFixedString kPackageDataLocationTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataLocationTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataLocationTypeName()
{
    BSFixedString_ctor_3(&kPackageDataLocationTypeName_f, "Location");
    atexit_f(destroy_kPackageDataLocationTypeName);
}
}   // namespace f4m_142a56890

// @f4 0x142a568b0
// `dynamic initializer for 'kPackageDataLocationWrapperTypeName''   bgspackagedata.cpp:51
namespace f4m_142a568c0 {
class BSFixedString;

extern BSFixedString kPackageDataLocationWrapperTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataLocationWrapperTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataLocationWrapperTypeName()
{
    BSFixedString_ctor_3(&kPackageDataLocationWrapperTypeName_f, "LocWrapper");
    atexit_f(destroy_kPackageDataLocationWrapperTypeName);
}
}   // namespace f4m_142a568c0

// @f4 0x142a568e0
// `dynamic initializer for 'kPackageDataRefTypeName''   bgspackagedata.cpp:45
namespace f4m_142a568f0 {
extern unsigned char kPackageDataRefTypeName_f[];
void BSFixedString_ctor_3(void*, const char*);
void atexit_f(void (*)());
void destroy_kPackageDataRefTypeName();

void init_kPackageDataRefTypeName()
{
    BSFixedString_ctor_3(kPackageDataRefTypeName_f, "Ref");
    atexit_f(destroy_kPackageDataRefTypeName);
}
}   // namespace f4m_142a568f0

// @f4 0x142a56910
// `dynamic initializer for 'kPackageDataTargetSelectorTypeName''   bgspackagedata.cpp:50
namespace f4m_142a56920 {
class BSFixedString;

extern BSFixedString kPackageDataTargetSelectorTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataTargetSelectorTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataTargetSelectorTypeName()
{
    BSFixedString_ctor_3(&kPackageDataTargetSelectorTypeName_f, "TargetSelector");
    atexit_f(destroy_kPackageDataTargetSelectorTypeName);
}
}   // namespace f4m_142a56920

// @f4 0x142bb8420
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb8430 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bb8430

// @f4 0x142bb8480
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb8490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb8490

// @f4 0x142bb8490
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bb84a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb84a0

// @f4 0x142bb84a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb84b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bb84b0

// @f4 0x142bb84b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb84c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bb84c0

// @f4 0x142bb84c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bb84d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bb84d0

// @f4 0x142bb84d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb84e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bb84e0

// @f4 0x142bb84e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb84f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb84f0

// @f4 0x142bb84f0
// `dynamic atexit destructor for 'autoRegBGSPackageDataBool''
namespace f4m_142bb8500 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataBool_f;

void destroy_autoRegBGSPackageDataBool()
{
    autoRegBGSPackageDataBool_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8500

// @f4 0x142bb8500
// `dynamic atexit destructor for 'autoRegBGSPackageDataFloat''
namespace f4m_142bb8510 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataFloat_f;

void destroy_autoRegBGSPackageDataFloat()
{
    autoRegBGSPackageDataFloat_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8510

// @f4 0x142bb8510
// `dynamic atexit destructor for 'autoRegBGSPackageDataInt''
namespace f4m_142bb8520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataInt_f;

void destroy_autoRegBGSPackageDataInt()
{
    autoRegBGSPackageDataInt_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8520

// @f4 0x142bb8520
// `dynamic atexit destructor for 'autoRegBGSPackageDataLocation''
namespace f4m_142bb8530 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataLocation_f;

void destroy_autoRegBGSPackageDataLocation()
{
    autoRegBGSPackageDataLocation_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8530

// @f4 0x142bb8530
// `dynamic atexit destructor for 'autoRegBGSPackageDataLocationSelector''
namespace f4m_142bb8540 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataLocationSelector_f;

void destroy_autoRegBGSPackageDataLocationSelector()
{
    autoRegBGSPackageDataLocationSelector_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8540

// @f4 0x142bb8540
// `dynamic atexit destructor for 'autoRegBGSPackageDataLocationWrapper''
namespace f4m_142bb8550 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataLocationWrapper_f;

void destroy_autoRegBGSPackageDataLocationWrapper()
{
    autoRegBGSPackageDataLocationWrapper_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8550

// @f4 0x142bb8550
// `dynamic atexit destructor for 'autoRegBGSPackageDataRefOLD''
namespace f4m_142bb8560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataRefOLD_f;

void destroy_autoRegBGSPackageDataRefOLD()
{
    autoRegBGSPackageDataRefOLD_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8560

// @f4 0x142bb8560
// `dynamic atexit destructor for 'autoRegBGSPackageDataTargetSelector''
namespace f4m_142bb8570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataTargetSelector_f;

void destroy_autoRegBGSPackageDataTargetSelector()
{
    autoRegBGSPackageDataTargetSelector_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8570

// @f4 0x142bb8570
// `dynamic atexit destructor for 'kPackageDataBoolTypeName''
namespace f4m_142bb8580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataBoolTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataBoolTypeName() { BSFixedString_dtor(&kPackageDataBoolTypeName_f); }
}   // namespace f4m_142bb8580

// @f4 0x142bb8580
// `dynamic atexit destructor for 'kPackageDataFloatTypeName''
namespace f4m_142bb8590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataFloatTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataFloatTypeName() { BSFixedString_dtor(&kPackageDataFloatTypeName_f); }
}   // namespace f4m_142bb8590

// @f4 0x142bb8590
// `dynamic atexit destructor for 'kPackageDataIntTypeName''
namespace f4m_142bb85a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataIntTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataIntTypeName() { BSFixedString_dtor(&kPackageDataIntTypeName_f); }
}   // namespace f4m_142bb85a0

// @f4 0x142bb85a0
// `dynamic atexit destructor for 'kPackageDataLocationTypeName''
namespace f4m_142bb85b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataLocationTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataLocationTypeName() { BSFixedString_dtor(&kPackageDataLocationTypeName_f); }
}   // namespace f4m_142bb85b0

// @f4 0x142bb85b0
// `dynamic atexit destructor for 'kPackageDataLocationWrapperTypeName''
namespace f4m_142bb85c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataLocationWrapperTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataLocationWrapperTypeName() { BSFixedString_dtor(&kPackageDataLocationWrapperTypeName_f); }
}   // namespace f4m_142bb85c0

// @f4 0x142bb85c0
// `dynamic atexit destructor for 'kPackageDataRefTypeName''
namespace f4m_142bb85d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataRefTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataRefTypeName() { BSFixedString_dtor(&kPackageDataRefTypeName_f); }
}   // namespace f4m_142bb85d0

// @f4 0x142bb85d0
// `dynamic atexit destructor for 'kPackageDataTargetSelectorTypeName''
namespace f4m_142bb85e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataTargetSelectorTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataTargetSelectorTypeName() { BSFixedString_dtor(&kPackageDataTargetSelectorTypeName_f); }
}   // namespace f4m_142bb85e0
