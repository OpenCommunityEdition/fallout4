#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include <stdint.h>
#include <float.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x141c125b0
// NiControllerSequence::LinkObject   nicontrollersequence.cpp:2551
namespace f4m_141c125c0 {
struct SeqRefObj {
    virtual ~SeqRefObj() {}
    virtual void DeleteThis() {}
    uint32_t refCount; // +8
};

struct SeqSource {
    uint8_t pad[8];
    uint32_t type; // +8
};

struct SeqTarget {
    uint8_t pad0[0x38];
    SeqRefObj* first;      // +0x38
    uint8_t pad1[0x20];
    SeqRefObj* second;     // +0x60
    uint8_t pad2[0x40];
    SeqRefObj** list;      // +0xa8
    uint16_t listCount;    // +0xb0
};

extern void NiObject_LinkObject(SeqTarget* self, SeqSource* src);
extern SeqRefObj* NiStream_GetObjectFromLinkID(SeqSource* src);

void NiControllerSequence_LinkObject(SeqTarget* self, SeqSource* src)
{
    NiObject_LinkObject(self, src);
    SeqRefObj* obj = NiStream_GetObjectFromLinkID(src);
    SeqRefObj* old = self->first;
    if (old != obj) {
        if (obj) _InterlockedIncrement((long*)&obj->refCount);
        self->first = obj;
        if (old) {
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0) old->DeleteThis();
        }
    }
    self->second = NiStream_GetObjectFromLinkID(src);
    uint16_t i = 0;
    if (src->type - 0x16 <= 6) {
        NiStream_GetObjectFromLinkID(src);
        self->list = 0;
        self->listCount = i;
    }
    if (src->type > 0x1c && i < self->listCount) {
        do {
            SeqRefObj* item = NiStream_GetObjectFromLinkID(src);
            SeqRefObj** slot = &self->list[i];
            SeqRefObj* cur = *slot;
            if (cur != item) {
                if (item) _InterlockedIncrement((long*)&item->refCount);
                *slot = item;
                if (cur) {
                    uint32_t remaining = _InterlockedDecrement((long*)&cur->refCount);
                    if (remaining == 0) cur->DeleteThis();
                }
            }
            ++i;
        } while (i < self->listCount);
    }
}
}   // namespace f4m_141c125c0

// @f4 0x141c126a0
// NiControllerSequence::RegisterStreamables   nicontrollersequence.cpp:2426
namespace f4m_141c126b0 {
class NiRTTI;
class NiCloningProcess;
class NiBinaryStream;
class NiObject;

class NiStream
{
public:
    // Virtual names and order: src: modding community (CommonLibF4 layout); slot positions confirmed by the match.
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* a_stream);
    virtual bool Load(char* a_buffer, uint64_t a_size);
    virtual bool Load(const char* a_fileName);
    virtual bool Save(NiBinaryStream* a_stream);
    virtual bool Save(char*& a_buffer, uint64_t& a_size);
    virtual bool Save(const char* a_fileName);
    virtual bool RegisterFixedString(const BSFixedString& a_string);
    virtual bool RegisterSaveObject(NiObject* a_object);
    virtual void ChangeObject(NiObject* a_object);
};

class NiObject : public NiRefObject
{
public:
    // Virtual names and order: src: modding community (CommonLibF4 layout); slot positions confirmed by the match.
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);
    virtual void LoadBinary(NiStream& a_stream);
    virtual void LinkObject(NiStream& a_stream);
    virtual bool RegisterStreamables(NiStream& a_stream);
    virtual void SaveBinary(NiStream& a_stream);
    virtual bool IsEqual(NiObject* a_object);
};

class NiInterpolator : public NiObject
{
};

class NiInterpController : public NiObject
{
};

class NiBlendInterpolator;
class NiTextKeyExtraData : public NiObject
{
};

class NiControllerSequence : public NiObject
{
public:
    class InterpArrayItem
    {
    public:
        NiInterpolator* interpolator;       // 00
        NiInterpController* interpCtlr;     // 08
        NiBlendInterpolator* blendInterp;   // 10
        uint8_t blendIdx;                   // 18
        uint8_t priority;                   // 19
    };

    class IDTag
    {
    public:
        BSFixedString avObjectName;     // 00
        BSFixedString propertyType;     // 08
        BSFixedString ctlrType;         // 10
        BSFixedString ctlrID;           // 18
        BSFixedString interpolatorID;   // 20
    };

    virtual bool RegisterStreamables(NiStream& a_stream);

    BSFixedString name;                 // 10
    uint32_t arraySize;                 // 18
    uint32_t arrayGrowBy;               // 1C
    InterpArrayItem* interpArray;       // 20
    IDTag* idTagArray;                  // 28
    float seqWeight;                    // 30
    NiTextKeyExtraData* textKeys;       // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    BSFixedString accumRootName;        // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unkA0;                     // A0
    NiObject** unkA8;                   // A8
    uint16_t unkB0;                     // B0
};

// src: PC_PDB_2019 0x141c126b0
bool NiControllerSequence::RegisterStreamables(NiStream& a_stream)
{
    if (!NiObject::RegisterStreamables(a_stream)) {
        return false;
    }

    for (uint32_t i = 0; i < arraySize; ++i) {
        InterpArrayItem& item = interpArray[i];
        if (item.interpolator) {
            item.interpolator->RegisterStreamables(a_stream);
        }
        if (item.interpCtlr) {
            item.interpCtlr->RegisterStreamables(a_stream);
        }

        IDTag& tag = idTagArray[i];
        a_stream.RegisterFixedString(tag.avObjectName);
        a_stream.RegisterFixedString(tag.propertyType);
        a_stream.RegisterFixedString(tag.ctlrType);
        a_stream.RegisterFixedString(tag.ctlrID);
        a_stream.RegisterFixedString(tag.interpolatorID);
    }

    if (textKeys) {
        textKeys->RegisterStreamables(a_stream);
    }

    a_stream.RegisterFixedString(name);
    a_stream.RegisterFixedString(accumRootName);

    for (uint16_t i = 0; i < unkB0; ++i) {
        unkA8[i]->RegisterStreamables(a_stream);
    }

    return true;
}
}   // namespace f4m_141c126b0

// @f4 0x141c12800
// NiControllerSequence::SaveBinary   nicontrollersequence.cpp:2454
namespace f4m_141c12810 {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Write(const T& value) {
        position += methods->write(this, &value, sizeof(value));
    }
};

class NiObject;
struct NiStream {
    struct Methods {
        void* preceding[11];
        void (*saveLink)(NiStream*, const NiObject*);
    };
    const Methods* methods;
    uint8_t unknown08[0x398];
    BinaryOutput* output;

    void SaveLink(const NiObject* object) { methods->saveLink(this, object); }
};

void NiStream_SaveFixedString(NiStream&, const BSFixedString&);
void NiObject_SaveBinary(NiObject*, NiStream&);

class NiObject {
public:
    uint8_t objectData[0x10];
};

class NiControllerSequence : public NiObject {
public:
    struct InterpArrayItem {
        NiObject* interpolator;
        NiObject* controller;
        NiObject* blendInterpolator;
        uint8_t blendIndex, priority;
    };
    struct IDTag {
        BSFixedString objectName, propertyType, controllerType, controllerID, interpolatorID;
    };
    BSFixedString name;
    uint32_t arraySize, growBy;
    InterpArrayItem* items;
    IDTag* tags;
    float weight;
    NiObject* textKeys;
    uint32_t cycleType;
    float frequency, beginKeyTime, endKeyTime;
    uint8_t timingState[0x10];
    NiObject* owner;
    uint8_t playbackState[0x20];
    BSFixedString accumRootName;
    uint8_t rootState[0x18];
    NiObject** animNotes;
    uint16_t numNotes;

    void SaveBinary(NiStream& stream);
};

static_assert(sizeof(NiControllerSequence::InterpArrayItem) == 0x20, "interpolator slot");
static_assert(sizeof(NiControllerSequence::IDTag) == 0x28, "identifier tag");

// src: NiControllerSequence RTTI and CommonLibF4's sequence and IDTag layouts.
void NiControllerSequence::SaveBinary(NiStream& stream)
{
    NiObject_SaveBinary(this, stream);
    NiStream_SaveFixedString(stream, name);
    stream.output->Write(arraySize);
    stream.output->Write(growBy);

    for (uint32_t i = 0; i < arraySize; ++i) {
        const InterpArrayItem& item = items[i];
        stream.SaveLink(item.interpolator);
        stream.SaveLink(item.controller);
        stream.output->Write(item.priority);
        const IDTag& tag = tags[i];
        NiStream_SaveFixedString(stream, tag.objectName);
        NiStream_SaveFixedString(stream, tag.propertyType);
        NiStream_SaveFixedString(stream, tag.controllerType);
        NiStream_SaveFixedString(stream, tag.controllerID);
        NiStream_SaveFixedString(stream, tag.interpolatorID);
    }
    stream.output->Write(weight);
    stream.SaveLink(textKeys);
    stream.output->Write(cycleType);
    stream.output->Write(frequency);
    stream.output->Write(beginKeyTime);
    stream.output->Write(endKeyTime);
    stream.SaveLink(owner);
    NiStream_SaveFixedString(stream, accumRootName);
    stream.output->Write(numNotes);
    for (uint16_t i = 0; i < numNotes; ++i)
        stream.SaveLink(animNotes[i]);
}
}   // namespace f4m_141c12810

// @f4 0x141c12c60
// NiControllerSequence::CreateObject   nicontrollersequence.cpp:2488
namespace f4m_141c12c70 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* NiControllerSequence_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141c12c70 {
    uint32_t prev;

    AutoTag_141c12c70(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_141c12c70()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_141c12c70()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xb8-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag_141c12c70()
{
    AutoTag_141c12c70 guard(0x74);
    void* obj = MemoryManager_Allocate(GetMemMgr_141c12c70(), 0xb8, 0, false);
    if (obj) {
        return NiControllerSequence_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_141c12c70

// @f4 0x141c131b0
// NiControllerSequence::CreateSequenceFromFile   nicontrollersequence.cpp:152
namespace f4m_141c131c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* NiStream_ctor(void*, int, void*);
void* NiStream_dtor(void*);
unsigned char NiStream_Load(void*, void*);
void* NiControllerSequence_CreateSequenceFromFile(void*, int, void*);

void NiControllerSequence_CreateSequenceFromFile_2(void* apArg1, int apArg2, Object* apArg3)
{
    unsigned char tmp[1792];
    Object3* tmp2;
    NiStream_ctor(tmp, apArg2, apArg3);
    tmp2 = 0;
    unsigned char result2 = NiStream_Load(tmp, apArg1);
    if (result2 == 0 && apArg3->m0 != 0)
    {
        Object2* value3 = apArg3->m0;
        apArg3->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value3->m8);
        if (count0 == 0)
        {
            value3->vf1();
        }
    }
    NiControllerSequence_CreateSequenceFromFile(tmp, apArg2, &tmp2);
    if ((void*)apArg3->m0 != (void*)tmp2)
    {
        Object2* value7 = apArg3->m0;
        if (tmp2 != 0)
        {
            void* value6 = apArg3->m0;
            _InterlockedIncrement((long*)&tmp2->m8);
            value7 = (Object2*)value6;
        }
        apArg3->m0 = (Object2*)tmp2;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                value7->vf1();
            }
        }
    }
    if (tmp2 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp2->m8) == 0)
        {
            tmp2->vf1();
        }
    }
    NiStream_dtor(tmp);
}
}   // namespace f4m_141c131c0

// @f4 0x141c133a0
// NiControllerSequence::CreateAllSequencesFromFile   nicontrollersequence.cpp:182
namespace f4m_141c133b0 {
void NiStream_ctor(uint64_t);
void NiStream_dtor(uint64_t);
uint64_t NiStream_Load(uint64_t, uint64_t);
uint8_t NiControllerSequence_CreateAllSequencesFromFile(uint64_t, uint64_t);

uint8_t NiControllerSequence_CreateAllSequencesFromFile_2(uint64_t arg1,uint64_t arg2)
{
  char value1;
  uint8_t value2;
  uint64_t value3;
  uint8_t value4 [1792];
  
  NiStream_ctor((uint64_t)(value4));
  value1 = (char)(NiStream_Load((uint64_t)(value4), (uint64_t)(arg1)));
  if (value1 == 0) {
    value2 = 0;
  }
  else {
    value3 = NiControllerSequence_CreateAllSequencesFromFile((uint64_t)(value4), (uint64_t)(arg2));
    value2 = (uint8_t)value3;
  }
  NiStream_dtor((uint64_t)(value4));
  return value2;
}
}   // namespace f4m_141c133b0

// @f4 0x141c136e0
// NiControllerSequence::SetPhase   nicontrollersequence.cpp:2842
namespace f4m_141c136f0 {
// src: PC_PDB_2019 (class name).  Reasoned field.
class NiInterpolator {
public:
    virtual ~NiInterpolator();

    uint8_t unk08[0x18 - 0x08];
    float m_fLastTime;
};

class NiTextKeyExtraData;
class NiControllerManager;
class NiAVObject;
class NiStringPalette;
class BSAnimNote;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
// src: PC_PDB_2019 (class layout)
class NiControllerSequence : public NiObject {
public:
    // One interpolator slot (32 bytes).  Reasoned layout.
    struct InterpArrayItem {
        void* m_pkBlendInterp;
        NiPointer<NiInterpolator> m_spInterpolator;
        uint8_t unk10[0x20 - 0x10];
    };

    // The names that bind a slot to its target (40 bytes).  Reasoned layout.
    struct IDTag {
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    enum CycleType {
    };
    enum AnimState {
    };

    void SetPhase(float afPhase, bool abUpdateControllers);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// Whether a controller type name is "NiTransformController" (checked by two of its letters).
inline bool IsTransformController(const char* apcType)
{
    return apcType && apcType[2] == 'T' && apcType[7] == 'f';
}

// src: PC_PDB_2019 0x141c136f0
void NiControllerSequence::SetPhase(float afPhase, bool abUpdateControllers)
{
    const float fOffset = afPhase + m_fBeginKeyTime;
    if (abUpdateControllers) {
        for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
            IDTag& kTag = m_pkIDTagArray[ui];
            if (m_pkInterpArray[ui].m_spInterpolator && kTag.m_kCtlrType.QString() &&
                !IsTransformController(kTag.m_kCtlrType.QString())) {
                m_pkInterpArray[ui].m_spInterpolator->m_fLastTime = afPhase;
            }
        }
    }
    m_fOffset = fOffset;
}
}   // namespace f4m_141c136f0

// @f4 0x141c138e0
// NiControllerSequence::RemoveInterpolator   nicontrollersequence.cpp:282
namespace f4m_141c138f0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefCounted_141c138f0 {
    void** vtbl;
    long refCount;      // 0x08
};

struct Slot_141c138f0 {
    RefCounted_141c138f0* ptr;
    char pad08[0x18];
};

struct Slot2_141c138f0 {
    char pad[0x28];
};

void NiControllerSequence_InterpArrayItem_ClearValues(Slot_141c138f0* slot);
void NiControllerSequence_IDTag_ClearValues(Slot2_141c138f0* slot);

struct Owner_141c138f0 {
    char pad00[0x20];
    Slot_141c138f0* slots;      // 0x20
    Slot2_141c138f0* slots2;    // 0x28

    void NiControllerSequence_RemoveInterpolator(uint32_t index);
};

static inline void Release_141c138f0(RefCounted_141c138f0* p)
{
    if (p) {
        if (AtomicDecrement(&p->refCount) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)p)[1](p);
        }
    }
}

void Owner_141c138f0::NiControllerSequence_RemoveInterpolator(uint32_t index)
{
    RefCounted_141c138f0* old = slots[index].ptr;
    if (old)
        _InterlockedIncrement(&old->refCount);
    NiControllerSequence_InterpArrayItem_ClearValues(&slots[index]);
    NiControllerSequence_IDTag_ClearValues(&slots2[index]);
    RefCounted_141c138f0* copy = old;
    if (copy)
        _InterlockedIncrement(&copy->refCount);
    Release_141c138f0(copy);
    Release_141c138f0(old);
}
}   // namespace f4m_141c138f0

// @f4 0x141c13970
// NiControllerSequence::RemoveInterpolator   nicontrollersequence.cpp:289
namespace f4m_141c13980 {
// src: PC_PDB_2019 0x141c13980 (declaration types; members are read and written at byte offsets)

void NiControllerSequence_IDTag_ClearValues(uint8_t*);
void NiControllerSequence_InterpArrayItem_ClearValues(uint8_t*);

void NiControllerSequence_RemoveInterpolator_2(uint8_t* self, uint32_t a1, uint8_t* a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    int32_t r3;
    int32_t r4;
    t0 = *(uint64_t*)(self + 0x20);
    t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)((uint64_t)a1 << (uint8_t)0x5) + t0));
    if ((t1 != (uint64_t)0)) {
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
        v0 = t1;
    } else {
        v0 = (uint64_t)0;
    }
    NiControllerSequence_InterpArrayItem_ClearValues((uint8_t*)(*(uint64_t*)(self + 0x20) + ((uint64_t)a1 << (uint8_t)0x5)));
    NiControllerSequence_IDTag_ClearValues((uint8_t*)(*(uint64_t*)(self + 0x28) + (((uint64_t)a1 + ((uint64_t)a1 * (uint64_t)4)) * (uint64_t)8)));
    t2 = *(uint64_t*)(a2);
    if ((t2 != v0)) {
        if ((v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)v0 + 0x8));
            v1 = v0;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(a2) = v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
        v2 = v1;
    } else {
        v2 = v0;
    }
    if ((v2 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)v2 + 0x8));
        if ((r4 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v2) + 0x8))(v2);
        }
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
}
}   // namespace f4m_141c13980

// @f4 0x141c142f0
// NiControllerSequence::GetTimeAt   nicontrollersequence.cpp:390
namespace f4m_141c14300 {
// src: PC_PDB_2019 (class and member names)
class NiTextKeyMatch {
public:
    virtual ~NiTextKeyMatch();
    virtual void VirtualFunction01();
    virtual bool IsKeyMatch(const BSFixedString& kText);   // slot 2
};

// src: PC_PDB_2019 (class and member names)
class NiTextKey {
public:
    float GetTime() const { return m_fTime; }
    const BSFixedString& GetText() const { return m_kText; }

    float m_fTime;
    BSFixedString m_kText;
};

// src: PC_PDB_2019 (class and member names)
class NiTextKeyExtraData {
public:
    NiTextKey* GetKeys(unsigned int& uiNumKeys) const
    {
        uiNumKeys = m_uiNumKeys;
        return m_pKeys;
    }

    uint8_t unk00[0x18];
    unsigned int m_uiNumKeys;
    NiTextKey* m_pKeys;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class and member names)
class NiControllerSequence {
public:
    enum CycleType {
        LOOP,
        REVERSE,
        CLAMP
    };

    float GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime);
    float ComputeScaledTime(float fTime, bool bStoreLastTime);

    uint8_t unk00[0x38];
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    uint8_t unk50[0x6c - 0x50];
    float m_fOffset;
};

// src: PC_PDB_2019 0x141c14300
float NiControllerSequence::GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime)
{
    float fMatchTime = m_fBeginKeyTime;
    const float fScaledTime = ComputeScaledTime(fCurrentTime + m_fOffset, false);
    bool bFirstMatch = m_eCycleType == LOOP;
    bool bFound = false;
    if (m_spTextKeys) {
        unsigned int uiNumKeys;
        NiTextKey* pkKeys = m_spTextKeys->GetKeys(uiNumKeys);
        bool bAhead = false;
        for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
            if (pkMatchObject->IsKeyMatch(pkKeys[ui].GetText())) {
                const float fKeyTime = pkKeys[ui].GetTime();
                bFound = true;
                if (fKeyTime >= fScaledTime) {
                    fMatchTime = fKeyTime;
                    bAhead = true;
                    break;
                }
                if (bFirstMatch) {
                    fMatchTime = fKeyTime;
                    bFirstMatch = false;
                }
            }
        }
        if (bFound) {
            if (!bAhead && m_eCycleType == LOOP) {
                fMatchTime += m_fEndKeyTime - m_fBeginKeyTime;
            }
            return (fMatchTime - fScaledTime) / m_fFrequency + fCurrentTime;
        }
    }
    return -FLT_MAX;
}
}   // namespace f4m_141c14300

// @f4 0x141c14420
// NiControllerSequence::GetKeyTimeAt   nicontrollersequence.cpp:447
namespace f4m_141c14430 {
extern unsigned char QEmptyString_2_destroy_empty[];
extern unsigned char DAT_142c4b1f4[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e1c958[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern unsigned char NiRefObject_ms_uiObjects[];
void BSFixedString_ctor(__int64);
void BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_dtor(__int64);
void BSFixedString_op_assign(__int64, __int64);
void atexit_f(__int64);

struct StackPair1_141c14430
{
    __int64 v_l40;
    __int64 v_l32;
};

float NiControllerSequence_GetKeyTimeAt(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1040;
    float v1041;
    __int64 v1044;
    unsigned int v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1061;
    __int64 v1075;
    __int64 v1076;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v1097;
    __int64 v1098;
    unsigned char v1103;
    float v1112;
    __int64 v1113;
    __int64 v1127;
    float v1143;
    __int64 v1148;
    __int64 v1149;
    StackPair1_141c14430 pair1;
    unsigned char t1;
    __int64 t7;
    __int64 t22;
    v1007 = (unsigned int)((int)(*(int*)DAT_1458d4178));
    v1008 = (__int64)((__int64)(a1));
    
    t1 = (unsigned char)((unsigned char)(v1007) & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        v1010 = (unsigned int)(v1007 | (unsigned int)1);
        v1011 = (__int64)((__int64)DAT_142c4bb83);
        v1012 = (__int64)((__int64)DAT_1458d4170);
        *(int*)DAT_1458d4178 = (int)(v1010);
        BSFixedString_ctor_2((__int64)(v1012), (__int64)(v1011));
        v1026 = (__int64)((__int64)QEmptyString_2_destroy_empty);
        atexit_f((__int64)(v1026));
    }
    v1040 = (__int64)((__int64)(*(__int64*)DAT_1458d4170));
    if ((__int64)*(__int64*)((char*)(v1008)) == v1040) {
        v1041 = (float)((float)(*(float*)DAT_142c4b1f4));
        return (float)(v1041);
    }
    v1044 = (__int64)((__int64)DAT_142c4cc38);
    v1045 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1044);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)(v1045);
    t7 = (__int64)((__int64)NiRefObject_ms_uiObjects);
    _InterlockedIncrement((long*)(t7));
    v1046 = (__int64)((__int64)DAT_142e1c958);
    v1047 = (__int64)((__int64)&pair1.v_l40);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1046);
    BSFixedString_ctor((__int64)(v1047));
    v1061 = (__int64)((__int64)&pair1.v_l32);
    BSFixedString_ctor((__int64)(v1061));
    v1075 = (__int64)((__int64)&pair1.v_l32);
    v1076 = (__int64)(v1008);
    BSFixedString_op_assign((__int64)(v1075), (__int64)(v1076));
    v1090 = (__int64)(*(__int64*)((char*)(a0) + 56));
    if (v1090 != (__int64)0) {
        v1091 = (unsigned int)(*(int*)((char*)(v1090) + 24));
        v1092 = (__int64)(*(__int64*)((char*)(v1090) + 32));
        if (v1091 != (unsigned int)0) {
            do {
                v1093 = (unsigned int)(v1045);
                v1094 = (__int64)(v1092 + (__int64)8);
                v1095 = (__int64)((__int64)&lframe);
                v1096 = (__int64)(v1093 << (unsigned char)4);
                v1097 = (__int64)(v1094 + v1096);
                v1098 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
                v1103 = (unsigned char)((unsigned char (*)(__int64, __int64))(*(__int64*)((char*)(v1098) + 16)))((__int64)(v1095), (__int64)(v1097));
                if (v1103 != (unsigned char)0) goto L141c14573;
                v1045 = (unsigned int)(v1045 + (unsigned int)1);
            } while (v1045 < v1091);
        }
    }
    v1112 = (float)((float)(*(float*)DAT_142c4b1f4));
    L141c1452c:;
    v1113 = (__int64)((__int64)&pair1.v_l32);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1046);
    BSFixedString_dtor((__int64)(v1113));
    v1127 = (__int64)((__int64)&pair1.v_l40);
    BSFixedString_dtor((__int64)(v1127));
    v1143 = (float)(v1112);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1044);
    t22 = (__int64)((__int64)NiRefObject_ms_uiObjects);
    _InterlockedDecrement((long*)(t22));
    return (float)(v1143);
    L141c14573:;
    v1148 = (unsigned int)(v1045);
    v1149 = (__int64)(v1148 + v1148);
    v1112 = (float)(*(float*)((char*)(v1092) + (v1149)*8));
    goto L141c1452c;
}
}   // namespace f4m_141c14430

// @f4 0x141c14580
// NiControllerSequence::GetKeyTimeAt   nicontrollersequence.cpp:460
namespace f4m_141c14590 {
extern float DAT_142c4b1f4;

struct Matcher_FUN_141c14590 {
	virtual void unk00();
	virtual void unk08();
	virtual bool Matches(void* entry);
};

struct Pair_FUN_141c14590 {
	float value;
	uint32_t unk04;
	uint8_t key[8];
};

struct Table_FUN_141c14590 {
	uint8_t unk00[0x18];
	uint32_t count;
	uint32_t unk1c;
	Pair_FUN_141c14590* pairs;
};

struct Owner_FUN_141c14590 {
	uint8_t unk00[0x38];
	Table_FUN_141c14590* table;

	float NiControllerSequence_GetKeyTimeAt_2(Matcher_FUN_141c14590* matcher);
};

float Owner_FUN_141c14590::NiControllerSequence_GetKeyTimeAt_2(Matcher_FUN_141c14590* matcher)
{
	if (matcher && table) {
		Pair_FUN_141c14590* pairs = table->pairs;
		uint32_t count = table->count;
		for (uint32_t i = 0; i < count; ++i) {
			if (matcher->Matches(pairs[i].key))
				return pairs[i].value;
		}
		return DAT_142c4b1f4;
	}
	return DAT_142c4b1f4;
}
}   // namespace f4m_141c14590

// @f4 0x141c14660
// NiControllerSequence::GetObjectNameAt   nicontrollersequence.cpp:346
namespace f4m_141c14670 {
char* BSFixedString_QString(void* entry);
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);
extern char DAT_142e1c988[];
extern char DAT_142e1c990[];

// One 32-byte record in the table that marks which entries are present.
struct PresenceRecord {
    uint64_t present;
    char reserved[0x18];
};

// One 40-byte text entry: two string references followed by unused fields.
struct TextEntry {
    void* first;
    void* second;
    char reserved[0x18];
};

struct TextTable {
    char reserved0[0x20];
    PresenceRecord* presence;
    TextEntry* entries;
};

// Builds the display text for the indexed entry into the caller's buffer.
// src: Fallout 4 PC 1.10.163 executable, layout from the access pattern
void NiControllerSequence_GetObjectNameAt(TextTable* self, uint32_t index, char* out)
{
    if (out == nullptr) {
        return;
    }

    if (self->presence[index].present == 0) {
        *out = 0;
        return;
    }

    TextEntry* entry = &self->entries[index];
    size_t size = strlen(BSFixedString_QString(&entry->first)) + 1;

    if (BSFixedString_QString(&entry->second) != nullptr) {
        size += (uint32_t)strlen(BSFixedString_QString(&entry->second)) + 6;
        FormatTextBuffer(out, size, DAT_142e1c990,
                         BSFixedString_QString(&entry->first), DAT_142e1c988,
                         BSFixedString_QString(&entry->second));
    } else {
        strcpy_s(out, size, BSFixedString_QString(&entry->first));
    }
}
}   // namespace f4m_141c14670

// @f4 0x141c14830
// NiControllerSequence::IDTag::RegisterStreamables   nicontrollersequence.cpp:2300
namespace f4m_141c14840 {
class DispatchInterface141c14840_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t NiControllerSequence_IDTag_RegisterStreamables(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface141c14840_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface141c14840_26*>(arg2)->Invoke(arg1 + 0x8);
    reinterpret_cast<DispatchInterface141c14840_33*>(arg2)->Invoke(arg1 + 0x10);
    reinterpret_cast<DispatchInterface141c14840_40*>(arg2)->Invoke(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface141c14840_57*>(arg2)->Invoke(arg1 + 0x20);
}
}   // namespace f4m_141c14840

// @f4 0x141c148a0
// NiControllerSequence::IDTag::SaveBinary   nicontrollersequence.cpp:2310
namespace f4m_141c148b0 {
struct Fields_141c148b0
{
    uint64_t field00;           // 0x00
    uint64_t field08;           // 0x08
    uint64_t field10;           // 0x10
    uint64_t field18;           // 0x18
    uint64_t field20;           // 0x20
};

void NiStream_SaveFixedString(void* stream, uint64_t* value);

// Streams the five 64-bit fields in order.
void NiControllerSequence_IDTag_SaveBinary(Fields_141c148b0* fields, void* stream)
{
    NiStream_SaveFixedString(stream, &fields->field00);
    NiStream_SaveFixedString(stream, &fields->field08);
    NiStream_SaveFixedString(stream, &fields->field10);
    NiStream_SaveFixedString(stream, &fields->field18);
    NiStream_SaveFixedString(stream, &fields->field20);
}
}   // namespace f4m_141c148b0

// @f4 0x141c14900
// NiControllerSequence::IDTag::LoadBinary   nicontrollersequence.cpp:2320
namespace f4m_141c14910 {
uint64_t NiStream_LoadFixedString(uint64_t, uint64_t);

uint64_t NiControllerSequence_IDTag_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiStream_LoadFixedString(arg2, arg1);
    NiStream_LoadFixedString(arg2, arg1 + 0x8);
    NiStream_LoadFixedString(arg2, arg1 + 0x10);
    NiStream_LoadFixedString(arg2, arg1 + 0x18);
    return NiStream_LoadFixedString(arg2, arg1 + 0x20);
}
}   // namespace f4m_141c14910

// @f4 0x141c14960
// NiControllerSequence::IDTag::HandleDeprecatedExtraData   nicontrollersequence.cpp:2335
namespace f4m_141c14970 {
uint8_t BSFixedString_ctor(uint8_t *);
uint64_t BSFixedString_ctor_2(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);
uint8_t * BSFixedString_op_assign_2(uint8_t *, uint8_t *);

void NiControllerSequence_IDTag_HandleDeprecatedExtraData(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint8_t *v5;
    uint32_t home_8 [2];
    uint8_t home_20[8];

    home_8[0] = *(uint32_t *)self;
    v1 = *(uint32_t *)(self + 8);
    v2 = *(uint32_t *)(self + 0x10);
    v3 = *(uint32_t *)(self + 0x18);
    v4 = *(uint32_t *)(self + 0x20);
    BSFixedString_ctor(home_20);
    memcpy_s(self,8,home_20,8);
    memcpy_s(self + 8,8,home_20,8);
    memcpy_s(self + 0x10,8,home_20,8);
    memcpy_s(self + 0x18,8,home_20,8);
    memcpy_s(self + 0x20,8,home_20,8);
    if (home_8[0] != 0xffffffff) {
        v5 = (uint8_t *) BSFixedString_ctor_2((uint8_t *)home_8, (char *)((uint64_t)home_8[0] + *(int64_t *)(a1 + 0x10)));
        BSFixedString_op_assign_2((uint8_t *)self,v5);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v1 != 0xffffffff) {
        v5 = (uint8_t *) BSFixedString_ctor_2((uint8_t *)home_8, (char *)((uint64_t)v1 + *(int64_t *)(a1 + 0x10)));
        BSFixedString_op_assign_2((uint8_t *)(self + 8),v5);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v2 != 0xffffffff) {
        v5 = (uint8_t *) BSFixedString_ctor_2((uint8_t *)home_8, (char *)((uint64_t)v2 + *(int64_t *)(a1 + 0x10)));
        BSFixedString_op_assign_2((uint8_t *)(self + 0x10),v5);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v3 != 0xffffffff) {
        v5 = (uint8_t *) BSFixedString_ctor_2((uint8_t *)home_8, (char *)((uint64_t)v3 + *(int64_t *)(a1 + 0x10)));
        BSFixedString_op_assign_2((uint8_t *)(self + 0x18),v5);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v4 != 0xffffffff) {
        v5 = (uint8_t *) BSFixedString_ctor_2((uint8_t *)home_8, (char *)((uint64_t)v4 + *(int64_t *)(a1 + 0x10)));
        BSFixedString_op_assign_2((uint8_t *)(self + 0x20),v5);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    BSFixedString_dtor(home_20);
    return;
}
}   // namespace f4m_141c14970

// @f4 0x141c14b60
// NiControllerSequence::AddInterpolator   nicontrollersequence.cpp:495
namespace f4m_141c14b70 {
struct Slot_141c18c50;

struct Object_141c14b70 {
    void* data; 
};

struct Interpolator_141c14b70 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount; 
};

struct Object2_141c14b70 {
    Interpolator_141c14b70* interpolator; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint8_t unk18; 
    uint8_t priority; 
};

struct IDTag_141c14b70 {
    Object_141c14b70 name; 
    Object_141c14b70 unk08; 
    Object_141c14b70 unk10; 
    Object_141c14b70 unk18; 
    Object_141c14b70 unk20; 
};

struct Object3_141c14b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t arraySize; 
    uint32_t growBy; 
    Object2_141c14b70* interpArray; 
    IDTag_141c14b70* idTagArray; 
};

extern "C" bool NiControllerSequence_ReallocateArrays(Object3_141c14b70* sequence);
void BSFixedString_op_assign(Slot_141c18c50*,const Slot_141c18c50*);

static inline void DecRefCount_141c14b70(Interpolator_141c14b70* object)
{
    long remaining = _InterlockedDecrement(&object->refCount);
    if (remaining == 0)
        object->unk08();
}

// src: PC_PDB_2019 0x141c14b70
int NiControllerSequence_AddInterpolator(Object3_141c14b70* sequence, Interpolator_141c14b70* interpolator, IDTag_141c14b70* tag, uint8_t priority)
{
    uint32_t count = sequence->arraySize;
    uint32_t index = 0;

    while (index < count && sequence->interpArray[index].interpolator != 0)
        ++index;

    if (index == count)
    {
        if (!NiControllerSequence_ReallocateArrays(sequence))
            return -1;
    }

    Object2_141c14b70* items = sequence->interpArray;
    Interpolator_141c14b70* previous = items[index].interpolator;
    if (previous != interpolator)
    {
        if (interpolator != 0)
            _InterlockedIncrement(&interpolator->refCount);
        items[index].interpolator = interpolator;
        if (previous != 0)
            DecRefCount_141c14b70(previous);
    }

    IDTag_141c14b70* destTag = &sequence->idTagArray[index];
    BSFixedString_op_assign((Slot_141c18c50*)&destTag->name, (const Slot_141c18c50*)&tag->name);
    BSFixedString_op_assign((Slot_141c18c50*)&destTag->unk08, (const Slot_141c18c50*)&tag->unk08);
    BSFixedString_op_assign((Slot_141c18c50*)&destTag->unk10, (const Slot_141c18c50*)&tag->unk10);
    BSFixedString_op_assign((Slot_141c18c50*)&destTag->unk18, (const Slot_141c18c50*)&tag->unk18);
    BSFixedString_op_assign((Slot_141c18c50*)&destTag->unk20, (const Slot_141c18c50*)&tag->unk20);

    sequence->interpArray[index].priority = priority;
    return (int)index;
}
}   // namespace f4m_141c14b70

// @f4 0x141c14ff0
// NiControllerSequence::StoreTargets   nicontrollersequence.cpp:752
namespace f4m_141c15000 {
class BSFixedString {
public:
    const char* QString() const;
    operator const char*() const { return QString(); }
    bool operator!() const;

    void* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            T* pOld = m_pObject;
            T* pObject = kPtr.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiRTTI {
public:
    const char* GetName() const { return m_pcName; }
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class BSGeometry;
class NiGeometry;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual BSGeometry* IsGeometry();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual NiGeometry* IsNiGeometry();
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->DynamicCast(pkRTTI);
    }
    NiObject* DynamicCast(const NiRTTI* pkRTTI) const { return (IsKindOf(pkRTTI) ? (NiObject*)this : 0); }
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp) {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
};

class NiTimeController;

class NiObjectNET : public NiObject {
public:
    void RemoveController(NiTimeController* pkCtlr);
    NiTimeController* GetControllers() const { return m_spControllers; }

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
};

class NiProperty : public NiObjectNET {
};

class NiAVObject : public NiObjectNET {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    void* m_spExtra;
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
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
};

class NiGeometry : public NiAVObject {
public:
    NiPointer<NiProperty> spProperties[2];
};

class BSGeometry : public NiAVObject {
public:
    void* unk120;
    void* unk128;
    NiPointer<NiProperty> spProperties[2];
};

class NiAVObjectPalette : public NiObject {
public:
    virtual NiAVObject* GetAVObject(const BSFixedString& kName);
};

class NiInterpolator : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool ResolveDependents(NiAVObjectPalette* pkPalette);
};

class NiBlendInterpolator : public NiInterpolator {
};

// Q14: NiBlendInterpolator::ms_RTTI and NiInterpController::INVALID_INDEX have no names in the symbol map
extern const NiRTTI NiBlendInterpolator_ms_RTTI;
extern const unsigned short NiInterpController_INVALID_INDEX;

class NiTimeController : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();

    NiTimeController* GetNext() const { return m_spNext; }
    void SetNext(NiTimeController* pkNext) { m_spNext = pkNext; }

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController {
public:
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const;
    virtual void v53();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex);
    virtual void v56();
    virtual const char* GetCtlrID();
    virtual void v58();
    virtual void v59();
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
        float fWeightThreshold, unsigned char ucArraySize) const;

    void SetManagerControlled(bool bManagerControlled)
    {
        if (bManagerControlled)
            m_uFlags |= 0x20;
        else
            m_uFlags &= ~0x20;
    }
};

class NiControllerManager : public NiTimeController {
public:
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
    void* unkA0;
    bool m_bCumulative;
    void* unkB0;
    void* unkB8;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    bool StoreTargets(NiAVObject* pkRoot);

protected:
    bool ResolveTransformInterpolators(NiAVObject* pkRoot, NiAVObjectPalette* pkPalette, unsigned int uiFlags);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    void* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    void* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c15000
bool NiControllerSequence::StoreTargets(NiAVObject* pkRoot)
{
    NiAVObjectPalette* pkPalette = m_pkOwner->m_spObjectPalette;
    if (m_kAccumRootName.QString())
        m_pkAccumRoot = pkPalette->GetAVObject(m_kAccumRootName);
    bool bUpdate = ResolveTransformInterpolators(pkRoot, pkPalette, 0);
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        NiInterpolator* pkInterp = m_pkInterpArray[ui].m_spInterpolator;
        if (!pkInterp)
            continue;
        IDTag& kTag = m_pkIDTagArray[ui];
        if (!pkInterp->ResolveDependents(pkPalette))
            continue;
        if (m_pkInterpArray[ui].m_pkBlendInterp)
            continue;
        NiAVObject* pkAVObject = pkPalette->GetAVObject(kTag.m_kAVObjectName);
        NiObjectNET* pkTarget = pkAVObject;
        if (pkAVObject) {
            BSGeometry* pkGeom = pkAVObject->IsGeometry();
            if (kTag.m_kPropertyType.QString() && pkGeom) {
                NiProperty* pkProp = pkGeom->spProperties[1];
                if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0) {
                    pkTarget = pkProp;
                } else {
                    pkProp = pkGeom->spProperties[0];
                    if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0)
                        pkTarget = pkProp;
                }
            }
        }
        NiGeometry* pkNiGeom = pkAVObject ? pkAVObject->IsNiGeometry() : 0;
        if (pkTarget) {
            if (kTag.m_kPropertyType.QString() && pkNiGeom) {
                NiProperty* pkProp = pkNiGeom->spProperties[1];
                if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0) {
                    pkTarget = pkProp;
                } else {
                    pkProp = pkNiGeom->spProperties[0];
                    if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0)
                        pkTarget = pkProp;
                }
            }
        }
        if (!pkTarget) {
            if (*reinterpret_cast<const unsigned short*>(kTag.m_kAVObjectName.QString()) == 0x2323)
                bRemovableObjects = true;
            continue;
        }
        NiInterpController* pkCtlr = 0;
        NiTimeController* pkTimeCtlr = pkTarget->GetControllers();
        while (pkTimeCtlr) {
            if (strcmp(pkTimeCtlr->GetRTTI()->GetName(), kTag.m_kCtlrType) == 0) {
                const char* pcCtlrID = static_cast<NiInterpController*>(pkTimeCtlr)->GetCtlrID();
                if (!pcCtlrID) {
                    if (!kTag.m_kCtlrID) {
                        pkCtlr = static_cast<NiInterpController*>(pkTimeCtlr);
                        break;
                    }
                } else if (kTag.m_kCtlrID.QString() && strcmp(pcCtlrID, kTag.m_kCtlrID) == 0) {
                    pkCtlr = static_cast<NiInterpController*>(pkTimeCtlr);
                    break;
                }
            }
            pkTimeCtlr = pkTimeCtlr->GetNext();
        }
        if (!pkCtlr) {
            pkCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            if (!pkCtlr)
                continue;
            pkCtlr->SetTarget(pkTarget);
            bUpdate = true;
            if (pkTarget == m_pkOwner->m_pkTarget) {
                pkTarget->RemoveController(pkCtlr);
                pkCtlr->SetNext(m_pkOwner->GetNext());
                m_pkOwner->SetNext(pkCtlr);
            }
        }
        unsigned short usIndex = pkCtlr->GetInterpolatorIndex(kTag.m_kInterpolatorID);
        if (usIndex == NiInterpController_INVALID_INDEX)
            continue;
        NiBlendInterpolator* pkBlendInterp = static_cast<NiBlendInterpolator*>(NiObject::DynamicCast(&NiBlendInterpolator_ms_RTTI, pkCtlr->GetInterpolator(usIndex)));
        bool bCumulative = false;
        if (m_pkAccumRoot == pkTarget && m_pkOwner->m_bCumulative)
            bCumulative = true;
        if (!pkBlendInterp) {
            pkBlendInterp = pkCtlr->CreateBlendInterpolator(usIndex, true, bCumulative, 0.0f, 2);
            pkCtlr->SetInterpolator(pkBlendInterp, usIndex);
            if (!pkBlendInterp)
                continue;
        }
        pkCtlr->SetManagerControlled(true);
        m_pkInterpArray[ui].m_spInterpCtlr = pkCtlr;
        m_pkInterpArray[ui].m_pkBlendInterp = pkBlendInterp;
    }
    if (bUpdate) {
        bool bSelectiveUpdate;
        bool bRigid;
        static_cast<NiAVObject*>(m_pkOwner->m_pkTarget)->SetSelectiveUpdateFlags(bSelectiveUpdate, true, bRigid);
    }
    return true;
}
}   // namespace f4m_141c15000

// @f4 0x141c155d0
// NiControllerSequence::ClearTargets   nicontrollersequence.cpp:1231
namespace f4m_141c155e0 {
struct Object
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
    virtual void vf40(float, int);
    uint8_t pad8[0x10];
    unsigned int m18;
    uint8_t pad1c[0x4];
    void* m20;
    uint8_t pad28[0x40];
    int m68;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    long m8;
};

void NiControllerSequence_ClearTargets(Object* seq, void* extra1, void* extra2, void* extra3)
{
    if (seq->m68 != 0)
    {
        seq->vf40(0.0f, 0);
    }
    for (unsigned int cur = 0; cur < seq->m18; cur++)
    {
        Object2* target = (Object2*)(*(void**)((uint8_t*)seq->m20 + ((uint64_t)cur << 5) + 0x8));
        if (target != 0)
        {
            (*(void**)((uint8_t*)seq->m20 + ((uint64_t)cur << 5) + 0x8)) = 0;
            long count = _InterlockedDecrement(&target->m8);
            if (count == 0)
            {
                target->vf1();
            }
        }
        (*(void**)((uint8_t*)seq->m20 + ((uint64_t)cur << 5) + 0x10)) = 0;
    }
}
}   // namespace f4m_141c155e0

// @f4 0x141c15660
// NiControllerSequence::Activate   nicontrollersequence.cpp:1247
namespace f4m_141c15670 {
// src: PC_PDB_2019 (class name).  Reasoned field.
class NiInterpolator {
public:
    virtual ~NiInterpolator();

    uint8_t unk08[0x18 - 0x08];
    float m_fLastTime;
};

class NiTextKeyExtraData;
class NiControllerSequence;

// src: PC_PDB_2019 (class name and member)
class NiControllerManager {
protected:
    friend class NiControllerSequence;
    void NotifySequenceActivate(NiControllerSequence* pkSequence);
};
class NiAVObject;
class NiStringPalette;
class BSAnimNote;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiObject {
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 (class layout)
class NiControllerSequence : public NiObject {
public:
    // One interpolator slot (32 bytes).  Reasoned layout.
    struct InterpArrayItem {
        void* m_pkBlendInterp;
        NiPointer<NiInterpolator> m_spInterpolator;
        uint8_t unk10[0x20 - 0x10];
    };

    // The names that bind a slot to its target (40 bytes).  Reasoned layout.
    struct IDTag {
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    enum CycleType {
    };
    enum AnimState {
        INACTIVE,
        ANIMATING,
        EASINGIN,
        EASINGOUT,
        TRANSSOURCE,
        TRANSDEST,
        MORPHSOURCE
    };

    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                  NiControllerSequence* pkTimeSyncSeq, bool bTransition);

protected:
    bool VerifyDependencies(NiControllerSequence* pkSequence)
    {
        NiControllerSequence* pkPartner = pkSequence->m_pkPartnerSequence;
        if (pkPartner) {
            if (pkPartner == this || !VerifyDependencies(pkPartner)) {
                return false;
            }
        }
        return true;
    }
    bool VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq);
    void AttachInterpolators(char cPriority);

    void SetState(AnimState eState)
    {
        bool bNotify = (m_eState == INACTIVE);
        m_eState = eState;
        if (bNotify) {
            m_pkOwner->NotifySequenceActivate(this);
        }
    }

public:

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c15670
bool NiControllerSequence::Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                                    NiControllerSequence* pkTimeSyncSeq, bool bTransition)
{
    if (m_eState != INACTIVE) {
        return false;
    }

    m_pkPartnerSequence = nullptr;
    if (pkTimeSyncSeq) {
        if (!VerifyDependencies(pkTimeSyncSeq) || !VerifyMatchingMorphKeys(pkTimeSyncSeq)) {
            return false;
        }
        m_pkPartnerSequence = pkTimeSyncSeq;
    }

    m_fSeqWeight = fWeight;
    AttachInterpolators(cPriority);

    if (fEaseInTime > 0.0f) {
        if (bTransition) {
            SetState(TRANSDEST);
        } else {
            SetState(EASINGIN);
        }
        m_fStartTime = -3.402823466e+38f;
        m_fEndTime = fEaseInTime;
    } else {
        SetState(ANIMATING);
        m_fStartTime = 0.0f;
    }

    if (bStartOver) {
        m_fOffset = -3.402823466e+38f;
    }
    m_fLastTime = -3.402823466e+38f;
    m_fLastScaledTime = 0.0f;
    return true;
}
}   // namespace f4m_141c15670

// @f4 0x141c15a40
// NiControllerSequence::StartMorph   nicontrollersequence.cpp:1424
namespace f4m_141c15a50 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf40(float, unsigned char, int);
    uint8_t pad8[0x58];
    void* m60;
    int m68;
};

struct Object2
{
    uint8_t pad0[0x30];
    float m30;
    uint8_t pad34[0x1c];
    unsigned int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    int m68;
    unsigned int m6c;
    unsigned int m70;
    float m74;
    uint8_t pad78[0x8];
    void* m80;
};

extern "C" unsigned char NiControllerSequence_Activate(Object*, unsigned char, void*, float, float, Object2*, unsigned char);
extern "C" void NiControllerSequence_AttachInterpolators(Object2*, unsigned char);
extern "C" void NiControllerManager_NotifySequenceActivate(void*, Object*);

bool NiControllerSequence_StartMorph(Object* apArg1, Object2* apArg2, float apArg3, int apArg4, float apArg5, float apArg6)
{
    apArg1->vf40(0.0f, 1, apArg4);
    if (NiControllerSequence_Activate(apArg1, (unsigned char)apArg4, 0, apArg5, apArg3, apArg2, 1) == 0 || apArg2->m68 != 0)
    {
        return false;
    }
    apArg2->m30 = apArg6;
    apArg2->m80 = 0;
    NiControllerSequence_AttachInterpolators(apArg2, (unsigned char)apArg4);
    if (apArg3 > 0.0f)
    {
        unsigned char oldState = (unsigned char)(apArg2->m68 == 0);
        apArg2->m68 = 5;
        if (oldState != 0)
        {
            NiControllerManager_NotifySequenceActivate(apArg2->m60, (Object*)(apArg2));
        }
        apArg2->m74 = apArg3;
        apArg2->m70 = 0xff7fffff;
    }
    else
    {
        unsigned char oldState = (unsigned char)(apArg2->m68 == 0);
        apArg2->m68 = 1;
        if (oldState != 0)
        {
            NiControllerManager_NotifySequenceActivate(apArg2->m60, (Object*)(apArg2));
        }
        apArg2->m70 = 0;
    }
    apArg2->m6c = 0xff7fffff;
    apArg2->m50 = 0xff7fffff;
    apArg2->m58 = 0;
    unsigned char oldState2 = (unsigned char)(apArg1->m68 == 0);
    apArg1->m68 = 6;
    if (oldState2 != 0)
    {
        NiControllerManager_NotifySequenceActivate(apArg1->m60, apArg1);
    }
    return true;
}
}   // namespace f4m_141c15a50

// @f4 0x141c15fb0
// NiControllerSequence::CanSyncTo   nicontrollersequence.cpp:2027
namespace f4m_141c15fc0 {
struct Item_141c15fc0
{
    char pad00[0x80];
    void* parent;               // 0x80
};

struct Owner_141c15fc0
{
    bool NiControllerSequence_VerifyDependencies(void* parent);
    bool NiControllerSequence_VerifyMatchingMorphKeys(Item_141c15fc0* item);
    bool NiControllerSequence_CanSyncTo(Item_141c15fc0* item);
};

bool Owner_141c15fc0::NiControllerSequence_CanSyncTo(Item_141c15fc0* item)
{
    if (item)
    {
        void* parent = item->parent;
        if (!parent || (parent != this && NiControllerSequence_VerifyDependencies(parent)))
        {
            if (NiControllerSequence_VerifyMatchingMorphKeys(item))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141c15fc0

// @f4 0x141c16420
// NiControllerSequence::ProcessClone   nicontrollersequence.cpp:2123
namespace f4m_141c16430 {
// src: PC_PDB_2019 0x141c16430 (names, layouts, line map; BSTHashMap/BSTScatterTableKernel)
// src: fnv_decomp (CC0) nianimation/nicontrollersequence.cpp:2650 (shape of NiControllerSequence::ProcessClone)
// src: CommonLibF4 include/RE/B/BSTHashMap.h (BSTScatterTableDefaultHashPolicy, BSTScatterTableKernel structure)

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aiSize, unsigned int aiCRC);
}

class NiCloningProcess;

class NiObject : public NiRefObject {
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiTimeController : public NiObject {};
class NiInterpController : public NiTimeController {};
class NiControllerManager : public NiTimeController {};
class NiInterpolator : public NiObject {};
class NiBlendInterpolator : public NiInterpolator {};

template<class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& r) {
        T* pOld = m_pObject;
        if (pOld != r.m_pObject) {
            T* pNew = r.m_pObject;
            if (pNew) pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
};

template<class K, class V> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template<class K> struct BSTScatterTableDefaultHashPolicy {
    __forceinline unsigned int operator()(K a_key) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)a_key, 0);
        return uiCRC;
    }
};

template<class K, class V> class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    __forceinline unsigned int CalcHash(K a_key) const {
        BSTScatterTableDefaultHashPolicy<K> hasher;
        return hasher(a_key);
    }
    __forceinline unsigned int CalcPos(unsigned int a_hash, unsigned int a_size) const {
        return a_hash & (a_size - 1);
    }
    __forceinline Entry* GetEntryAt(Entry* a_table, unsigned int a_pos) const {
        return &a_table[a_pos];
    }
    __forceinline bool IsBucketUsed(const Entry* a_entry) const {
        return a_entry && a_entry->pNext != 0;
    }
    __forceinline bool KeysMatch(K a_lhs, K a_rhs) const {
        return a_lhs == a_rhs;
    }
    __forceinline Entry* AdvanceEntry(const Entry* a_entry) const {
        return a_entry->pNext;
    }
    __forceinline V GetValue(const Entry* a_entry) const {
        return a_entry->value;
    }
};

template<class K, class V> class BSTHashMap : public BSTScatterTableKernel<K, V> {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    unsigned char pad00[0xc];
    unsigned int uiSize;            // 0xc
    unsigned char pad10[0x8];
    Entry* pTerminator;             // 0x18
    unsigned char pad20[0x8];
    Entry* pTable;                  // 0x28

    __forceinline Entry* FindEntry(K pKey) const {
        unsigned int uiCRC = CalcHash(pKey);
        Entry* pItem = 0;
        if (pTable) {
            Entry* p = GetEntryAt(pTable, CalcPos(uiCRC, uiSize));
            if (IsBucketUsed(p)) {
                do {
                    if (KeysMatch(p->key, pKey)) { pItem = p; break; }
                    p = AdvanceEntry(p);
                } while (p && p != pTerminator);
            }
        }
        return pItem;
    }

    bool GetAt(K pKey, V& pVal) const {
        Entry* pItem = FindEntry(pKey);
        bool bFound = pItem != 0;
        if (bFound) pVal = GetValue(pItem);
        return bFound;
    }
};

class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
    __forceinline bool GetClone(NiObject* a_obj, NiObject*& a_clone) const {
        return m_kCloneMap.GetAt(a_obj, a_clone);
    }
};

class NiControllerSequence : public NiObject {
public:
    enum AnimState { INACTIVE = 0 };
    struct InterpArrayItem {
        NiPointer<NiInterpolator> m_spInterpolator;     // 0x00
        NiPointer<NiInterpController> m_spInterpCtlr;   // 0x08
        NiBlendInterpolator* m_pkBlendInterp;           // 0x10
        unsigned char m_ucBlendIdx;                     // 0x18
        unsigned char m_ucPriority;                     // 0x19
    };

    unsigned char pad10[0x8];
    unsigned int m_uiArraySize;                         // 0x18
    unsigned int m_uiArrayGrowBy;                       // 0x1c
    InterpArrayItem* m_pkInterpArray;                   // 0x20
    unsigned char pad28[0x38];
    NiControllerManager* m_pkOwner;                     // 0x60
    AnimState m_eState;                                 // 0x68
    unsigned char pad6c[0x14];
    NiControllerSequence* m_pkPartnerSequence;          // 0x80
    unsigned char pad88[8];
    NiAVObject* m_pkAccumRoot;                          // 0x90
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

void NiControllerSequence::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);
    NiObject* pkClone = 0;
    kCloning.GetClone(this, pkClone);
    NiControllerSequence* pkDest = (NiControllerSequence*)pkClone;
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        NiInterpolator* pkInterp = m_pkInterpArray[ui].m_spInterpolator;
        if (!pkInterp)
            continue;
        if (!m_pkOwner) {
            pkInterp->ProcessClone(kCloning);
            NiInterpController* pkCtrl = m_pkInterpArray[ui].m_spInterpCtlr;
            if (pkCtrl)
                pkCtrl->ProcessClone(kCloning);
        } else {
            if (!m_eState) {
                pkInterp->ProcessClone(kCloning);
            } else if (kCloning.GetClone(pkInterp, pkClone)) {
                pkDest->m_pkInterpArray[ui].m_spInterpolator = (NiInterpolator*)pkClone;
            } else {
                pkDest->m_pkInterpArray[ui].m_spInterpolator = m_pkInterpArray[ui].m_spInterpolator;
            }
            if (kCloning.GetClone(m_pkInterpArray[ui].m_spInterpCtlr, pkClone))
                pkDest->m_pkInterpArray[ui].m_spInterpCtlr = (NiInterpController*)pkClone;
            else
                pkDest->m_pkInterpArray[ui].m_spInterpCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            if (kCloning.GetClone(m_pkInterpArray[ui].m_pkBlendInterp, pkClone))
                pkDest->m_pkInterpArray[ui].m_pkBlendInterp = (NiBlendInterpolator*)pkClone;
            else
                pkDest->m_pkInterpArray[ui].m_pkBlendInterp = m_pkInterpArray[ui].m_pkBlendInterp;
        }
    }
    if (kCloning.GetClone(m_pkOwner, pkClone))
        pkDest->m_pkOwner = (NiControllerManager*)pkClone;
    else
        pkDest->m_pkOwner = m_pkOwner;
    if (kCloning.GetClone(m_pkPartnerSequence, pkClone))
        pkDest->m_pkPartnerSequence = (NiControllerSequence*)pkClone;
    else
        pkDest->m_pkPartnerSequence = m_pkPartnerSequence;
    if (kCloning.GetClone(m_pkAccumRoot, pkClone))
        pkDest->m_pkAccumRoot = (NiAVObject*)pkClone;
    else
        pkDest->m_pkAccumRoot = m_pkAccumRoot;
}
}   // namespace f4m_141c16430

// @f4 0x141c16900
// NiControllerSequence::PostLinkObject   nicontrollersequence.cpp:2573
namespace f4m_141c16910 {
struct BinaryStream;

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class StringPalette_141c16910
{
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Item_141c16910
{
    char data[0x28];
};

void NiControllerSequence_IDTag_HandleDeprecatedExtraData(Item_141c16910* item, StringPalette_141c16910* palette, BinaryStream* stream);

struct Sequence_141c16910
{
    virtual void v00();
    char pad08[0x10];
    uint32_t arraySize;                 // 0x18
    char pad1c[0x28 - 0x1c];
    Item_141c16910* items;              // 0x28
    char pad30[0x98 - 0x30];
    StringPalette_141c16910* palette;   // 0x98

    void NiControllerSequence_PostLinkObject(BinaryStream* stream);
};

void NiObject_PostLinkObject(Sequence_141c16910* self, BinaryStream* stream);

void Sequence_141c16910::NiControllerSequence_PostLinkObject(BinaryStream* stream)
{
    NiObject_PostLinkObject(this, stream);
    if (palette)
    {
        for (uint32_t i = 0; i < arraySize; ++i)
            NiControllerSequence_IDTag_HandleDeprecatedExtraData(&items[i], palette, stream);
        StringPalette_141c16910* held = palette;
        if (held)
        {
            palette = 0;
            if (AtomicDecrement(&held->refCount) == 0)
                held->DeleteThis();
        }
    }
}
}   // namespace f4m_141c16910

// @f4 0x141c16990
// NiControllerSequence::ChangeBlendInterpolator   nicontrollersequence.cpp:1013
namespace f4m_141c169a0 {
class NiRTTI {};
class NiTimeController;
class NiAVObject;
class NiInterpolator;
struct IDTag;
struct InterpArrayItem;

struct NiObjectNET
{
    void** vtable;
    volatile long refCount;
};

class NiAVObject : public NiObjectNET {};

struct BlendItem
{
    char data[0x48];
};

class NiTimeController
{
public:
    void** vtable;
    volatile long refCount;
    char pad10[0x38];
    BlendItem* blendArray;
    void** interpolators;
    unsigned short numInterpolators;
};

struct TargetObject
{
    void** vtable;
};

struct IDTag
{
    char name[0x28];
};

struct InterpArrayItem
{
    char pad0[0x10];
    NiInterpolator* interpolator;
    char pad18[0x8];
};

class NiControllerManager
{
public:
    char pad0[0xc0];
    TargetObject* target;
};

class NiControllerSequence
{
public:
    void** vtable;
    volatile long refCount;
    void* m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    char extraPad[8];

    // src: PC_PDB_2019 0x141c169a0
    void ChangeBlendInterpolator(NiAVObject* apRoot);
};

extern "C" NiRTTI NiMultiTargetTransformController_ms_RTTI;
extern "C" unsigned short NiInterpController_INVALID_INDEX;

extern "C" NiTimeController* NiObjectNET_GetController(NiAVObject* obj, const NiRTTI* type);

static inline void add_ref(NiTimeController* p)
{
    _InterlockedIncrement(&p->refCount);
}

static inline void release_ref(NiTimeController* p)
{
    long count0 = _InterlockedDecrement(&p->refCount);
    if (count0 == 0)
        ((void(*)(NiTimeController*))p->vtable[1])(p);
}

// src: PC_PDB_2019 0x141c169a0
void NiControllerSequence::ChangeBlendInterpolator(NiAVObject* apRoot)
{
    NiTimeController* controller = NiObjectNET_GetController(apRoot, &NiMultiTargetTransformController_ms_RTTI);
    if (controller)
    {
        add_ref(controller);
        TargetObject* target = m_pkOwner->target;
        unsigned int i = 0;
        if (i < m_uiArraySize)
        {
            void* savedR14;
            savedR14 = nullptr;
            do
            {
                IDTag* tag = &m_pkIDTagArray[i];
                void* found = ((void*(*)(TargetObject*, IDTag*))target->vtable[0x140/8])(target, tag);
                if (found)
                {
                    int n = controller->numInterpolators;
                    unsigned short j = 0;
                    if (n > 0)
                    {
                        for (; j < n; ++j)
                        {
                            if (controller->interpolators[j] == found)
                            {
                                if (j != NiInterpController_INVALID_INDEX)
                                    m_pkInterpArray[i].interpolator =
                                        (NiInterpolator*)&controller->blendArray[j];
                                break;
                            }
                        }
                    }
                }
                ++i;
            } while (i < m_uiArraySize);
        }
        release_ref(controller);
    }
}
}   // namespace f4m_141c169a0

// @f4 0x141c16e70
// NiControllerSequence::SetupSequenceFromLoadedData   nicontrollersequence.cpp:130
namespace f4m_141c16e80 {
void NiControllerManager_NotifySequenceActivate(void* owner, void* self);

struct Obj2_141c16e80 {
    char pad0[0x50];
    float f50;
    float f54;
    char pad58[8];
    void* owner60;
    unsigned int state;
    float f6c;
    float f70;
    float f74;
    float f78;

    void NiControllerSequence_ComputeScaledTime(float t, bool b);
    void NiControllerSequence_SetupSequenceFromLoadedData(float a, float b, float c, float d, unsigned int* mode);
};

void Obj2_141c16e80::NiControllerSequence_SetupSequenceFromLoadedData(float a, float b, float c, float d, unsigned int* mode)
{
    unsigned int newState = *mode;
    bool changed = (state == 0 && newState != 0);
    state = newState;
    if (changed)
        NiControllerManager_NotifySequenceActivate(owner60, this);
    if (newState == 1)
        f70 = 0.0f;
    f50 = b;
    f54 = c;
    f70 = -3.402823466e+38f;
    f74 = -3.402823466e+38f;
    f78 = d;
    if (state - 1 <= 2)
        NiControllerSequence_ComputeScaledTime(a + f6c, true);
}
}   // namespace f4m_141c16e80

// @f4 0x141c16f40
// NiControllerSequence::NiControllerSequence   nicontrollersequence.cpp:88
namespace f4m_141c16f50 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    void* m38;
    int m40;
    int m44;
    int m48;
    unsigned int m4c;
    unsigned int m50;
    unsigned int m54;
    unsigned int m58;
    uint8_t pad5c[0x4];
    void* m60;
    int m68;
    unsigned int m6c;
    unsigned int m70;
    unsigned int m74;
    unsigned int m78;
    uint8_t pad7c[0x4];
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
    void* m98;
    short ma0;
    uint8_t pada2[0x6];
    void* ma8;
    unsigned short mb0;
    unsigned char mb2;
};

extern "C" unsigned char DAT_142e1c5e8[];
extern "C" void BSFixedString_ctor(void*);
extern "C" void NiObject_ctor(void*);

void* NiControllerSequence_ctor(Object* apArg1)
{
    uintptr_t zero = 0;

    NiObject_ctor(apArg1);
    apArg1->m0 = &DAT_142e1c5e8;
    BSFixedString_ctor(&apArg1->m10);
    apArg1->m30 = 0x3f800000;
    apArg1->m18 = (void*)zero;
    apArg1->m20 = (void*)zero;
    apArg1->m28 = (void*)zero;
    (&apArg1->m38)[0] = (void*)zero;
    apArg1->m40 = 0;
    apArg1->m44 = 0x3f800000;
    apArg1->m48 = 0x7f7fffff;
    apArg1->m4c = 0xff7fffff;
    apArg1->m50 = 0xff7fffff;
    apArg1->m54 = 0xff7fffff;
    apArg1->m58 = 0xff7fffff;
    apArg1->m60 = (void*)zero;
    apArg1->m68 = 0;
    apArg1->m6c = 0xff7fffff;
    apArg1->m70 = 0xff7fffff;
    apArg1->m74 = 0xff7fffff;
    apArg1->m78 = 0xff7fffff;
    apArg1->m80 = (void*)zero;
    BSFixedString_ctor(&apArg1->m88);
    apArg1->m90 = (void*)zero;
    (&apArg1->m98)[0] = (void*)zero;
    apArg1->ma0 = -1;
    apArg1->ma8 = (void*)zero;
    apArg1->mb0 = (unsigned short)zero;
    apArg1->mb2 = (unsigned char)zero;
    return apArg1;
}
}   // namespace f4m_141c16f50

// @f4 0x141c17480
// NiControllerSequence::InterpArrayItem::RegisterStreamables   nicontrollersequence.cpp:2237
namespace f4m_141c17490 {
struct Object;
class Type1_0;
class Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
};

class Type2_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29(unsigned __int64);
};



void NiControllerSequence_InterpArrayItem_RegisterStreamables(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	v0->V29();
	}
	Type2_8* v1 = apThis->p8;
	if (v1)
	{
	v1->V29(auiArg1);
	}
}
}   // namespace f4m_141c17490

// @f4 0x141c174d0
// NiControllerSequence::InterpArrayItem::SaveBinary   nicontrollersequence.cpp:2249
namespace f4m_141c174e0 {
class DispatchInterface141c174e0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c174e0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c174e0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiControllerSequence_InterpArrayItem_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface141c174e0_19*>(arg2)->Invoke(value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface141c174e0_26*>(arg2)->Invoke(value5);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c174e0_40*>(value7)->Invoke(arg1 + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c174e0

// @f4 0x141c17530
// NiControllerSequence::InterpArrayItem::LoadBinary   nicontrollersequence.cpp:2264
namespace f4m_141c17540 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiObject {
public:
    virtual void UnusedSlot0();
    virtual void DeleteThis();
    volatile long refCount;
};

class NiBinaryStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t Read(void* data, uint32_t size);

    size_t position;
};

class NiStream {
public:
    NiObject* ResolveLinkID();

    char unknown[0x398];
    NiBinaryStream* istr;
};

struct InterpArrayItem {
    NiObject* spInterpolator;
    NiObject* spInterpCtlr;
    void* pBlendInterp;
    uint8_t ucBlendIdx;
    uint8_t ucPriority;

    void LoadBinary(NiStream& kStream);
};

static inline void AssignPointer(NiObject*& slot, NiObject* next)
{
    NiObject* previous = slot;
    if (previous != next) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        slot = next;
        if (previous && AtomicDecrement(&previous->refCount) == 0)
            previous->DeleteThis();
    }
}

// src: PC_PDB_2019 0x141c17540
void InterpArrayItem::LoadBinary(NiStream& kStream)
{
    AssignPointer(spInterpolator, kStream.ResolveLinkID());
    AssignPointer(spInterpCtlr, kStream.ResolveLinkID());
    NiBinaryStream* istr = kStream.istr;
    istr->position += istr->Read(&ucPriority, 1);
}
}   // namespace f4m_141c17540

// @f4 0x141c175e0
// NiControllerSequence::InterpArrayItem::IsEqual   nicontrollersequence.cpp:2272
namespace f4m_141c175f0 {
// src: PC_PDB_2019 0x141c175f0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the destructor and slot 31, IsEqual, with its parameter); the slots this function does not call
// are named by their vtable offsets
class NiObject
{
public:
    virtual ~NiObject();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool IsEqual(NiObject* pObject);
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiInterpController : public NiObject
{
};

class NiBlendInterpolator;

// src: PDB 1.10.155 (the nested InterpArrayItem: members, IsEqual and its parameter)
class NiControllerSequence
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(const InterpArrayItem& kDest);

    private:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };
};

// True when kDest holds an equal interpolator and an equal controller (or neither, like this one) at the same priority.
bool NiControllerSequence::InterpArrayItem::IsEqual(const InterpArrayItem& kDest)
{
    // either both have an interpolator or neither does, and two are equal
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator) ||
        (m_spInterpolator && kDest.m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator)))
    {
        return false;
    }

    // the same for the controller
    if ((m_spInterpCtlr && !kDest.m_spInterpCtlr) || (!m_spInterpCtlr && kDest.m_spInterpCtlr))
    {
        return false;
    }
    if (m_spInterpCtlr && kDest.m_spInterpCtlr && !m_spInterpCtlr->IsEqual(kDest.m_spInterpCtlr))
    {
        return false;
    }

    if (m_ucPriority != kDest.m_ucPriority)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_141c175f0

// @f4 0x141c17680
// NiControllerSequence::AttachInterpolators   nicontrollersequence.cpp:1499
namespace f4m_141c17690 {
// One entry of the array walked here: a pointer, a callback object, a result byte and a
// selector byte.
struct Entry {
    void*         field0;    // 0x00: first argument of the virtual call (may be null)
    unsigned __int64 unk08;  // 0x08
    void*         field10;   // 0x10: object whose virtual slot 0x1e0 is called (may be null)
    unsigned char ok18;      // 0x18: result of the virtual call
    unsigned char byte19;    // 0x19: selector byte, 0xff means "use the incoming flag"
    unsigned char unk1a;     // 0x1a
    unsigned char unk1b;     // 0x1b
    unsigned char unk1c;     // 0x1c
    unsigned char unk1d;     // 0x1d
    unsigned char unk1e;     // 0x1e
    unsigned char unk1f;     // 0x1f
};

// Stand-in for the array-owning object.
struct ThisClass {
    unsigned __int64 unk00;   // 0x00
    unsigned __int64 unk08;   // 0x08
    unsigned __int64 unk10;   // 0x10
    unsigned int     count18; // 0x18: number of entries
    unsigned int     unk1c;   // 0x1c
    Entry*           arr20;   // 0x20: entry array
    unsigned __int64 unk28;   // 0x28
    float            f30;     // 0x30: float passed to the virtual call
};

// Stand-in for the object reached through Entry::field10; only slot 0x1e0 is known.
struct SlotHolder {
    virtual void vm00();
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
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53();
    virtual void vm54();
    virtual void vm55();
    virtual void vm56();
    virtual void vm57();
    virtual void vm58();
    virtual void vm59();
    virtual bool vm60(void* a, float b, unsigned char c, float d); // 0x1e0
};

extern float DAT_142c48d60;

// Walks the entry array. For every live entry the selector byte picks the index passed to
// the entry's virtual slot 0x1e0; a selector of 0xff falls back to the incoming flag. The
// call result is kept in the entry's own byte.
void NiControllerSequence_AttachInterpolators(ThisClass* self, char flag)
{
    unsigned i = 0;
    if (i < self->count18) {
        float scale = DAT_142c48d60;
        do {
            Entry* e = &self->arr20[i];
            if (e->field0 && e->field10) {
                int idx = e->byte19 == 0xff ? flag : e->byte19;
                e->ok18 = ((SlotHolder*)e->field10)->vm60(e->field0, self->f30,
                                                          (unsigned char)idx, scale);
            }
            ++i;
        } while (i < self->count18);
    }
}
}   // namespace f4m_141c17690

// @f4 0x141c17720
// NiControllerSequence::DetachInterpolators   nicontrollersequence.cpp:1521
namespace f4m_141c17730 {
struct ListenerEntry;

struct ListenerTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(uint8_t flag);
};

struct ListenerEntry {
    uint64_t unk00;
    uint64_t unk08;
    ListenerTarget* target;
    uint8_t flag;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint32_t unk1c;
};

struct ListenerOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    ListenerEntry* entries;
};

void NiControllerSequence_DetachInterpolators(ListenerOwner* owner)
{
    for (uint32_t i = 0; i < owner->unk18; ++i) {
        ListenerEntry* entry = &owner->entries[i];
        if (entry->target != 0)
            entry->target->unk1e8(entry->flag);
    }
}
}   // namespace f4m_141c17730

// @f4 0x141c17c90
// NiControllerSequence::SetInterpsWeightAndTime   nicontrollersequence.cpp:1846
namespace f4m_141c17ca0 {
struct Slot_141c17ca0
{
	char pad0[8];
	float f08;          // 0x08
	char pad1[8];
	float f14;          // 0x14
	float f18;          // 0x18
	char pad2[4];
};

struct Target_141c17ca0
{
	char pad0[0x18];
	uint8_t flags;      // 0x18
	char pad1;
	uint8_t kind;       // 0x1a
	uint8_t index;      // 0x1b
	char pad2[4];
	Slot_141c17ca0* slots;  // 0x20
	char pad3[0x34 - 0x28];
	float value;        // 0x34
	union { struct { float minX, minY, minZ; }; float min[3]; };  // 0x38
	void SetDirty() { flags |= 4; }
};

struct Entry_141c17ca0
{
	char pad[0x10];
	Target_141c17ca0* target;   // 0x10
	uint8_t index;              // 0x18
	char pad2[7];
};

struct Holder_141c17ca0
{
	char pad[0x18];
	uint32_t count;             // 0x18
	uint32_t pad1c;
	Entry_141c17ca0* entries;   // 0x20

	void NiControllerSequence_SetInterpsWeightAndTime(float a, float b, float c);
};

void Holder_141c17ca0::NiControllerSequence_SetInterpsWeightAndTime(float a, float b, float c)
{
	for (uint32_t i = 0; i < count; ++i) {
		Entry_141c17ca0* entry = &entries[i];
		Target_141c17ca0* target = entry->target;
		if (!target)
			continue;
		uint8_t index = entry->index;
		if (target->kind == 1 && index == target->index) {
			target->value = c;
		} else {
			target->slots[index].f18 = c;
			target->slots[index].f08 = a;
			target->slots[index].f14 = b;
			target->min[0] = -FLT_MAX;
			target->min[1] = -FLT_MAX;
			target->min[2] = -FLT_MAX;
			target->flags |= 4;
		}
	}
}
}   // namespace f4m_141c17ca0

// @f4 0x141c17d20
// NiControllerSequence::VerifyDependencies   nicontrollersequence.cpp:1865
namespace f4m_141c17d30 {
class Node
{
public:
    uint8_t unknown000[0x80];
    Node* parent;
};

bool NiControllerSequence_VerifyDependencies(Node* object, Node* node)
{
    Node* current = node->parent;
    while (current != NULL)
    {
        if (current == object)
            return false;
        current = current->parent;
    }
    return true;
}
}   // namespace f4m_141c17d30

// @f4 0x141c17d50
// NiControllerSequence::VerifyMatchingMorphKeys   nicontrollersequence.cpp:1884
namespace f4m_141c17d60 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

const char* BSFixedString_QString(const BSFixedString* name);

extern const char* NiControllerSequence_pMorphTag;
extern unsigned int NiControllerSequence_uiMorphTagLen;

// src: Gamebryo 2.6 NiTextKey
struct NiTextKey
{
    float m_fTime;
    BSFixedString m_kText;
    const char* GetText() const { return BSFixedString_QString(&m_kText); }
};

// src: Gamebryo 2.6 NiTextKeyExtraData
struct NiTextKeyExtraData
{
    char pad_00[0x18];
    unsigned int m_uiNumKeys;
    char pad_1c[4];
    NiTextKey* m_pkKeys;
};

class NiControllerSequence
{
public:
    bool VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq);
protected:
    char pad_00[0x38];
    NiTextKeyExtraData* m_spTextKeys;
};

// src: PC_PDB_2019 0x141c17d60
// src: Gamebryo 2.6 source NiControllerSequence.cpp
bool NiControllerSequence::VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq)
{
    NiTextKeyExtraData* pkTextKeys2;
    pkTextKeys2 = m_spTextKeys;
    if (pkTextKeys2 == NULL || pkTimeSyncSeq->m_spTextKeys == NULL)
    {
        return false;
    }
    NiTextKeyExtraData* pkTextKeys1 = pkTimeSyncSeq->m_spTextKeys;

    const NiTextKey* pkKeys1 = pkTextKeys1->m_pkKeys;
    unsigned int uiNumKeys1 = pkTextKeys1->m_uiNumKeys;
    unsigned int uiNumKeys2 = pkTextKeys2->m_uiNumKeys;
    NiTextKey* pkKeys2 = pkTextKeys2->m_pkKeys;

    bool bMorphKeysExist1 = false;
    unsigned int ui;
    for (ui = 0; ui < uiNumKeys1; ui++)
    {
        const char* pcText1 = pkKeys1[ui].GetText();
        if (_strnicmp(pcText1, NiControllerSequence_pMorphTag, NiControllerSequence_uiMorphTagLen) == 0)
        {
            bMorphKeysExist1 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys2; uj++)
            {
                const char* pcText2 = pkKeys2[uj].GetText();
                if (strcmp(pcText1, pcText2) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist1)
    {
        return false;
    }

    bool bMorphKeysExist2 = false;
    for (ui = 0; ui < uiNumKeys2; ui++)
    {
        const char* pcText2 = pkKeys2[ui].GetText();
        unsigned int n = NiControllerSequence_uiMorphTagLen;
        if (_strnicmp(pcText2, NiControllerSequence_pMorphTag, n) == 0)
        {
            bMorphKeysExist2 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys1; uj++)
            {
                const char* pcText1 = pkKeys1[uj].GetText();
                if (strcmp(pcText2, pcText1) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist2)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_141c17d60

// @f4 0x141c189d0
// CreateNS_NiControllerSequence::Create   nicontrollersequence.cpp:2488
namespace f4m_141c189e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiControllerSequence_CreateObject();

void CreateNS_NiControllerSequence_Create(void)
{
    NiControllerSequence_CreateObject();
    return;
}
}   // namespace f4m_141c189e0

// @f4 0x141c189e0
// NiBinaryStreamLoadEnum<enum NiTimeController::CycleType>   nibinaryloadsave.h:77
namespace f4m_141c189f0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_f(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c189f0

// @f4 0x141c18a00
// NiBinaryStreamSaveEnum<enum NiTimeController::CycleType>   nibinaryloadsave.h:130
namespace f4m_141c18a10 {
struct PositionTrackingStream141c18a10 {
    typedef size_t (*Transfer)(PositionTrackingStream141c18a10*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c18a10(PositionTrackingStream141c18a10* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c18a10

// @f4 0x141c18a20
// NiStreamLoadEnum<enum NiTimeController::CycleType>   nistream.inl:42
namespace f4m_141c18a30 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_f(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c18a30

// @f4 0x141c18a50
// NiStreamSaveEnum<enum NiTimeController::CycleType>   nistream.inl:69
namespace f4m_141c18a60 {
struct Virtual7
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 F6(void* apArg, int aiSize);
};

void NiStreamSaveEnum_f(char* apThis, void* apArg)
{
	Virtual7* pStream = *reinterpret_cast<Virtual7**>(apThis + 0x3a0);
	*reinterpret_cast<__int64*>(reinterpret_cast<char*>(pStream) + 8) += pStream->F6(apArg, 4);
}
}   // namespace f4m_141c18a60

// @f4 0x141c18ba0
// NiTPrimitiveSet<unsigned int>::NiTPrimitiveSet<unsigned int>   nitset.inl:230
namespace f4m_141c18bb0 {
void* NiMalloc(uint64_t size);

struct AllocatedData
{
    void* data;
    uint32_t count;
    uint32_t unknown00c;
};

AllocatedData* NiTPrimitiveSet_ctor(AllocatedData* object, uint32_t count)
{
    if (count != 0)
        object->data = NiMalloc(static_cast<uint64_t>(count) << 2);
    else
        object->data = NULL;
    object->count = count;
    object->unknown00c = 0;
    return object;
}
}   // namespace f4m_141c18bb0

// @f4 0x141c18bf0
// NiTSet<unsigned int,NiTMallocInterface<unsigned int> >::NiTSet<unsigned int,NiTMallocInterface<unsigned int> >   nitset.inl:19
namespace f4m_141c18c00 {
struct IndexStorage
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t count;
};

void* NiMalloc(size_t size);

IndexStorage* NiTSet_ctor(IndexStorage* storage, uint32_t capacity)
{
    if (capacity)
        storage->entries = static_cast<uint32_t*>(NiMalloc(static_cast<size_t>(capacity) * sizeof(uint32_t)));
    else
        storage->entries = 0;
    storage->capacity = capacity;
    storage->count = 0;
    return storage;
}
}   // namespace f4m_141c18c00

// @f4 0x141c18c40
// NiControllerSequence::IDTag::IDTag   nicontrollersequence.inl:66
namespace f4m_141c18c50 {
struct Slot_141c18c50
{
    uint64_t unk00;
};

struct Bundle_141c18c50
{
    Slot_141c18c50 slots[5];
};

void BSFixedString_ctor(Slot_141c18c50* slot);
void BSFixedString_op_assign(Slot_141c18c50* dst, const Slot_141c18c50* src);

Bundle_141c18c50* NiControllerSequence_IDTag_ctor(Bundle_141c18c50* dst, const Bundle_141c18c50* src)
{
    BSFixedString_ctor(&dst->slots[0]);
    BSFixedString_ctor(&dst->slots[1]);
    BSFixedString_ctor(&dst->slots[2]);
    BSFixedString_ctor(&dst->slots[3]);
    BSFixedString_ctor(&dst->slots[4]);
    BSFixedString_op_assign(&dst->slots[0], &src->slots[0]);
    BSFixedString_op_assign(&dst->slots[1], &src->slots[1]);
    BSFixedString_op_assign(&dst->slots[2], &src->slots[2]);
    BSFixedString_op_assign(&dst->slots[3], &src->slots[3]);
    BSFixedString_op_assign(&dst->slots[4], &src->slots[4]);
    return dst;
}
}   // namespace f4m_141c18c50

// @f4 0x141c18cf0
// NiControllerSequence::IDTag::IDTag   nicontrollersequence.inl:56
namespace f4m_141c18d00 {
struct Slot_141c18c50;

struct Slot_141c18d00 {
    uint64_t unk00;
};

struct Object_141c18d00 {
    Slot_141c18d00 slots[5];
};
void BSFixedString_ctor(Slot_141c18c50*);
void NiControllerSequence_IDTag_ClearValues(Object_141c18d00* object);
void BSFixedString_op_assign(Slot_141c18c50*,const Slot_141c18c50*);

Object_141c18d00* NiControllerSequence_IDTag_ctor_2(Object_141c18d00* object, void* a, void* b, void* c, void* d, void* e)
{
    BSFixedString_ctor((Slot_141c18c50*)(&object->slots[0]));
    BSFixedString_ctor((Slot_141c18c50*)(&object->slots[1]));
    BSFixedString_ctor((Slot_141c18c50*)(&object->slots[2]));
    BSFixedString_ctor((Slot_141c18c50*)(&object->slots[3]));
    BSFixedString_ctor((Slot_141c18c50*)(&object->slots[4]));
    NiControllerSequence_IDTag_ClearValues(object);
    BSFixedString_op_assign((Slot_141c18c50*)(&object->slots[0]), (const Slot_141c18c50*)a);
    BSFixedString_op_assign((Slot_141c18c50*)(&object->slots[1]), (const Slot_141c18c50*)b);
    BSFixedString_op_assign((Slot_141c18c50*)(&object->slots[2]), (const Slot_141c18c50*)c);
    BSFixedString_op_assign((Slot_141c18c50*)(&object->slots[3]), (const Slot_141c18c50*)d);
    BSFixedString_op_assign((Slot_141c18c50*)(&object->slots[4]), (const Slot_141c18c50*)e);
    return object;
}
}   // namespace f4m_141c18d00

// @f4 0x141c18e20
// NiMultiTargetTransformController::NiMultiTargetTransformController   nimultitargettransformcontroller.inl:24
namespace f4m_141c18e30 {
struct Object2_141c18e30;

void NiInterpController_ctor(Object2_141c18e30* controller);
void NiMultiTargetTransformController_AllocateStorage(Object2_141c18e30* controller, uint16_t value);

extern const char DAT_142e1c758;

struct Object2_141c18e30 {
    const void* vtable;
    uint8_t unk08[0x48 - 0x08];
    uint64_t unk48;
    uint64_t unk50;
    uint16_t unk58;
};

Object2_141c18e30* NiMultiTargetTransformController_ctor(Object2_141c18e30* controller, uint16_t value)
{
    NiInterpController_ctor(controller);
    controller->vtable = &DAT_142e1c758;
    controller->unk48 = 0;
    controller->unk50 = 0;
    controller->unk58 = 0;
    NiMultiTargetTransformController_AllocateStorage(controller, value);
    return controller;
}
}   // namespace f4m_141c18e30

// @f4 0x141c18e70
// NiTextKeyMatch::NiTextKeyMatch   nitextkeymatch.inl:17
namespace f4m_141c18e80 {
uint64_t BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_op_assign(uint64_t, uint64_t);

extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char DAT_142e1c958[];

uint64_t NiTextKeyMatch_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e1c958);
    BSFixedString_ctor((arg1 + 16));
    BSFixedString_ctor(arg1 + 0x18);
    BSFixedString_op_assign(arg1 + 0x18, arg2);
    return arg1;
}
}   // namespace f4m_141c18e80

// @f4 0x141c18fe0
// NiControllerSequence::IDTag::~IDTag
namespace f4m_141c18ff0 {
uint64_t BSFixedString_dtor(uint64_t);

uint64_t NiControllerSequence_IDTag_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x20));
    BSFixedString_dtor(arg1 + 0x18);
    BSFixedString_dtor(arg1 + 0x10);
    BSFixedString_dtor(arg1 + 0x8);
    return BSFixedString_dtor(arg1);
}
}   // namespace f4m_141c18ff0

// @f4 0x141c19020
// NiControllerSequence::InterpArrayItem::~InterpArrayItem
namespace f4m_141c19030 {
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

// Two reference-counted pointers; NiControllerSequence_InterpArrayItem_dtor releases both, the second first.
struct PointerPair_141c19030
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void NiControllerSequence_InterpArrayItem_dtor();
};

void PointerPair_141c19030::NiControllerSequence_InterpArrayItem_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141c19030

// @f4 0x141c19080
// NiTextKeyMatch::~NiTextKeyMatch   nitextkeymatch.inl:23
namespace f4m_141c19090 {
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char DAT_142e1c958[];
extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t NiTextKeyMatch_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = reinterpret_cast<uintptr_t>(DAT_142e1c958);
    BSFixedString_dtor((arg1 + 0x18));
    BSFixedString_dtor(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_141c19090

// @f4 0x141c190c0
// NiPointer<BSAnimNote>::operator=   nismartpointer.h:143
namespace f4m_141c190d0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c190d0

// @f4 0x141c19100
// NiPointer<BSAnimNote>::operator=   nismartpointer.h:155
namespace f4m_141c19110 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c19110

// @f4 0x141c19140
// NiPointer<BSMultiTargetTreadTransfController>::operator=   nismartpointer.h:155
namespace f4m_141c19150 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c19150

// @f4 0x141c19180
// NiPointer<NiInterpController>::operator=   nismartpointer.h:143
namespace f4m_141c19190 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_4(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c19190

// @f4 0x141c191c0
// NiPointer<NiInterpController>::operator=   nismartpointer.h:155
namespace f4m_141c191d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_5(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c191d0

// @f4 0x141c19200
// NiPointer<NiInterpolator>::operator=   nismartpointer.h:143
namespace f4m_141c19210 {
// A reference-counted engine object: its virtual table comes first and its
// reference count sits at +0x08.  src: RTTI (NiRefObject)
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;  // +0x08
};

// A pointer that holds one reference to its object.  src: RTTI (NiPointer)
struct NiPointer {
    NiRefObject* object;  // +0x00
};

// Takes the reference held by rhs, releasing the one held before.
// src: reasoned name
NiPointer* NiPointer_Assign(NiPointer* self, const NiPointer* rhs)
{
    NiRefObject* object = rhs->object;
    NiRefObject* old = self->object;
    if (old != object) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        self->object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    return self;
}
}   // namespace f4m_141c19210

// @f4 0x141c19240
// NiPointer<NiInterpolator>::operator=   nismartpointer.h:155
namespace f4m_141c19250 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_6(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c19250

// @f4 0x141c19280
// NiPointer<NiMultiTargetTransformController>::operator=   nismartpointer.h:155
namespace f4m_141c19290 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_7(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c19290

// @f4 0x141c192c0
// NiPointer<NiStringPalette>::operator=   nismartpointer.h:155
namespace f4m_141c192d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_8(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c192d0

// @f4 0x141c19300
// NiPointer<NiTextKeyExtraData>::operator=   nismartpointer.h:143
namespace f4m_141c19310 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_141c19310
{
    virtual ~NiRefObject_141c19310();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct NiPointer_141c19310
{
    NiPointer_141c19310& NiPointer_op_assign_9(const NiPointer_141c19310& other);

    NiRefObject_141c19310* object;
};

// Assignment: takes a reference to the other object and releases the current one.
NiPointer_141c19310& NiPointer_141c19310::NiPointer_op_assign_9(const NiPointer_141c19310& other)
{
    NiRefObject_141c19310* previous = object;
    NiRefObject_141c19310* next = other.object;
    if (previous != next)
    {
        if (next)
        {
            _InterlockedIncrement(&next->refCount);
        }
        object = next;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
        {
            previous->DeleteThis();
        }
    }
    return *this;
}
}   // namespace f4m_141c19310

// @f4 0x141c19340
// NiPointer<NiTextKeyExtraData>::operator=   nismartpointer.h:155
namespace f4m_141c19350 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_10(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c19350

// @f4 0x141c19380
// NiControllerSequence::IDTag::operator=   nicontrollersequence.inl:76
namespace f4m_141c19390 {
void BSFixedString_op_assign(void*, void*);

void* NiControllerSequence_IDTag_op_assign(void* apArg1, void* apArg2)
{
    BSFixedString_op_assign(apArg1, apArg2);
    BSFixedString_op_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 8));
    BSFixedString_op_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x10),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x10));
    BSFixedString_op_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x18));
    BSFixedString_op_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x20));
    return apArg1;
}
}   // namespace f4m_141c19390

// @f4 0x141c193e0
// NiControllerSequence::InterpArrayItem::operator=
namespace f4m_141c193f0 {
// src: PC_PDB_2019 0x141c193f0 (declaration types; members are read and written at byte offsets)

uint8_t* NiControllerSequence_InterpArrayItem_op_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a1);
    t1 = *(uint64_t*)(self);
    if ((t1 != t0)) {
        if ((t0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self) = v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x8);
    t4 = *(uint64_t*)(a1 + 0x8);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x8) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    *(uint8_t*)(self + 0x18) = (uint8_t)*(uint8_t*)(a1 + 0x18);
    *(uint8_t*)(self + 0x19) = (uint8_t)*(uint8_t*)(a1 + 0x19);
    return self;
}
}   // namespace f4m_141c193f0

// @f4 0x141c195a0
// NiPointer<BSAnimNote>::`vector deleting destructor'
namespace f4m_141c195b0 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_vector_deleting_destructor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c195b0

// @f4 0x141c198f0
// NiControllerSequence::IDTag::`default constructor closure'
namespace f4m_141c19900 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_assign(void*, void*);
void* NiControllerSequence_IDTag_ClearValues(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void NiControllerSequence_IDTag_default_constructor_closure(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty_2);
            if ((DAT_1458d4178 & 1) == 0)
            {
                DAT_1458d4178 = DAT_1458d4178 | 1;
                BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
                atexit_f(QEmptyString_2_destroy_empty_2);
                if ((DAT_1458d4178 & 1) == 0)
                {
                    DAT_1458d4178 = DAT_1458d4178 | 1;
                    BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
                    atexit_f(QEmptyString_2_destroy_empty_2);
                    if ((DAT_1458d4178 & 1) == 0)
                    {
                        DAT_1458d4178 = DAT_1458d4178 | 1;
                        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
                        atexit_f(QEmptyString_2_destroy_empty_2);
                    }
                }
            }
        }
    }
    BSFixedString_ctor(apArg1);
    BSFixedString_ctor(&apArg1->m8);
    BSFixedString_ctor(&apArg1->m10);
    BSFixedString_ctor(&apArg1->m18);
    BSFixedString_ctor(&apArg1->m20);
    NiControllerSequence_IDTag_ClearValues(apArg1);
    BSFixedString_op_assign(apArg1, DAT_1458d4170);
    BSFixedString_op_assign(&apArg1->m8, DAT_1458d4170);
    BSFixedString_op_assign(&apArg1->m10, DAT_1458d4170);
    BSFixedString_op_assign(&apArg1->m18, DAT_1458d4170);
    BSFixedString_op_assign(&apArg1->m20, DAT_1458d4170);
}
}   // namespace f4m_141c19900

// @f4 0x141c19ab0
// NiControllerSequence::`scalar deleting destructor'
namespace f4m_141c19ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiControllerSequence_dtor(void*, int);

void* NiControllerSequence_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiControllerSequence_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c19ac0

// @f4 0x141c19b10
// NiMultiTargetTransformController::`scalar deleting destructor'
namespace f4m_141c19b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiMultiTargetTransformController_dtor(void*, int);

void* NiMultiTargetTransformController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiMultiTargetTransformController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c19b20

// @f4 0x141c19b70
// NiTextKeyMatch::`scalar deleting destructor'
namespace f4m_141c19b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e1c958[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* NiTextKeyMatch_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e1c958;
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c19b80

// @f4 0x141c19c60
// NiTArray<NiPointer<NiControllerSequence>,NiTNewInterface<NiPointer<NiControllerSequence> > >::Add   nitarray.inl:203
namespace f4m_141c19c70 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_Add(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize(object, count + object->unknown016, capacity);
    NiTArray_SetAt(object, count, source);
    return count;
}
}   // namespace f4m_141c19c70

// @f4 0x141c19cb0
// NiTSet<unsigned int,NiTMallocInterface<unsigned int> >::Add   nitset.inl:73
namespace f4m_141c19cc0 {
struct IntArray_141c19cc0
{
    uint32_t* data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t size;          // 0x0c

    void NiTSet_Realloc(uint32_t newCapacity);
    void NiTSet_Add(const uint32_t* value);
};

void IntArray_141c19cc0::NiTSet_Add(const uint32_t* value)
{
    if (size == capacity)
        NiTSet_Realloc(capacity ? capacity * 2 : 1);
    data[size] = *value;
    ++size;
}
}   // namespace f4m_141c19cc0

// @f4 0x141c19d00
// NiTSet<NiControllerSequence *,NiTMallocInterface<NiControllerSequence *> >::Add   nitset.inl:73
namespace f4m_141c19d10 {
// A growing array of eight-byte values.  src: reasoned name
struct GrowArray
{
    void* m_pData;             // +0x00
    unsigned int m_uiCapacity; // +0x08
    unsigned int m_uiSize;     // +0x0C
};

// Grows the array's block to the requested capacity.  src: reasoned name
void NiTSet_Realloc_2(GrowArray* self, unsigned int aCapacity);

// Appends a copy of one value, growing the block when it is full.
// src: reasoned name
void NiTSet_Add_2(GrowArray* self, unsigned long long* aValue)
{
    unsigned int capacity = self->m_uiCapacity;
    if (self->m_uiSize == capacity)
    {
        NiTSet_Realloc_2(self, capacity ? capacity * 2 : 1);
    }
    ((unsigned long long*)self->m_pData)[self->m_uiSize] = *aValue;
    ++self->m_uiSize;
}
}   // namespace f4m_141c19d10

// @f4 0x141c19da0
// NiTSet<NiControllerSequence *,NiTMallocInterface<NiControllerSequence *> >::AddUnique   nitset.inl:88
namespace f4m_141c19db0 {
class NiControllerSequence;

template <class T>
class NiTMallocInterface
{
public:
    static void * Allocate(unsigned int uiSize);
    static void Deallocate(void * pvMem);
};

template <class T, class ALLOC>
class NiTSet
{
public:
    unsigned int FindIndex(T const & element) const;
    void AddUnique(T const & element);

protected:
    void Realloc(unsigned int uiNewSize);

    T * m_pkArray;
    unsigned int m_uiSize;
    unsigned int m_uiCount;
};

template <class T, class ALLOC>
unsigned int NiTSet<T, ALLOC>::FindIndex(T const & element) const
{
    for (unsigned int i = 0; i < m_uiCount; i++)
    {
        if (m_pkArray[i] == element)
        {
            return i;
        }
    }
    return (unsigned int)-1;
}

template <class T, class ALLOC>
void NiTSet<T, ALLOC>::AddUnique(T const & element)
{
    if (FindIndex(element) == (unsigned int)-1)
    {
        if (m_uiCount == m_uiSize)
        {
            Realloc(m_uiSize ? m_uiSize * 2 : 1);
        }
        m_pkArray[m_uiCount++] = element;
    }
}

// src: PC_PDB_2019 0x141c19db0
template void NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *> >::AddUnique(
    NiControllerSequence * const & element);
}   // namespace f4m_141c19db0

// @f4 0x141c19e10
// NiControllerSequence::IDTag::AreValuesClear   nicontrollersequence.inl:153
namespace f4m_141c19e20 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Five names that must all be resolved.
struct NameSet
{
    FixedString names[5];

    bool NiControllerSequence_IDTag_AreValuesClear();
};

bool op_equals(FixedString* name, bool create);

// True when every one of the five names resolves.
bool NameSet::NiControllerSequence_IDTag_AreValuesClear()
{
    return op_equals(&names[0], false) && op_equals(&names[1], false) && op_equals(&names[2], false) &&
           op_equals(&names[3], false) && op_equals(&names[4], false);
}
}   // namespace f4m_141c19e20

// @f4 0x141c19ea0
// NiControllerSequence::IDTag::ClearValues   nicontrollersequence.inl:144
namespace f4m_141c19eb0 {
struct BSFixedString_141c19eb0 {
    const char* data;
};

struct Target_141c19eb0 {
    BSFixedString_141c19eb0 field0;
    BSFixedString_141c19eb0 field8;
    BSFixedString_141c19eb0 field10;
    BSFixedString_141c19eb0 field18;
    BSFixedString_141c19eb0 field20;
};

BSFixedString_141c19eb0* BSFixedString_ctor_2(BSFixedString_141c19eb0* self, const char* text);
void BSFixedString_dtor(BSFixedString_141c19eb0* self);
void BSFixedString_op_assign_2(void* target, const BSFixedString_141c19eb0* value);

void NiControllerSequence_IDTag_ClearValues(Target_141c19eb0* target)
{
    BSFixedString_141c19eb0 temp;
    BSFixedString_op_assign_2(target, BSFixedString_ctor_2(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_op_assign_2(&target->field8, BSFixedString_ctor_2(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_op_assign_2(&target->field10, BSFixedString_ctor_2(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_op_assign_2(&target->field18, BSFixedString_ctor_2(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_op_assign_2(&target->field20, BSFixedString_ctor_2(&temp, 0));
    BSFixedString_dtor(&temp);
}
}   // namespace f4m_141c19eb0

// @f4 0x141c19f60
// NiControllerSequence::InterpArrayItem::ClearValues   nicontrollersequence.inl:30
namespace f4m_141c19f70 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c19f70_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141c19f70_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint8_t NiBlendInterpolator_INVALID_INDEX;

uint32_t NiControllerSequence_InterpArrayItem_ClearValues(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c19f70_25*>(value131)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value401 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value401)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface141c19f70_42*>(value401)->Invoke();
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
    const uint8_t value771 = NiBlendInterpolator_INVALID_INDEX;
    *reinterpret_cast<uint8_t*>(arg1 + 0x19) = 0xff;
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value771));
    return static_cast<uint32_t>(value771);
}
}   // namespace f4m_141c19f70

// @f4 0x141c1a140
// NiControllerSequence::GetRTTI   nicontrollersequence.h:63
namespace f4m_141c1a150 {
struct NiRTTI;
extern const NiRTTI NiControllerSequence_ms_RTTI;

class NiControllerSequence {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiControllerSequence::GetRTTI() const
{
    return &NiControllerSequence_ms_RTTI;
}
}   // namespace f4m_141c1a150

// @f4 0x141c1a150
// NiMultiTargetTransformController::GetRTTI   nimultitargettransformcontroller.h:33
namespace f4m_141c1a160 {
struct NiRTTI;
extern const NiRTTI NiMultiTargetTransformController_ms_RTTI;

class NiMultiTargetTransformController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMultiTargetTransformController::GetRTTI() const
{
    return &NiMultiTargetTransformController_ms_RTTI;
}
}   // namespace f4m_141c1a160

// @f4 0x141c1a160
// NiTArray<char *,NiTMallocInterface<char *> >::GetSize   nitarray.inl:53
namespace f4m_141c1a170 {
// Object whose 16-bit field at offset 0x12 this getter reads. Only the
// fields up to the accessed offset are laid out here.
class Unk141c1a170 {
public:
    unsigned short NiTArray_GetSize() const;

    void* unk00;
    unsigned int unk08;
    unsigned short unk0C;
    unsigned short unk0E;
    unsigned short unk10;
    unsigned short unk12;
};

static_assert(offsetof(Unk141c1a170, unk12) == 0x12, "field offset");

// Returns the 16-bit field at offset 0x12, zero-extended.
unsigned short Unk141c1a170::NiTArray_GetSize() const
{
    return unk12;
}
}   // namespace f4m_141c1a170

// @f4 0x141c1a170
// NiTSet<unsigned int,NiTMallocInterface<unsigned int> >::GetSize   nitset.inl:43
namespace f4m_141c1a180 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};
int NiTSet_GetSize(const UnknownRecord* record)
{
    return record->unk0c;
}
}   // namespace f4m_141c1a180

// @f4 0x141c1a180
// NiSequence::GetTextKeys   nisequence.inl:37
namespace f4m_141c1a190 {
// Object read by the getter below; only the accessed field is known.
// Fields are named placeholders at their offsets.
class Unk141c1a190 {
public:
    void* NiSequence_GetTextKeys();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

static_assert(offsetof(Unk141c1a190, unk48) == 0x48, "field offset");

// Returns the pointer stored at offset 0x48.
void* Unk141c1a190::NiSequence_GetTextKeys()
{
    return unk48;
}
}   // namespace f4m_141c1a190

// @f4 0x141c1a190
// NiTextKeyMatch::IsKeyMatch   nitextkeymatch.inl:28
namespace f4m_141c1a1a0 {
uint64_t BSFixedString_op_assign(uint64_t);

uint8_t NiTextKeyMatch_IsKeyMatch(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value2 != value1)) {
        BSFixedString_op_assign((arg1 + 16));
        return 1;
    }
    return 0;
}
}   // namespace f4m_141c1a1a0

// @f4 0x141c1a1c0
// NiControllerSequence::IDTag::IsTransformController   nicontrollersequence.h:260
namespace f4m_141c1a1d0 {
struct Object;
struct Result0;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Result0
{
	char pad00[0x2];
	unsigned char u2;
	char pad03[0x4];
	unsigned char u7;
};

Result0* BSFixedString_QString(void*);

unsigned char NiControllerSequence_IDTag_IsTransformController(Object* apThis)
{
	Result0* r0 = BSFixedString_QString(&apThis->k10);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u2 == 0x54)
	{
	if (v0->u7 == 0x66)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141c1a1d0

// @f4 0x141c1a1f0
// NiControllerSequence::IDTag::IsTreadController   nicontrollersequence.h:262
namespace f4m_141c1a200 {
// Stand-in for the engine's interned string.  The constructor writes the interned
// pointer into the object at rcx (src: BSFixedString constructor symbol in the executable).
struct BSFixedString {
    void BSFixedString_ctor_2(const char* text);
    const char* data;
};

// Object whose controller name is compared with the lazily built static name.
struct BSTreadTransfController {
    void* owner;                        // 0x00
    uint64_t instanceId;                // 0x08
    BSFixedString controllerName;       // 0x10
};

extern uint32_t DAT_145c0a808;          // one-time initialization flag
extern BSFixedString DAT_145c0a800;     // lazily constructed static controller name
extern char IsTreadController_2_destroy_pc[];            // manager passed to the registration call

void atexit_f(void* manager);

// Returns whether this controller's name is the "BSTreadTransfController" singleton.
bool NiControllerSequence_IDTag_IsTreadController(BSTreadTransfController* self)
{
    uint32_t flags = DAT_145c0a808;
    if (!(flags & 1)) {
        DAT_145c0a808 = flags | 1;
        DAT_145c0a800.BSFixedString_ctor_2("BSTreadTransfController");
        atexit_f(IsTreadController_2_destroy_pc);
    }
    return DAT_145c0a800.data == self->controllerName.data;
}
}   // namespace f4m_141c1a200

// @f4 0x141c1a240
// NiControllerManager::NotifySequenceActivate   nicontrollermanager.inl:179
namespace f4m_141c1a250 {
struct PointerList {
    void** data;
    uint32_t capacity;
    uint32_t size;

    uint32_t Find(void* item) const
    {
        for (uint32_t i = 0; i < size; ++i) {
            if (data[i] == item) {
                return i;
            }
        }
        return 0xFFFFFFFF;
    }
};

struct Container {
    char pad[0x60];
    PointerList items;
};

void NiTSet_Realloc_2(PointerList* list, uint32_t newCapacity);

void NiControllerManager_NotifySequenceActivate(Container* self, void* item)
{
    PointerList* list = &self->items;
    if (list->Find(item) != 0xFFFFFFFF) {
        return;
    }
    uint32_t capacity = list->capacity;
    if (list->size == capacity) {
        NiTSet_Realloc_2(list, capacity != 0 ? capacity * 2 : 1);
    }
    list->data[list->size] = item;
    ++list->size;
}
}   // namespace f4m_141c1a250

// @f4 0x141c1a2f0
// NiTSet<unsigned int,NiTMallocInterface<unsigned int> >::Realloc   nitset.inl:192
namespace f4m_141c1a300 {
struct IntArray_141c1a300 {
    uint32_t* data;     
    uint32_t capacity;  
    uint32_t size;      
};

void* NiMalloc(uint64_t bytes);
void NiFree(void* ptr);

void NiTSet_Realloc(IntArray_141c1a300* array, uint32_t newCapacity)
{
    if (newCapacity == array->capacity)
        return;

    uint32_t* newData;
    if (newCapacity != 0)
    {
        uint64_t bytes = (uint64_t)newCapacity << 2;
        newData = (uint32_t*)NiMalloc(bytes);
        uint32_t i = 0;
        if (array->size > 0)
        {
            do
            {
                newData[i] = array->data[i];
                ++i;
            } while (i < array->size);
        }
    }
    else
    {
        newData = 0;
    }

    NiFree(array->data);
    array->data = newData;
    array->capacity = newCapacity;
}
}   // namespace f4m_141c1a300

// @f4 0x141c1a380
// NiTSet<NiControllerSequence *,NiTMallocInterface<NiControllerSequence *> >::Realloc   nitset.inl:192
namespace f4m_141c1a390 {
extern "C" void* NiMalloc(size_t size);
extern "C" void NiFree_f(void* block);

// A dynamic array of pointers.  src: reasoned name
struct PointerArray
{
    void** m_pData;       // 0x00
    uint32_t m_uSize;     // 0x08
    uint32_t m_uCount;    // 0x0c
};

// src: reasoned name — reallocates the array for the requested size.
void NiTSet_Realloc_2(PointerArray* self, uint32_t size)
{
    if (size == self->m_uSize)
        return;

    void** data;
    if (size)
    {
        data = (void**)NiMalloc((size_t)size * 8);
        for (uint32_t i = 0; i < self->m_uCount; ++i)
            data[i] = self->m_pData[i];
    }
    else
    {
        data = NULL;
    }

    NiFree_f(self->m_pData);
    self->m_pData = data;
    self->m_uSize = size;
}
}   // namespace f4m_141c1a390

// @f4 0x141c1a680
// NiControllerSequence::SetState   nicontrollersequence.cpp:110
namespace f4m_141c1a690 {
struct StateOwner_141c1a690
{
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
    void* target60;
    uint32_t mode68;
    uint32_t unk6C;
    uint32_t unk70;
};

void NiControllerManager_NotifySequenceActivate(void* target, StateOwner_141c1a690* owner);

void NiControllerSequence_SetState(StateOwner_141c1a690* owner, uint32_t mode)
{
    bool changed = owner->mode68 == 0 && mode != 0;
    owner->mode68 = mode;

    if (changed)
        NiControllerManager_NotifySequenceActivate(owner->target60, owner);

    if (mode == 1)
        owner->unk70 = 0;
}
}   // namespace f4m_141c1a690

// @f4 0x142af07d0
// `dynamic initializer for 'NiControllerSequence::ms_RTTI''   nicontrollersequence.cpp:36
namespace f4m_142af07e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiControllerSequence_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiControllerSequence type by name.  src: STRING "NiControllerSequence"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiControllerSequence_ms_RTTI, "NiControllerSequence", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af07e0

// @f4 0x142bfe1d0
// `NiControllerSequence::IDTag::IsTreadController'::`2'::`dynamic atexit destructor for 'pc''
namespace f4m_142bfe1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c0a800;
void BSFixedString_dtor(void *object);

void IsTreadController_2_destroy_pc_2() { BSFixedString_dtor(&DAT_145c0a800); }
}   // namespace f4m_142bfe1e0
