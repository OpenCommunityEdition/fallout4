#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfb6c0
// BSReference::LoadBinary   bsreference.cpp:66
namespace f4m_141cfb6d0 {
// The load stream (virtual 0x48 registers a loaded object).
class FUN_141cfb6d0_Stream
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08();
    virtual void Register(void* object); // 0x48

    void  NiStream_LoadCString(void* id);  // reads a link id
    void* BSStream_GetObjectReference(void* id);  // resolves a link id
};

// Reasoned: a node that loads its base data and a link to another object.
struct FUN_141cfb6d0_Node
{
    void NiObject_LoadBinary(FUN_141cfb6d0_Stream* stream); // the base load
    void BSReference_LoadBinary(FUN_141cfb6d0_Stream* stream);

    uint8_t unk00[0x10];
    void*   link; // 0x10
};

void FUN_141cfb6d0_Node::BSReference_LoadBinary(FUN_141cfb6d0_Stream* stream)
{
    NiObject_LoadBinary(stream);
    stream->NiStream_LoadCString(&link);
    void* object = stream->BSStream_GetObjectReference(link);
    if (object)
        stream->Register(object);
}
}   // namespace f4m_141cfb6d0

// @f4 0x141cfb710
// BSReference::LinkObject   bsreference.cpp:95
namespace f4m_141cfb720 {
class BSReference;

void BSReference_LinkObject(BSReference*)
{
}
}   // namespace f4m_141cfb720

// @f4 0x141cfb720
// BSReference::RegisterStreamables   bsreference.cpp:104
namespace f4m_141cfb730 {
class BSReference;

bool BSReference_RegisterStreamables(const BSReference*)
{
    return true;
}
}   // namespace f4m_141cfb730

// @f4 0x141cfb730
// BSReference::SaveBinary   bsreference.cpp:113
namespace f4m_141cfb740 {
extern "C" {
    void NiObject_SaveBinary(void* param);
    void NiStream_SaveCString(void* param1, void* param2);
}

void BSReference_SaveBinary(void* param_rcx, void* param_rdx) {
    NiObject_SaveBinary(param_rcx);
    void* arg_rdx = *(void**)((uint8_t*)param_rcx + 0x10);
    NiStream_SaveCString(param_rdx, arg_rdx);
}
}   // namespace f4m_141cfb740

// @f4 0x141cfb770
// BSReference::IsEqual   bsreference.cpp:128
namespace f4m_141cfb780 {
uint64_t NiObject_IsEqual();

bool BSReference_IsEqual(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiObject_IsEqual();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value2 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
            if (!(value3 == 0)) {
                const uint32_t callResult2 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(value2), reinterpret_cast<const char*>(value3)));
                return callResult2 == 0;
            }
            return static_cast<bool>(0);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_141cfb780

// @f4 0x141cfb7d0
// BSReference::CreateObject   bsreference.cpp:51
namespace f4m_141cfb7e0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class RefBase_FUN_141b94ee0
{
public:
    RefBase_FUN_141b94ee0() throw();
    virtual ~RefBase_FUN_141b94ee0();
    char pad08[0x10 - 0x8];
};

class BSReference : public RefBase_FUN_141b94ee0
{
public:
    BSReference() throw() : target(0) {}
    virtual ~BSReference();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    static BSReference* BSReference_CreateObject();

    void* target;       // 0x10
};

BSReference* BSReference::BSReference_CreateObject()
{
    return new BSReference();
}
}   // namespace f4m_141cfb7e0

// @f4 0x141cfb840
// BSReference::SetName   bsreference.cpp:32
namespace f4m_141cfb850 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct NamedBlock {
    void BSReference_SetName(const char* text);

    uint8_t unk00[0x10];
    char* name;
};

// Replaces the block's name with a heap copy of text.
void NamedBlock::BSReference_SetName(const char* text) {
    char* old = name;
    GetMemoryManager().Deallocate(old, false);
    name = 0;
    if (text) {
        size_t length = strlen(text);
        name = static_cast<char*>(GetMemoryManager().Allocate(length + 1, 0, false));
        if (name) {
            strcpy_s(name, length + 1, text);
        }
    }
}
}   // namespace f4m_141cfb850

// @f4 0x141cfb910
// BSNodeReferences::LoadBinary   bsreference.cpp:163
namespace f4m_141cfb920 {
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadMultipleLinkIDs(void*);

void BSNodeReferences_LoadBinary(void* apArg1, void* apArg2)
{
    NiObject_LoadBinary(apArg1, apArg2);
    NiStream_ReadMultipleLinkIDs(apArg2);
}
}   // namespace f4m_141cfb920

// @f4 0x141cfb940
// BSNodeReferences::LinkObject   bsreference.cpp:179
namespace f4m_141cfb950 {
struct ObjectStream;
struct SceneObject;
struct SceneNode;

typedef void (*AttachChild)(SceneNode* node, SceneObject* child, bool firstAvailable);

struct SceneNode
{
    const AttachChild* dispatch;
};

struct NodeReferenceStorage
{
    void* entries;
    uint32_t size;
    uint32_t capacity;
};

struct NodeReferences
{
    void* dispatch;
    uint32_t referenceCount;
    NodeReferenceStorage references;

    void BSNodeReferences_LinkObject(ObjectStream* stream);
};

void NiObject_LinkObject(NodeReferences* references, ObjectStream* stream);
uint32_t NiStream_GetNumberOfLinkIDs(ObjectStream* stream);
void NiTArray_SetSize(NodeReferenceStorage* references, uint32_t count);
void* NiStream_GetObjectFromLinkID(ObjectStream* stream);

void NodeReferences::BSNodeReferences_LinkObject(ObjectStream* stream)
{
    NiObject_LinkObject(this, stream);
    const uint32_t linkCount = NiStream_GetNumberOfLinkIDs(stream);
    if (linkCount)
    {
        NiTArray_SetSize(&references, linkCount);
        const uint32_t pairs = linkCount >> 1;
        if (pairs)
        {
            size_t pairCount = pairs;
            do
            {
                SceneNode* node = static_cast<SceneNode*>(NiStream_GetObjectFromLinkID(stream));
                SceneObject* child = static_cast<SceneObject*>(NiStream_GetObjectFromLinkID(stream));
                if (node && child)
                    node->dispatch[58](node, child, false);
            } while (--pairCount);
        }
    }
}
}   // namespace f4m_141cfb950

// @f4 0x141cfb9d0
// BSNodeReferences::RegisterStreamables   bsreference.cpp:211
namespace f4m_141cfb9e0 {
void NiObject_RegisterStreamables();

void BSNodeReferences_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141cfb9e0

// @f4 0x141cfb9e0
// BSNodeReferences::SaveBinary   bsreference.cpp:220
namespace f4m_141cfb9f0 {
class NiObject;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28();
    virtual uint64_t Write(const void* apBuffer, uint32_t auiBytes);

    uint64_t uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28();
    virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48(); virtual void V50();
    virtual void SaveLinkID(const NiObject* apObject);

    unsigned char pad008[0x398];
    NiBinaryStream* pOstr;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& arStream);
    unsigned char pad08[0x8];
};

struct BSNodeReferenceEntry : public NiObject {
    unsigned char pad10[0x18];
    NiObject* pTarget;
};

class BSNodeReferences : public NiObject {
public:
    virtual void SaveBinary(NiStream& arStream);

    void* pUnk10;
    BSNodeReferenceEntry** ppEntries;
    uint32_t uiPad20;
    uint16_t usCount;
};

// src: PC_PDB_2019 0x141cfb9f0
void BSNodeReferences::SaveBinary(NiStream& arStream)
{
    NiObject::SaveBinary(arStream);
    unsigned int uiCount = usCount;
    NiBinaryStream* pOstr = arStream.pOstr;
    unsigned int uiLinks = uiCount * 2;
    pOstr->uiAbsoluteCurrentPos += pOstr->Write(&uiLinks, 4);
    for (unsigned int i = 0; i < uiCount; ++i) {
        BSNodeReferenceEntry* pEntry = ppEntries[i];
        if (pEntry) {
            arStream.SaveLinkID(pEntry->pTarget);
            arStream.SaveLinkID(pEntry);
        }
    }
}
}   // namespace f4m_141cfb9f0

// @f4 0x141cfba80
// BSNodeReferences::IsEqual   bsreference.cpp:249
namespace f4m_141cfba90 {
class BSNodeReferences;

bool BSNodeReferences_IsEqual(const BSNodeReferences*)
{
    return false;
}
}   // namespace f4m_141cfba90

// @f4 0x141cfba90
// BSNodeReferences::CreateObject   bsreference.cpp:151
namespace f4m_141cfbaa0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class NiObjectBase_FUN_141b94ee0 {
public:
    NiObjectBase_FUN_141b94ee0() throw();
    virtual ~NiObjectBase_FUN_141b94ee0();
    uint32_t refCount;
};

class NiAVObject;

template <class T>
struct NiTPrimitiveArrayFields {
    NiTPrimitiveArrayFields() throw()
    {
        growBy = 0x10000;
        size = 0;
        data = 0;
    }
    T* data;
    uint32_t size;
    uint32_t growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTPrimitiveArrayFields<T> {
public:
    NiTPrimitiveArray() throw() {}
    virtual ~NiTPrimitiveArray();
};

// src: RTTI (class name)
class BSNodeReferences : public NiObjectBase_FUN_141b94ee0 {
public:
    BSNodeReferences() throw() {}
    virtual ~BSNodeReferences();
    NiTPrimitiveArray<NiAVObject*> nodes;
};

BSNodeReferences* BSNodeReferences_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(BSNodeReferences), 0, false);
    if (memory)
        return new (memory) BSNodeReferences;
    return 0;
}
}   // namespace f4m_141cfbaa0

// @f4 0x141cfbb20
// BSNodeReferences::AddParentRef   bsreference.cpp:262
namespace f4m_141cfbb30 {
struct NiRTTI {
    const char* m_name;
    const NiRTTI* m_base;
};

extern "C" const NiRTTI NiAVObject_ms_RTTI;  // NiAVObject RTTI.

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* type) const {
        for (const NiRTTI* candidate = GetRTTI(); candidate; candidate = candidate->m_base) {
            if (candidate == type)
                return true;
        }
        return false;
    }
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
    void* m_spControllers;
    void* m_extraData;
};

class NiNode;
class NiAVObject : public NiObjectNET {
public:
    NiNode* GetParent() const { return m_pkParent; }

private:
    NiNode* m_pkParent;
};

class NiNode : public NiAVObject {};

class BSStream {
public:
    NiObjectNET* GetObjectReference(const char* name);
};

template <class T> class NiTMallocInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int size);

    void SetAtGrow(unsigned int index, const T& element) {
        if (index >= m_usMaxSize)
            SetSize(index + m_usGrowBy);
        if (index >= m_usSize) {
            ++m_usESize;
            m_usSize = static_cast<unsigned short>(index + 1);
        } else if (!m_pBase[index]) {
            ++m_usESize;
        }
        m_pBase[index] = element;
    }

    void Add(const T& element) { SetAtGrow(m_usSize, element); }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class BSNodeReferences : public NiObject {
protected:
    bool AddParentRef(BSStream& stream, NiObject* object);

private:
    NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> m_parentReferences;
};

// src: PC_PDB_2019 0x141cfbb30
bool BSNodeReferences::AddParentRef(BSStream& stream, NiObject* object) {
    if (object) {
        NiAVObject* child = object->IsKindOf(&NiAVObject_ms_RTTI) ? static_cast<NiAVObject*>(object) : nullptr;
        if (child) {
            NiNode* parent = child->GetParent();
            if (parent && stream.GetObjectReference(parent->GetName().QString())) {
                m_parentReferences.Add(child);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141cfbb30

// @f4 0x141cfbc20
// CreateNS_BSReference::Create   bsreference.cpp:54
namespace f4m_141cfbc30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSReference_CreateObject();

void CreateNS_BSReference_Create(void)
{
    BSReference_CreateObject();
    return;
}
}   // namespace f4m_141cfbc30

// @f4 0x141cfbc30
// CreateNS_BSNodeReferences::Create   bsreference.cpp:154
namespace f4m_141cfbc40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSNodeReferences_CreateObject();

void CreateNS_BSNodeReferences_Create(void)
{
    BSNodeReferences_CreateObject();
    return;
}
}   // namespace f4m_141cfbc40

// @f4 0x141cfbc40
// BSReference::BSReference   bsreference.h:54
namespace f4m_141cfbc50 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* DAT_142e32838[];
void NiObject_ctor(Object* apThis);

Object* BSReference_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e32838;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141cfbc50

// @f4 0x141cfbc70
// NiTArray<NiAVObject *,NiTMallocInterface<NiAVObject *> >::Add   nitarray.inl:203
namespace f4m_141cfbc80 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize(unsigned int capacity);
    void NiTArray_SetAt(unsigned int index, char*& element);
    unsigned int NiTArray_Add(char*& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_Add(char*& element)
{
    unsigned int index = size;
    if (index >= capacity)
        NiTArray_SetSize(index + growth);
    NiTArray_SetAt(index, element);
    return index;
}
}   // namespace f4m_141cfbc80

// @f4 0x141cfbcf0
// NiTArray<NiAVObject *,NiTMallocInterface<NiAVObject *> >::SetAt   nitarray.inl:151
namespace f4m_141cfbd00 {
// src: New Vegas Pointer-array NiTArray_SetAt with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void NiTArray_SetAt(unsigned int uiIndex, char* const& element);
};
void PointerArray::NiTArray_SetAt(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace f4m_141cfbd00

// @f4 0x141cfbd60
// NiTArray<NiAVObject *,NiTMallocInterface<NiAVObject *> >::SetAtGrow   nitarray.inl:189
namespace f4m_141cfbd70 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize(unsigned int capacity);
    void NiTArray_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_SetAtGrow(unsigned int index, char* const& element)
{
    if (index >= capacity)
        NiTArray_SetSize(index + growth);
    NiTArray_SetAt(index, element);
    return index;
}
}   // namespace f4m_141cfbd70

// @f4 0x141cfbdb0
// NiTArray<NiAVObject *,NiTMallocInterface<NiAVObject *> >::SetSize   nitarray.inl:77
namespace f4m_141cfbdc0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_141cfbdc0

// @f4 0x142af5850
// `dynamic initializer for 'BSNodeReferences::ms_RTTI''   bsreference.cpp:25
namespace f4m_142af5860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNodeReferences_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNodeReferences type by name.  src: STRING "BSNodeReferences"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSNodeReferences_ms_RTTI, "BSNodeReferences", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af5860

// @f4 0x142af5870
// `dynamic initializer for 'BSReference::ms_RTTI''   bsreference.cpp:24
namespace f4m_142af5880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSReference_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSReference type by name.  src: STRING "BSReference"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&BSReference_ms_RTTI, "BSReference", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af5880
