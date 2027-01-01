#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

extern DEFAULT_OBJECT_DATA pDefaultObjectData[394];

const DEFAULT_OBJECT_DATA &BGSDefaultObjectManager::GetDefaultObjectData(unsigned int auiObject) {
    return pDefaultObjectData[auiObject];
}
