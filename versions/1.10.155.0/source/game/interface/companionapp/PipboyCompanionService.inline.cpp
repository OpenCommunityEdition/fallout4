// The inline functions and templates of headers that the original's compiler wrote out for PipboyCompanionService.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Json { class __declspec(dllexport) FastWriter; }
class __declspec(dllexport) BSByteBuffer;
class __declspec(dllexport) PipboyDataManager;
class __declspec(dllexport) PipboyValue;
class __declspec(dllexport) PipboyCommandResult;

#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscompanion/bsbytebuffer.h"
#include "bscompanion/bscompanionconnection.h"
#include "bscompanion/bscompanionservice.h"
#include "bscore/bscoremath.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/tesforms/character/bgsbasealias.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign<std::_String_iterator<std::_String_val<std::_Simple_types<char>>>>(std::_String_iterator<std::_String_val<std::_Simple_types<char>>>, std::_String_iterator<std::_String_val<std::_Simple_types<char>>>);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> && std::forward<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &);
template BSCompanionService<PipboyCompanionService>::BSCompanionService();
template BSTEventSink<OnCompanionDisconnected::Event>::BSTEventSink();
template BSTSingletonSDM<PipboyCompanionService, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService, BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>::BSTSingletonSDMOpStaticBuffer();
template BSCompanionService<PipboyCompanionService>::~BSCompanionService();
template BSTEventSink<LocalMapPostRendered::Event>::~BSTEventSink();
template BSTEventSink<LocalMapRendered::Event>::~BSTEventSink();
template BSTEventSink<OnCompanionDisconnected::Event>::~BSTEventSink();
template BSTSingletonSDM<PipboyCompanionService, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService, BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>::~BSTSingletonSDMOpStaticBuffer();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::operator=(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &&);
template bool std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::operator==(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template __int64 std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::operator-(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template __int64 std::_String_iterator<std::_String_val<std::_Simple_types<char>>>::operator-(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template struct Emit<int (*)(volatile int *, int, int), &BSAtomicCompareExchange>;
template void BSCompanionService<PipboyCompanionService>::CloseConnections();
template PipboyCompanionService * BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>::Create();
template void BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>::Destroy(PipboyCompanionService *);
template void BSCompanionService<PipboyCompanionService>::InitSDM();
template void BSTSingletonSDM<PipboyCompanionService, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService, BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>::InitSDM();
template void BSCompanionService<PipboyCompanionService>::Initialize();
template bool BSCompanionService<PipboyCompanionService>::IsConnected() const;
template void BSCompanionService<PipboyCompanionService>::KillSDM();
template void BSTSingletonSDM<PipboyCompanionService, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService, BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>::KillSDM();
template void BSCompanionService<PipboyCompanionService>::OnClientStarted();
template void BSCompanionService<PipboyCompanionService>::OnConnected();
template void BSCompanionService<PipboyCompanionService>::OnDisconnected();
template bool BSCompanionService<PipboyCompanionService>::ProcessConnection(BSCompanionConnection *);
template BSEventNotifyControl BSCompanionService<PipboyCompanionService>::ProcessEvent(OnCompanionDisconnected::Event const &, BSTEventSource<OnCompanionDisconnected::Event> *);
template void * BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService, BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>::QInitialized();
template PipboyCompanionService & BSTSingletonSDM<PipboyCompanionService, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template PipboyCompanionService & BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService, BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>::QInstance();
template PipboyCompanionService *& BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService, BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>::QInstancePtr();
template unsigned int BSCompanionService<PipboyCompanionService>::ServiceThreadFunc(void *);
template void BSCompanionService<PipboyCompanionService>::Shutdown();
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Assign_rv(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &&);
template void std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::_Compat(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Pdif(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>, std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>);
template std::_String_iterator<std::_String_val<std::_Simple_types<char>>> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::end();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::replace(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>, std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>, std::_String_iterator<std::_String_val<std::_Simple_types<char>>>, std::_String_iterator<std::_String_val<std::_Simple_types<char>>>);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::replace(unsigned __int64, unsigned __int64, std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, unsigned __int64, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::replace(unsigned __int64, unsigned __int64, char const *, unsigned __int64);
