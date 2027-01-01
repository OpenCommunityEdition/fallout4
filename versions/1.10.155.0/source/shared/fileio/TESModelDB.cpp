#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1401372f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140137300 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140137300

// @f4 0x140137340
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140137350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140137350

// @f4 0x140137390
// TESModelDB::QueueTextureSet   tesmodeldb.cpp:135
namespace f4m_1401373a0 {
struct TESModel;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct TESModel
{
    uint8_t pad0[0xf];
    unsigned char mf;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

struct Object6
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object7
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct StackObj20
{
    void* m0;
    Object6* m8;
    void* m10;
    int m18;
};

struct StackObj40
{
    void* m0;
    Object7* m8;
    void* m10;
    int m18;
};

extern unsigned char DAT_142c54e70[];
extern unsigned char DAT_142c57c00[];
Object2* BSAutoQueuedResourceCollection_op_arrow(void*, TESModel*, int);
Object4* BSAutoQueuedResourceCollection_op_arrow_2(void*);
void TESModel_QueueMaterials(void*, void*);
void TESModel_QueueTextures(void*, void*, int);
void QueuedFile_QueueMe(void*);

void TESModelDB_QueueTextureSet(void* apThis, TESModel* apTESModel, unsigned int aTextureLoadLevel)
{
    StackObj40 queuedtex;
    StackObj20 queuedmat;
    if (apThis == 0)
        return;
    if (apTESModel == 0)
        goto L_115;
    unsigned int level = aTextureLoadLevel;
    TESModel* model = apTESModel;
    void* db = apThis;
    unsigned char flags = apTESModel->mf;
    (&queuedtex.m8)[0] = 0;
    (&queuedtex.m10)[0] = model;
    (&queuedtex.m0)[0] = DAT_142c54e70;
    (&queuedtex.m18)[0] = flags;
    Object2* result = BSAutoQueuedResourceCollection_op_arrow(&queuedtex, model, level);
    (&result->m0->m80)[0] = 0;
    TESModel_QueueTextures(db, &queuedtex, level);
    unsigned char flags2 = model->mf;
    (&queuedmat.m0)[0] = DAT_142c57c00;
    (&queuedmat.m18)[0] = flags2;
    (&queuedmat.m8)[0] = 0;
    (&queuedmat.m10)[0] = model;
    Object4* result3 = BSAutoQueuedResourceCollection_op_arrow_2(&queuedmat);
    (&result3->m0->m80)[0] = 0;
    TESModel_QueueMaterials(db, &queuedmat);
    Object6* ptr = queuedmat.m8;
    (&queuedmat.m0)[0] = DAT_142c57c00;
    if (ptr != 0)
    {
        QueuedFile_QueueMe(ptr);
        ptr = queuedmat.m8;
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
            {
                Object6* obj = ptr;
                obj->vf0(1);
            }
        }
    }
    Object7* ptr2 = queuedtex.m8;
    (&queuedtex.m0)[0] = DAT_142c54e70;
    if (ptr2 != 0)
    {
        QueuedFile_QueueMe(ptr2);
        ptr2 = queuedtex.m8;
        if (ptr2 != 0)
        {
            if (_InterlockedDecrement((long*)&ptr2->m30) == 0)
            {
                Object7* obj2 = ptr2;
                obj2->vf0(1);
            }
        }
    }
L_115: ;
}
}   // namespace f4m_1401373a0

// @f4 0x1401374c0
// TESModelDB::Request   tesmodeldb.cpp:164
namespace f4m_1401374d0 {
extern "C" void TESModelDB_QueueTextureSet(void* self, void* a, uint32_t b);
extern "C" void BSModelDB_Request(void* self, void* a, void* b, uint32_t c);

struct Cls_1401374d0 {
    void* vtable;
};

extern "C" void TESModelDB_Request(Cls_1401374d0* self, void* a, uint8_t* b, void* d)
{
    uint32_t r8d = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(d) + 4);
    TESModelDB_QueueTextureSet(self, b, r8d);
    void** vt = *reinterpret_cast<void***>(self);
    uint8_t bl = b[0xF];
    void* result = reinterpret_cast<void* (*)(void*)>(vt[7])(self);
    BSModelDB_Request(result, a, d, bl);
}
}   // namespace f4m_1401374d0

// @f4 0x140137530
// TESModelDB::ExistsIn   tesmodeldb.cpp:202
namespace f4m_140137540 {
struct FileSystem;

struct FilePath
{
    void* name;
    uint32_t hash;
};

char* BSResource_PrepareName(char* buffer, uint32_t capacity, const char* path, const char* prefix);
FilePath* BSResource_ID_ctor(FilePath* result, const char* path);
bool BSResource_IEntryDB_ExistsIn(FileSystem* fileSystem, const FilePath* path);
extern FileSystem* DAT_1458cd0a0;

struct RelativeMeshPath
{
    char buffer[260];
    const char* path;

    explicit RelativeMeshPath(const char* source)
    {
        path = BSResource_PrepareName(buffer, sizeof(buffer), source, "meshes\\");
    }

    const char* GetPath() const { return path; }
};

bool TESModelDB_ExistsIn(const char* source)
{
    RelativeMeshPath meshPath(source);
    FileSystem* fileSystem = DAT_1458cd0a0;
    FilePath path;
    return BSResource_IEntryDB_ExistsIn(fileSystem, BSResource_ID_ctor(&path, meshPath.GetPath()));
}
}   // namespace f4m_140137540

// @f4 0x140137590
// TESModelDB::InitSDM   tesmodeldb.cpp:211
namespace f4m_1401375a0 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arString) throw();

    const char* pString;
};

namespace BSModelDB
{
    class BSModelProcessor;
}

extern BSModelDB::BSModelProcessor* DAT_1458d3370;   // BSTSingletonExplicit<BSModelDB::BSModelProcessor>::pInstanceS

// src: PC_PDB_2019 (BSTSingletonExplicit<T>)
template <class T>
class BSTSingletonExplicit
{
public:
    BSTSingletonExplicit() { DAT_1458d3370 = static_cast<T*>(this); }
};

namespace BSModelDB
{
    // src: PC_PDB_2019 (BSModelDB::BSModelProcessor)
    class __declspec(novtable) BSModelProcessor : public BSTSingletonExplicit<BSModelProcessor>
    {
    public:
        virtual ~BSModelProcessor();

        static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory);
    };

    void InitSDM() throw();
}

extern const void* const DAT_142c57be8[];   // TESModelDB::`anonymous namespace'::TESProcessor vftable

namespace TESModelDB
{
    namespace
    {
        // src: PC_PDB_2019 (TESModelDB::`anonymous namespace'::TESProcessor)
        class __declspec(novtable) TESProcessor : public BSModelDB::BSModelProcessor
        {
        public:
            TESProcessor() throw()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142c57be8;
            }
        };
    }

    void InitSDM();
}

extern BSFixedString BSModelDB_ErrorObjectName;   // the error marker model name

// src: PC_PDB_2019 0x1401375a0
void TESModelDB::InitSDM()
{
    MemoryContextScope scope(0x10);
    new TESProcessor();
    BSModelDB_ErrorObjectName = BSFixedString("Meshes\\Marker_Error.NIF");
    BSModelDB::InitSDM();
}
}   // namespace f4m_1401375a0

// @f4 0x140137670
// TESModelDB::KillSDM   tesmodeldb.cpp:232
namespace f4m_140137680 {
uint64_t BSModelDB_KillSDM();
class DispatchInterface140137680_21 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_1458d3370;

uint64_t TESModelDB_KillSDM()
{
    const uint64_t callResult1 = BSModelDB_KillSDM();
    const uint64_t value2 = DAT_1458d3370;
    if (value2 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface140137680_21*>(value2)->Invoke(1);
}
}   // namespace f4m_140137680

// @f4 0x1401376a0
// TESModelDB::TESQueuedHandles::AddRequest   tesmodeldb.cpp:196
namespace f4m_1401376b0 {
// Stand-ins (Q5 flagged until include/ has the classes).
class P2_1401376b0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* Slot7();
};

struct P3_1401376b0 {
    uint32_t u00;       // +0x00
    uint32_t f4;        // +0x04
};

extern void TESModelDB_QueueTextureSet(void*, void*, uint32_t);
extern void* BSModelDB_QueuedHandles_AddRequest(void*, void*, void*);

void* TESModelDB_TESQueuedHandles_AddRequest(void* p1, P2_1401376b0* p2, P3_1401376b0* p3)
{
    void* v = p2->Slot7();
    TESModelDB_QueueTextureSet(p2, p1, p3->f4);
    return BSModelDB_QueuedHandles_AddRequest(p1, v, p3);
}
}   // namespace f4m_1401376b0

// @f4 0x140137700
// TESModelDB::TESQueuedHandles::AddRequest   tesmodeldb.cpp:174
namespace f4m_140137710 {
extern "C" void TESModelDB_QueueTextureSet(void* self, void* arg2, uint32_t arg3);
extern "C" void BSModelDB_QueuedHandles_AddRequest(void* self, void* arg2, void* arg3);

extern "C" void TESModelDB_TESQueuedHandles_AddRequest_2(void* self, void* arg2, void* arg3, void* arg4)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg4) + 4);
    TESModelDB_QueueTextureSet(arg2, self, count);
    BSModelDB_QueuedHandles_AddRequest(self, arg3, arg4);
}
}   // namespace f4m_140137710

// @f4 0x140137760
// <lambda_099559f48cccb5e0c3028cf17d7e277f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140137770 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_099559f4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140137770

// @f4 0x1401377e0
// <lambda_4e07e77872a00742160aac5c5e6a69c4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401377f0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4e07e778_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401377f0

// @f4 0x140137870
// <lambda_b8a5e4f19adfd900e0c32c3e1625d47c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140137880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b8a5e4f1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140137880

// @f4 0x1401378c0
// <lambda_b8a5e4f19adfd900e0c32c3e1625d47c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401378d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b8a5e4f1(ManagedObject* const& object)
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
}   // namespace f4m_1401378d0

// @f4 0x140137940
// <lambda_0622fedc6022cba30070676c945cb8db>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140137950 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_0622fedc_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140137950

// @f4 0x140137960
// <lambda_0622fedc6022cba30070676c945cb8db>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140137970 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0622fedc(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140137970

// @f4 0x140137a40
// TESModelDB::`anonymous namespace'::NameContext::NameContext   tesmodeldb.cpp:42
namespace f4m_140137a50 {
struct Object {
    uint8_t unknown000[0x108];
    void* unknown108;
};

void* BSResource_PrepareName(Object* object, int size, const char* name, const char* directory);

Object* TESModelDB_NameContext_ctor(Object* object, const char* name)
{
    object->unknown108 = BSResource_PrepareName(object, 0x104, name, "meshes\\");
    return object;
}
}   // namespace f4m_140137a50

// @f4 0x140137a70
// BSResource::NameContext::NameContext   bsresourceutil.h:131
namespace f4m_140137a80 {
struct Object;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
};

unsigned __int64 BSResource_PrepareName(Object*, unsigned int, unsigned __int64, unsigned __int64);

Object* BSResource_NameContext_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = BSResource_PrepareName(apThis, 0x104, auiArg1, auiArg2);
	apThis->u108 = r0;
	return apThis;
}
}   // namespace f4m_140137a80

// @f4 0x140137ae0
// BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::~BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>   bsqueuedresourcecollection.h:310
namespace f4m_140137af0 {
namespace BSMaterialDB
{
    // Handles of queued material loads; counted, deleted through its virtual destructor.
    class QueuedHandles
    {
    public:
        virtual ~QueuedHandles();

        uint8_t unk08[0x28];
        volatile long refCount;  // 0x30
    };
}

void QueuedFile_QueueMe(BSMaterialDB::QueuedHandles* handles);

// Owns a set of queued resource handles and cancels them when destroyed.  src: RTTI
template <class Handles>
class BSAutoQueuedResourceCollection
{
public:
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (handles)
            QueuedFile_QueueMe(handles);
        Handles* held = handles;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    Handles* handles;  // 0x08
};

// The material database's queued collection.
class MaterialQueueCollection : public BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>
{
public:
    void BSAutoQueuedResourceCollection_dtor();
};

// Destructor: cancels the queued handles and drops the reference to them.
void MaterialQueueCollection::BSAutoQueuedResourceCollection_dtor()
{
    this->BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::~BSAutoQueuedResourceCollection();
}
}   // namespace f4m_140137af0

// @f4 0x140137b90
// BSTSmartPointer<BSMaterialDB::QueuedHandles,BSTSmartPointerGamebryoRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140137ba0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140137ba0

// @f4 0x140137c10
// BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_140137c20 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* BSMaterialDB_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner137c20
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_op_arrow_2();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner137c20::BSAutoQueuedResourceCollection_op_arrow_2()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? BSMaterialDB_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_140137c20

// @f4 0x140137cd0
// BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::`scalar deleting destructor'
namespace f4m_140137ce0 {
extern "C" void* DAT_142c57c00;
extern "C" void QueuedFile_QueueMe(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct RefCounted_140137ce0 {
    virtual void Release(int flag);
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Cls_140137ce0 {
    void* vtable;
    RefCounted_140137ce0* unk08;
};

extern "C" Cls_140137ce0* BSAutoQueuedResourceCollection_scalar_deleting_destructor(Cls_140137ce0* self, uint32_t flags)
{
    self->vtable = &DAT_142c57c00;
    RefCounted_140137ce0* p = self->unk08;
    if (p != nullptr) {
        QueuedFile_QueueMe(p);
    }
    RefCounted_140137ce0* q = self->unk08;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            q->Release(1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140137ce0

// @f4 0x140137d60
// BSModelDB::BSModelProcessor::`scalar deleting destructor'
namespace f4m_140137d70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSModelDB_BSModelProcessor_dtor(void* object);

void* BSModelDB_BSModelProcessor_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSModelDB_BSModelProcessor_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140137d70

// @f4 0x140137dc0
// TESModelDB::`anonymous namespace'::TESProcessor::`scalar deleting destructor'
namespace f4m_140137dd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSModelDB_BSModelProcessor_dtor(void* object);

void* TESModelDB_TESProcessor_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSModelDB_BSModelProcessor_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140137dd0

// @f4 0x140137e40
// TESModelDB::`anonymous namespace'::TESProcessor::PostCreate   tesmodeldb.cpp:62
namespace f4m_140137e50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xc0];
    Object4* mc0; // +0xc0
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* vf41(void*, int);
};

struct Object5
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct StackObj30
{
    float m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
};


extern int DAT_1436d9b50;
extern int DAT_1438cce00;
extern unsigned char bRenameModel;
extern unsigned char DAT_1438cc980[];
void* RemoveEditorMarkers(void*, void*, void*, Object*);
void* ConfigureFadeNodeRange(void*, float, int);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_QString(void*);
void* NiAVObject_Update(void*, void*);
Object2* NiControllerManager_GetNiControllerManager(void*);
void* BSModelDB_BSModelProcessor_PostCreate(void*, void*, void*, Object*, void*);
Object7* BSFadeNode_ctor(void*, void*);
void* BSFadeNode_SetLODMultType(void*, int);

void TESModelDB_TESProcessor_PostCreate(void* apThis, Object5* arArgs, void* apNameText, Object* arNode, Object6* aruiFlags)
{
    StackObj30 tmp;
    void* value18;
    void* result;
    Object2* result2;
    void* value6;
    Object4* value3;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    Object7* value17;
    void* result7;
    void* result8;
    Object7* result9;
    Object3* value15;
    void* value14;
    void* result10;
    void* value22;
    void* result11;
    void* result12;
    void* result13;
    result = RemoveEditorMarkers(arNode->m0, arArgs, apNameText, arNode);
    if (bRenameModel != 0)
    {
        result2 = (Object2*)NiControllerManager_GetNiControllerManager(arNode->m0);
        value6 = result2->mc0;
        if (result2 != 0 && result2->mc0 != 0)
        {
            value3 = result2->mc0;
            result3 = BSFixedString_QString(&arNode->m0->m10);
            if (result3 != 0)
            {
                result4 = value3->vf41(&arNode->m0->m10, 0);
            }
            value6 = value3;
        }
    }
    result5 = BSModelDB_BSModelProcessor_PostCreate(apThis, arArgs, apNameText, arNode, aruiFlags);
    if ((arArgs->m8 & 1) != 0)
    {
        aruiFlags->m0 = 2;
    }
    result6 = arNode->m0->vf6();
    value17 = (Object7*)result6;
    if ((arArgs->m8 & 0x10) != 0)
    {
        if (result6 != 0)
        {
            value18 = result6;
            goto L_12a;
        }
        if (DAT_1438cce00 != 2)
        {
            result7 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        result8 = MemoryManager_Allocate(DAT_1438cc980, 0x1c0, 0x10, 1);
        Object7* value13;
        if (result8 != 0)
        {
            result9 = (Object7*)(BSFadeNode_ctor(result8, arNode->m0));
            value13 = result9;
        }
        else
        {
            value13 = 0;
        }
        if ((void*)arNode->m0 != (void*)value13)
        {
            value15 = arNode->m0;
            if (value13 != 0)
            {
                value14 = arNode->m0;
                _InterlockedIncrement((long*)&value13->m8);
                value15 = (Object3*)value14;
            }
            arNode->m0 = (Object3*)value13;
            if (value15 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value15->m8);
                if (count0 == 0)
                {
                    result10 = value15->vf1();
                }
            }
        }
        value17 = value13;
    }
    value22 = value17;
    if (value17 != 0)
    {
        value18 = value17;
        L_12a: ;
        tmp.m8 = 0;
        tmp.m10 = 8;
        tmp.m18 = 0;
        tmp.m0 = 0.0f;
        result11 = NiAVObject_Update(value18, &tmp);
        result12 = ConfigureFadeNodeRange(value18, (float)((__int64)((unsigned int)DAT_1436d9b50)), 0);
        result13 = BSFadeNode_SetLODMultType(value18, arArgs->m0);
        value22 = value18;
    }
}
}   // namespace f4m_140137e50

// @f4 0x1429aa6c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aa6d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aa6d0
