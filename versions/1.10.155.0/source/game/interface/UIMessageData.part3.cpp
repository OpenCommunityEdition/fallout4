#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1412b96b0
// SendUIMessage::StartLoadingScreenFade   uimessagedata.cpp:82
namespace f4m_1412b96c0 {
struct Object2;
struct UIMessageQueue;

struct IFadeDoneCallback
{
    virtual void* Destroy(int);

    long refs;
};

extern char DAT_142d8d468[];
extern UIMessageQueue* DAT_1458d0ac8;

extern "C" Object2* MemoryManager_Allocate(void*, int, int, int);
void UIMessage_ctor(void*);
const BSFixedString& InterfaceStrings_QFaderMenu();

struct FaderData
{
    virtual void* Destroy(int);

    BSFixedString menuName;
    uint32_t messageType;
    IFadeDoneCallback* volatile callback;
    float elapsed;
    float minSeconds;
    float duration;
    volatile uint8_t type;
    volatile bool fadeIn;
    bool flag2e;
    bool flag2f;
    bool useMinSeconds;
    char flag31;

    __forceinline FaderData* Initialize()
    {
        UIMessage_ctor(this);
        auto t1 = (void**)this;
        (t1)[0] = (void*)&DAT_142d8d468;
        callback = 0;
        reinterpret_cast<uint64_t*>(&elapsed)[0] = 0;
        const_cast<float&>(duration) = 1.0f;
        reinterpret_cast<uint32_t*>(const_cast<uint8_t*>(&type))[0] = 0x10106;
        useMinSeconds = false;
        flag31 = true;
        return this;
    }
};

struct FaderOwner
{
    FaderData* data;

    explicit FaderOwner(FaderData* value) : data(value) {}

    ~FaderOwner()
    {
        if (data)
            data->Destroy(1);
    }
    FaderOwner(const FaderOwner& rhs_) { data = rhs_.data; }
};

extern "C" void UIMessageQueue_AddMessage(UIMessageQueue*, const BSFixedString&, int, FaderOwner&);

template<class T> inline T QLoad(const T& v) { return v; }

static inline void Help_1(FaderData*& data, bool fadeIn)
{
    data->fadeIn = fadeIn;
    (&data->flag2e)[0] = true;
}

void SendUIMessage_StartLoadingScreenFade(bool abFadeOut, float afFadeDuration,
    IFadeDoneCallback* apCallback, float afMinSeconds)
{
    Object2* __restrict memory;
    FaderData* data;
    memory = MemoryManager_Allocate(&MemoryManager::Instance(), 0x38, 0, 0);
    
    if (memory)
        data = (FaderData*)(reinterpret_cast<FaderData*>(memory)->Initialize());
    else
        data = reinterpret_cast<FaderData*>(memory);

    
    FaderOwner pdata(data);
    bool fadeIn = !abFadeOut;
    Help_1(data, fadeIn);
    (&data->flag2f)[0] = true;
    data->duration = afFadeDuration;
    (&data->type)[0] = 0xc;

    if (apCallback)
    {
        
        
        _InterlockedIncrement(&apCallback->refs);
        
        
        IFadeDoneCallback* previous;
        previous = data->callback;
        if (apCallback != previous)
        {
            _InterlockedIncrement(&apCallback->refs);
            (&data->callback)[0] = apCallback;
            if (previous)
            {
                if ((_InterlockedDecrement(&previous->refs)) == 0)
                    previous->Destroy(1);
            }
        }

        if ((_InterlockedDecrement(&apCallback->refs)) == 0)
            apCallback->Destroy(1);
    }

    if (afMinSeconds != 0.0f)
    {
        (&data->minSeconds)[0] = afMinSeconds;
        (&data->useMinSeconds)[0] = true;
    }

    UIMessageQueue* __restrict queue = DAT_1458d0ac8;
    const BSFixedString& menu = InterfaceStrings_QFaderMenu();
    UIMessageQueue_AddMessage(queue, menu, 1, pdata);
}
}   // namespace f4m_1412b96c0
