#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bsresource/bsresourceentrydb.h"

class BSSystemMonitor;
class BSSystemMonitorMessageModelInfoSendPacket;
class NiNode;
template <class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace `anonymous-namespace' {

struct Timer {
    Timer();
    BSPrecisionTimer PrecisionTimer;  // 0x0
    float fDuration;  // 0x10
    float fDurationPrev;  // 0x14
};

struct SendModelInfoFunctor {
private:
    SendModelInfoFunctor(const `anonymous-namespace'::SendModelInfoFunctor &);
public:
    SendModelInfoFunctor(BSSystemMonitor &, BSSystemMonitorMessageModelInfoSendPacket &);
    ~SendModelInfoFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &);
private:
    const `anonymous-namespace'::SendModelInfoFunctor & operator=(const `anonymous-namespace'::SendModelInfoFunctor &);
    BSSystemMonitor & Monitor;  // 0x0
    BSSystemMonitorMessageModelInfoSendPacket & PacketMessage;  // 0x8
};

}  // namespace `anonymous-namespace'
