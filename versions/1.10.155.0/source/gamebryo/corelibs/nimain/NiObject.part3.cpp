#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <windows.h>
#include <new>

// @f4 0x141b94980
// NiObject::CreateClone   niobject.cpp:150
namespace f4m_141b94990 {
class BGSRetargetOnDeleteExtraData;

BGSRetargetOnDeleteExtraData* NiObject_CreateClone(BGSRetargetOnDeleteExtraData* self)
{
    return self;
}
}   // namespace f4m_141b94990

// @f4 0x141b94990
// NiObject::CopyMembers   niobject.cpp:174
namespace f4m_141b949a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

void BSCRC32_GenerateCRC(void*, void*, int);
unsigned char BSTScatterTableKernel_SetAt(Object2*, void*, unsigned int, void*, void*, void*);
void BSTScatterTableBase_Rehash(Object2*);

void NiObject_CopyMembers(void* apArg1, void* apArg2, Object* apArg3)
{
    void* tmp;
    uint32_t tmp2;
    char tmp3;
    tmp = apArg1;
    Object2* sub = (Object2*)&apArg3->m8;
    BSCRC32_GenerateCRC(&tmp2, apArg1, 0);
    int value2 = tmp2;
    if (0 == (BSTScatterTableKernel_SetAt(sub, sub->m20, tmp2, &tmp, &apArg2, &tmp3)))
    {
        do
        {
            BSTScatterTableBase_Rehash(sub);
        } while (0 == (BSTScatterTableKernel_SetAt(sub, sub->m20, value2, &tmp, &apArg2, &tmp3)));
    }
}
}   // namespace f4m_141b949a0

// @f4 0x141b94a30
// NiObject::LoadBinary   niobject.cpp:251
namespace f4m_141b94a40 {
class BSPortal;

// src: RTTI (slot 27 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiObject_LoadBinary(BSPortal* object)
{
}
}   // namespace f4m_141b94a40

// @f4 0x141b94a40
// NiObject::LinkObject   niobject.cpp:255
namespace f4m_141b94a50 {
class BSPortal;

// src: RTTI (slot 28 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiObject_LinkObject(BSPortal* object)
{
}
}   // namespace f4m_141b94a50

// @f4 0x141b94a50
// NiObject::RegisterStreamables   niobject.cpp:263
namespace f4m_141b94a60 {
// Registers an object with a stream for saving.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();
    bool NiObject_RegisterStreamables(NiStream& stream);   // NiObject::RegisterStreamables (src: CommonLibF4 NiObject.h, slot 1D)
};

bool NiObject::NiObject_RegisterStreamables(NiStream& stream)
{
    return stream.RegisterSaveObject(this);
}
}   // namespace f4m_141b94a60

// @f4 0x141b94a70
// NiObject::SaveBinary   niobject.cpp:271
namespace f4m_141b94a80 {
class BSPortal;

// src: RTTI (slot 30 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiObject_SaveBinary(BSPortal* object)
{
}
}   // namespace f4m_141b94a80

// @f4 0x141b94a80
// NiObject::IsEqual   niobject.cpp:285
namespace f4m_141b94a90 {
// Two objects are equal at this level when the other exists and both have the same runtime type name.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: CommonLibF4 NiRTTI.h
class NiRTTI
{
public:
    const char* name;
    const NiRTTI* baseRTTI;
};
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_IsEqual(NiObject* object);   // NiObject::IsEqual itself (src: CommonLibF4 NiObject.h, slot 0x1F)

    unsigned char unknown008[0x8];
};


bool NiObject::NiObject_IsEqual(NiObject* object)
{
    if (!object)
        return false;
    const char* otherName = object->GetRTTI()->name;
    if (strcmp(GetRTTI()->name, otherName) != 0)
        return false;
    return true;
}
}   // namespace f4m_141b94a90

// @f4 0x141b94bd0
// NiObject::Clone   niobject.cpp:140
namespace f4m_141b94be0 {
struct FUN_141b94be0_Object;

typedef void* (FUN_141b94be0_Method)(FUN_141b94be0_Object*, void*);

struct FUN_141b94be0_Vtable {
    uint8_t unk00[0xd0];
    FUN_141b94be0_Method* method_d0;
    uint8_t unk_d8[0x100 - 0xd8];
    FUN_141b94be0_Method* method_100;
};

struct FUN_141b94be0_Object {
    FUN_141b94be0_Vtable* vtable;
};

extern "C" void* NiObject_Clone(FUN_141b94be0_Object* self, void* arg)
{
    FUN_141b94be0_Vtable* vtable = self->vtable;
    void* result = vtable->method_d0(self, arg);
    FUN_141b94be0_Vtable* vtable2 = self->vtable;
    vtable2->method_100(self, arg);
    return result;
}
}   // namespace f4m_141b94be0

// @f4 0x141b94c20
// NiObject::CreateSharedClone   niobject.cpp:156
namespace f4m_141b94c30 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class NiObject;

struct CloneMap {
	struct Entry {
		NiObject* key;
		NiObject* value;
		Entry* next;
	};
	Entry* find(Entry* apEntries, unsigned int auiHash, NiObject* const* apKey) const
	{
		Entry* result = 0;
		if (apEntries) {
			Entry* e = &apEntries[auiHash & (capacity - 1)];
			if (e && e->next) {
				do {
					if (e->key == *apKey) {
						result = e;
						break;
					}
					e = e->next;
				} while (e && e != sentinel);
			}
		}
		return result;
	}
	static unsigned int CalcHash(NiObject* key)
	{
		unsigned int hash;
		BSCRC32::GenerateCRC(hash, (unsigned __int64)key, 0);
		return hash;
	}
	bool GetAt(NiObject* const& key, NiObject*& value) const
	{
		Entry* e = find(entries, CalcHash(key), &key);
		bool found = e != 0;
		if (found)
			value = e->value;
		return found;
	}

	unsigned int pad00;
	unsigned int capacity;
	unsigned __int64 pad08;
	Entry* sentinel;
	unsigned __int64 pad18;
	Entry* entries;
};
struct NiCloningProcess {
	void* pad00;
	CloneMap cloneMap;
};

class NiObject {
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
	virtual NiObject* CreateClone(NiCloningProcess& kCloning);
	NiObject* CreateSharedClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141b94c30
NiObject* NiObject::CreateSharedClone(NiCloningProcess& kCloning)
{
	NiObject* pClone;
	if (kCloning.cloneMap.GetAt(this, pClone))
		return pClone;
	return CreateClone(kCloning);
}
}   // namespace f4m_141b94c30

// @f4 0x141b94cd0
// NiObject::ProcessClone   niobject.cpp:165
namespace f4m_141b94ce0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class NiObject;

struct NoOpPreviousValueFunctor
{
};

struct ProcessMapKernel_141b94ce0
{
    char pad00[0x20];
    void* pEntries;                 // 0x20
};

struct NiCloningProcess
{
    char pad00[0x38];
    ProcessMapKernel_141b94ce0 kProcessMap;     // kernel of m_kProcessMap
};

// BSTScatterTableKernel<...NiObject*,bool...>::SetAt<NoOpPreviousValueFunctor>
bool BSTScatterTableKernel_SetAt_2(ProcessMapKernel_141b94ce0* apTable, void* apEntries, unsigned int auiHash, NiObject* const* apKey, const bool* apValue, NoOpPreviousValueFunctor* apFunctor);
// BSTScatterTableBase<...>::Rehash (grow)
void BSTScatterTableBase_Rehash_2(ProcessMapKernel_141b94ce0* apTable);

class NiObject
{
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141b94ce0
void NiObject::ProcessClone(NiCloningProcess& kCloning)
{
    ProcessMapKernel_141b94ce0* pTable = &kCloning.kProcessMap;
    NiObject* pKey = this;
    bool bValue = true;
    NoOpPreviousValueFunctor kFunctor;
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)pKey, 0);
    unsigned int uiHash = uiCRC;
    if (!BSTScatterTableKernel_SetAt_2(pTable, pTable->pEntries, uiHash, &pKey, &bValue, &kFunctor))
    {
        do
        {
            BSTScatterTableBase_Rehash_2(pTable);
        } while (!BSTScatterTableKernel_SetAt_2(pTable, pTable->pEntries, uiHash, &pKey, &bValue, &kFunctor));
    }
}
}   // namespace f4m_141b94ce0

// @f4 0x141b94d70
// NiObject::CreateDeepCopy   niobject.cpp:208
namespace f4m_141b94d80 {
extern const unsigned char DAT_142e14428[];

struct NiObject;

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiObject
{
    virtual void Unused0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void CreateDeepCopy(NiPointer<NiObject>& aspObject); // src: PC_PDB_2019 0x141b94d80
};

struct DeepCopyStream_141b94d80
{
    const void* vtable;
    unsigned char unk08[0x358];
    NiObject** topObject;
    unsigned char unk368[0x398];
};

void NiStream_ctor(DeepCopyStream_141b94d80* stream);
void NiStream_InsertObject(DeepCopyStream_141b94d80* stream, NiObject* source);
void NiStream_Save(DeepCopyStream_141b94d80* stream, void** buffer, unsigned __int64* size);
void NiStream_Load(DeepCopyStream_141b94d80* stream, void* buffer, unsigned __int64 size);
void NiStream_dtor(DeepCopyStream_141b94d80* stream);
void NiFree(void* ptr);

void NiObject::CreateDeepCopy(NiPointer<NiObject>& aspObject)
{
    DeepCopyStream_141b94d80 stream;
    NiStream_ctor(&stream);
    stream.vtable = DAT_142e14428;
    NiStream_InsertObject(&stream, this);

    void* buffer = nullptr;
    unsigned __int64 uiBufferSize = 0;
    NiStream_Save(&stream, &buffer, &uiBufferSize);
    NiStream_Load(&stream, buffer, uiBufferSize);

    NiObject* copy = *stream.topObject;
    if (copy)
        _InterlockedIncrement(&copy->m_uiRefCount);

    NiFree(buffer);

    NiObject* previous = aspObject.m_pObject;
    if (previous != copy)
    {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        aspObject.m_pObject = copy;
        if (previous)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    if (copy)
    {
        uint32_t newRefCount = _InterlockedDecrement(&copy->m_uiRefCount);
        if (newRefCount == 0)
            copy->DeleteThis();
    }

    NiStream_dtor(&stream);
}
}   // namespace f4m_141b94d80

// @f4 0x141b94e60
// NiObject::PostLinkObject   niobject.cpp:259
namespace f4m_141b94e70 {
class BGSRetargetOnDeleteExtraData;

void NiObject_PostLinkObject(BGSRetargetOnDeleteExtraData*)
{
}
}   // namespace f4m_141b94e70

// @f4 0x141b94e70
// NiObject::StreamCanSkip   niobject.cpp:275
namespace f4m_141b94e80 {
class BGSRetargetOnDeleteExtraData;

bool NiObject_StreamCanSkip(const BGSRetargetOnDeleteExtraData*)
{
    return false;
}
}   // namespace f4m_141b94e80

// @f4 0x141b94e80
// NiObject::GetStreamableRTTI   niobject.cpp:280
namespace f4m_141b94e90 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void NiObject_GetStreamableRTTI(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_141b94e90

// @f4 0x141b94e90
// NiObject::GetBlockAllocationSize   niobject.cpp:107
namespace f4m_141b94ea0 {
class BGSRetargetOnDeleteExtraData;

int NiObject_GetBlockAllocationSize(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace f4m_141b94ea0

// @f4 0x141b94ea0
// NiObject::GetGroup   niobject.cpp:112
namespace f4m_141b94eb0 {
class BGSRetargetOnDeleteExtraData;

int NiObject_GetGroup(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace f4m_141b94eb0

// @f4 0x141b94eb0
// NiObject::SetGroup   niobject.cpp:117
namespace f4m_141b94ec0 {
class BGSRetargetOnDeleteExtraData;

void NiObject_SetGroup(BGSRetargetOnDeleteExtraData*)
{
}
}   // namespace f4m_141b94ec0

// @f4 0x141b94ec0
// NiObject::IsNiControllerManager   niobject.cpp:123
namespace f4m_141b94ed0 {
class BGSRetargetOnDeleteExtraData;

int NiObject_IsNiControllerManager(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace f4m_141b94ed0

// @f4 0x141b94ed0
// NiObject::NiObject   niobject.cpp:97
namespace f4m_141b94ee0 {
extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char DAT_142e142c8[];

uint64_t NiObject_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e142c8);
    return arg1;
}
}   // namespace f4m_141b94ee0

// @f4 0x141b95460
// `anonymous namespace'::DeepCopyStream::DeepCopyStream
namespace f4m_141b95470 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiStream_ctor(ConstructedObject* object);

extern const char DAT_142e14428;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* DeepCopyStream_ctor(ConstructedObject* object)
{
    NiStream_ctor(object);
    object->vtable = &DAT_142e14428;
    return object;
}
}   // namespace f4m_141b95470

// @f4 0x141b95600
// `anonymous namespace'::DeepCopyStream::`scalar deleting destructor'
namespace f4m_141b95610 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DeepCopyStream;

void NiStream_dtor(DeepCopyStream* object);  // DeepCopyStream's destructor

// src: RTTI (slot 0 of DeepCopyStream's vtable, .?AVDeepCopyStream@?A0x6f4c581a@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeepCopyStream* object, unsigned int flags)
{
    NiStream_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b95610

// @f4 0x141b95660
// NiObject::`scalar deleting destructor'
namespace f4m_141b95670 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls141b95670 {
public:
    void* vtbl;         // +0x00

    Cls141b95670* NiObject_scalar_deleting_destructor(int flags);
};

Cls141b95670* Cls141b95670::NiObject_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141b95670

// @f4 0x141b95b90
// `anonymous namespace'::DeepCopyStream::LoadHeader   niobject.cpp:194
namespace f4m_141b95ba0 {
extern "C" void NiTLargeArray_SetSize(void* self, uint32_t value);

struct Cls_141b95ba0 {
    uint8_t unk00[0x318];
    uint8_t field318[0x80];
    void* field398;
};

extern "C" bool DeepCopyStream_LoadHeader(Cls_141b95ba0* self)
{
    void* obj = self->field398;
    uint32_t value;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint64_t(__fastcall* Fn_141b95ba0)(void*, uint32_t*, uint32_t);
    uint64_t result = reinterpret_cast<Fn_141b95ba0>(vtable[5])(obj, &value, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 8) += result;
    NiTLargeArray_SetSize(self->field318, value);
    return true;
}
}   // namespace f4m_141b95ba0

// @f4 0x141b95e00
// `anonymous namespace'::DeepCopyStream::SaveHeader   niobject.cpp:189
namespace f4m_141b95e10 {
class DispatchInterface141b95e10_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t DeepCopyStream_SaveHeader(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x32c);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    outputValue1 = value1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b95e10_28*>(value2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141b95e10

// @f4 0x142aee990
// `dynamic initializer for 'NiObject::ms_RTTI''   niobject.cpp:93
namespace f4m_142aee9a0 {
extern unsigned char NiObject_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, int);

void init_ms_RTTI()
{
    NiRTTI_ctor(NiObject_ms_RTTI, "NiObject", 0);
}
}   // namespace f4m_142aee9a0

// @f4 0x142aee9b0
// `dynamic initializer for 'NiMainSDMObject''   niobject.cpp:26
namespace f4m_142aee9c0 {
extern unsigned char NiMainSDMObject_f[];
void NiMainSDM_ctor(void*);

void init_NiMainSDMObject()
{
    NiMainSDM_ctor(NiMainSDMObject_f);
}
}   // namespace f4m_142aee9c0
