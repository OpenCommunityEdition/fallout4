#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140396440
// ImageSpaceModifierInstanceForm::~ImageSpaceModifierInstanceForm   imagespacemodifierinstance.cpp:85
namespace f4m_140396450 {
class NiRefObject_140396450 {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

template <class T>
struct NiPointer_140396450 {
    ~NiPointer_140396450()
    {
        T* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            const long count = _InterlockedDecrement(&old->refCount);
            if (count == 0) {
                old->DeleteThis();
            }
        }
    }

    T* ptr;
};

class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    uint8_t unk08[0x38];
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstanceForm();

    NiPointer_140396450<NiRefObject_140396450> form;   // +0x40
};

extern BSSpinLock DAT_1459d66d8;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;

// src: RTTI (vtable ??_7ImageSpaceModifierInstanceForm@@6B@)
// Drops the form and forgets this instance in the two current-instance slots, under the instance lock.
ImageSpaceModifierInstanceForm::~ImageSpaceModifierInstanceForm()
{
    BSAutoLock<BSSpinLock> guard(DAT_1459d66d8);
    form.Reset();
    if (ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance == this) {
        ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance = 0;
    }
    if (ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance == this) {
        ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = 0;
    }
}
}   // namespace f4m_140396450

// @f4 0x140396700
// ImageSpaceModifierInstanceForm::CreateInstance   imagespacemodifierinstance.cpp:246
namespace f4m_140396710 {
// ImageSpaceModifierInstanceForm::CreateInstance
// src: PC_PDB_2019 0x140396710


bool operator==(const BSFixedString& arLhs, const char* apRhs);   // 0x141b42020

__forceinline void* __cdecl operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}
void __cdecl operator delete(void* apMem) throw();

class NiAVObject;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = nullptr) : m_pObject(apObj) {}
    T* m_pObject;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    T* begin() { if (!size) return nullptr; return static_cast<T*>(data); }
    T* end() { if (!size) return nullptr; return static_cast<T*>(data) + size; }
};

class TESImageSpaceModifier : public TESForm {
public:
};

struct TESDataHandler {
    uint8_t pad000[0x920];
    BSTArray<TESForm*> pFormArrayIMAD;   // 0x920
};

extern "C" {
    extern TESDataHandler* DAT_1458cf080;
}

class NiObject : public NiRefObject {
protected:
    NiObject();   // 0x141b94ee0
};

class ImageSpaceModifierInstance : public NiObject {
public:
    ImageSpaceModifierInstance(float afStrength, NiAVObject* apTarget)
        : fStrength(afStrength)
        , spTarget(apTarget)
        , pAgeFlags(nullptr) {}

    virtual ~ImageSpaceModifierInstance();

    float fStrength;                 // 0x10
    NiPointer<NiAVObject> spTarget;  // 0x18
    void* pAgeFlags;                 // 0x20
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget)
        : ImageSpaceModifierInstance(afStrength, apTarget)
        , pImageSpaceMod(apMod)
        , pLastImageSpaceMod(nullptr)
        , fLastStrength(0)
        , spField40(nullptr)
        , uiField48(0) {}

    virtual ~ImageSpaceModifierInstanceForm();

    static ImageSpaceModifierInstanceForm* CreateInstance(const BSFixedString& arName);

    TESImageSpaceModifier* pImageSpaceMod;       // 0x28
    void*                  pLastImageSpaceMod;   // 0x30
    uint32_t               fLastStrength;        // 0x38
    NiPointer<NiAVObject>  spField40;            // 0x40
    uint32_t               uiField48;            // 0x48
};

// Creates an ImageSpaceModifierInstanceForm matching the given editor ID.
// src: PC_PDB_2019 0x140396710
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::CreateInstance(const BSFixedString& arName) {
    ImageSpaceModifierInstanceForm* pResult = nullptr;
    TESImageSpaceModifier* pFound = nullptr;
    BSTArray<TESForm*>& rArr = DAT_1458cf080->pFormArrayIMAD;
    TESForm** it = rArr.begin();
    TESForm** end = rArr.end();
    if (it != end) {
        for (; it != end; ++it) {
            TESForm* pForm = *it;
            if (pForm && arName == pForm->GetFormEditorID()) {
                pFound = static_cast<TESImageSpaceModifier*>(pForm);
                break;
            }
        }
        pResult = nullptr;
        if (pFound) {
            pResult = new ImageSpaceModifierInstanceForm(pFound, 1.0f, nullptr);
        }
    }
    return pResult;
}
}   // namespace f4m_140396710

// @f4 0x140396830
// ImageSpaceModifierInstanceForm::Trigger   imagespacemodifierinstance.cpp:128
namespace f4m_140396840 {
class MemoryManager;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
static inline void* Allocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
}
class NiAVObject;
class TESImageSpaceModifier;
class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    long refCount;
    char instanceData[0x1c];
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { unsigned count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    static void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);
    TESImageSpaceModifier *pImageSpaceMod, *pLastImageSpaceMod;
    float fLastStrength;
    NiAVObject* spLastTarget;
    float fTransitionTime;
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* tes_f;

// src: PC_PDB_2019 0x140396840
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::Trigger(
        TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceForm* instance = 0;
    if (apMod) {
        instance = new ImageSpaceModifierInstanceForm(apMod, afStrength, apTarget);
        if (instance) {
            InstanceList entry = {instance, 0};
            InstanceList* tail = &tes_f->modifiers;
            while (tail->m_pkNext) tail = tail->m_pkNext;
            if (tail->m_item.ptr)
                tail->m_pkNext = new InstanceNode(entry);
            else
                tail->m_item = entry.m_item;
        }
    }
    return instance;
}
}   // namespace f4m_140396840

// @f4 0x140396a60
// ImageSpaceModifierInstanceForm::TriggerIfNotActive   imagespacemodifierinstance.cpp:178
namespace f4m_140396a70 {
class MemoryManager;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
static __forceinline void* Allocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
}
class NiAVObject;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual ImageSpaceModifierInstanceForm* GetInstanceForm();
    long refCount;
    char instanceData[0x1c];
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { unsigned count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    static __forceinline void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);
    TESImageSpaceModifier *pImageSpaceMod, *pLastImageSpaceMod;
    float fLastStrength;
    NiAVObject* spLastTarget;
    float fTransitionTime;
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier*, float, NiAVObject*);
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static __forceinline void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* tes_f;

static __forceinline bool IsActive(TESImageSpaceModifier* apMod) {
    for (InstanceList* node = &tes_f->modifiers; node; node = node->m_pkNext) {
        ImageSpaceModifierInstance* existing = node->m_item.ptr;
        if (existing && existing->GetInstanceForm() && existing->GetInstanceForm()->pImageSpaceMod == apMod)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 0x140396a70
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::TriggerIfNotActive(
        TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceForm* instance = 0;
    if (apMod && !IsActive(apMod)) {
        instance = new ImageSpaceModifierInstanceForm(apMod, afStrength, apTarget);
        if (instance) {
            InstanceList entry = {instance, 0};
            InstanceList* tail = &tes_f->modifiers;
            while (tail->m_pkNext) tail = tail->m_pkNext;
            if (tail->m_item.ptr)
                tail->m_pkNext = new InstanceNode(entry);
            else
                tail->m_item = entry.m_item;
        }
    }
    return instance;
}
}   // namespace f4m_140396a70

// @f4 0x140397990
// ImageSpaceModifierInstanceRB::ImageSpaceModifierInstanceRB   imagespacemodifierinstance.cpp:534
namespace f4m_1403979a0 {
class NiPoint2 { public: float x, y; };
class NiBound { public: NiPoint3 center; float radius; };
class NiTransform { public: float rotate[3][4]; NiPoint3 translate; float scale; };
class NiNode;
class NiTimeController;
class NiExtraDataContainer;

class NiObject
{
public:
    virtual ~NiObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

protected:
    NiObject();

private:
    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : ptr(object)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer();

private:
    T* ptr;
};

class NiObjectNET : public NiObject
{
    const char* name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiAVObject : public NiObjectNET
{
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
};

class ImageSpaceModifierInstance : public NiObject
{
public:
    virtual ~ImageSpaceModifierInstance();

protected:
    ImageSpaceModifierInstance(float strength, NiAVObject* target)
        : fStrength(strength), spTarget(target), fAge(0.0f), flags(0)
    {}

private:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    uint32_t flags;
};

class __declspec(novtable) ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance
{
protected:
    ImageSpaceModifierInstanceTemp(float strength, NiAVObject* target, float duration)
        : ImageSpaceModifierInstance(strength, target), fDuration(duration)
    {}

private:
    float fDuration;
};

class ImageSpaceModData
{
public:
    struct DepthOfField
    {
        float strength, distance, range, vignetteRadius, vignetteStrength, mode;
    };

    float fadeAmount, fadeR, fadeG, fadeB;
    float blurRadius, doubleVisionStrength;
    float radiusBlurStrength, radiusBlurRampUp, radiusBlurStart, radiusBlurRampDown, radiusBlurDownStart;
    float radiusBlurCenterX, radiusBlurCenterY;
    DepthOfField depthOfField;
    float motionBlurStrength;
};

class ImageSpaceManager
{
public:
    static void GetRadialBlurCenterFromWorldBound(const NiBound& bound, NiPoint2& center);
};

class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp
{
public:
    ImageSpaceModifierInstanceRB(float afStrength, NiAVObject* apTarget, float afDuration, float afRampup,
        float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter);
    virtual ~ImageSpaceModifierInstanceRB();

private:
    ImageSpaceModData kData;
};

// src: PC_PDB_2019 0x1403979a0
ImageSpaceModifierInstanceRB::ImageSpaceModifierInstanceRB(float afStrength, NiAVObject* apTarget, float afDuration,
    float afRampup, float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter)
    : ImageSpaceModifierInstanceTemp(afStrength, apTarget, afDuration), kData()
{
    NiPoint2 kparams;
    if (apTarget)
        ImageSpaceManager::GetRadialBlurCenterFromWorldBound(apTarget->GetWorldBound(), kparams);

    kData.radiusBlurStrength = afStrength;
    kData.radiusBlurStart = afStart;
    kData.radiusBlurRampUp = afRampup;
    kData.radiusBlurRampDown = afRampdown;
    kData.radiusBlurDownStart = afDownStart;
    kData.radiusBlurCenterX = aCenter.x;
    kData.radiusBlurCenterY = aCenter.y;
}
}   // namespace f4m_1403979a0

// @f4 0x140397b60
// ImageSpaceModifierInstanceRB::Trigger   imagespacemodifierinstance.cpp:576
namespace f4m_140397b70 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
inline void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}
extern __declspec(thread) unsigned etMemContextS;struct MemoryContext{unsigned old;MemoryContext(unsigned n):old(etMemContextS){etMemContextS=n;}~MemoryContext(){etMemContextS=old;}};
class NiPoint2{public:float x,y;NiPoint2():x(0),y(0){}};class NiAVObject;
class ImageSpaceModifierInstanceRB{public:virtual void Delete(unsigned);virtual void Release();long refs;unsigned unk0c;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;
ImageSpaceModifierInstanceRB(float,NiAVObject*,float,float,float,float,float,const NiPoint2&);static void* operator new(size_t n){return Allocate(n);}static ImageSpaceModifierInstanceRB* Trigger(float,float,float,float,float,NiAVObject*,float);
void Add(){_InterlockedIncrement(&refs);}void Drop(){if(!_InterlockedDecrement(&refs))Release();}};
struct Smart{ImageSpaceModifierInstanceRB* ptr;Smart(){}Smart(ImageSpaceModifierInstanceRB* p):ptr(p){if(p){p->Add();ptr=p;}}};
typedef BSSimpleList<Smart> List; struct Node:List{Node(ImageSpaceModifierInstanceRB* p){new(&m_item)Smart(p);m_pkNext=0;}static void* operator new(size_t n){return Allocate(n);}};
struct Manager{unsigned long long unk00;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;unsigned long long unk80;unsigned long long unk88;unsigned long long unk90;unsigned long long unk98;List list;};extern Manager* tes_f;
// src: PC_PDB_2019 0x140397b70
ImageSpaceModifierInstanceRB* ImageSpaceModifierInstanceRB::Trigger(float strength,float rampup,float start,float rampdown,float downstart,NiAVObject* target,float duration){MemoryContext context(0x1f);ImageSpaceModifierInstanceRB* p=new ImageSpaceModifierInstanceRB(strength,target,duration,rampup,start,rampdown,downstart,NiPoint2());if(p){p->Add();List* last=&tes_f->list;while(last->m_pkNext)last=last->m_pkNext;if(last->m_item.ptr){last->m_pkNext=new Node(p);}else{p->Add();last->m_item.ptr=p;}p->Drop();}return p;}
}   // namespace f4m_140397b70
