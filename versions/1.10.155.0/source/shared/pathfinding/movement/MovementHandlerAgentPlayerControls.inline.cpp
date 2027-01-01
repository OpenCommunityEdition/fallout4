// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentPlayerControls.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Movement { struct __declspec(dllexport) MaxSpeeds; }
namespace MovementLargeDelta { struct __declspec(dllexport) CurrentState; }
namespace MovementLargeDelta { struct __declspec(dllexport) DesiredState; }
namespace MovementLargeDelta { struct __declspec(dllexport) IdleSelectionData; }
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) IMovementMessageInterface;
struct __declspec(dllexport) IMovementPlayerControls;
struct __declspec(dllexport) IMovementPlayerControlsFilter;
class __declspec(dllexport) IMovementQueryDesiredDeltas;
class __declspec(dllexport) IMovementSelectIdle;
struct __declspec(dllexport) IMovementSetPlayerControls;

#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/imovementmessageinterface.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementlargedelta.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/movement/imovementplayercontrols.h"
#include "shared/pathfinding/movement/movementhandleragentplayercontrols.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template IMovementPlayerControls * IMovementControllerRegisterInterface::GetInterface<IMovementPlayerControls>();
template IMovementPlayerControlsFilter * IMovementControllerRegisterInterface::GetInterface<IMovementPlayerControlsFilter>();
template IMovementMessageInterface * IMovementControllerRegisterInterface::GetInterface<IMovementMessageInterface>();
template IMovementSelectIdle * IMovementControllerRegisterInterface::GetInterface<IMovementSelectIdle>();
template bool BSPathingStreamRead::Read<bool>(bool &);
template bool BSPathingStreamRead::ReadEnum<IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT>(IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT &);
template bool BSPathingStreamWrite::WriteEnum<IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT>(IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT);
template AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::Destroy(MovementAgent const *) const;
template struct Emit<bool (*)(BSPathingStreamRead &, bool &), &BSPathingStream::Trait<bool>::Read>;
