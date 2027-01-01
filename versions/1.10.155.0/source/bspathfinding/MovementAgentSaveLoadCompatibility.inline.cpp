// The inline functions and templates of headers that the original's compiler wrote out for MovementAgentSaveLoadCompatibility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentsaveloadcompatibility.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template bool BSPathingStreamRead::ReadEnum<MovementHandlerAgentLargeDeltaLoadScrapper::LARGE_DELTA_STATE>(MovementHandlerAgentLargeDeltaLoadScrapper::LARGE_DELTA_STATE &);
template bool BSPathingStreamRead::ReadEnum<MovementHandlerAgentTranslationControllerLoadScrapper::TRANSLATION_CONTROL_TYPE>(MovementHandlerAgentTranslationControllerLoadScrapper::TRANSLATION_CONTROL_TYPE &);
template AutoRegisterCreator<MovementHandlerAgentAngleControllerLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<MovementHandlerAgentLargeDeltaLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<MovementHandlerAgentTranslationControllerLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentTranslationControllerLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentAngleControllerLoadScrapper>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentLargeDeltaLoadScrapper>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentTranslationControllerLoadScrapper>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent>::BSTDerivedCreator();
template BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent>::BSTDerivedCreator();
template BSTDerivedCreator<MovementHandlerAgentTranslationControllerLoadScrapper, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentAngleControllerLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<MovementHandlerAgentLargeDeltaLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<MovementHandlerAgentTranslationControllerLoadScrapper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentTranslationControllerLoadScrapper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentAngleControllerLoadScrapper>::~AutoRegisterMovementAgentCreator();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentLargeDeltaLoadScrapper>::~AutoRegisterMovementAgentCreator();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentTranslationControllerLoadScrapper>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent>::~BSTDerivedCreator();
template BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent>::~BSTDerivedCreator();
template BSTDerivedCreator<MovementHandlerAgentTranslationControllerLoadScrapper, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTDerivedCreator<MovementHandlerAgentTranslationControllerLoadScrapper, MovementAgent>::Destroy(MovementAgent const *) const;
