#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include <stddef.h>
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x141b975c0
// NiObjectNET::RegisterStreamables   niobjectnet.cpp:379
namespace f4m_141b975d0 {
class NiObjectNETStream;

// src: Gamebryo (NiObject: RegisterStreamables is vtable slot 29)
class NiObjectNETExtra {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual bool v29(NiObjectNETStream& stream);
};

// src: Gamebryo (NiStream: slot 7 registers a fixed string)
class NiObjectNETStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual bool v07(const void* name);
};

// src: RTTI (.?AVNiObjectNET@@); the fields this function registers
struct NiObjectNETStreamView {
    uint8_t unk00[0x10];
    uint8_t name[8];               // 10 (a BSFixedString)
    NiObjectNETExtra* controller;  // 18
    void* extraData;               // 20
};

bool NiObject_RegisterStreamables(NiObjectNETStreamView* object, NiObjectNETStream& stream);   // NiObject::RegisterStreamables
void NiExtraDataContainer_RegisterStreamables(void* extraData, NiObjectNETStream& stream);                 // registers the extra data

// src: RTTI (slot 29 of NiObjectNET's vtable) and Gamebryo (NiObjectNET::RegisterStreamables): the base object, the
// name, the extra data and the controller.
bool RegisterStreamables(NiObjectNETStreamView* object, NiObjectNETStream& stream)
{
    if (!NiObject_RegisterStreamables(object, stream)) {
        return false;
    }
    if (!stream.v07(object->name)) {
        return false;
    }
    if (object->extraData) {
        NiExtraDataContainer_RegisterStreamables(object->extraData, stream);
    }
    if (object->controller) {
        object->controller->v29(stream);
    }
    return true;
}
}   // namespace f4m_141b975d0

// @f4 0x141b97810
// NiObjectNET::SetName   niobjectnet.cpp:109
namespace f4m_141b97820 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSFixedString_op_assign_2(void*);

void NiObjectNET_SetName_2(Object* apArg1)
{
    BSFixedString_op_assign_2(&apArg1->m10);
}
}   // namespace f4m_141b97820

// @f4 0x141b978b0
// NiObjectNET::AddExtraData   niobjectnet.cpp:177
namespace f4m_141b978c0 {
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142e147b4[];  // "ED%03u"
extern const char DAT_142e147c0[];  // "ExtraData"

// src: PDB 1.10.155
const struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: F4SE
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: PDB 1.10.155
class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;
};

// src: PDB 1.10.155
template <unsigned int SIZE>
class BSStaticStringT
{
public:
    BSStaticStringT()
        : pString(nullptr)
        , sLen(0)
        , sMaxLen(0)
    {
    }

    char m_acBuffer[SIZE];
    char* pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

// src: PDB 1.10.155
class NiObjectNET : public NiObject
{
public:
    bool AddExtraData(NiExtraData* pkExtra);

    BSFixedString m_kName;
    void* m_spControllers;
    void* pExtra;
};

void BSsprintf_f(char* pcBuffer, size_t uiSize, const char* pcFormat, ...);  // BSsprintf
bool BSStringT_Set(void* pString, const char* pcText, size_t uiLength);       // BSStringT<char,256,FixedLengthMemoryManagementPol>::Set
unsigned short NiObjectNET_GetExtraDataSize(const NiObjectNET* pObject);                     // NiObjectNET::GetExtraDataSize
void* BSFixedString_ctor(void* pString, const char* pcText);                       // BSFixedString::BSFixedString
void BSFixedString_dtor(void* pString);                                            // BSFixedString::~BSFixedString
unsigned int BSFixedString_QLength(const void* pString);                              // BSFixedString::QLength
const BSFixedString* NiExtraData_GetName(NiExtraData* pkExtra);                     // NiExtraData::GetName
void NiExtraData_SetName(NiExtraData* pkExtra, const void* pkName);                 // NiExtraData::SetName
bool NiObjectNET_InsertExtraData(NiObjectNET* pObject, NiExtraData* pkExtra);               // NiObjectNET::InsertExtraData
void* BSStringT_op_add(void* pString, const char* pcText);                       // BSStringT<char,256,FixedLengthMemoryManagementPol>::operator+=

bool NiObjectNET::AddExtraData(NiExtraData* pkExtra)
{
    if (pkExtra == nullptr)
        return false;

    if (BSFixedString_QLength(NiExtraData_GetName(pkExtra)) == 0)
    {
        const char* pcName = pkExtra->GetRTTI()->m_pcName;
        if (pcName != nullptr && strlen(pcName) != 0)
        {
            unsigned __int16 usExtraDataSize = NiObjectNET_GetExtraDataSize(this);
            BSStaticStringT<256> tstring;
            char pcSuffix[6];
            BSsprintf_f(pcSuffix, sizeof(pcSuffix), DAT_142e147b4, usExtraDataSize);

            const char* pcFound = strstr(pcName, DAT_142e147c0);
            unsigned int uiLength = (pcFound > pcName) ? (unsigned int)(pcFound - pcName) : 0;
            BSStringT_Set(&tstring, pcName, uiLength);
            BSStringT_op_add(&tstring, pcSuffix);

            const char* pcText = (tstring.pString != nullptr) ? tstring.pString : (const char*)DAT_142c4bb83;
            BSFixedString kName;
            void* pkName = BSFixedString_ctor(&kName, pcText);
            NiExtraData_SetName(pkExtra, pkName);
            BSFixedString_dtor(&kName);
        }
    }

    return NiObjectNET_InsertExtraData(this, pkExtra);
}
}   // namespace f4m_141b978c0

// @f4 0x141b97a50
// NiObjectNET::RemoveExtraData   niobjectnet.cpp:235
namespace f4m_141b97a60 {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject {
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraDataContainer* extraData;

    bool RemoveExtraData(const BSFixedString& key);
};

class NiExtraDataContainer {
    friend class NiObjectNET;
protected:
    bool RemoveExtra(const BSFixedString& key);
};

// src: PC_PDB_2019 0x141b97a60
bool NiObjectNET::RemoveExtraData(const BSFixedString& key)
{
    if (!key.QLength())
        return false;
    return extraData ? extraData->RemoveExtra(key) : false;
}
}   // namespace f4m_141b97a60

// @f4 0x141b97ad0
// NiObjectNET::RemoveAllExtraData   niobjectnet.cpp:253
namespace f4m_141b97ae0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Sub_141b97ae0 {
    uint8_t unk00[0x18];
    BSReadWriteLock lock18;
};

struct Obj_141b97ae0 {
    uint8_t unk00[0x20];
    Sub_141b97ae0* ptr20;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSTArray_dtor(Sub_141b97ae0* s);
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* p);
}

void NiObjectNET_RemoveAllExtraData(Obj_141b97ae0* self) {
    Sub_141b97ae0* s = self->ptr20;
    if (s) {
        {
            AutoWriteLock guard(&s->lock18);
        }
        BSTArray_dtor(s);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(s, false);
        self->ptr20 = 0;
    }
}
}   // namespace f4m_141b97ae0

// @f4 0x141b97b60
// NiObjectNET::PrependController   niobjectnet.cpp:265
namespace f4m_141b97b70 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_141b97b70
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;
};

struct RefPtr_141b97b70
{
    RefPtr_141b97b70& operator=(RefObject_141b97b70* other)
    {
        RefObject_141b97b70* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefObject_141b97b70* object;
};

struct Child_141b97b70 : public RefObject_141b97b70
{
    char pad0C[0x40 - 0x10];
    RefPtr_141b97b70 owner;         // 0x40
};

struct Parent_141b97b70
{
    char pad00[0x18];
    RefPtr_141b97b70 child;         // 0x18
    void NiObjectNET_PrependController(Child_141b97b70* newChild, void* unused);
};

void Parent_141b97b70::NiObjectNET_PrependController(Child_141b97b70* newChild, void* unused)
{
    if (newChild)
    {
        newChild->owner = child.object;
        child = newChild;
    }
}
}   // namespace f4m_141b97b70

// @f4 0x142aee9e0
// `dynamic initializer for 'NiObjectNET::ms_RTTI''   niobjectnet.cpp:24
namespace f4m_142aee9f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiObjectNET_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiObjectNET type by name.  src: STRING "NiObjectNET"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiObjectNET_ms_RTTI, "NiObjectNET", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aee9f0
