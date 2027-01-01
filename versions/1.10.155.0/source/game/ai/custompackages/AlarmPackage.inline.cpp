// The inline functions and templates of headers that the original's compiler wrote out for AlarmPackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Crime;
class __declspec(dllexport) BGSCrimeGoldEvent;

#include "game/ai/custompackages/alarmpackage.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSCrimeGoldEvent>(BGSCrimeGoldEvent const &);
