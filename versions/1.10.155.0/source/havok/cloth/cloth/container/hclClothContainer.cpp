#include "havok/cloth/cloth/container/hclclothcontainer.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclClothContainer::hclClothContainer() {
}



hclClothContainer::hclClothContainer(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                                     m_collidables(aFinishLoadedObjectFlag), m_clothDatas(aFinishLoadedObjectFlag) {}
