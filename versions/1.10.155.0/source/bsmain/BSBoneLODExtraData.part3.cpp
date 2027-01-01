#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cf8bf0
// BSBoneLODTuple::SaveBinary   bsbonelodextradata.cpp:233
namespace f4m_141cf8c00 {
struct Result
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Accumulator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(Result* result, int count);

    uint64_t total;
};

struct Source
{
    uint8_t unknown000[0x3a0];
    Accumulator* unknown3a0;
};

void NiStream_SaveFixedString(Source* source, uint8_t* data);

void BSBoneLODTuple_SaveBinary(Result* result, Source* source)
{
    Accumulator* accumulator = source->unknown3a0;
    uint64_t added = accumulator->unknown030(result, 4);
    accumulator->total += added;
    NiStream_SaveFixedString(source, &result->unknown008);
}
}   // namespace f4m_141cf8c00

// @f4 0x141cf8c50
// BSBoneLODTuple::LoadBinary   bsbonelodextradata.cpp:225
namespace f4m_141cf8c60 {
struct BinaryInput;
typedef size_t (*ReadBytes)(BinaryInput*, void*, uint32_t);

struct BinaryInput
{
    const char* dispatch;
    size_t bytesRead;

    size_t Read(void* data, uint32_t size)
    {
        return (*reinterpret_cast<const ReadBytes*>(dispatch + 0x28))(this, data, size);
    }
};

struct ObjectReader
{
    BinaryInput* Input()
    {
        return *reinterpret_cast<BinaryInput**>(reinterpret_cast<char*>(this) + 0x398);
    }
};

struct InternedName
{
    const char* text;
};

struct NamedRecord
{
    uint32_t index;
    InternedName name;
};

void NiStream_LoadFixedString(ObjectReader* reader, InternedName* name);

void BSBoneLODTuple_LoadBinary(NamedRecord* record, ObjectReader* reader)
{
    BinaryInput* input = reader->Input();
    input->bytesRead += input->Read(&record->index, sizeof(record->index));
    NiStream_LoadFixedString(reader, &record->name);
}
}   // namespace f4m_141cf8c60

// @f4 0x141cf8cb0
// BSBoneLODExtraData::CreateClone   bsbonelodextradata.cpp:60
namespace f4m_141cf8cc0 {
class BSBoneLODExtraData;

BSBoneLODExtraData* BSBoneLODExtraData_CreateClone(BSBoneLODExtraData* self)
{
    return self;
}
}   // namespace f4m_141cf8cc0

// @f4 0x141cf8cc0
// BSBoneLODExtraData::CopyMembers   bsbonelodextradata.cpp:68
namespace f4m_141cf8cd0 {
struct BSFixedString;
extern void BSFixedString_ctor(BSFixedString* name, const BSFixedString* other);
extern void BSFixedString_dtor(BSFixedString* name);

struct BSFixedString {
    const char* data;

    BSFixedString(const BSFixedString& other) { BSFixedString_ctor(this, &other); }
    ~BSFixedString() { BSFixedString_dtor(this); }
};

struct Entry141cf8cd0 {
    uint32_t id;
    BSFixedString name;
};

struct EntryList141cf8cd0 {
    char header[0x18];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void NiExtraData_CopyMembers(EntryList141cf8cd0* list, EntryList141cf8cd0* target);
extern void BSBoneLODExtraData_AddBoneLODData(EntryList141cf8cd0* target, uint32_t id, BSFixedString* name) throw();

// src: reasoned name (copies the base data, then adds every entry to the target)
void EntryList141cf8cd0_CopyTo(EntryList141cf8cd0* list, EntryList141cf8cd0* target)
{
    NiExtraData_CopyMembers(list, target);
    for (uint32_t i = 0; i < list->base.size; ++i) {
        Entry141cf8cd0 entry = static_cast<Entry141cf8cd0*>(list->allocator.data)[i];
        BSBoneLODExtraData_AddBoneLODData(target, entry.id, &entry.name);
    }
}
}   // namespace f4m_141cf8cd0

// @f4 0x141cf8e30
// BSBoneLODExtraData::LinkObject   bsbonelodextradata.cpp:109
namespace f4m_141cf8e40 {
void NiExtraData_LinkObject();

void BSBoneLODExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cf8e40

// @f4 0x141cf8e40
// BSBoneLODExtraData::RegisterStreamables   bsbonelodextradata.cpp:119
namespace f4m_141cf8e50 {
// src: modding community (Gamebryo NiStream: RegisterFixedString is vtable slot 7)
class NiStream {
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool RegisterFixedString(const BSFixedString& string);
};

// src: reasoned layout. One bone LOD entry (16 bytes): its bone name at +0x08.
struct BoneLODEntry {
    uint32_t distance;       // 00
    uint32_t unk04;
    BSFixedString boneName;  // 08
};

// src: RTTI (.?AVBSBoneLODExtraData@@); fields from this function
class BSBoneLODExtraData {
public:
    virtual ~BSBoneLODExtraData();

    void* unk08;
    void* unk10;
    BoneLODEntry* entries;   // 18 (array storage)
    uint32_t entryCapacity;  // 20
    uint32_t unk24;
    uint32_t entryCount;     // 28
};

bool NiExtraData_RegisterStreamables(BSBoneLODExtraData* data, NiStream& stream);  // NiExtraData::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSBoneLODExtraData) and RTTI.
// Registers the base extra data, then each bone name, stopping at the first that fails.
bool RegisterStreamables(BSBoneLODExtraData* data, NiStream& stream)
{
    bool result = NiExtraData_RegisterStreamables(data, stream);
    if (result) {
        BoneLODEntry* it = data->entryCount == 0 ? 0 : data->entries;
        BoneLODEntry* end = data->entryCount == 0 ? 0 : data->entries + data->entryCount;
        for (; it != end; ++it) {
            result = stream.RegisterFixedString(it->boneName);
            if (!result) {
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_141cf8e50

// @f4 0x141cf8ec0
// BSBoneLODExtraData::SaveBinary   bsbonelodextradata.cpp:138
namespace f4m_141cf8ed0 {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    char pad[0x3a0];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// BSBoneLODTuple // src: PDB 1.10.155
struct BSBoneLODTuple
{
    unsigned int uiDistance;
    BSFixedString BoneName;
};

// The game's dynamic array; the two bases are the shared header's types. // src: PDB 1.10.155
template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
};

// BSBoneLODExtraData // src: PDB 1.10.155
struct BSBoneLODExtraData
{
    char pad[0x18]; // NiExtraData base
    BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> BoneLODA;
};

// NiExtraData::SaveBinary // src: PDB 1.10.155
extern "C" void NiExtraData_SaveBinary(BSBoneLODExtraData *self, NiStream *stream);

// NiStream::SaveFixedString // src: PDB 1.10.155
extern "C" void NiStream_SaveFixedString(NiStream *stream, BSFixedString *string);

// BSBoneLODExtraData::SaveBinary // src: PDB 1.10.155
extern "C" void __fastcall BSBoneLODExtraData_SaveBinary(BSBoneLODExtraData *self, NiStream *stream)
{
    NiExtraData_SaveBinary(self, stream);
    unsigned int boneLODCount = self->BoneLODA.size;
    NiBinaryStream *ostr = stream->m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &boneLODCount, 4u);

    for (unsigned int i = 0; i < boneLODCount; ++i)
    {
        ostr = stream->m_pkOstr;
        BSFixedString *entry = (BSFixedString *)((char *)self->BoneLODA.data + (uint64_t)i * 16);
        ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, entry, 4u);
        NiStream_SaveFixedString(stream, entry + 1);
    }
}
}   // namespace f4m_141cf8ed0

// @f4 0x141cf8f70
// BSBoneLODExtraData::IsEqual   bsbonelodextradata.cpp:156
namespace f4m_141cf8f80 {
void NiExtraData_IsEqual();

void BSBoneLODExtraData_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}
}   // namespace f4m_141cf8f80

// @f4 0x141cf9060
// BSBoneLODExtraData::BSBoneLODExtraData   bsbonelodextradata.cpp:31
namespace f4m_141cf9070 {
// Stand-in for the NiExtraData base object (0x18 bytes).
struct NiExtraData {
    NiExtraData();
    virtual ~NiExtraData();
    unsigned char pad[0x10];
};

// The BoneLODA array's two storage helpers; its constructor is inlined into
// the enclosing constructor by the compiler.
struct BoneLODArray {
    BSTArrayHeapAllocator allocator; // +0x00 (this+0x18)
    BSTArrayBase arrayBase;          // +0x10 (this+0x28)
    BoneLODArray();
};

// BSBoneLODExtraData: NiExtraData base at +0x00, BoneLODA at +0x18.
struct BSBoneLODExtraData : NiExtraData {
    BoneLODArray BoneLODA;
    BSBoneLODExtraData();
};

extern "C" {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);
void NiExtraData_SetName(void* self, const char* data);
extern char BSBoneLODExtraData_TagS[];
}

BoneLODArray::BoneLODArray()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&arrayBase);
}

// src: PC_PDB_2019 0x141cf9070
BSBoneLODExtraData::BSBoneLODExtraData()
{
    NiExtraData_SetName(this, BSBoneLODExtraData_TagS);
}
}   // namespace f4m_141cf9070

// @f4 0x141cf90c0
// BSBoneLODExtraData::~BSBoneLODExtraData   bsbonelodextradata.cpp:37
namespace f4m_141cf90d0 {
// Stand-in for the base extra-data class; its destructor is NiExtraData_dtor.
class NiExtraData_FUN_141b96670
{
public:
    virtual ~NiExtraData_FUN_141b96670();

    char pad08[0x18 - 0x8];
};

// Stand-in for the member at 0x18; its destructor is BSTArray_dtor.
class BoneLODList_FUN_141cf9550
{
public:
    ~BoneLODList_FUN_141cf9550() throw();

    void* data[2];
};

// src: RTTI (vtable ??_7BSBoneLODExtraData@@6B@)
class BSBoneLODExtraData : public NiExtraData_FUN_141b96670
{
public:
    virtual ~BSBoneLODExtraData();

    BoneLODList_FUN_141cf9550 bones;   // 0x18
};

BSBoneLODExtraData::~BSBoneLODExtraData()
{
}
}   // namespace f4m_141cf90d0

// @f4 0x141cf9220
// CreateNS_BSBoneLODExtraData::Create   bsbonelodextradata.cpp:174
namespace f4m_141cf9230 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBoneLODExtraData_CreateObject();

void CreateNS_BSBoneLODExtraData_Create(void)
{
    BSBoneLODExtraData_CreateObject();
    return;
}
}   // namespace f4m_141cf9230

// @f4 0x141cf9290
// FindFirstGreaterEqualSorted<BSBoneLODTuple,ArrayQuickSortFunctor<BSBoneLODTuple>,BSTArrayHeapAllocator,BSBoneLODTuple>   bstarrayalg.inl:262
namespace f4m_141cf92a0 {
class IProcedureTreeExecState;

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted_f(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x141cf92a0
template unsigned int FindFirstGreaterEqualSorted_f<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace f4m_141cf92a0

// @f4 0x141cf9310
// FindFirstGreaterEqualSorted<BSBoneLODTuple,ArrayQuickSortFunctor<BSBoneLODTuple>,BSTArrayHeapAllocator,BSBoneLODTuple>   bstarrayalg.inl:210
namespace f4m_141cf9320 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
class IProcedureTreeExecState;
class BGSProcedureTreeSimultaneousExecState
{
public:
    struct ChildInfo
    {
        bool operator>(const ChildInfo& arOther) const { return iIndex > arOther.iIndex; }
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted_141cf9320(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x141cf9320
template <>
unsigned int FindFirstGreaterEqualSorted_141cf9320<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray, const BGSProcedureTreeSimultaneousExecState::ChildInfo& arKey, const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_141cf9320

// @f4 0x141cf93b0
// SortedInsert<BSBoneLODTuple,ArrayQuickSortFunctor<BSBoneLODTuple>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_141cf93c0 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_141cf93c0

// @f4 0x141cf93f0
// SortedInsert<BSBoneLODTuple,BSTArrayHeapAllocator>   bstarrayalg.inl:346
namespace f4m_141cf9400 {
class BSFixedString {
    const char* data;
};
class BSBoneLODTuple {
    unsigned distance;
    BSFixedString boneName;
public:
    bool operator>(const BSBoneLODTuple& other) const { return distance > other.distance; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141cf9400
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>&, const BSBoneLODTuple&);
}   // namespace f4m_141cf9400

// @f4 0x141cf94f0
// BSBoneLODTuple::BSBoneLODTuple   bsbonelodextradata.h:44
namespace f4m_141cf9500 {
void* BSFixedString_ctor(void* self, const void* src) throw();

struct Obj_FUN_141cf9500
{
    uint32_t id;
    void* sub;
};

Obj_FUN_141cf9500* BSBoneLODTuple_ctor_2(Obj_FUN_141cf9500* self, uint32_t newId, const void* src) throw()
{
    self->id = newId;
    BSFixedString_ctor(&self->sub, src);
    return self;
}
}   // namespace f4m_141cf9500

// @f4 0x141cf9680
// BSBoneLODExtraData::`scalar deleting destructor'
namespace f4m_141cf9690 {
// BSBoneLODExtraData vftable  // src: RTTI
extern const unsigned char DAT_142e33ad8[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BSBoneLODExtraData  // src: PDB 1.10.155
struct BSBoneLODExtraData {
    const unsigned char* vftable;  // 0x00
    char pad_08[0x10];             // 0x08 - 0x17 (padding to BoneLODA at 0x18)
};

// BSTArray<BSBoneLODTuple,BSTArrayHeapAllocator>::~BSTArray  // src: PDB 1.10.155
void BSTArray_dtor(void* pBoneLODA);
// NiExtraData::~NiExtraData  // src: PDB 1.10.155
void NiExtraData_dtor(BSBoneLODExtraData* thisObj);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, bool zero);

// BSBoneLODExtraData::`scalar deleting destructor'  // src: PDB 1.10.155
BSBoneLODExtraData* BSBoneLODExtraData_scalar_deleting_destructor(BSBoneLODExtraData* thisObj, int flags)
{
    thisObj->vftable = DAT_142e33ad8;
    BSTArray_dtor((char*)thisObj + 0x18);
    NiExtraData_dtor(thisObj);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisObj, false);
    }
    return thisObj;
}
}   // namespace f4m_141cf9690

// @f4 0x142af54f0
// `dynamic initializer for 'BSBoneLODExtraData::TagS''   bsbonelodextradata.cpp:27
namespace f4m_142af5500 {
class BSFixedString;

extern BSFixedString BSBoneLODExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSBoneLODFixedString()
{
    BSFixedString_ctor_2(&BSBoneLODExtraData_TagS, "BSBoneLOD");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af5500

// @f4 0x142af5520
// `dynamic initializer for 'BSBoneLODExtraData::ms_RTTI''   bsbonelodextradata.cpp:24
namespace f4m_142af5530 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBoneLODExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBoneLODExtraData type by name.  src: STRING "BSBoneLODExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBoneLODExtraData_ms_RTTI, "BSBoneLODExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af5530

// @f4 0x142bfebd0
// `dynamic atexit destructor for 'BSBoneLODExtraData::TagS''
namespace f4m_142bfebe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBoneLODExtraData_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSBoneLODExtraData_TagS); }
}   // namespace f4m_142bfebe0
