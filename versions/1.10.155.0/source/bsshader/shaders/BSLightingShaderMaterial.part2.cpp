#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x142826540
// BSLightingShaderMaterialBase::LoadTextureSet   bslightingshadermaterial.cpp:760
namespace f4m_142826550 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};
struct BSNonReentrantSpinLock {
  long lLock;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&lLock, 0);
  }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned int uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (uiNewRefCount == 0)
      DeleteThis();
  }
};
class NiTexture : public NiRefObject {};
class BSTextureSet : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  NiPointer &operator=(T *pObject) {
    T *pOld = m_pObject;
    if (pOld != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
};

namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
struct EntryBase;
template <class T> class EntryDB;
template <class D, class DB> struct EntryDBTraits {
  struct CArgs;
};
struct EntryBase {
  unsigned int uiFile, uiExt, uiDir;
  unsigned int Ctrl;
  void *pStream;
};
template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
};
template <class E> class EntryQueue {
public:
  unsigned __int64 lock;
  E *head;
  E **tail;
  void Push(E *apEntry);
};
struct EntryDBBaseUtil {
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
} // namespace BSResource
typedef BSResource::Entry<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>
    TextureEntry;

struct TextureDBState {
  unsigned char precedingState[0x22700];
  struct {
    BSResource::EntryQueue<TextureEntry> Buckets[64];
    volatile unsigned int uiStep;
    void Push(TextureEntry *apEntry, unsigned int auiStepDelay) {
      auiStepDelay += uiStep;
      auiStepDelay &= 63;
      Buckets[auiStepDelay].Push(apEntry);
    }
  } ReleaseQueueData;
};
extern TextureDBState *DAT_1458d0800;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
  E *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType() {
    if (pEntry) {
      E *released = pEntry;
      TextureDBState *state = DAT_1458d0800;
      if (EntryDBBaseUtil::ReleaseEntryAction(released))
        state->ReleaseQueueData.Push(released, 63);
    }
  }
};
} // namespace BSResource
typedef BSResource::RHandleType<TextureEntry,
                                BSResource::EntryDB<BSTextureDB::DBTraits> >
    TextureHandle;

extern NiTexture *DAT_146542000;
extern bool DAT_146722da0;

class BSShaderMaterial {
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
  unsigned char pad08[0x30];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
  virtual void PrefetchTextures(TextureHandle *apHandles,
                                BSTextureSet *apTextureSet);
  virtual void LoadPrefetchedTextures(BSTextureSet *apTextureSet,
                                      TextureHandle *apHandles);
  virtual void OnLoadTextureSet(BSTextureSet *apTextureSet);
  float kSpecularColor[4];
  NiPointer<NiTexture> spDiffuseTexture;
  NiPointer<NiTexture> spNormalTexture;
  NiPointer<NiTexture> spRimSoftLightingTexture;
  NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
  NiPointer<NiTexture> spLookupTexture;
  int eTextureClampMode;
  NiPointer<BSTextureSet> spTextureSet;
  float fMaterialAlpha;
  float fRefractionPower;
  float fSmoothness;
  float fSpecularColorScale;
  float fFresnelPower;
  float fWetnessControl_SpecScale;
  float fWetnessControl_SpecPowerScale;
  float fWetnessControl_SpecMin;
  float fWetnessControl_EnvMapScale;
  float fWetnessControl_FresnelPower;
  float fWetnessControl_Metalness;
  float fSubSurfaceLightRolloff;
  float fRimLightPower;
  float fBackLightPower;
  float fLookupScale;
  BSNonReentrantSpinLock LoadTextureSetLock;
  void LoadTextureSet(const char *apcFilename, BSTextureSet *apTextureSet,
                      bool abDoXenonSpecularCheck);
};

// src: PC_PDB_2019 0x142826550
void BSLightingShaderMaterialBase::LoadTextureSet(const char *apcFilename,
                                                  BSTextureSet *apTextureSet,
                                                  bool abDoXenonSpecularCheck) {
  BSAutoLock<BSNonReentrantSpinLock> lock(LoadTextureSetLock);
  if (spDiffuseTexture == DAT_146542000 || !spDiffuseTexture) {
    if (apTextureSet)
      spTextureSet = apTextureSet;
    BSTextureSet *pTextureSet = spTextureSet;
    if (pTextureSet) {
      if (DAT_146722da0) {
        TextureHandle hprefetchTextures[10];
        PrefetchTextures(hprefetchTextures, pTextureSet);
        LoadPrefetchedTextures(pTextureSet, hprefetchTextures);
      } else {
        OnLoadTextureSet(pTextureSet);
      }
    }
  }
}
}   // namespace f4m_142826550

// @f4 0x1428272d0
// BSLightingShaderMaterial::Create   bslightingshadermaterial.cpp:956
namespace f4m_1428272e0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1428272e0
{
    explicit ScopedMemoryContext_1428272e0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1428272e0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class ShaderMaterialBase_FUN_142825a00
{
public:
    ShaderMaterialBase_FUN_142825a00() throw();
    virtual void Dummy();
    char data[0xB8];
};

class BSLightingShaderMaterial : public ShaderMaterialBase_FUN_142825a00
{
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    BSLightingShaderMaterial() throw() {}
    virtual void Dummy() {}

    static BSLightingShaderMaterial* BSLightingShaderMaterial_Create();
};

BSLightingShaderMaterial* BSLightingShaderMaterial::BSLightingShaderMaterial_Create()
{
    ScopedMemoryContext_1428272e0 context(0x1A);
    return new BSLightingShaderMaterial();
}
}   // namespace f4m_1428272e0

// @f4 0x1428282c0
// BSLightingShaderMaterialGlowmap::Create   bslightingshadermaterial.cpp:1678
namespace f4m_1428282d0 {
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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};



extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialGlowmap@@6B@ at DAT_143095fa8, the vtable the inlined constructor installs).
extern void* DAT_143095fa8;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541ff8;

// A BSLightingShaderMaterialGlowmap (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct GlowmapMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	GlowmapMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &DAT_143095fa8;
		m_objectC0.m_object = DAT_146541ff8;
		NiRefObject* object = DAT_146541ff8;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
GlowmapMaterialNew* BSLightingShaderMaterialGlowmap_Create()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(GlowmapMaterialNew), 0, false);
	return new (memory) GlowmapMaterialNew;
}
}   // namespace f4m_1428282d0

// @f4 0x142828640
// BSLightingShaderMaterialParallax::Create   bslightingshadermaterial.cpp:1876
namespace f4m_142828650 {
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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};



extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialParallax@@6B@ at DAT_143096048, the vtable the inlined constructor installs).
extern void* DAT_143096048;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541fc0;

// A BSLightingShaderMaterialParallax (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct ParallaxMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	ParallaxMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &DAT_143096048;
		m_objectC0.m_object = DAT_146541fc0;
		NiRefObject* object = DAT_146541fc0;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
ParallaxMaterialNew* BSLightingShaderMaterialParallax_Create()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(ParallaxMaterialNew), 0, false);
	return new (memory) ParallaxMaterialNew;
}
}   // namespace f4m_142828650

// @f4 0x142828f70
// BSLightingShaderMaterialDismemberment::Create   bslightingshadermaterial.cpp:2377
namespace f4m_142828f80 {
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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};



extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialDismemberment@@6B@ at DAT_143096188, the vtable the inlined constructor installs).
extern void* DAT_143096188;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541fc0;

// A BSLightingShaderMaterialDismemberment (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct DismembermentMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	DismembermentMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &DAT_143096188;
		m_objectC0.m_object = DAT_146541fc0;
		NiRefObject* object = DAT_146541fc0;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
DismembermentMaterialNew* BSLightingShaderMaterialDismemberment_Create()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(DismembermentMaterialNew), 0, false);
	return new (memory) DismembermentMaterialNew;
}
}   // namespace f4m_142828f80

// @f4 0x142829390
// BSLightingShaderMaterialFace::Create   bslightingshadermaterial.cpp:2600
namespace f4m_1428293a0 {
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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};



extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at DAT_143096228, the vtable the inlined constructor installs).
extern void* DAT_143096228;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541ff8;

// A BSLightingShaderMaterialFace (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct FaceMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	FaceMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &DAT_143096228;
		m_objectC0.m_object = DAT_146541ff8;
		NiRefObject* object = DAT_146541ff8;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
FaceMaterialNew* BSLightingShaderMaterialFace_Create()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(FaceMaterialNew), 0, false);
	return new (memory) FaceMaterialNew;
}
}   // namespace f4m_1428293a0

// @f4 0x142b4b890
// `dynamic initializer for 'bDefaultLandscape_WetnessControl_UseScreenSpaceReflections''   bslightingshadermaterial.cpp:49
namespace f4m_142b4b8a0 {
// src: PC_PDB_2019 0x142b4b8a0: bDefaultLandscape_WetnessControl_UseScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b4b8a0 and its atexit
// destructor 0x142c091d0.
SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections("bDefaultLandscape_WetnessControl_UseScreenSpaceReflections", true);
}   // namespace f4m_142b4b8a0

// @f4 0x142c091c0
// `dynamic atexit destructor for 'bDefaultLandscape_WetnessControl_UseScreenSpaceReflections''
namespace f4m_142c091d0 {
// src: PC_PDB_2019 0x142b4b8a0: bDefaultLandscape_WetnessControl_UseScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b4b8a0 and its atexit
// destructor 0x142c091d0.
SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections("bDefaultLandscape_WetnessControl_UseScreenSpaceReflections", true);
}   // namespace f4m_142c091d0

// @f4 0x142c09200
// `dynamic atexit destructor for 'fDefaultLandscape_WetnessControl_EnvMapScale''
namespace f4m_142c09210 {
// src: PC_PDB_2019 0x142b4b900: fDefaultLandscape_WetnessControl_EnvMapScale. One definition, two functions: its dynamic initializer 0x142b4b900 and its atexit
// destructor 0x142c09210.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_EnvMapScale("fDefaultLandscape_WetnessControl_EnvMapScale", 1.5f);
}   // namespace f4m_142c09210

// @f4 0x142c09240
// `dynamic atexit destructor for 'fDefaultLandscape_WetnessControl_FresnelPower''
namespace f4m_142c09250 {
// src: PC_PDB_2019 0x142b4b970: fDefaultLandscape_WetnessControl_FresnelPower. One definition, two functions: its dynamic initializer 0x142b4b970 and its atexit
// destructor 0x142c09250.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_FresnelPower("fDefaultLandscape_WetnessControl_FresnelPower", 0.65f);
}   // namespace f4m_142c09250

// @f4 0x142c09280
// `dynamic atexit destructor for 'fDefaultLandscape_WetnessControl_Metalness''
namespace f4m_142c09290 {
// src: PC_PDB_2019 0x142b4b9e0: fDefaultLandscape_WetnessControl_Metalness. One definition, two functions: its dynamic initializer 0x142b4b9e0 and its atexit
// destructor 0x142c09290.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_Metalness("fDefaultLandscape_WetnessControl_Metalness", 0.35f);
}   // namespace f4m_142c09290

// @f4 0x142c092c0
// `dynamic atexit destructor for 'fDefaultLandscape_WetnessControl_SpecMin''
namespace f4m_142c092d0 {
// src: PC_PDB_2019 0x142b4ba50: fDefaultLandscape_WetnessControl_SpecMin. One definition, two functions: its dynamic initializer 0x142b4ba50 and its atexit
// destructor 0x142c092d0.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecMin("fDefaultLandscape_WetnessControl_SpecMin", 0.3f);
}   // namespace f4m_142c092d0

// @f4 0x142c09300
// `dynamic atexit destructor for 'fDefaultLandscape_WetnessControl_SpecPowerScale''
namespace f4m_142c09310 {
// src: PC_PDB_2019 0x142b4bac0: fDefaultLandscape_WetnessControl_SpecPowerScale. One definition, two functions: its dynamic initializer 0x142b4bac0 and its atexit
// destructor 0x142c09310.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecPowerScale("fDefaultLandscape_WetnessControl_SpecPowerScale", 2.75f);
}   // namespace f4m_142c09310

// @f4 0x142c09340
// `dynamic atexit destructor for 'fDefaultLandscape_WetnessControl_SpecScale''
namespace f4m_142c09350 {
// src: PC_PDB_2019 0x142b4bb30: fDefaultLandscape_WetnessControl_SpecScale. One definition, two functions: its dynamic initializer 0x142b4bb30 and its atexit
// destructor 0x142c09350.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecScale("fDefaultLandscape_WetnessControl_SpecScale", 0.5f);
}   // namespace f4m_142c09350
