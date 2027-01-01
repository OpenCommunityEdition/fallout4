#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141af5200
// BSNullImplGameSound::BSNullImplGameSound   bsnullimplgamesound.cpp:19
namespace f4m_141af5210 {
// BSGameSound::BSGameSound()
void BSGameSound_ctor(void* sound);

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& src) : x(src.x), y(src.y), z(src.z) {}

    float x;
    float y;
    float z;
};

// Origin point the null sound reports as its position.
extern const NiPoint3 NiPoint3_ZERO;

// The real constructor (called below) installs BSGameSound's own vtable.
class __declspec(novtable) BSGameSound
{
public:
    BSGameSound() { BSGameSound_ctor(this); }
    virtual ~BSGameSound();

    uint8_t unk08[0xC8 - 0x08];
};

// src: RTTI (BSNullImplGameSound vtable)
class BSNullImplGameSound : public BSGameSound
{
public:
    BSNullImplGameSound();
    virtual ~BSNullImplGameSound();

    NiPoint3 position;  // C8
};

BSNullImplGameSound::BSNullImplGameSound() :
    position(NiPoint3_ZERO)
{
}
}   // namespace f4m_141af5210

// @f4 0x141af5260
// BSNullImplGameSound::SyncOpen   bsnullimplgamesound.cpp:74
namespace f4m_141af5270 {
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_SyncOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}
}   // namespace f4m_141af5270

// @f4 0x141af5270
// BSNullImplGameSound::StartAsyncOpen   bsnullimplgamesound.cpp:75
namespace f4m_141af5280 {
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_StartAsyncOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}
}   // namespace f4m_141af5280

// @f4 0x141af5280
// BSNullImplGameSound::TestAsyncOpenReady   bsnullimplgamesound.cpp:76
namespace f4m_141af5290 {
class BSNullImplGameSound;

bool BSNullImplGameSound_TestAsyncOpenReady(const BSNullImplGameSound*)
{
    return true;
}
}   // namespace f4m_141af5290

// @f4 0x141af5290
// BSNullImplGameSound::FinishAsyncOpen   bsnullimplgamesound.cpp:77
namespace f4m_141af52a0 {
class BSNullImplGameSound;

bool BSNullImplGameSound_FinishAsyncOpen(const BSNullImplGameSound*)
{
    return true;
}
}   // namespace f4m_141af52a0

// @f4 0x141af52a0
// BSNullImplGameSound::HandleExternalOpen   bsnullimplgamesound.cpp:78
namespace f4m_141af52b0 {
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_HandleExternalOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}
}   // namespace f4m_141af52b0

// @f4 0x141af52b0
// BSNullImplGameSound::Prepare   bsnullimplgamesound.cpp:23
namespace f4m_141af52c0 {
struct Record_141af52c0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90;
    unsigned int flags;
};

// src: reasoned - sets flag bit four and reports success.
bool SetFourthFlagAndSucceed(Record_141af52c0* record)
{
    record->flags |= 0x10;
    return true;
}
}   // namespace f4m_141af52c0

// @f4 0x141af52c0
// BSNullImplGameSound::UpdateEmitterPosition   bsnullimplgamesound.cpp:80
namespace f4m_141af52d0 {
class BSNullImplGameSound;

void BSNullImplGameSound_UpdateEmitterPosition(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af52d0

// @f4 0x141af52d0
// BSNullImplGameSound::Update   bsnullimplgamesound.cpp:62
namespace f4m_141af52e0 {
uint64_t BSGameSound_Update();

uint8_t BSNullImplGameSound_Update(uint64_t arg1)
{
    BSGameSound_Update();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x94);
    if (!((value2 & (1u << 11)) != 0)) {
        if (!((value2 & (1u << 13)) != 0)) {
            if (!((value2 & (1u << 12)) != 0)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x98) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x98) & 0xffffff7fu);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_141af52e0

// @f4 0x141af5320
// BSNullImplGameSound::Seek   bsnullimplgamesound.cpp:86
namespace f4m_141af5330 {
class BSNullImplGameSound;

void BSNullImplGameSound_Seek(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5330

// @f4 0x141af5330
// BSNullImplGameSound::WaitForSyncedSeek   bsnullimplgamesound.cpp:87
namespace f4m_141af5340 {
class BSNullImplGameSound;

void BSNullImplGameSound_WaitForSyncedSeek(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5340

// @f4 0x141af5340
// BSNullImplGameSound::SeekForClone   bsnullimplgamesound.cpp:88
namespace f4m_141af5350 {
class BSNullImplGameSound;

void BSNullImplGameSound_SeekForClone(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5350

// @f4 0x141af5350
// BSNullImplGameSound::IsSeeking   bsnullimplgamesound.cpp:89
namespace f4m_141af5360 {
class BSNullImplGameSound;

bool BSNullImplGameSound_IsSeeking(const BSNullImplGameSound*)
{
    return false;
}
}   // namespace f4m_141af5360

// @f4 0x141af5360
// BSNullImplGameSound::GetCurrentPlaybackPosition   bsnullimplgamesound.cpp:91
namespace f4m_141af5370 {
class BSNullImplGameSound;

int BSNullImplGameSound_GetCurrentPlaybackPosition(const BSNullImplGameSound*)
{
    return 0;
}
}   // namespace f4m_141af5370

// @f4 0x141af5370
// BSNullImplGameSound::PlayImpl   bsnullimplgamesound.cpp:30
namespace f4m_141af5380 {
struct Cls_141af5380 {
    uint8_t unk00[0x98];
    uint32_t flags;
};

extern "C" void BSNullImplGameSound_PlayImpl(Cls_141af5380* self)
{
    uint32_t v = self->flags;
    v = v | 0x80U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v = v & ~0x200U;
    self->flags = v;
}
}   // namespace f4m_141af5380

// @f4 0x141af5390
// BSNullImplGameSound::PauseImpl   bsnullimplgamesound.cpp:37
namespace f4m_141af53a0 {
struct StateBits_141af53a0
{
    char reserved[0x98];
    unsigned int bits0to6 : 7;
    unsigned int bit7 : 1;
    unsigned int bit8 : 1;
    unsigned int bit9 : 1;
};

// src: reasoned name (bit 7 = 0, bit 9 = 1 in the flags dword at +0x98)
void ClearFlag7SetFlag9_141af53a0(StateBits_141af53a0* state)
{
    state->bit9 = 1;
    state->bit7 = 0;
}
}   // namespace f4m_141af53a0

// @f4 0x141af53b0
// BSNullImplGameSound::StopImpl   bsnullimplgamesound.cpp:44
namespace f4m_141af53c0 {
// An object whose 32-bit flag word sits at +0x98 (the fields before it are not known here).
struct FlagHolder_141af53c0
{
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
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	unsigned int m_flags;  // 98

	void BSNullImplGameSound_StopImpl();
};

// Clears flag bits 7 and 9.
void FlagHolder_141af53c0::BSNullImplGameSound_StopImpl()
{
	m_flags &= ~0x280u;
}
}   // namespace f4m_141af53c0

// @f4 0x141af53d0
// BSNullImplGameSound::StartSyncedPlaybackImpl   bsnullimplgamesound.cpp:50
namespace f4m_141af53e0 {
struct Object;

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
};


void BSNullImplGameSound_StartSyncedPlaybackImpl(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace f4m_141af53e0

// @f4 0x141af53e0
// BSNullImplGameSound::StopSyncedPlaybackImpl   bsnullimplgamesound.cpp:55
namespace f4m_141af53f0 {
class Voice_141af53f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20(bool flag);
};

// src: reasoned; vtable slot 20 with true. Name unknown.
void BSNullImplGameSound_StopSyncedPlaybackImpl(Voice_141af53f0* voice)
{
    voice->Slot20(true);
}
}   // namespace f4m_141af53f0

// @f4 0x141af5400
// BSNullImplGameSound::SetVolumeImpl   bsnullimplgamesound.cpp:79
namespace f4m_141af5410 {
class BSNullImplGameSound;

void BSNullImplGameSound_SetVolumeImpl(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5410

// @f4 0x141af5410
// BSNullImplGameSound::RecalcAttenuationCurveImpl   bsnullimplgamesound.cpp:83
namespace f4m_141af5420 {
class BSNullImplGameSound;

void BSNullImplGameSound_RecalcAttenuationCurveImpl(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5420

// @f4 0x141af5420
// BSNullImplGameSound::DoApplyEffectChain   bsnullimplgamesound.cpp:84
namespace f4m_141af5430 {
class BSNullImplGameSound;

void BSNullImplGameSound_DoApplyEffectChain(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5430

// @f4 0x141af5430
// BSNullImplGameSound::DoApplyReverbIndex   bsnullimplgamesound.cpp:85
namespace f4m_141af5440 {
class BSNullImplGameSound;

void BSNullImplGameSound_DoApplyReverbIndex(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5440

// @f4 0x141af5440
// BSNullImplGameSound::SetEmitterPositionImpl   bsnullimplgamesound.cpp:81
namespace f4m_141af5450 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToC8And4ToCCAnd8ToD0(uint32_t* dest, const uint32_t* src) {
    dest[50] = src[0];
    dest[51] = src[1];
    dest[52] = src[2];
}
}   // namespace f4m_141af5450

// @f4 0x141af5470
// BSNullImplGameSound::GetEmitterPositionImpl   bsnullimplgamesound.cpp:82
namespace f4m_141af5480 {
// src: REASONED copies the observed fields in order.
void CopyDwordC8To0AndCCTo4AndD0To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[50];
    dest[1] = src[51];
    dest[2] = src[52];
}
}   // namespace f4m_141af5480

// @f4 0x141af5490
// BSNullImplGameSound::~BSNullImplGameSound
namespace f4m_141af54a0 {
void BSGameSound_dtor();

void BSNullImplGameSound_dtor(void)
{
    BSGameSound_dtor();
    return;
}
}   // namespace f4m_141af54a0

// @f4 0x141af54a0
// BSNullImplGameSound::`scalar deleting destructor'
namespace f4m_141af54b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSGameSound_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNullImplGameSound_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSGameSound_dtor(apArg1, apArg2);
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
}   // namespace f4m_141af54b0
