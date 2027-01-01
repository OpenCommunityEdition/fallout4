#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <new>
#include <xmmintrin.h>
#include "NiTransform.h"
#include <stdint.h>
#include <emmintrin.h>
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "BSTSingletonSDM.h"
#include "BSIntrusiveRefCounted.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x14285a920
// BSLight::BSLight   bslight.cpp:93
namespace f4m_14285a930 {
extern long NiRefObject_ms_uiObjects;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();

class NiRefObject {
public:
  NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject() throw();
  virtual void DeleteThis() throw();
  void DecRefCount() throw() {
    unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
  long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}
  NiPointer &operator=(T *rhs) throw() {
    T *old = m_pObject;
    if (old != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->m_uiRefCount);
      m_pObject = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

struct NiPoint3A {
  float x, y, z, w;
  NiPoint3A(const NiPoint3 &p) throw() : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase array;
  BSTArray() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&array);
  }
};

class BSPointerAllocator {
public:
  BSPointerAllocator() throw() : uiCount(0) {}
  void *Allocate() throw();
  unsigned int uiCount;
};

template <class T> class NiTPointerAllocator {};

template <class T> struct NiTListItem {
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};

template <class Allocator, class T> class NiTPointerListBase {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  BSPointerAllocator m_kAllocator;
  NiTPointerListBase() throw() {
    m_pkHead = 0;
    m_pkTail = 0;
  }
};

class BSFadeNode;
extern BSFadeNode *BSLight_spFadeNodeListFenceObject;

template <class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
  NiTListItem<T> *pSpareNode;
  FadeNodeListT() throw() {
    pSpareNode = static_cast<NiTListItem<T> *>(this->m_kAllocator.Allocate());
    pSpareNode->m_element = BSLight_spFadeNodeListFenceObject;
  }
};

struct FadeLock : BSSpinLock {
  FadeLock() throw() {
    owningThread = 0;
    lockCount = 0;
  }
};

class NiLight : public NiRefObject {};
class BSFadeNode : public NiRefObject {};
class BSMultiBoundNode;
class BSPortal;
class NiNode;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry : public NiRefObject {};
class NiCamera : public NiRefObject {};
class NiTexture : public NiRefObject {};
class BSLensFlareRenderData;

class BSLight : public NiRefObject {
public:
  enum eShape { SHAPE_NONE = 0 };
  BSLight();
  virtual ~BSLight() throw();

  float fLODDimmer;
  float fLuminance;
  unsigned int usFrustumCull;
  unsigned int pad1c;
  char kGoboProjection[0x40];
  char kShapeRotation[0x24];
  char pad84[0xc];
  NiPoint3A bPointPosition;
  float fCenterAndHalfExtents[6];
  NiPointer<NiLight> spLight;
  FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
  FadeLock FadeNodeListLock;
  void *kGeomListFence;
  BSTArray<BSMultiBoundNode *> kMultiboundRooms;
  BSTArray<BSPortal *> kPortals;
  BSTArray<NiNode *> kProcessedNodes;
  BSPortalGraph *pPortalGraph;
  BSCullingProcess *pCullingProcess;
  NiPointer<BSGeometry> spGeometry;
  NiPointer<NiCamera> spCamera;
  NiPointer<NiTexture> spGoboTexture;
  unsigned int uiAddFadeNodeLock;
  unsigned int LensFlareLastFrame;
  unsigned int LensFlareFrameCount;
  unsigned int LensFlareIndex;
  bool bPointLight;
  bool bAmbientLight;
  bool bDynamicLight;
  bool bPortalStrict;
  bool bShowDebugTexture;
  bool bAffectLand;
  bool bAffectWater;
  bool bLODFade;
  bool bSpecular;
  bool bAttenuationOnly;
  bool bIgnoreRoughness;
  bool bIgnoreRim;
  bool bOccluded;
  bool bStencilVolume;
  bool bTemporary;
  eShape kShape;
  BSLensFlareRenderData *pLensFlare;
};

// src: PC_PDB_2019 0x14285a930
BSLight::BSLight()
    : fLODDimmer(0), fLuminance(0), usFrustumCull(0), bPointPosition(NiPoint3_ZERO), kGeomListFence(0),
      pPortalGraph(0), pCullingProcess(0), uiAddFadeNodeLock(0), bPointLight(false), bAmbientLight(false),
      bDynamicLight(false), bPortalStrict(false), bShowDebugTexture(false), bAffectLand(true), bAffectWater(false),
      bLODFade(true), bSpecular(true), bAttenuationOnly(false), bIgnoreRoughness(false), bIgnoreRim(false),
      bOccluded(false), bStencilVolume(false), bTemporary(false), kShape(SHAPE_NONE), pLensFlare(0) {
}
}   // namespace f4m_14285a930

// @f4 0x14285aab0
// BSLight::~BSLight   bslight.cpp:102
namespace f4m_14285aac0 {
extern long NiRefObject_ms_uiObjects;
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class NiRefObject {
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();
    void DecRefCount() throw() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }
    long m_uiRefCount;
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* rhs) throw() {
        if (m_pObject != rhs) {
            if (rhs)
                _InterlockedIncrement(&rhs->m_uiRefCount);
            T* old = m_pObject;
            m_pObject = rhs;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~BSTArray() throw() {
        clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSPointerAllocator {
public:
    void Deallocate(void* p) throw();
    unsigned __int64 uiCount;
};

template<class T> class NiTPointerAllocator {};

template<class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class Allocator, class T> class NiTPointerListBase {
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
    ~NiTPointerListBase() throw() { RemoveAll(); }
    void RemoveAll() throw();
};

template<class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    NiTListItem<T>* pSpareNode;
    ~FadeNodeListT() throw() {
        NiTListItem<T>* pNode = pSpareNode;
        pNode->m_element = 0;
        this->m_kAllocator.Deallocate(pNode);
    }
};


class NiLight : public NiRefObject {};
class BSFadeNode : public NiRefObject {};
class BSMultiBoundNode;
class BSPortal;
class NiNode;
class BSPortalGraph;
class BSGeometry : public NiRefObject {};
class NiCamera : public NiRefObject {};
class NiTexture : public NiRefObject {};
class BSLensFlareRenderData;

class BSCullingProcess {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual ~BSCullingProcess() throw();
};

class BSLight : public NiRefObject {
public:
    virtual ~BSLight() throw();
    void RemoveAllObjects() throw();

    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    char kGoboProjection[0x40];
    char kShapeRotation[0x24];
    char pad84[0xc];
    char bPointPosition[0x10];
    char fCenterAndHalfExtents[0x18];
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<BSMultiBoundNode*> kMultiboundRooms;
    BSTArray<BSPortal*> kPortals;
    BSTArray<NiNode*> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool flags[15];
    int kShape;
    BSLensFlareRenderData* pLensFlare;
};

// src: PC_PDB_2019 0x14285aac0
BSLight::~BSLight()
{
    RemoveAllObjects();
    spLight = 0;
    usFrustumCull = 0;
    kGeomListFence = 0;
    kMultiboundRooms.clear();
    kPortals.clear();
    kProcessedNodes.clear();
    if (pCullingProcess)
        delete pCullingProcess;
}
}   // namespace f4m_14285aac0

// @f4 0x14285b240
// BSLight::RemoveLightFromRoomAndPortals   bslight.cpp:294
namespace f4m_14285b250 {
template <class T>
struct SceneLinks : BSTArrayHeapAllocator, BSTArrayBase {
    int find(T* item) const {
        int index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if (static_cast<T**>(data)[i] == item)
                index = i;
        return index;
    }
    void removeAt(unsigned index) {
        unsigned remaining = size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        MoveItems(data, index, size - moved, moved, sizeof(T*));
        --size;
    }
};

struct SceneGroup;
struct SceneMember;
struct SceneOwner {
    char sceneState[0xf0];
    SceneLinks<SceneGroup> groups;
    SceneLinks<SceneMember> members;
};
struct SceneObject {
    char objectState[0x140];
    SceneLinks<SceneOwner> owners;
};
struct SceneMember {
    char memberState[0x140];
    SceneObject* object;
};
struct SceneLink {
    SceneLink* next;
    SceneLink* previous;
    SceneMember* member;
};
struct SceneGroup {
    char groupState[0x150];
    SceneLink* first;
    char listState[0x40];
    SceneLinks<SceneOwner> owners;
};
struct SceneFilter;
void* BSPortalGraphEntry_GetVisibilityFromMap(SceneFilter*, SceneObject*);

void BSLight_RemoveLightFromRoomAndPortals(SceneOwner* owner, SceneFilter* filter, SceneGroup* group)
{
    int ownerIndex = group->owners.find(owner);
    if (ownerIndex != -1)
        group->owners.removeAt(ownerIndex);
    int groupIndex = owner->groups.find(group);
    if (groupIndex != -1)
        owner->groups.removeAt(groupIndex);
    SceneLink* link = group->first;
    while (link) {
        SceneMember*& value = link->member;
        link = link->next;
        SceneMember* member = value;
        if (member && (!filter || !BSPortalGraphEntry_GetVisibilityFromMap(filter, member->object))) {
            int objectOwnerIndex = member->object->owners.find(owner);
            if (objectOwnerIndex != -1)
                member->object->owners.removeAt(objectOwnerIndex);
            int memberIndex = owner->members.find(member);
            if (memberIndex != -1)
                owner->members.removeAt(memberIndex);
        }
    }
}
}   // namespace f4m_14285b250

// @f4 0x14285b4b0
// BSLight::AddObject   bslight.cpp:343
namespace f4m_14285b4c0 {
// src: reasoned 0x14285b4c0
class BSCullingProcess;
class NiGeometry_x { public: char pad[0xbc]; int vertexCount; };
class NiAVObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual NiGeometry_x* AsGeometry();
    char pad[0x108 - 8];
    unsigned __int64 flags;
};
class NiRefObject { public: virtual ~NiRefObject(); virtual void v1(); virtual void v2(); };
class BSLight : public NiRefObject {
public:
    virtual bool IsDisabled();
    void AddObject(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    friend void BSLight_AddObject(BSLight*, NiAVObject*, BSCullingProcess*, bool);
protected:
    void ParseObjectAddRadius(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
};
void BSLight_AddObject(BSLight* self, NiAVObject* obj, BSCullingProcess* cull, bool activeOnly)
{
    if (self->IsDisabled())
        return;
    if (!obj)
        return;
    NiGeometry_x* geom = obj->AsGeometry();
    if (!geom)
        return;
    if (activeOnly) {
        unsigned __int64 f = obj->flags;
        unsigned char b42 = (unsigned char)(f >> 42) & 1;
        if (!b42) {
            unsigned char b11 = (unsigned char)(f >> 11) & 1;
            if (!b11)
                return;
        }
    }
    if (obj->flags & 1)
        return;
    if (geom->vertexCount == 0)
        return;
    self->ParseObjectAddRadius((NiAVObject*)geom, cull, activeOnly);
}
}   // namespace f4m_14285b4c0

// @f4 0x14285b550
// BSLight::AddObjectCullVis   bslight.cpp:371
namespace f4m_14285b560 {
class NiNode;
class BSFadeNode;

class NiBound {
public:
    float fData[4];
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();          // 20
    virtual void Unk05();
    virtual BSFadeNode* IsFadeNode();  // 30

    bool GetFlag(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }

    char pad08[0xb0 - 0x08];
    NiBound m_kWorldBound;       // B0
    char padc0[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 108
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                  // 08
    unsigned short m_usMaxSize;  // 10
    unsigned short m_usSize;     // 12
    unsigned short m_usESize;    // 14
    unsigned short m_usGrowBy;   // 16
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiNode : public NiAVObject {
public:
    char pad110[0x120 - 0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

class BSFadeNode : public NiNode {
};

class BSCullingProcess {
public:
    virtual void Unk00();
    virtual void Unk01();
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
    virtual bool TestBaseVisibility(const NiBound& kBound);  // F8
};

class BSLight : public NiRefObject {
public:
    void AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    void AddFadeNode(BSFadeNode* apFadeNode);
};

// src: PC_PDB_2019 0x14285b560
void BSLight::AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    if (abActiveOnly && !apAVObject->GetFlag(42) && !apAVObject->GetFlag(11))
        return;
    if (!apAVObject)
        return;

    NiNode* pNode = apAVObject->IsNode();
    if (!pNode || !apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
        return;

    unsigned int uiCount = pNode->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < uiCount; ++i) {
        NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
        if (!pChild)
            continue;
        if (pChild->GetFlag(14)) {
            BSFadeNode* pFadeNode = pChild->IsFadeNode();
            if (pFadeNode) {
                if (apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
                    AddFadeNode(pFadeNode);
                continue;
            }
        }
        AddObjectCullVis(pChild, apCullingProcess, abActiveOnly);
    }
}
}   // namespace f4m_14285b560

// @f4 0x14285b850
// BSLight::AddFadeNodeLocked   bslight.cpp:473
namespace f4m_14285b860 {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

struct Request;

struct GuardedQueue;
void BSLight_AddFadeNode(GuardedQueue* queue, Request* request);

// Queue guarded by a simple yield lock at 0x160.
struct GuardedQueue
{
    uint8_t pad000[0x160];
    long lock;  // 0x160

    void BSLight_AddFadeNodeLocked(Request* request);
};

// Runs the queue operation while holding the lock, yielding the thread while it is taken.
void GuardedQueue::BSLight_AddFadeNodeLocked(Request* request)
{
    while (_InterlockedCompareExchange(&lock, 1, 0) == 1)
        SwitchToThread();
    _mm_mfence();
    BSLight_AddFadeNode(this, request);
    lock = 0;
}
}   // namespace f4m_14285b860

// @f4 0x14285b8c0
// BSLight::RemoveObject   bslight.cpp:487
namespace f4m_14285b8d0 {
class Item_14285b8d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* Get();  // slot 4
};
void BSLight_ParseObjectRemove(void* object, void* value);

// Passes the item's slot-4 value to BSLight_ParseObjectRemove when there is one.
void BSLight_RemoveObject(void* object, Item_14285b8d0* item)
{
    if (item) {
        void* value = item->Get();
        if (value) {
            BSLight_ParseObjectRemove(object, value);
        }
    }
}
}   // namespace f4m_14285b8d0

// @f4 0x14285b900
// BSLight::RemoveFadeNode   bslight.cpp:497
namespace f4m_14285b910 {
// src: RTTI, the scene graph's primary inheritance chain.
class NiObject : public NiRefObject {};
class NiAVObject : public NiObject {};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
    template <class T> friend class NiPointer;
};
class NiLight;

// src: PC_PDB_2019, reference-counted scene object pointer.
template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    // src: reasoned name for initializing a lookup view.
    enum Borrowed { Borrow };
    NiPointer(T* object, Borrowed) : m_pObject(object) {}

    // Q14: Keep the pointer load in the deletion path after the reference-count update.
    ~NiPointer() throw()
    {
        if (m_pObject) {
            const long count = DecrementReference(m_pObject);
            if (count == 0)
                m_pObject->DeleteThis();
        }
    }

private:
    // src: reasoned name for the atomic reference count update.
    static long DecrementReference(T* object)
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
    }

    T* m_pObject; // src: reasoned name for the retained object.
};

// src: PC_PDB_2019, list type and specialization in the Remove symbol.
template <class T>
class NiTPointerAllocator;
template <class T>
class NiTListItem;

template <class Allocator, class T>
class NiTListBase {
protected:
    virtual ~NiTListBase();

    // src: reasoned names for the doubly linked list state.
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

template <class Allocator, class T>
class NiTPointerListBase : public NiTListBase<Allocator, T> {
public:
    // src: PC_PDB_2019 0x14285f3a0
    T Remove(const T& item) throw(); // Q14: The removal call has no exception cleanup in this build.
    T RemovePos(void*& position) throw(); // src: PC_PDB_2019 0x14285f860
};

template <class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    // src: PC_PDB_2019 0x14285f7b0
    void RemoveItem(BSFadeNode* node, void* position) throw()
    {
        if (!position) {
            // Q14: The scoped reference owns the node while the list reads the lookup key.
            static_assert(sizeof(T) == sizeof(position), "Lookup key must fit in the cursor storage");
            static_assert(__alignof(T) <= __alignof(void*), "Lookup key must use pointer alignment");
            const T* key = ::new (&position) T(node, T::Borrow);
            const T retainedNode(node);
            const T removed = this->Remove(*key);
        } else {
            this->RemovePos(position);
        }
    }

};

// src: PC_PDB_2019, aligned position and rotation types in BSLight.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class NiMatrix3 {
    NiPoint3A m_aafEntry[3]; // src: reasoned name for the matrix rows.
};

// src: PC_PDB_2019, BSLight layout through FadeNodeListLock.
class BSLight : public NiRefObject {
public:
    void RemoveFadeNode(BSFadeNode* apGeom);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
};

// src: PC_PDB_2019 0x14285b910
void BSLight::RemoveFadeNode(BSFadeNode* apGeom)
{
    BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
    lFadeNodeList.RemoveItem(apGeom, nullptr);
}
}   // namespace f4m_14285b910

// @f4 0x14285bb60
// BSLight::InitSDM   bslight.cpp:831
namespace f4m_14285bb70 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* BSLight_spFadeNodeListFenceObject;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
__int64 BSFadeNode_ctor(__int64);
__int64 BSFixedString_ctor(__int64, __int64);
void NiObjectNET_SetName(__int64, __int64);
void BSFixedString_dtor(__int64);
}

void BSLight_InitSDM(__int64 dummy)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    __int64 result = (__int64)MemoryManager_Allocate(DAT_1438cc980, 0x1c0, 0x10, 1);
    if (result != 0) {
        result = BSFadeNode_ctor(result);
    }
    __int64 old = (__int64)BSLight_spFadeNodeListFenceObject;
    if (old != result) {
        __int64 prev = old;
        if (result != 0) {
            _InterlockedIncrement((long*)((char*)result + 8));
        }
        old = result;
        BSLight_spFadeNodeListFenceObject = (void*)result;
        if (prev != 0) {
            if (_InterlockedDecrement((long*)((char*)prev + 8)) == 0) {
                ((vc0*)prev)->s1();
            }
            old = (__int64)BSLight_spFadeNodeListFenceObject;
        }
    }
    __int64 temp;
    __int64 str = BSFixedString_ctor((__int64)&temp, (__int64)"fence");
    NiObjectNET_SetName(old, str);
    BSFixedString_dtor((__int64)&temp);
}
}   // namespace f4m_14285bb70

// @f4 0x14285bc20
// BSLight::KillSDM   bslight.cpp:837
namespace f4m_14285bc30 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* BSLight_spFadeNodeListFenceObject;

void BSLight_KillSDM()
{
	RefCounted* pObject = BSLight_spFadeNodeListFenceObject;
	if (pObject)
	{
		BSLight_spFadeNodeListFenceObject = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_14285bc30

// @f4 0x14285bc50
// BSLight::SetLight   bslight.cpp:1018
namespace f4m_14285bc60 {
struct NiRTTI {
    const char* m_pcName;           // src: reasoned name from the type descriptor
    const NiRTTI* m_pkBaseRTTI;     // src: reasoned name from the base type chain
};

extern const NiRTTI NiPointLight_ms_RTTI;
extern const NiRTTI NiAmbientLight_ms_RTTI;

class NiRefObject { // src: RTTI
public:
    virtual ~NiRefObject();
    virtual void DeleteThis(); // src: reasoned name from the reference release

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount() {
        const unsigned int count = static_cast<unsigned int>(_InterlockedDecrement(&m_uiRefCount));
        if (count == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount; // src: reasoned name from the atomic reference count
};

template <class T>
class NiPointer { // src: PC_PDB_2019, BSLight::spLight
public:
    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject; // src: reasoned name from the reference assignment
};

class NiObject : public NiRefObject { // src: RTTI
public:
    virtual const NiRTTI* GetRTTI() const; // src: PC_PDB_2019, NiLight vtable slot 2

    static bool IsKindOf(const NiRTTI* type, const NiObject* object) {
        if (!object)
            return false;
        return object->IsKindOf(type);
    }

    bool IsKindOf(const NiRTTI* type) const { // src: reasoned name from the base type search
        for (const NiRTTI* current = GetRTTI(); current; current = current->m_pkBaseRTTI) {
            if (current == type)
                return true;
        }
        return false;
    }
};

class NiExtraData;
class NiTimeController;
class NiNode;

class NiObjectNET : public NiObject { // src: RTTI
    const char* m_kName;                      // src: modding community
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtraData;
};

__declspec(align(16)) struct NiPoint3A { // src: PC_PDB_2019, BSLight::bPointPosition
    float x;
    float y;
    float z;

    NiPoint3A& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

struct NiMatrix3 { // src: PC_PDB_2019, BSLight::kShapeRotation
    NiPoint3A rows[3]; // src: reasoned name from the matrix layout
};

struct NiTransform { // src: modding community
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiAVObject : public NiObjectNET { // src: RTTI
public:
    NiNode* m_pkParent;     // src: modding community
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiLight : public NiAVObject {}; // src: RTTI

namespace DirectX {
__declspec(align(16)) struct XMFLOAT4X4A { // src: PC_PDB_2019, BSLight::kGoboProjection
    float m[4][4];
};
}

class BSFadeNode;
class BSMultiBoundNode;
class BSPortal;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry;
class NiCamera;
class NiTexture;

template <class T>
class FadeNodeListT { // src: PC_PDB_2019, BSLight::lFadeNodeList
    struct Node {
        T item;
        Node* next;
    };

    Node* head; // src: reasoned names for the list state
    Node* tail;
    Node* freeNodes;
    unsigned int size;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {}; // src: PC_PDB_2019, BSLight::kPortals

class BSLight : public NiRefObject { // src: PC_PDB_2019, BSLight layout
public:
    virtual void SetLight(NiLight* apLight);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;
    BSTArray<BSPortal*, BSTArrayHeapAllocator> kPortals;
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool bPointLight;
    bool bAmbientLight;
    bool bDynamicLight;
};

// src: PC_PDB_2019 0x14285bc60
void BSLight::SetLight(NiLight* apLight) {
    spLight = apLight;
    bPointLight = NiObject::IsKindOf(&NiPointLight_ms_RTTI, apLight);
    if (bPointLight && bDynamicLight)
        bPointPosition = apLight->m_kWorld.translate;
    if (!bPointLight)
        fLODDimmer = 1.0f;
    if (!apLight) {
        bAmbientLight = false;
        return;
    }
    bAmbientLight = apLight->IsKindOf(&NiAmbientLight_ms_RTTI);
}
}   // namespace f4m_14285bc60

// @f4 0x14285c3b0
// BSLight::InsertUnusedFence   bslight.cpp:1281
namespace f4m_14285c3c0 {
struct ListNode_14285c3c0 {
    ListNode_14285c3c0* prev;
    ListNode_14285c3c0* next;
};

struct ListOwner_14285c3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    ListNode_14285c3c0* head;
    ListNode_14285c3c0* tail;
    uint32_t count;
    uint32_t unkD4;
    ListNode_14285c3c0* newNode;
    BSSpinLock lock;
    uint64_t unkE8;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);

void BSLight_InsertUnusedFence(ListOwner_14285c3c0* owner)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, 0);

    ListNode_14285c3c0* node = owner->newNode;
    node->next = 0;
    node->prev = owner->head;

    if (owner->head != 0)
        owner->head->next = node;
    else
        owner->tail = node;

    ++owner->count;
    owner->head = node;
    owner->unkE8 = (uint64_t)node;

    if (lock != 0) {
        uint32_t previous = lock->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_14285c3c0

// @f4 0x14285c450
// BSLight::RemoveUnusedGeom   bslight.cpp:1293
namespace f4m_14285c460 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14285c460
{
    explicit BSAutoLock_14285c460(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_14285c460() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Table_14285c460
{
    void FadeNodeListT_DeleteAfterFence(void* key, void* owner) throw();
};

struct Owner_14285c460
{
    void BSLight_RemoveUnusedGeom();

    char pad00[0xc0];
    Table_14285c460 table;          // 0xc0
    char padc1[0xe0 - 0xc1];
    BSSpinLock lock;                // 0xe0
    char pade8[8];                  // 0xe8
};

void Owner_14285c460::BSLight_RemoveUnusedGeom()
{
    BSAutoLock_14285c460 guard(&lock);
    table.FadeNodeListT_DeleteAfterFence(pade8, this);
}
}   // namespace f4m_14285c460

// @f4 0x14285c730
// BSLight::ComputeProjection   bslight.cpp:1355
namespace f4m_14285c740 {
class NiCamera {
  public:
    NiPoint3 GetAxis(int i) const {
        const NiPoint4 &axis = m_kWorld.m_Rotate.m_pEntry[i];
        NiPoint3 point = {axis.v.x, axis.v.y, axis.v.z};
        return point;
    }

    char objectData[0x70];
    NiTransform m_kWorld;
};

class NiFrustum {
  public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};

namespace DirectX {
struct XMMATRIX {
    __m128 rows[4];

    __m128 transform(const __m128 &row) const {
        // Pair the Y and W products, then X and Z, before the final sum.
        return _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), rows[1]),
                       _mm_mul_ps(_mm_shuffle_ps(row, row, 0xff), rows[3])),
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row, row, 0x00), rows[0]),
                       _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), rows[2])));
    }
};

inline XMMATRIX operator*(const XMMATRIX &a, const XMMATRIX &b) {
    XMMATRIX result = {{
        b.transform(a.rows[0]), b.transform(a.rows[1]),
        b.transform(a.rows[2]), b.transform(a.rows[3])
    }};
    return result;
}

struct __declspec(align(16)) XMFLOAT4X4A {
    float m[4][4];
};
} // namespace DirectX

using DirectX::XMMATRIX;

class BSLight {
  public:
    void ComputeProjection(DirectX::XMFLOAT4X4A &, const NiCamera *, const NiFrustum &, bool) const;
};

namespace BSGraphics {
class State {
  public:
    void CalculateCameraViewProj(DirectX::XMMATRIX &, DirectX::XMMATRIX &, DirectX::XMMATRIX &,
                                 const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiFrustum &) const;
};
} // namespace BSGraphics

extern BSGraphics::State BSGraphics_gState;
extern const __m128 DAT_143098280, DAT_143098290, DirectX_g_XMIdentityR2, DAT_1430957d0;

// src: PC_PDB_2019 0x14285c740
void BSLight::ComputeProjection(DirectX::XMFLOAT4X4A &aOutProj, const NiCamera *apCamera,
                                const NiFrustum &akFrustum, bool abParabolic) const {
    NiFrustum kfrustum = akFrustum;
    kfrustum.m_fBottom = akFrustum.m_fTop;
    kfrustum.m_fTop = akFrustum.m_fBottom;

    NiPoint3 forward = apCamera->GetAxis(0);
    NiPoint3 up = apCamera->GetAxis(1);
    NiPoint3 right = apCamera->GetAxis(2);
    XMMATRIX kview, kproj, kviewproj;
    BSGraphics_gState.CalculateCameraViewProj(kview, kproj, kviewproj, forward, up, right, kfrustum);
    if (kfrustum.m_bOrtho && !abParabolic) {
        // Map clip-space X and Y into texture coordinates.
        XMMATRIX bias;
        bias.rows[0] = DAT_143098280;
        bias.rows[1] = DAT_143098290;
        bias.rows[2] = DirectX_g_XMIdentityR2;
        bias.rows[3] = DAT_1430957d0;
        kproj = kproj * bias;
    }

    // The view axes are right, up and forward.
    const NiPoint3 &position = apCamera->m_kWorld.m_Translate;
    const float cameraY = position.y;
    const float forwardY = forward.y;
    const float forwardX = forward.x;
    const float forwardZ = forward.z;
    float tz = forwardY * cameraY;
    tz += forwardX * position.x;
    tz = -(tz + forwardZ * position.z);
    const float tx = -(right.y * position.y + right.x * position.x + right.z * position.z);
    const float ty = -(up.y * position.y + up.x * position.x + up.z * position.z);
    kview.rows[3].m128_f32[0] = tx;
    kview.rows[3].m128_f32[1] = ty;
    kview.rows[3].m128_f32[2] = tz;

    XMMATRIX &result = *reinterpret_cast<XMMATRIX *>(&aOutProj);
    result = kview * kproj;
}
}   // namespace f4m_14285c740

// @f4 0x14285cb70
// BSLight::RemoveFromPortalGraph   bslight.cpp:1431
namespace f4m_14285cb80 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* p;
        iterator(T* ptr = 0) : p(ptr) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(this->data); return iterator(p); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t i)
    {
        return static_cast<T*>(this->data)[i];
    }

    uint32_t Find(const T& item) const
    {
        uint32_t idx = ~0u;
        uint32_t n = size;
        for (uint32_t i = 0; i < n && idx == ~0u; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                idx = i;
        }
        return idx;
    }

    void RemoveAt(uint32_t idx)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, idx, idx + 1, size - idx - 1, sizeof(T));
            --size;
        }
    }

    void Remove(const T& item)
    {
        uint32_t idx = Find(item);
        if (idx != ~0u)
            RemoveAt(idx);
    }
};

class BSLight;
class NiNode;

struct Block64
{
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

class BSPortalGraph
{
public:
    Block64 b0;
    uint64_t f40;
    uint64_t f48;
    uint32_t uiCount;
};

class BSMultiBoundNode
{
public:
    // 0x198 = 408 = 6 * 64 (384) + 3 * 8 (24)
    Block64 b0, b1, b2, b3, b4, b5;
    uint64_t f180, f188, f190;
    BSTArray<BSLight*> kLights;
};

class BSPortalSharedNode
{
public:
    // 0x140 = 320 = 5 * 64
    Block64 b0, b1, b2, b3, b4;
    BSTArray<BSLight*> kLights;
};

class BSPortal
{
public:
    // 0x140 = 320 = 5 * 64
    Block64 b0, b1, b2, b3, b4;
    BSPortalSharedNode* pSharedNode;
};

class BSLight : public NiRefObject
{
public:
    void RemoveFromPortalGraph();

    // 0x10..0xf0 = 224 bytes = 3 * 64 (192) + 4 * 8 (32)
    Block64 b0, b1, b2;
    uint64_t fD0, fD8, fE0, fE8;
    BSTArray<BSMultiBoundNode*> kMultiboundRooms;
    BSTArray<BSPortal*> kPortals;
    BSTArray<NiNode*> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
};

// src: PC_PDB_2019 0x14285cb80
void BSLight::RemoveFromPortalGraph()
{
    if (pPortalGraph->uiCount > 0) {
        for (uint32_t i = 0; i < kMultiboundRooms.size; ++i) {
            BSMultiBoundNode* pRoom = kMultiboundRooms[i];
            if (pRoom && pRoom->kLights.size != 0)
                pRoom->kLights.Remove(this);
        }

        for (BSPortal* pPortal : kPortals) {
            if (pPortal && pPortal->pSharedNode && pPortal->pSharedNode->kLights.size != 0)
                {
                uint32_t idx = pPortal->pSharedNode->kLights.Find(this);
                if (idx != ~0u)
                    pPortal->pSharedNode->kLights.RemoveAt(idx);
            }
        }
    }
}
}   // namespace f4m_14285cb80

// @f4 0x14285cd70
// BSLight::SetShape   bslight.cpp:1472
namespace f4m_14285cd80 {
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
    void Set(const NiPoint3& center, float radius) {
        m_kCenter = center;
        m_fRadius = radius;
    }
};
class NiColorA { public: float r, g, b, a; };
class BSGeometry {
public:
    virtual ~BSGeometry();
    virtual void DeleteThis();
    long refCount;
    char sceneState[0x114];
    NiBound kModelBound;
};
class NiLight {
public:
    char lightData[0x150];
    NiBound ModelBound;
    void SetModelBound(const NiBound& bound) { ModelBound.Set(bound.m_kCenter, bound.m_fRadius); }
};
class BSShader;
class BSDFLightShader {
public:
    char shaderState[0x120];
    BSGeometry* spScreenShape;
    BSGeometry* spSphereShape;
    BSGeometry* spHemisphereShape;
    BSGeometry* spBoxShape;
};
extern BSShader* BSShaderManager_GetShader(int);
extern void* NiPointer_op_assign(void*, BSGeometry*);
extern bool BSGraphics_Renderer_TryLock(void*);
extern void BSGraphics_Renderer_Unlock(void*);
extern BSGeometry* BSShaderUtil_GenerateCone(float, float, float, unsigned short, NiColorA, bool);
extern char BSGraphics_gRenderer[];
extern NiColorA NiColorA_WHITE;

class BSLight {
public:
    enum eShape { None, Screen, Sphere, Hemisphere, Custom, Box, Cone };
    char transforms[0xa0];
    float fCenterAndHalfExtents[6];
    NiLight* spLight;
    char geometryLists[0x88];
    BSGeometry* spGeometry;
    char lightFlags[0x2d];
    bool bStencilVolume;
    bool bTemporary;
    eShape kShape;
    void SetShape(eShape aShape, float afParamX, float afParamY, float afParamZ,
                  float afParamHX, float afParamHY, float afParamHZ);
};

// src: PC_PDB_2019 0x14285cd80
void BSLight::SetShape(eShape aShape, float afParamX, float afParamY, float afParamZ,
                       float afParamHX, float afParamHY, float afParamHZ) {
    if (kShape == aShape) return;
    kShape = aShape;
    bStencilVolume = false;
    BSDFLightShader* shader = reinterpret_cast<BSDFLightShader*>(BSShaderManager_GetShader(5));
    if (!shader) return;
    switch (kShape) {
    case Screen: NiPointer_op_assign(&spGeometry, shader->spScreenShape); break;
    case Sphere: NiPointer_op_assign(&spGeometry, shader->spSphereShape); break;
    case Hemisphere:
        NiPointer_op_assign(&spGeometry, shader->spHemisphereShape);
        bStencilVolume = true;
        break;
    case Box:
        NiPointer_op_assign(&spGeometry, shader->spBoxShape);
        fCenterAndHalfExtents[0] = afParamX;
        fCenterAndHalfExtents[1] = afParamY;
        fCenterAndHalfExtents[2] = afParamZ;
        fCenterAndHalfExtents[3] = afParamHX;
        fCenterAndHalfExtents[4] = afParamHY;
        fCenterAndHalfExtents[5] = afParamHZ;
        bStencilVolume = true;
        break;
    case Cone:
        if (BSGraphics_Renderer_TryLock(BSGraphics_gRenderer)) {
            NiPointer_op_assign(&spGeometry, BSShaderUtil_GenerateCone(afParamX, afParamY, afParamZ, 18, NiColorA_WHITE, false));
            spLight->SetModelBound(spGeometry->kModelBound);
            BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        }
        bStencilVolume = true;
        break;
    case Custom: break;
    default:
        BSGeometry* previous = spGeometry;
        if (previous) {
            spGeometry = 0;
            if (!_InterlockedDecrement(&previous->refCount)) previous->DeleteThis();
        }
    }
}
}   // namespace f4m_14285cd80

// @f4 0x14285d680
// BSLight::ParseObjectAddRadius   bslight.cpp:655
namespace f4m_14285d690 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : center(NiPoint3_ZERO), radiusBits(0) {}
};
struct MultiBoundVolume;
struct VolumeMethods {
  void *baseMethods[43];
  int (*test)(MultiBoundVolume *, const NiBound &);
};
struct MultiBoundVolume {
  VolumeMethods *methods;
  int test(const NiBound &sphere) { return methods->test(this, sphere); }
};
struct MultiBound {
  char boundState[0x18];
  MultiBoundVolume *volume;
};
struct SceneObject {
  virtual ~SceneObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const SceneObject *AsConstNode() const;
  virtual SceneObject *AsNode();
  virtual SceneObject *AsSwitchNode();
  virtual SceneObject *AsFadeNode();
  virtual SceneObject *AsMultiBoundNode();
  char namedObject[0x20];
  SceneObject *parent;
  char transforms[0xd8];
  unsigned __int64 flags;
  char nodeState[0x18];
  SceneObject **children;
  unsigned short capacity, extent;
  char childState[0xc];
  MultiBound *multiBound;
  bool flag(unsigned n) const { return (flags >> n) & 1; }
  bool visible() const { return flag(42) || flag(11); }
};
struct Observer {
  char sceneState[0xa0];
  NiPoint3 position;
  char frustumState[0x8c];
  float radius;
};
extern const char ShadowSceneNode_ms_RTTI;
struct Traversal {
  char state[0xb8];
  Observer *observer;
  void BSLight_ParseObjectAddRadiusRec(SceneObject *, void *, bool);
};

void BSLight_ParseObjectAddRadius(Traversal *traversal, SceneObject *object, void *context,
                   bool filter) {
  if (!object)
    return;
  SceneObject *root = object->AsNode();
  if (!root || (filter && !root->visible()))
    return;
  if (root->parent && root->parent->GetRTTI() == &ShadowSceneNode_ms_RTTI) {
    NiBound sphere;
    sphere.center = NiPoint3(traversal->observer->position);
    sphere.radius = traversal->observer->radius;
    for (unsigned i = 0; i < root->extent; ++i) {
      SceneObject *item = root->children[i];
      SceneObject *node = item ? item->AsNode() : 0;
      if (!node)
        continue;
      if (!node->flag(11)) {
        SceneObject *boundNode = node->AsMultiBoundNode();
        if (boundNode && (!filter || boundNode->visible()) &&
            !boundNode->multiBound->volume->test(sphere))
          continue;
      }
      for (unsigned j = 0; j < node->extent; ++j) {
        SceneObject *child = node->children[j];
        if (child && (!filter || child->visible()))
          traversal->BSLight_ParseObjectAddRadiusRec(child, context, filter);
      }
    }
  } else {
    traversal->BSLight_ParseObjectAddRadiusRec(root, context, filter);
  }
}
}   // namespace f4m_14285d690

// @f4 0x14285e8e0
// <lambda_3aef1a357e08cda6a7dd2e48666e977e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14285e8f0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3aef1a35_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14285e8f0

// @f4 0x14285e970
// <lambda_df1b9a7ff428ee83b12a6429cd85f979>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14285e980 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_df1b9a7f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14285e980

// @f4 0x14285e990
// <lambda_df1b9a7ff428ee83b12a6429cd85f979>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14285e9a0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_df1b9a7f(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14285e9a0

// @f4 0x14285eb50
// FadeNodeListT<NiPointer<BSFadeNode> >::FadeNodeListT<NiPointer<BSFadeNode> >   bslight.h:71
namespace f4m_14285eb60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The member at +0x10: a word cleared on construction; BSPointerAllocator_Allocate takes a cleared entry from the shared queue.
struct EntryQueueRef
{
	int m_unk00;  // 00

	ListEntry* BSPointerAllocator_Allocate();
};

// An owner with a current entry at +0x18, built by FadeNodeListT_ctor.
struct CurrentEntryHolder
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryQueueRef m_queue;  // 10
	ListEntry* m_current;  // 18

	CurrentEntryHolder* FadeNodeListT_ctor(const NiPointer<NiRefObject>* a_object);
};

// Clears the first fields, takes a fresh entry as the current one and gives it a counted reference to a_object.
CurrentEntryHolder* CurrentEntryHolder::FadeNodeListT_ctor(const NiPointer<NiRefObject>* a_object)
{
	m_queue.m_unk00 = 0;
	m_unk00 = 0;
	m_unk08 = 0;
	ListEntry* entry = m_queue.BSPointerAllocator_Allocate();
	m_current = entry;
	NiRefObject* old = entry->m_object10.m_object;
	NiRefObject* object = a_object->m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		entry->m_object10.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	return this;
}
}   // namespace f4m_14285eb60

// @f4 0x14285ec80
// FadeNodeListT<NiPointer<BSFadeNode> >::~FadeNodeListT<NiPointer<BSFadeNode> >   bslight.h:78
namespace f4m_14285ec90 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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
// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(ListEntry* a_entry);
};

// An owner whose current entry sits at +0x18 and whose list is at +0x10.
struct CurrentEntryOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10
	ListEntry* m_current;  // 18

	void* FadeNodeListT_dtor();
	void* NiTPointerListBase_RemoveAll();
};

// Drops the current entry's pointer at +0x10 (set to null, the old object released), hands the entry to the list at
// +0x10, then NiTPointerListBase_RemoveAll on this.
void* CurrentEntryOwner::FadeNodeListT_dtor()
{
	ListEntry* entry = m_current;
	NiRefObject* old = entry->m_object10.m_object;
	if (old) {
		entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(entry);
	return NiTPointerListBase_RemoveAll();
}
}   // namespace f4m_14285ec90

// @f4 0x14285ed00
// BSLight::operator delete   bslight.h:205
namespace f4m_14285ed10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSLight_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_14285ed10

// @f4 0x14285edc0
// BSLight::`scalar deleting destructor'
namespace f4m_14285edd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSLight_dtor(void*, int);

void* BSLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14285edd0

// @f4 0x14285efe0
// FadeNodeListT<NiPointer<BSFadeNode> >::DeleteAfterFence   bslight.h:114
namespace f4m_14285eff0 {
struct Member_FUN_14285eff0 {
    void* value;
};

struct Object_FUN_14285eff0 {
    void* unk00;
    uint32_t kind;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    Member_FUN_14285eff0 member;
};

struct Node_FUN_14285eff0 {
    Node_FUN_14285eff0* next;
    void* unk08;
    Object_FUN_14285eff0* object;
};

struct Manager_FUN_14285eff0 {
    void* unk00;
};

typedef void (*Hook_FUN_14285eff0)(Object_FUN_14285eff0*);
extern Hook_FUN_14285eff0 BSShaderManager_pGarbageCollectorCallback;

void FadeNodeListT_DetachFence(Manager_FUN_14285eff0* self);
void BSShaderPropertyLightData_RemoveLight(Member_FUN_14285eff0* member, void* arg);
void FadeNodeListT_RemoveItem(Manager_FUN_14285eff0* self, Object_FUN_14285eff0* object, Node_FUN_14285eff0* node);

void FadeNodeListT_DeleteAfterFence(Manager_FUN_14285eff0* self, Node_FUN_14285eff0** list, void* arg) {
    FadeNodeListT_DetachFence(self);
    while (*list) {
        Node_FUN_14285eff0* node = *list;
        *list = node->next;
        Object_FUN_14285eff0* object = node->object;
        if (object) {
            BSShaderPropertyLightData_RemoveLight(&object->member, arg);
            if (object->kind == 1 && BSShaderManager_pGarbageCollectorCallback) {
                BSShaderManager_pGarbageCollectorCallback(object);
            }
            FadeNodeListT_RemoveItem(self, object, node);
        }
    }
}
}   // namespace f4m_14285eff0

// @f4 0x14285f0d0
// FadeNodeListT<NiPointer<BSFadeNode> >::DetachFence   bslight.h:144
namespace f4m_14285f0e0 {
void FadeNodeListT_DetachFence(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 != value61)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(value1);
        *reinterpret_cast<uint64_t*>(arg2) = value111;
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value171);
        *reinterpret_cast<uint64_t*>(arg1) = value201;
        if (!(value201 == 0)) {
            *reinterpret_cast<uint64_t*>(value201 + 0x8) = static_cast<uint64_t>(0);
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        }
    } else {
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value1 != value491)) {
            *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value601;
            if (!(value601 == 0)) {
                *reinterpret_cast<uint64_t*>(value601) = static_cast<uint64_t>(0);
            } else {
                *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
            const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value1);
            *reinterpret_cast<uint64_t*>(arg2) = value911;
            if (!(value871 == 0)) {
                *reinterpret_cast<uint64_t*>(value871) = value911;
            }
            if (!(value911 == 0)) {
                *reinterpret_cast<uint64_t*>(value911 + 0x8) = value871;
            }
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) - 1);
}
}   // namespace f4m_14285f0e0

// @f4 0x14285f180
// BSShaderManager::GarbageCollectorAdd   bsshadermanager.h:234
namespace f4m_14285f190 {
class NiAVObject;

class BSShaderManager
{
public:
    static void GarbageCollectorAdd(NiAVObject* apObject);
};

extern void (*BSShaderManager_pGarbageCollectorCallback)(NiAVObject*);

// src: PC_PDB_2019 0x14285f190
void BSShaderManager::GarbageCollectorAdd(NiAVObject* apObject)
{
    BSShaderManager_pGarbageCollectorCallback(apObject);
}
}   // namespace f4m_14285f190

// @f4 0x14285f1d0
// BSLight::GetProjection   bslight.h:462
namespace f4m_14285f1e0 {
__m128 BSLight_GetProjection(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x20));
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x30));
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x40));
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x50));
    _mm_store_ps(reinterpret_cast<float*>(arg3), value1);
    _mm_store_ps(reinterpret_cast<float*>(arg3 + 0x10), value2);
    _mm_store_ps(reinterpret_cast<float*>(arg3 + 0x20), value3);
    _mm_store_ps(reinterpret_cast<float*>(arg3 + 0x30), value4);
    return value1;
}
}   // namespace f4m_14285f1e0

// @f4 0x14285f2a0
// BSDFLightShader::QBoxShape   bsdflightshader.h:65
namespace f4m_14285f2b0 {
uintptr_t BSDFLightShader_QBoxShape(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_14285f2b0

// @f4 0x14285f2c0
// BSShaderManager::QGarbageCollectorCallbackSet   bsshadermanager.h:251
namespace f4m_14285f2d0 {
extern void* BSShaderManager_pGarbageCollectorCallback;

bool BSShaderManager_QGarbageCollectorCallbackSet()
{
    return BSShaderManager_pGarbageCollectorCallback != 0;
}
}   // namespace f4m_14285f2d0

// @f4 0x14285f2d0
// BSDFLightShader::QHemisphereShape   bsdflightshader.h:64
namespace f4m_14285f2e0 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* BSDFLightShader_QHemisphereShape(Obj* self) { return self->m_value; }
}   // namespace f4m_14285f2e0

// @f4 0x14285f2e0
// BSLight::QShapeCenter   bslight.h:471
namespace f4m_14285f2f0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDwordA0To0AndA4To4AndA8To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[40];
    dest[1] = src[41];
    dest[2] = src[42];
    return dest;
}
}   // namespace f4m_14285f2f0

// @f4 0x14285f310
// BSLight::QShapeScale   bslight.h:474
namespace f4m_14285f320 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDwordACTo0AndB0To4AndB4To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[43];
    dest[1] = src[44];
    dest[2] = src[45];
    return dest;
}
}   // namespace f4m_14285f320

// @f4 0x142b4ca80
// `dynamic initializer for 'BSLight::spFadeNodeListFenceObject''   bslight.cpp:828
namespace f4m_142b4ca90 {
void atexit_f(void (*)());
void destroy_spFadeNodeListFenceObject();

void init_spFadeNodeListFenceObject()
{
    atexit_f(destroy_spFadeNodeListFenceObject);
}
}   // namespace f4m_142b4ca90

// @f4 0x142c09d90
// `dynamic atexit destructor for 'BSLight::spFadeNodeListFenceObject''
namespace f4m_142c09da0 {
struct RefObject_142c09da0
{
    virtual ~RefObject_142c09da0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09da0* BSLight_spFadeNodeListFenceObject;

void destroy_spFadeNodeListFenceObject()
{
    RefObject_142c09da0* object = BSLight_spFadeNodeListFenceObject;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09da0
