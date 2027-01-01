#include "f4_common.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140c66300
// MagicCaster::SetDesiredTarget   magiccaster.cpp:2127
namespace f4m_140c66310 {
enum { HANDLE_REF_COUNT_MASK = 0x3ff };

extern uint32_t BSUntypedPointerHandle_hNull;   // the bits of the null handle

template <uint32_t Bits, uint32_t GenBits>
class BSUntypedPointerHandle;

template <class T, class Handle>
class BSPointerHandle
{
public:
    static const BSPointerHandle BSUntypedPointerHandle_hNull;   // the null handle

    BSPointerHandle() : iBits(f4m_140c66310::BSUntypedPointerHandle_hNull) {}
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    uint32_t iBits;   // 0x0
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* apPtr);
};

inline ObjectRefHandle GetHandle(TESObjectREFR* apRefr)
{
    if (!(apRefr->m_uiRefCount & HANDLE_REF_COUNT_MASK)) {
        return ObjectRefHandle::BSUntypedPointerHandle_hNull;
    }
    const ObjectRefHandle& rhandle = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRefr);
    return rhandle;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();

    void SetDesiredTarget(TESObjectREFR* apDesiredTarget);

    char pad08[0x18];
    ObjectRefHandle hDesiredTarget;   // 0x20
};

// src: PC_PDB_2019 0x140c66310
void MagicCaster::SetDesiredTarget(TESObjectREFR* apDesiredTarget)
{
    hDesiredTarget = apDesiredTarget ? GetHandle(apDesiredTarget) : ObjectRefHandle();
}
}   // namespace f4m_140c66310

// @f4 0x140c664a0
// MagicCaster::SetNextTargetUpdate   magiccaster.cpp:2149
namespace f4m_140c664b0 {
namespace MagicSystem {
float GetMagicCasterTargetUpdateInterval();
}

class MagicCaster
{
public:
    void SetNextTargetUpdate();

    char pad00[0x34];
    float fCastingTimer;       // 0x34
    char pad38[0x8];
    float fNextTargetUpdate;   // 0x40
};

// src: PC_PDB_2019 0x140c664b0
void MagicCaster::SetNextTargetUpdate()
{
    const float castingTimer = fCastingTimer;
    fNextTargetUpdate = MagicSystem::GetMagicCasterTargetUpdateInterval() + castingTimer;
}
}   // namespace f4m_140c664b0

// @f4 0x140c664f0
// MagicCaster::SaveGame   magiccaster.cpp:2030
namespace f4m_140c66500 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];       // 18 BGSSaveLoadFormHeader
    TESForm* pForm;             // 28
};

class MagicItem;

// src: PC_PDB_2019
class MagicCaster
{
public:
    // src: PC_PDB_2019
    enum State
    {
        STATE_NONE = 0,
    };

    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 25

    uint8_t hSounds[0x20 - 0x08];               // 08 BSTArray<BSSoundHandle>
    ObjectRefHandle hDesiredTarget;             // 20
    MagicItem* pCurrentSpell;                   // 28
    State eState;                               // 30
    float fCastingTimer;                        // 34
    float fCurrentSpellCost;                    // 38
    float fMagnitudeOverride;                   // 3c
    float fNextTargetUpdate;                    // 40
    float fProjectileTimer;                     // 44
};

// src: PC_PDB_2019 0x140c66500
void MagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->SaveFormID((const TESForm*)pCurrentSpell, 0);
    apSaveGameBuffer->Write(fCastingTimer);
    apSaveGameBuffer->Write(fCurrentSpellCost);
    HandlePointer<TESObjectREFR> spdesiredTarget = LookupHandle(hDesiredTarget);
    apSaveGameBuffer->SaveFormID(spdesiredTarget.m_pointer, 0);
    if (spdesiredTarget.m_pointer)
        spdesiredTarget.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(fProjectileTimer);
}
}   // namespace f4m_140c66500

// @f4 0x140c66620
// MagicCaster::LoadGame   magiccaster.cpp:2018
namespace f4m_140c66630 {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

class MagicItem : public ::TESForm {};

class TESForm
{
public:
    static ::TESForm* GetFormByNumericID(unsigned int aiSearchID) throw();
};

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
    bool LoadFormID(unsigned int& aiFormID) throw();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle) throw();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

class MagicCaster
{
public:
    enum State : int;

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    char pad08[0x18];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;   // 0x20
    MagicItem* pCurrentSpell;   // 0x28
    State eState;               // 0x30
    float fCastingTimer;        // 0x34
    float fCurrentSpellCost;    // 0x38
    char pad3c[0x8];
    float fProjectileTimer;     // 0x44
};

// src: PC_PDB_2019 0x140c66630
void MagicCaster::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&eState, 4, 4);
    {
        unsigned int iformID = 0;
        apLoadGameBuffer->LoadFormID(iformID);
        pCurrentSpell = dynamic_cast<MagicItem*>(TESForm::GetFormByNumericID(iformID));
    }
    apLoadGameBuffer->LoadDataEndian(&fCastingTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fCurrentSpellCost, 4, 4);
    apLoadGameBuffer->LoadFormID(hDesiredTarget);
    apLoadGameBuffer->LoadDataEndian(&fProjectileTimer, 4, 4);
}
}   // namespace f4m_140c66630

// @f4 0x140c66970
// MagicCaster::PrepareSound   magiccaster.cpp:2182
namespace f4m_140c66980 {
// src: PC_PDB_2019 0x140c66980
//
// MagicCaster::PrepareSound: looks up the sound the current spell makes for one
// of the magic system's sound ids, releases the handle the caster kept for that
// id, and starts the sound on the caster's reference so it follows it.
//
// Only the engine types this function touches are declared below, with the
// layouts the pack gives and the virtual tables of the executable.

namespace MagicSystem
{
enum SoundID
{
	kSoundID_None = 0
};
}

class NiAVObject;
class BGSSoundDescriptorForm;
class EffectSetting;
class MagicTarget;
class TESObjectREFR;

// The interface the audio manager starts a sound from. The per-playback data it
// can carry along is nested in it.
class BSISoundDescriptor
{
public:
	struct ExtraResolutionData;

	virtual void Reserved00();
	virtual void Reserved01();
	virtual void Reserved02();
};

// A running sound: the handle id plus its flags.
class BSSoundHandle
{
public:
	bool Release(bool abFadeOut);
	void SetObjectToFollow(NiAVObject* apObject);

	uint32_t uiHandle;   // +0
	uint32_t uiFlags;    // +4
};

// The audio manager. Only the one query this function makes is declared.
class BSAudioManager
{
public:
	float GetListenerDistance(const NiPoint3& arPosition) const;
	bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor,
	                    float afDistance, unsigned int auiType, BSISoundDescriptor::ExtraResolutionData* apExtraData);
};

// BSAudioManager::QPlatformInstance
BSAudioManager* BSAudioManager_QInstance();

// The header every game object starts with: the virtual table, the form id, the
// type and flags, and the file the form came from.
class TESForm
{
public:
	virtual void Reserved00();
	virtual void Reserved01();
	virtual void Reserved02();

	uint32_t m_formID;        // +8
	uint32_t m_formType;      // +0xc
	uint32_t m_formFlags;     // +0x10
	void*    m_pParentFile;   // +0x18
};

// A sound descriptor that is also a form: the descriptor interface sits after
// the form header.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// The magic item's effect setting; its sound table is what PrepareSound reads.
class EffectSetting
{
public:
	BGSSoundDescriptorForm* GetSound(MagicSystem::SoundID aeID) const;
};

// The spell being cast.
class MagicItem
{
public:
	EffectSetting* GetAVEffect();
};

// The engine's dynamic array: the allocator's block comes first, the element
// count last. Only the element access this function makes is declared here; the
// shared header owns the allocator and the count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A pointer handle the caster keeps for its desired target.
struct BSPointerHandle
{
	uint64_t m_handle;
};

// A reference in the world. The table is walked by the reference's own
// interface; the node accessor this function calls sits at 0x460, and the
// position its 3D is measured from at 0xd0.
class TESObjectREFR
{
public:
	virtual void Reserved000();
	virtual void Reserved001();
	virtual void Reserved002();
	virtual void Reserved003();
	virtual void Reserved004();
	virtual void Reserved005();
	virtual void Reserved006();
	virtual void Reserved007();
	virtual void Reserved008();
	virtual void Reserved009();
	virtual void Reserved010();
	virtual void Reserved011();
	virtual void Reserved012();
	virtual void Reserved013();
	virtual void Reserved014();
	virtual void Reserved015();
	virtual void Reserved016();
	virtual void Reserved017();
	virtual void Reserved018();
	virtual void Reserved019();
	virtual void Reserved020();
	virtual void Reserved021();
	virtual void Reserved022();
	virtual void Reserved023();
	virtual void Reserved024();
	virtual void Reserved025();
	virtual void Reserved026();
	virtual void Reserved027();
	virtual void Reserved028();
	virtual void Reserved029();
	virtual void Reserved030();
	virtual void Reserved031();
	virtual void Reserved032();
	virtual void Reserved033();
	virtual void Reserved034();
	virtual void Reserved035();
	virtual void Reserved036();
	virtual void Reserved037();
	virtual void Reserved038();
	virtual void Reserved039();
	virtual void Reserved040();
	virtual void Reserved041();
	virtual void Reserved042();
	virtual void Reserved043();
	virtual void Reserved044();
	virtual void Reserved045();
	virtual void Reserved046();
	virtual void Reserved047();
	virtual void Reserved048();
	virtual void Reserved049();
	virtual void Reserved050();
	virtual void Reserved051();
	virtual void Reserved052();
	virtual void Reserved053();
	virtual void Reserved054();
	virtual void Reserved055();
	virtual void Reserved056();
	virtual void Reserved057();
	virtual void Reserved058();
	virtual void Reserved059();
	virtual void Reserved060();
	virtual void Reserved061();
	virtual void Reserved062();
	virtual void Reserved063();
	virtual void Reserved064();
	virtual void Reserved065();
	virtual void Reserved066();
	virtual void Reserved067();
	virtual void Reserved068();
	virtual void Reserved069();
	virtual void Reserved070();
	virtual void Reserved071();
	virtual void Reserved072();
	virtual void Reserved073();
	virtual void Reserved074();
	virtual void Reserved075();
	virtual void Reserved076();
	virtual void Reserved077();
	virtual void Reserved078();
	virtual void Reserved079();
	virtual void Reserved080();
	virtual void Reserved081();
	virtual void Reserved082();
	virtual void Reserved083();
	virtual void Reserved084();
	virtual void Reserved085();
	virtual void Reserved086();
	virtual void Reserved087();
	virtual void Reserved088();
	virtual void Reserved089();
	virtual void Reserved090();
	virtual void Reserved091();
	virtual void Reserved092();
	virtual void Reserved093();
	virtual void Reserved094();
	virtual void Reserved095();
	virtual void Reserved096();
	virtual void Reserved097();
	virtual void Reserved098();
	virtual void Reserved099();
	virtual void Reserved100();
	virtual void Reserved101();
	virtual void Reserved102();
	virtual void Reserved103();
	virtual void Reserved104();
	virtual void Reserved105();
	virtual void Reserved106();
	virtual void Reserved107();
	virtual void Reserved108();
	virtual void Reserved109();
	virtual void Reserved110();
	virtual void Reserved111();
	virtual void Reserved112();
	virtual void Reserved113();
	virtual void Reserved114();
	virtual void Reserved115();
	virtual void Reserved116();
	virtual void Reserved117();
	virtual void Reserved118();
	virtual void Reserved119();
	virtual void Reserved120();
	virtual void Reserved121();
	virtual void Reserved122();
	virtual void Reserved123();
	virtual void Reserved124();
	virtual void Reserved125();
	virtual void Reserved126();
	virtual void Reserved127();
	virtual void Reserved128();
	virtual void Reserved129();
	virtual void Reserved130();
	virtual void Reserved131();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual NiAVObject* Load3D(bool abBackground);
	virtual void Release3DRelatedData();
	virtual void Set3D(NiAVObject* apNode, bool abBackground);
	virtual bool ShouldBackgroundClone() const;
	virtual void Reserved138();
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* Get3D(bool abBackground) const;
};

// The position a reference's 3D sits at; the members before it are not part of
// what this function reads.
inline NiPoint3& PositionOf(TESObjectREFR* apRefr)
{
	return *(NiPoint3*)((char*)apRefr + 0xd0);
}

class MagicCaster
{
public:
	virtual ~MagicCaster();
	virtual void Update(float afTime);
	virtual void Reserved02();
	virtual MagicTarget* FindTouchTarget();
	virtual void RequestCastImpl();
	virtual void Reserved05();
	virtual void StartReadyImpl();
	virtual void Reserved07();
	virtual void Reserved08();
	virtual void Reserved09();
	virtual void Reserved10();
	virtual void Reserved11();
	virtual TESObjectREFR* GetCasterRefr();
	virtual void PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell);

	BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;   // +8
	BSPointerHandle hDesiredTarget;                           // +0x20
	MagicItem* pCurrentSpell;                                 // +0x28
};

void MagicCaster::PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell)
{
	MagicItem* pSpell = apSpell ? apSpell : pCurrentSpell;
	EffectSetting* pEffect = pSpell ? pSpell->GetAVEffect() : NULL;
	BGSSoundDescriptorForm* pSound = pEffect ? pEffect->GetSound(aeID) : NULL;

	BSSoundHandle& hSound = hSounds[aeID];
	hSound.Release(true);

	TESObjectREFR* pRefr = GetCasterRefr();
	if (pSound && pRefr)
	{
		float fDistance = BSAudioManager_QInstance()->GetListenerDistance(PositionOf(pRefr));
		BSAudioManager_QInstance()->GetSoundHandle(hSound, *pSound, fDistance, 0, NULL);
		hSound.SetObjectToFollow(pRefr->Get3D());
	}
}
}   // namespace f4m_140c66980

// @f4 0x140c66a60
// MagicCaster::PlaySound   magiccaster.cpp:2233
namespace f4m_140c66a70 {
class BSSoundHandle
{
public:
    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5

    bool IsValid() const;
    bool IsPlaying() const;
    bool Play();
    bool SetPosition(const NiPoint3& arPos);
    bool Stop();
};

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class MagicItem;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void PrepareSound(MagicSystem::SoundID, MagicItem*);   // slot 28

    void PlaySound(MagicSystem::SoundID aeID);

    BSSoundHandle* hSounds;   // 0x08 (the array's data pointer)
};

// src: PC_PDB_2019 0x140c66a70
void MagicCaster::PlaySound(MagicSystem::SoundID aeID)
{
    BSSoundHandle& handle = hSounds[static_cast<uint32_t>(aeID)];
    if (!handle.IsValid()) {
        PrepareSound(aeID, NULL);
    }
    if (handle.IsValid()) {
        if (handle.IsPlaying()) {
            handle.Stop();
        }
        handle.SetPosition(reinterpret_cast<const NiPoint3&>(GetCasterStatsObject()->data.Location));
        handle.Play();
    }
}
}   // namespace f4m_140c66a70

// @f4 0x140c66dc0
// MagicCaster::GetDefaultProjectileOrigin   magiccaster.cpp:2136
namespace f4m_140c66dd0 {
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}
class NiNode : public NiAVObject {};

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();   // slot 15

    void GetDefaultProjectileOrigin(NiPoint3& arResult, TESObjectREFR* apCasterREFR);
};

// src: PC_PDB_2019 0x140c66dd0
void MagicCaster::GetDefaultProjectileOrigin(NiPoint3& arResult, TESObjectREFR* apCasterREFR)
{
    if (!apCasterREFR) {
        apCasterREFR = GetCasterObjectReference(NULL);
    }
    NiNode* pnode = GetMagicNode();
    if (pnode) {
        arResult = reinterpret_cast<const NiPoint3&>(pnode->m_kWorld.m_Translate);
    } else if (apCasterREFR) {
        arResult = reinterpret_cast<const NiPoint3&>(apCasterREFR->data.Location);
    }
}
}   // namespace f4m_140c66dd0
