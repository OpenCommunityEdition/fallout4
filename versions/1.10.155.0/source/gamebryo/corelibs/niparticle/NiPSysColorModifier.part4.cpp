#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c6d9e0
// NiPSysColorModifier::CopyMembers   nipsyscolormodifier.cpp:103
namespace f4m_141c6d9f0 {
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

class NiColorData {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
    uint32_t field0c;
    uint32_t keyCount;
    uint32_t field14;
    uint8_t* keys;
    uint32_t field20;
    uint8_t keyStride;
};

class NiPSysModifier_FUN_141c651d0 {
public:
    NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
    virtual void Slot0();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

class ColorDataPtr {
public:
    ColorDataPtr() : p(0) {}
    ColorDataPtr& operator=(NiColorData* data) {
        NiColorData* old = p;
        if (old != data) {
            if (data)
                _InterlockedIncrement((long*)&data->refCount);
            p = data;
            if (old) {
                uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
                if (remaining == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    NiColorData* p;
};

class NiPSysColorModifier : public NiPSysModifier_FUN_141c651d0 {
public:
    virtual void Slot0();
    ColorDataPtr colorData;
    uint32_t firstKey;
    uint32_t lastKey;
};

void NiPSysModifier_CopyMembers(NiPSysColorModifier* self, NiPSysColorModifier* clone);

void NiPSysColorModifier_CopyMembers(NiPSysColorModifier* self, NiPSysColorModifier* clone)
{
    NiPSysModifier_CopyMembers(self, clone);
    clone->colorData = self->colorData.p;
    clone->firstKey = 0;
    clone->lastKey = 0;
    NiColorData* c = clone->colorData.p;
    if (c) {
        uint32_t count = c->keyCount;
        uint8_t stride = c->keyStride;
        uint8_t* keys = c->keys;
        if (count) {
            clone->firstKey = *(uint32_t*)keys;
            clone->lastKey = *(uint32_t*)(keys + (count - 1) * stride);
        }
    }
}
}   // namespace f4m_141c6d9f0

// @f4 0x141c6daa0
// NiPSysColorModifier::LinkObject   nipsyscolormodifier.cpp:123
namespace f4m_141c6dab0 {
struct RefObject_141c6dab0 {
    virtual void unk00();
    virtual void unk08();
    long refCount;                           
    uint32_t unk0c;                          
    uint32_t count;                          
    uint32_t unk14;                          
    uint8_t* data;                           
    uint32_t unk20;                          
    uint8_t stride;                          
};

struct Owner_141c6dab0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    RefObject_141c6dab0* object;             
    uint32_t first;                          
    uint32_t last;                           
};

void NiPSysModifier_LinkObject(Owner_141c6dab0* owner);
RefObject_141c6dab0* NiStream_GetObjectFromLinkID(void* arg);

void NiPSysColorModifier_LinkObject(Owner_141c6dab0* owner, void* arg)
{
    NiPSysModifier_LinkObject(owner);

    RefObject_141c6dab0* incoming = NiStream_GetObjectFromLinkID(arg);
    RefObject_141c6dab0* current = owner->object;
    if (current != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        owner->object = incoming;
        if (current != 0) {
            long count0 = _InterlockedDecrement(&current->refCount);
            if (count0 == 0)
                current->unk08();
        }
    }

    owner->first = 0;
    owner->last = 0;

    RefObject_141c6dab0* obj = owner->object;
    if (obj != 0) {
        uint32_t count = obj->count;
        uint8_t stride = obj->stride;
        uint8_t* data = obj->data;
        if (count != 0) {
            owner->first = *(uint32_t*)data;
            owner->last = *(uint32_t*)(data + (count - 1) * stride);
        }
    }
}
}   // namespace f4m_141c6dab0

// @f4 0x141c6dcc0
// NiPSysColorModifier::NiPSysColorModifier   nipsyscolormodifier.cpp:26
namespace f4m_141c6dcd0 {
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

class NiColorData {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
    uint32_t field0c;
    uint32_t keyCount;
    uint32_t field14;
    uint8_t* keys;
    uint32_t field20;
    uint8_t keyStride;
};

class NiPSysModifier_FUN_141c651d0 {
public:
    NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
    virtual void Slot0();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

class ColorDataPtr {
public:
    ColorDataPtr() : p(0) {}
    ColorDataPtr& operator=(NiColorData* data) {
        NiColorData* old = p;
        if (old != data) {
            if (data)
                _InterlockedIncrement((long*)&data->refCount);
            p = data;
            if (old) {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    NiColorData* p;
};

class NiPSysColorModifier : public NiPSysModifier_FUN_141c651d0 {
public:
    NiPSysColorModifier(const char* name, NiColorData* data) throw();
    virtual void Slot0();
    ColorDataPtr colorData;
    uint32_t firstKey;
    uint32_t lastKey;
};

NiPSysColorModifier::NiPSysColorModifier(const char* name, NiColorData* data) throw()
    : NiPSysModifier_FUN_141c651d0(BSFixedString(name), 0xbb8)
{
    firstKey = 0;
    lastKey = 0;
    colorData = data;
    firstKey = 0;
    lastKey = 0;
    NiColorData* c = colorData.p;
    if (c) {
        uint32_t count = c->keyCount;
        uint8_t stride = c->keyStride;
        uint8_t* keys = c->keys;
        if (count) {
            firstKey = *(uint32_t*)keys;
            lastKey = *(uint32_t*)(keys + (count - 1) * stride);
        }
    }
}
}   // namespace f4m_141c6dcd0

// @f4 0x141c6dd80
// NiPSysColorModifier::Update   nipsyscolormodifier.cpp:42
namespace f4m_141c6dd90 {
class NiColorA
{
public:
	NiColorA() {}
	NiColorA(const NiColorA& a_rhs) : r(a_rhs.r), g(a_rhs.g), b(a_rhs.b), a(a_rhs.a) {}

	float r;
	float g;
	float b;
	float a;
};

class NiAnimationKey
{
public:
	enum KeyType
	{
		NOINTERP,
		LINKEY,
		BEZKEY,
		TCBKEY,
		EULERKEY,
		STEPKEY,
		NUMKEYTYPES
	};

	float m_fTime;  // 00
};

class NiColorKey : public NiAnimationKey
{
public:
	static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

	NiColorA m_Color;  // 04
};

struct NiParticleInfo
{
	NiPoint3       m_kVelocity;         // 00
	float          m_fAge;              // 0C
	float          m_fLifeSpan;         // 10
	float          m_fLastUpdate;       // 14
	unsigned short m_usGeneration;      // 18
	unsigned short m_usCode;            // 1A
	short          sSubTexFrame;        // 1C
	unsigned short sSubTexFrameCount;   // 1E
};

class NiObject : public NiRefObject
{
};

class NiColorData : public NiObject
{
public:
	unsigned int             m_uiNumKeys;  // 10
	NiColorKey*              m_pkKeys;     // 18
	NiAnimationKey::KeyType  m_eType;      // 20
	unsigned char            m_ucKeySize;  // 24
};

class NiBound
{
public:
	NiPoint3 m_kCenter;  // 00
	float    m_fRadius;  // 0C
};

class NiParticlesData : public NiObject
{
public:
	bool            m_bIsOldRotatingParticlesObject;  // 10
	unsigned short  m_usVertices;                     // 12
	unsigned short  m_usActive;                       // 14
	void*           unk18;                            // 18
	NiBound         m_kBound;                         // 20
	void*           m_pkRotations;                    // 30
	NiPoint3*       pPositions;                       // 38
	NiColorA*       pColors;                          // 40
	float*          m_pfRadii;                        // 48
	float*          m_pfSizes;                        // 50
	float*          m_pfRotationAngles;               // 58
	NiPoint3*       m_pkRotationAxes;                 // 60
	NiColorA*       m_pkSubTextureOffsets;            // 68
	unsigned char*  m_pucTextureIndices;              // 70
	unsigned int    m_uiSubTextureOffsetCount;        // 78
	float           fAspectRatio;                     // 7C
	float           fSpeedToAspectAspect2;            // 80
	float           fSpeedToAspectSpeed1;             // 84
	float           fSpeedToAspectSpeed2;             // 88
	unsigned short  usFlags;                          // 8C
};

class NiPSysData : public NiParticlesData
{
public:
	NiParticleInfo* m_pkParticleInfo;  // 90
};

class NiParticleSystem;

class NiPSysModifier : public NiObject
{
public:
	void*              m_kName;    // 10
	unsigned int       m_uiOrder;  // 18
	NiParticleSystem*  m_pkTarget; // 20
	bool               m_bActive;  // 28
};

class NiPSysColorModifier : public NiPSysModifier
{
public:
	virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apPositions, NiPoint3* apUnused, NiColorA* apColors);

	NiColorData* m_spColorData;  // 30
	float        m_fLoKeyTime;   // 38
	float        m_fHiKeyTime;   // 3C
};

template <class T>
inline T NiMax(T a, T b)
{
	return (a > b) ? a : b;
}

template <class T>
inline T NiMin(T a, T b)
{
	return (a < b) ? a : b;
}

// src: PC_PDB_2019 0x141c6dd90
bool NiPSysColorModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apPositions, NiPoint3* apUnused, NiColorA* apColors)
{
	NiParticleInfo* pkInfo = pkData->m_pkParticleInfo;
	if (apColors) {
		unsigned short usActive = pkData->m_usActive;
		unsigned int uiLastIdx = 0;
		NiColorData* pkColorData = m_spColorData;
		unsigned int uiNumKeys = pkColorData->m_uiNumKeys;
		NiAnimationKey::KeyType eType = pkColorData->m_eType;
		unsigned char ucSize = pkColorData->m_ucKeySize;
		NiColorKey* pkKeys = pkColorData->m_pkKeys;
		for (unsigned short i = 0; i < usActive; ++i) {
			float fLoc = pkInfo->m_fAge / pkInfo->m_fLifeSpan;
			fLoc = NiMax(fLoc, m_fLoKeyTime);
			if (fLoc >= m_fHiKeyTime) {
				fLoc = m_fHiKeyTime;
			}
			uiLastIdx = 0;
			NiColorA kColor = NiColorKey::GenInterp(fLoc, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
			apColors[i] = kColor;
			++pkInfo;
		}
	}
	return true;
}
}   // namespace f4m_141c6dd90

// @f4 0x142af3130
// `dynamic initializer for 'NiPSysColorModifier::ms_RTTI''   nipsyscolormodifier.cpp:20
namespace f4m_142af3140 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysColorModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysColorModifier type by name.  src: STRING "NiPSysColorModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysColorModifier_ms_RTTI, "NiPSysColorModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3140
