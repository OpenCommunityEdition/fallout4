#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "Setting.h"

// @f4 0x140a26e50
// HUDDirectionalHitIndicatorDataModel::~HUDDirectionalHitIndicatorDataModel   huddirectionalhitindicatordatamodel.cpp:39
namespace f4m_140a26e60 {
// src: PC_PDB_2019 0x140a26e60
// HUDDirectionalHitIndicatorDataModel::~HUDDirectionalHitIndicatorDataModel()
// (Game/Interface/HUD/HUDDirectionalHitIndicatorDataModel.cpp): stops listening for HUD mode changes and hit events,
// then frees the valid HUD modes, the queued hit sources and the indicator event source.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data) {
            unsigned int count = size;
            T* items = (T*)data;
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTEventSink<T>, reduced)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

// src: PC_PDB_2019 (BSTGlobalEvent, reduced)
class BSTGlobalEvent
{
public:
    template <class T>
    class EventSource
    {
    public:
        char unk00[0x10];
        BSTEventSource<T> Source;   // 10
    };
};

struct HUDModeEvent;
class TESHitEvent;
class DirectionalHitIndicatorResultEvent;

extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;   // BSTGlobalEvent::EventSource<HUDModeEvent>::pinstanceS

// src: PC_PDB_2019 (TESObjectREFR_Events::UnregisterForHit)
void TESObjectREFR_Events_UnregisterForHit(BSTEventSink<TESHitEvent>* apSink);

// src: PC_PDB_2019 (BSTValueEventSource<T>, reduced: 0x30 bytes, out-of-line virtual destructor)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    char unk08[0x30 - 0x08];
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class Actor;

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    unsigned int uiHandle;
};

// src: PC_PDB_2019 (HUDModes)
class HUDModes : public BSTArray<BSFixedString>
{
};

// src: PC_PDB_2019 (HUDDirectionalHitIndicatorDataModel)
class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent>
{
public:
    virtual ~HUDDirectionalHitIndicatorDataModel();

    BSTValueEventSource<DirectionalHitIndicatorResultEvent> CurrentDirectionalHitIndicators;   // 10
    BSTArray<BSTTuple<unsigned __int64, ActorHandle> > QueuedHitSourcesA;                     // 40
    HUDModes ValidHUDModes;                                                                    // 58
};

HUDDirectionalHitIndicatorDataModel::~HUDDirectionalHitIndicatorDataModel()
{
    if (DAT_145a60e70)
        DAT_145a60e70->Source.UnregisterSink(this);
    TESObjectREFR_Events_UnregisterForHit(this);
}
}   // namespace f4m_140a26e60
