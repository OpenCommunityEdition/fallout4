#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include "NiPoint3.h"

// @f4 0x140a23e30
// HUDCrosshair::UpdateReticleState   hudcrosshair.cpp:158
namespace f4m_140a23e40 {
class BSFixedStringCS
{
public:
    BSFixedStringCS() throw();
    BSFixedStringCS(const BSFixedStringCS&) throw();
    BSFixedStringCS(const char*) throw();
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS&) throw();
    const char* QString() const throw();

    void* data;
};

inline void* operator new(size_t, void* p) throw() { return p; }

class BSGFxObject
{
public:
    void SetMemberString(const char*, const char*);

private:
    void* value;
};

class HUDCrosshair;

class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int) const;
    friend class HUDCrosshair;
};

class Actor
{
public:
    bool IsOnMount() const;
};

namespace nsFlashCrosshair
{
    const BSFixedStringCS& QCSNone();
    const BSFixedStringCS& QCSStandard();
    const BSFixedStringCS& QCSActivate();
    const BSFixedStringCS& QCSCommand();
    const BSFixedStringCS& QCSDot();
}

enum CrosshairMode
{
    kCrosshairModeNone = 0,
    kCrosshairModeDot1 = 1,
    kCrosshairModeDot2 = 2,
    kCrosshairModeDot3 = 3,
    kCrosshairMode4 = 4,
    kCrosshairMode5 = 5,
    kCrosshairMode6 = 6,
    kCrosshairModeCommand = 7,
    kCrosshairModeActivate = 8
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() {}
    bool has_value() const { return _active; }
    T& value() { return _value; }
    const T& value() const { return _value; }
    BSTOptional& operator=(const BSTOptional& a_rhs)
    {
        _active = false;
        if (a_rhs._active)
        {
            _value = a_rhs._value;
            _active = true;
        }
        return *this;
    }

private:
    union
    {
        T _value;
        unsigned char _buffer[sizeof(T)];
    };
    bool _active;
};

class PlayerCrosshairModeEvent
{
public:
    typedef CrosshairMode value_type;

    BSTOptional<CrosshairMode> optionalValue;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<typename T::value_type> optionalValue;
        bool eventReceived;
    };

    BSTEventValueData eventDataStruct;
    BSSpinLock dataLock;
};

class HUDCrosshair
{
    class FXCrosshairBase
    {
    public:
        void* vptr;
        BSGFxObject movie;
        unsigned char pad[0x4c0];
    };

private:
    void UpdateReticleState() throw();

    unsigned char pad000[0xf8];
    FXCrosshairBase CrosshairBase_mc;
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;
    unsigned char pad5e8[0x18];
public:
    BSFixedStringCS CurrentReticleState;
};

extern PlayerCamera* DAT_1458ceb28;
extern Actor* pPlayer;
extern BSFixedStringCS requestedStateStr_f;
extern unsigned int DAT_145a60ce8;
extern "C" void QCSrequestedState_2_destroy_requestedStateStr();
extern "C" int atexit(void (*)(void));

// src: PC_PDB_2019 0x140a23e40
void HUDCrosshair::UpdateReticleState() throw()
{
    BSFixedStringCS requestedState(CurrentReticleState);
    bool currentCrosshairMode = DAT_1458ceb28->QCameraEquals(0);

    BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData crosshairModeData;
    {
        BSAutoLock<BSSpinLock> autoLock(CrosshairModeEvent.dataLock);
        crosshairModeData = CrosshairModeEvent.eventDataStruct;
    }

    if (crosshairModeData.optionalValue.has_value())
    {
        bool hasState = true;
        switch (crosshairModeData.optionalValue.value())
        {
        case kCrosshairModeNone:
            hasState = false;
            break;
        case kCrosshairModeDot1:
        case kCrosshairModeDot2:
        case kCrosshairModeDot3:
            requestedState = nsFlashCrosshair::QCSDot();
            break;
        case kCrosshairMode4:
            if (!currentCrosshairMode && pPlayer->IsOnMount())
                requestedState = nsFlashCrosshair::QCSNone();
            else
                requestedState = nsFlashCrosshair::QCSStandard();
            break;
        case kCrosshairMode5:
            if (currentCrosshairMode)
                requestedState = nsFlashCrosshair::QCSNone();
            else
                requestedState = nsFlashCrosshair::QCSDot();
            break;
        case kCrosshairMode6:
            requestedState = nsFlashCrosshair::QCSNone();
            break;
        case kCrosshairModeCommand:
            requestedState = nsFlashCrosshair::QCSCommand();
            break;
        case kCrosshairModeActivate:
            requestedState = nsFlashCrosshair::QCSActivate();
            break;
        }
    }

    if (CurrentReticleState.data != requestedState.data)
    {
        CurrentReticleState = requestedState;
        const char* currentState = CurrentReticleState.QString();
        if ((DAT_145a60ce8 & 1) == 0)
        {
            DAT_145a60ce8 |= 1;
            new (&requestedStateStr_f) BSFixedStringCS("requestedState");
            atexit(&QCSrequestedState_2_destroy_requestedStateStr);
        }
        CrosshairBase_mc.movie.SetMemberString(requestedStateStr_f.QString(), currentState);
    }
}
}   // namespace f4m_140a23e40

// @f4 0x140a25cb0
// HUDCrosshair::FXCrosshairBase::`scalar deleting destructor'
namespace f4m_140a25cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDCrosshair_FXCrosshairBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCrosshair_FXCrosshairBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDCrosshair_FXCrosshairBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a25cc0

// @f4 0x140a25d10
// HUDCrosshair::FXCrosshairBase::FXCrosshairTicks::`scalar deleting destructor'
namespace f4m_140a25d20 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0xb0];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
	Member2c0 k2c0;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

Object* FXCrosshairBase_FXCrosshairTicks_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k2c0);
	BSGFxShaderFXTarget_dtor(&apThis->k210);
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140a25d20

// @f4 0x140a25fa0
// BSTValueEventSink<HUDRolloverIsCrime>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a25fb0 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a25fb0<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a25fb0 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a25fb0::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a25fb0

// @f4 0x142a79650
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a79660 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79660()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a79660
