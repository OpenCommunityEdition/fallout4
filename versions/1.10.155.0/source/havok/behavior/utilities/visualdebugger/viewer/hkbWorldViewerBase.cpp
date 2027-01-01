#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"
#include "havok/source/common/base/container/array/hkarray.h"

extern hkClass hkbCharacterControlCommandClass;

void hkbWorldViewerBase::worldAddedCallback(hkbWorld *apHkbWorld) {
    apHkbWorld->addListener(this);
    const hkArray<hkbCharacter *, hkContainerHeapAllocator> &kCharacters = apHkbWorld->getCharacters();
    for (int i = 0; i < kCharacters.getSize(); ++i)
        characterAddedToContextCallback(kCharacters[i]);
}

void hkbWorldViewerBase::worldRemovedCallback(hkbWorld *apHkbWorld) {
    apHkbWorld->removeListener(this);
    const hkArray<hkbCharacter *, hkContainerHeapAllocator> &kCharacters = apHkbWorld->getCharacters();
    for (int i = 0; i < kCharacters.getSize(); ++i)
        characterRemovedFromContextCallback(kCharacters[i]);
}

void hkbWorldViewerBase::characterAddedToContextCallback(hkbCharacter *apHkbCharacter) {
    if (isVisible(apHkbCharacter))
        showCharacter(apHkbCharacter);
}

void hkbWorldViewerBase::characterRemovedFromContextCallback(hkbCharacter *apHkbCharacter) {
    if (isVisible(apHkbCharacter))
        hideCharacter(apHkbCharacter);
}

void hkbWorldViewerBase::receiveObjectCallback(hkReferencedObject *apReferencedObject, const hkClass *apClass) {
    if (hkbCharacterControlCommandClass.equals(apClass))
        handleCharacterControlCommand(*static_cast<hkbCharacterControlCommand *>(apReferencedObject));
}
