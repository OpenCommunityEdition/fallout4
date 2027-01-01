// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentPlayerControls.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CurrentMovementData;
namespace MovementLargeDelta { struct __declspec(dllexport) CurrentState; }
struct __declspec(dllexport) DesiredMovementData;
namespace MovementLargeDelta { struct __declspec(dllexport) DesiredState; }
class __declspec(dllexport) IMovementQueryDesiredDeltas;
struct __declspec(dllexport) IPipelineStageInterface;
namespace MovementLargeDelta { struct __declspec(dllexport) IdleSelectionData; }
namespace Movement { struct __declspec(dllexport) MaxSpeeds; }
struct __declspec(dllexport) MovementData;
class __declspec(dllexport) MovementVector;
class __declspec(dllexport) NiPoint3A;
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) IMovementMessageInterface;
struct __declspec(dllexport) IMovementPlayerControls;
struct __declspec(dllexport) IMovementPlayerControlsFilter;
class __declspec(dllexport) IMovementSelectIdle;
struct __declspec(dllexport) IMovementSetPlayerControls;
struct __declspec(dllexport) IMovementHandlerAgent;
struct __declspec(dllexport) IMovementTweenerAgent;

#include "bscore/bscoremath.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementmessageinterface.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementlargedelta.h"
#include "bspathfinding/movementtypes.h"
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
template AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::Destroy(MovementAgent const *) const;
template struct Emit<bool (*)(BSPathingStreamRead &, bool &), &BSPathingStream::Trait<bool>::Read>;
