// The inline functions and templates of headers that the original's compiler wrote out for GameMovementAgentSaveLoadCompatibility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/gamemovementagentsaveloadcompatibility.local.h"

template AutoRegisterCreator<MovementPlannerAgentHorseControlsLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<MovementPlannerAgentKeepOffsetLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentHorseControlsLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPlannerAgentHorseControlsLoadScrapper>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template AutoRegisterMovementAgentCreator<MovementPlannerAgentKeepOffsetLoadScrapper>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementPlannerAgentHorseControlsLoadScrapper, MovementAgent>::BSTDerivedCreator();
template BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementPlannerAgentHorseControlsLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<MovementPlannerAgentKeepOffsetLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentHorseControlsLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementPlannerAgentHorseControlsLoadScrapper>::~AutoRegisterMovementAgentCreator();
template AutoRegisterMovementAgentCreator<MovementPlannerAgentKeepOffsetLoadScrapper>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementPlannerAgentHorseControlsLoadScrapper, MovementAgent>::~BSTDerivedCreator();
template BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementPlannerAgentHorseControlsLoadScrapper, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent>::Destroy(MovementAgent const *) const;
