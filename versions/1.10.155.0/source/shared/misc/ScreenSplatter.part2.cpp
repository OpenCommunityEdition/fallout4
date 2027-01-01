#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"
#include "NiPoint3.h"
#include <cstdlib>
#include <new>
#include "Setting.h"

// @f4 0x1401e4ae0
// BSSplatterExtraData::KillSDM   screensplatter.cpp:55
namespace f4m_1401e4af0 {
class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};



extern char BSSplatterExtraData_sTag[];
void BSFixedString_op_assign(void*, const BSFixedString&);

void BSSplatterExtraData_KillSDM()
{
	BSFixedString_op_assign(BSSplatterExtraData_sTag, BSFixedString((const char*)0));
}
}   // namespace f4m_1401e4af0

// @f4 0x1401e4b20
// ScreenSplatter::Update   screensplatter.cpp:136
namespace f4m_1401e4b30 {
extern BSFixedString BSSplatterExtraData_sTag;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *get() const { return m_pObject; }
  void Acquire(T *p) {
    if (p)
      p->IncRefCount();
  }
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  NiPointer(T *p) : m_pObject(p) { Acquire(p); }
  ~NiPointer() { Release(m_pObject); }
};
class NiExtraData : public NiRefObject {
public:
  BSFixedString name;
};
struct SplatterData {
  float elapsed, duration, alpha;
  unsigned count;
};
class BSSplatterExtraData : public NiExtraData {
public:
  SplatterData data;
};
class NiObjectNET : public NiRefObject {
public:
  NiExtraData *GetExtraData(const BSFixedString &) const;
};
class NiUpdateData;
class NiAVObject : public NiObjectNET {
public:
  void Update(NiUpdateData &);
};
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : time(t), camera(0), flags(f), renderObjects(0), fadeNodeDepth(0) {}
};
class NiNode : public NiAVObject {
public:
  char nodeState[0x120 - 0x10];
  struct Children {
    void *vtable;
    NiPointer<NiAVObject> *base;
    unsigned short maxSize, size;
    NiPointer<NiAVObject> const &GetAt(unsigned i) const { return base[i]; }
  } children;
  void DetachChildAt(unsigned i) {
    struct Dispatch {
      void *earlierSlots[63];
      void (*detachChildAt)(NiNode *, unsigned);
    };
    (*reinterpret_cast<Dispatch **>(this))->detachChildAt(this, i);
  }
};
class ScreenSplatterTextureManager {
public:
  void Update();
};
class NiObjectGarbage {
public:
  static bool Add(const NiPointer<NiRefObject> &);
};
extern bool ScreenSplatter_bEnabled;
extern unsigned ScreenSplatter_uiCount;
extern NiPointer<NiNode> ScreenSplatter_spRoot;
extern float DAT_145b5b6d0, DAT_1437280e8, BSBloodSplatterShader_fFlareOffsetScale, DAT_1437281a8, BSBloodSplatterShader_fFlareMult,
    DAT_1437281d8, BSBloodSplatterShader_fGlobalAlpha;
class ScreenSplatter {
public:
  static void Update();
};
// src: PC_PDB_2019 0x1401e4b30
void ScreenSplatter::Update() {
  if (ScreenSplatter_bEnabled) {
    const float delta = DAT_145b5b6d0;
    const unsigned count = ScreenSplatter_spRoot->children.size;
    BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance().Update();
    for (unsigned i = 0; i < count; ++i) {
      NiAVObject *child = ScreenSplatter_spRoot->children.GetAt(i);
      if (child) {
        BSSplatterExtraData *extra =
            static_cast<BSSplatterExtraData *>(child->GetExtraData(BSSplatterExtraData_sTag));
        extra->data.elapsed += delta;
        if (extra->data.elapsed >= extra->data.duration) {
          ScreenSplatter_uiCount -= extra->data.count;
          NiPointer<NiRefObject> sp(ScreenSplatter_spRoot->children.GetAt(i).get());
          ScreenSplatter_spRoot->DetachChildAt(i);
          NiObjectGarbage::Add(sp);
        } else {
          if (extra->data.elapsed / extra->data.duration >= DAT_1437280e8) {
            float fadeStart = extra->data.duration * DAT_1437280e8;
            extra->data.alpha =
                1.0f - (extra->data.elapsed - fadeStart) / (extra->data.duration - fadeStart);
          }
          NiUpdateData UpdateData(extra->data.elapsed, 1);
          child->Update(UpdateData);
        }
      }
    }
    BSBloodSplatterShader_fFlareOffsetScale = DAT_1437281a8;
    BSBloodSplatterShader_fFlareMult = DAT_1437281d8;
    float fade = BSBloodSplatterShader_fGlobalAlpha;
    if (!(fade >= 1.0f)) {
      fade += delta * 2.5f;
      if (fade > 1.0f)
        fade = 1.0f;
      BSBloodSplatterShader_fGlobalAlpha = fade;
    }
  }
}
}   // namespace f4m_1401e4b30

// @f4 0x1401e4d20
// ScreenSplatter::Activate   screensplatter.cpp:201
namespace f4m_1401e4d30 {
class MemoryManager;
class BSFixedString {
    const char* value;
public:
    BSFixedString(const char*);
    ~BSFixedString();
};
extern BSFixedString BSSplatterExtraData_sTag;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
class NiExtraData {
public:
    virtual ~NiExtraData();
    long refCount;
    const char* name;
    NiExtraData(const BSFixedString&);
};
struct SplatterData {
    float elapsed, duration, alpha;
    unsigned count;
};
class BSSplatterExtraData : public NiExtraData {
public:
    SplatterData data;
    virtual ~BSSplatterExtraData();
    BSSplatterExtraData(const SplatterData& value) : NiExtraData(BSSplatterExtraData_sTag), data(value) {}
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};
class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {
public:
    struct Dispatch {
        void* otherMethods[58];
        void (*Attach)(NiNode*, NiAVObject*, bool);
    };
    Dispatch* methods;
};
class NiUpdateData {
public:
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
extern NiNode* ScreenSplatter_CreateGeometry(unsigned short);
extern bool NiObjectNET_AddExtraData(NiObjectNET*, NiExtraData*);
extern void NiObjectNET_SetName(NiObjectNET*, BSFixedString&&);
extern void BSBloodSplatterShaderProperty_SetFadeSourceRecurse(NiAVObject*, float*);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern bool ScreenSplatter_bEnabled;
extern unsigned DAT_1437281f0, ScreenSplatter_uiCount;
extern float DAT_1437280d0;
extern NiNode* ScreenSplatter_spRoot;
enum ScreenSplatterType { Blood };
class ScreenSplatter {
public:
    static void Activate(unsigned, float, ScreenSplatterType);
};

// src: PC_PDB_2019 0x1401e4d30
void ScreenSplatter::Activate(unsigned auiCount, float afDuration, ScreenSplatterType) {
    if (ScreenSplatter_bEnabled) {
        unsigned remaining = DAT_1437281f0 - ScreenSplatter_uiCount;
        unsigned short count = static_cast<unsigned short>(auiCount < remaining ? auiCount : remaining);
        if (count) {
            NiNode* node = ScreenSplatter_CreateGeometry(count);
            ScreenSplatter_uiCount += count;
            SplatterData splatterData;
            splatterData.alpha = 1.0f;
            splatterData.elapsed = 0.0f;
            splatterData.duration = afDuration > 0.0f ? afDuration : DAT_1437280d0;
            splatterData.count = count;
            BSSplatterExtraData* extra = new BSSplatterExtraData(splatterData);
            NiObjectNET_AddExtraData(node, extra);
            NiObjectNET_SetName(node, BSFixedString("ScreenSplatterRoot"));
            ScreenSplatter_spRoot->methods->Attach(ScreenSplatter_spRoot, node, true);
            BSBloodSplatterShaderProperty_SetFadeSourceRecurse(node, &extra->data.alpha);
            NiUpdateData UpdateData;
            NiAVObject_Update(ScreenSplatter_spRoot, UpdateData);
        }
    }
}
}   // namespace f4m_1401e4d30

// @f4 0x1401e4f00
// ScreenSplatter::Init   screensplatter.cpp:238
namespace f4m_1401e4f10 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
    unsigned previous;
    AutoMemContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }
};
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
    unsigned char objectState[0x60 - 12];
    NiPoint3 translate;
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 16, true);
    }
};
class NiCamera : public NiAVObject {
public:
    unsigned char cameraState[0x1a0 - 0x70];
    NiCamera();
};
class NiNode : public NiAVObject {
public:
    unsigned char nodeState[0x140 - 0x70];
    NiNode(unsigned);
};
template<class T> struct NiPointer {
    T* ptr;
    void operator=(T* value) {
        if (ptr != value) {
            T* previous = ptr;
            if (value) _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (previous) {
                unsigned newRefCount = _InterlockedDecrement(&previous->refCount);
                if (!newRefCount) previous->DeleteThis();
            }
        }
    }
};
struct NiUpdateData {
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
struct NiFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool ortho;
};
class ScreenSplatterTextureManager;
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern bool NiCamera_LookAtWorldPoint(NiCamera*, const NiPoint3&, const NiPoint3&);
extern void NiFrustum_ctor(NiFrustum*, bool);
extern void NiCamera_SetViewFrustum(NiCamera*, const NiFrustum&);
extern ScreenSplatterTextureManager& BSTSingletonImplicit_QInstance();
extern void ScreenSplatterTextureManager_Begin(ScreenSplatterTextureManager*);
extern NiPointer<NiCamera> ScreenSplatter_spCamera;
extern NiPointer<NiNode> ScreenSplatter_spRoot;
extern bool DAT_1436da750, ScreenSplatter_bEnabled;
extern unsigned DAT_146541f68, DAT_146541f6c, ScreenSplatter_uiCount;
extern float ScreenSplatter_fWRadius, ScreenSplatter_fHRadius;
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Y;
class ScreenSplatter { public: static void Init(); };

// src: PC_PDB_2019 0x1401e4f10
void ScreenSplatter::Init() {
    AutoMemContext context(92);
    ScreenSplatter_bEnabled = DAT_1436da750;
    if (ScreenSplatter_bEnabled) {
        float aspect = float(DAT_146541f68) / float(DAT_146541f6c);
        ScreenSplatter_spCamera = new NiCamera;
        NiPoint3& position = ScreenSplatter_spCamera.ptr->translate;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 1.00001f;
        NiUpdateData UpdateData1;
        NiAVObject_Update(ScreenSplatter_spCamera.ptr, UpdateData1);
        NiCamera_LookAtWorldPoint(ScreenSplatter_spCamera.ptr, NiPoint3_ZERO, NiPoint3_UNIT_Y);
        NiFrustum frustum;
        NiFrustum_ctor(&frustum, false);
        frustum.ortho = false;
        frustum.top = 0.5f;
        frustum.bottom = -0.5f;
        frustum.left = aspect * -0.5f;
        frustum.right = aspect * 0.5f;
        frustum.farPlane = 10000.0f;
        frustum.nearPlane = 1.0f;
        NiCamera_SetViewFrustum(ScreenSplatter_spCamera.ptr, frustum);
        NiUpdateData UpdateData2;
        NiAVObject_Update(ScreenSplatter_spCamera.ptr, UpdateData2);
        ScreenSplatter_fWRadius = frustum.right;
        ScreenSplatter_fHRadius = frustum.top;
        ScreenSplatter_spRoot = new NiNode(0);
        ScreenSplatter_uiCount = 0;
        ScreenSplatterTextureManager_Begin(&BSTSingletonImplicit_QInstance());
    }
}
}   // namespace f4m_1401e4f10

// @f4 0x1401e63d0
// ScreenSplatterTextureManager::~ScreenSplatterTextureManager
namespace f4m_1401e63e0 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TexEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            TexEntry* pEnt = pEntry;
            if (pEnt) {
                EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEnt);
                }
            }
        }
    };
}

class ScreenSplatterTextureManager {
public:
    BSResource::RHandleType<TexEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handles[3];
    bool bComplete[3];
    ~ScreenSplatterTextureManager();
};

// src: PC_PDB_2019 0x1401e63e0
ScreenSplatterTextureManager::~ScreenSplatterTextureManager() {
}
}   // namespace f4m_1401e63e0

// @f4 0x1429b3900
// `dynamic initializer for 'bBloodSplatterEnabled''   screensplatter.cpp:41
namespace f4m_1429b3910 {
// src: PC_PDB_2019 0x1429b3910: bBloodSplatterEnabled. One definition, two functions: its dynamic initializer 0x1429b3910 and its atexit
// destructor 0x142b5b340.
SettingT<INISettingCollection> bBloodSplatterEnabled("bBloodSplatterEnabled:ScreenSplatter", true);
}   // namespace f4m_1429b3910

// @f4 0x142b5b330
// `dynamic atexit destructor for 'bBloodSplatterEnabled''
namespace f4m_142b5b340 {
// src: PC_PDB_2019 0x1429b3910: bBloodSplatterEnabled. One definition, two functions: its dynamic initializer 0x1429b3910 and its atexit
// destructor 0x142b5b340.
SettingT<INISettingCollection> bBloodSplatterEnabled("bBloodSplatterEnabled:ScreenSplatter", true);
}   // namespace f4m_142b5b340

// @f4 0x142b5b370
// `BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b5b380 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TexEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            TexEntry* pEnt = pEntry;
            if (pEnt) {
                EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEnt);
                }
            }
        }
    };
}

class ScreenSplatterTextureManager {
public:
    BSResource::RHandleType<TexEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handles[3];
};

extern ScreenSplatterTextureManager DAT_1458defa0;

// Q14: the compiler-generated atexit destructor of QInstance's static instance, written by hand.
// src: PC_PDB_2019 0x142b5b380
void QInstance_10_destroy_instance()
{
    DAT_1458defa0.~ScreenSplatterTextureManager();
}
}   // namespace f4m_142b5b380
