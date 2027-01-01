#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x1402e53b0
// BGSArtObject::Load   bgsartobject.cpp:57
namespace f4m_1402e53c0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    void __fastcall TESForm_LoadForm(void* form, void* file);
    int32_t __fastcall TESFile_GetTESChunk(void* file);
    void __fastcall TESModel_LoadModelChunk(void* modl, void* file);
    void __fastcall TESForm_LoadVMData(void* form, void* file);
    void __fastcall TESFile_GetChunkData(void* file, void* dst, uint32_t sz);
    void* __fastcall MemoryManager_AutoScrapBuffer_ctor(void* outBuf, uint32_t sz, uint32_t align);
    void __fastcall MemoryManager_AutoScrapBuffer_dtor(void* buf);
    void __fastcall TESForm_LoadSoundTagComponent(void* form, void* file);
    void __fastcall Template_Items_Load(void* obj, void* file);
    bool __fastcall TESFile_NextChunk(void* file);
    void __fastcall BGSKeywordForm_Load(void* kw, void* file);
}

struct _1402e53c0_Model {
    uint8_t pad00[0x30];
    uint64_t f30;
    float f38;
    uint32_t pad3C;
};

struct _1402e53c0_File {
    uint8_t pad00[0x2b8];
    uint32_t chunkSize;
};

struct _1402e53c0_TlsGuard {
    uint32_t saved;
    _1402e53c0_TlsGuard(uint32_t v) { saved = etMemContextS; etMemContextS = v; }
    ~_1402e53c0_TlsGuard() { etMemContextS = saved; }
};

struct _1402e53c0_Buf {
    void* p;
    _1402e53c0_Buf(uint32_t sz) { MemoryManager_AutoScrapBuffer_ctor(this, sz, 8); }
    ~_1402e53c0_Buf() { MemoryManager_AutoScrapBuffer_dtor(this); }
};

struct _1402e53c0_Form {
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void __fastcall Call158(void* f) {}
    virtual void v160() {}
    virtual void __fastcall Call168(void* f) {}
    virtual void v170() {}
    virtual void v178() {}
    virtual void v180() {}
    virtual void v188() {}
    virtual void v190() {}
    virtual void v198() {}
    virtual void v1a0() {}
    virtual void v1a8() {}
    virtual void v1b0() {}
    virtual void v1b8() {}
    virtual void v1c0() {}
    virtual void v1c8() {}
    virtual void v1d0() {}
    virtual void __fastcall Call1D8(void* edid) {}
    virtual void v1e0() {}
    virtual void v1e8() {}
    virtual void v1f0() {}
    virtual void v1f8() {}
    virtual void v200() {}
    virtual void v208() {}
    virtual void v210() {}
    virtual void v218() {}
    virtual void* __fastcall Call220() { return 0; }
    uint8_t pad08[128];
    _1402e53c0_Model modl;
    uint32_t fC8;

    // src: reasoned name
    bool __fastcall Load(_1402e53c0_File* file);
};

bool __fastcall _1402e53c0_Form::Load(_1402e53c0_File* file) {
    TESForm_LoadForm(this, file);
    for (int32_t tag = TESFile_GetTESChunk(file); tag != 0; tag = TESFile_NextChunk(file) ? TESFile_GetTESChunk(file) : 0) {
        switch (tag) {
        case 0x44444f4d:
        case 0x44534f4d:
        case 0x4c444f4d:
        case 0x54444f4d:
            TESModel_LoadModelChunk(this ? &modl : 0, file);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x43444f4d: {
            float v = 0.0f;
            TESFile_GetChunkData(file, &v, 4);
            _1402e53c0_Model* m = this ? &modl : 0;
            m->f38 = v;
            break;
        }
        case 0x44494445: {
            _1402e53c0_TlsGuard guard(0x62);
            _1402e53c0_Buf buf(file->chunkSize);
            void* p = buf.p;
            TESFile_GetChunkData(file, p, file->chunkSize);
            Call1D8(p);
            break;
        }
        case 0x444e424f:
            Call158(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            void* o = Call220();
            if (o) Template_Items_Load(o, file);
            break;
        }
        case 0x4e525450:
            Call168(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 0x53444f4d: {
            uint32_t v = 0;
            TESFile_GetChunkData(file, &v, 4);
            _1402e53c0_Model* m = this ? &modl : 0;
            m->f30 = v;
            break;
        }
        case 0x4d414e44:
            TESFile_GetChunkData(file, &fC8, 4);
            break;
        case 0x5a49534b:
            BGSKeywordForm_Load((uint8_t*)this + 0x68, file);
            break;
        }
    }
    return true;
}
}   // namespace f4m_1402e53c0

// @f4 0x1402e5690
// BGSArtObjectCloneTask::BGSArtObjectCloneTask   bgsartobject.cpp:95
namespace f4m_1402e56a0 {
// src: PDB 1.10.155
// BGSArtObjectCloneTask constructor.


enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_DEFAULT = 1
};

class QueuedFile {
public:
    virtual ~QueuedFile() {}
    virtual void Unk0() {}
    void* m08;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct IEntryDB {
        struct PostFlushNotify {
            virtual ~PostFlushNotify() {}
            virtual void Unk() {}
        };
    };
    template <class T> class EntryDB {};
}

extern void BSTArrayBase_ctor(void* obj);

class BSQueuedResourceCollectionBase
    : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY priority, QueuedFile* file, bool b);
    void* m68;
    void* m70;
    void* m78;
    void* m80;
};

struct SmallArray {
    SmallArray() : capacity(0x80000000u) {
        BSTArrayBase_ctor(&base);
    }
    unsigned int capacity;
    unsigned int pad[7];
    unsigned int base;
};

template <class T, bool N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* file, bool b)
        : BSQueuedResourceCollectionBase(priority, file, b)
    {
    }
    SmallArray mArray;
};

class BGSArtObjectCloneTask
    : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, true> {
public:
    BGSArtObjectCloneTask(void* param);
    int mB0;
    void* mB8;
    unsigned long long mC0;
    unsigned int mC8;
};

BGSArtObjectCloneTask::BGSArtObjectCloneTask(void* param)
    : BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, true>(
          IO_TASK_PRIORITY_DEFAULT, 0, true),
      mB0(-1),
      mB8(param),
      mC0(0),
      mC8(0)
{
}
}   // namespace f4m_1402e56a0

// @f4 0x1402e5730
// BGSArtObjectCloneTask::~BGSArtObjectCloneTask   bgsartobject.cpp:100
namespace f4m_1402e5740 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    static void DecRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->DecRefCount();
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        DecRef(pObject);
    }

    T* m_pObject;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

class NiNode : public NiRefObject
{
};

class QueuedFile
{
public:
    virtual ~QueuedFile();

    char queuedFileState[0x58];
};

namespace BSResource {

class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();

        PostFlushNotify* pNext;
    };
};

}

class ModelHandleEntryArray;
void BSTArray_Clear(ModelHandleEntryArray* array, bool abFreeMemory);

// BSTArray<BSQueuedResourceCollection<...>::HandleEntry, BSTSmallArrayHeapAllocator<24> >; Clear is out of line.
class ModelHandleEntryArray
{
public:
    ~ModelHandleEntryArray()
    {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&base);
    }

    unsigned int uiCapacityAndLocal;
    union
    {
        void* pHeap;
        char aLocal[0x18];
    };
    BSTArrayBase base;
};

template <unsigned int N>
class __declspec(novtable) BSQueuedModelCollection : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual ~BSQueuedModelCollection() {}

    void* pCollectionOwner;
    void* pCollectionLock;
    void* pCollectionHead;
    ModelHandleEntryArray QueuedHandles;
    unsigned int uiLoadState;
};

class BGSArtObject;

class BGSArtObjectCloneTask : public BSQueuedModelCollection<1>
{
public:
    virtual ~BGSArtObjectCloneTask();

    BGSArtObject* pArtObject;
    NiPointer<NiNode> spClone;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1402e5740
BGSArtObjectCloneTask::~BGSArtObjectCloneTask()
{
    pArtObject = 0;
}
}   // namespace f4m_1402e5740

// @f4 0x1402e6190
// ConcreteObjectFormFactory<BGSArtObject,129,84,4>::ConcreteObjectFormFactory<BGSArtObject,129,84,4>   tesform.h:231
namespace f4m_1402e61a0 {
// The constructor of ConcreteObjectFormFactory<BGSArtObject, 129, 84, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 129 (0x81); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSArtObject;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402e61a0 {
public:
    IFormFactory_1402e61a0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402e61a0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402e61a0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402e61a0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402e61a0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSArtObject, 129, 84, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402e61a0

// @f4 0x1402e6320
// ConcreteObjectFormFactory<BGSArtObject,129,84,4>::~ConcreteObjectFormFactory<BGSArtObject,129,84,4>
namespace f4m_1402e6330 {
// The destructor of ConcreteFormFactory<BGSArtObject, 129>: clears the factory slot of form type 129 (0x81), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402e6330 {
public:
    virtual ~FormFactoryBase_1402e6330() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSArtObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402e6330 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSArtObject, 129>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1402e6330

// @f4 0x142b627f0
// `anonymous namespace'::`dynamic atexit destructor for 'sArtObjectFactory''
namespace f4m_142b62800 {
// Destroys the global ConcreteFormFactory<BGSArtObject, 129>: clears the factory slot of form type 129 (0x81), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62800 {
public:
    virtual ~FormFactoryBase_142b62800() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSArtObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62800 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSArtObject (form type 129).
extern ConcreteFormFactory<BGSArtObject, 129> sArtObjectFactory_f;

// Destroys the global factory at shutdown.
void destroy_sArtObjectFactory()
{
    sArtObjectFactory_f.ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62800
