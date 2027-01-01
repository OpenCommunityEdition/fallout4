#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

AnimationFileManagerSingleton::~AnimationFileManagerSingleton() {}

RequestIdleFunctor::RequestIdleFunctor(const BSFixedString &arEventName, const BSFixedString &arAnimFilePath,
                                       const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &aspManager) :
                                       EventName(arEventName), AnimFilePath(arAnimFilePath), spManager(aspManager), bSuccess(false) {}
