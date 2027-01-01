#include "shared/distantterrain/bgsterrainnode.h"
#include "shared/distantterrain/bgsterrainupdatemanager.h"

namespace BGSBtoDB { BSResource::ErrorCode Request(BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &arResult, BGSTerrainNode *apNode, int aiLevel, short asCellX, short asCellY); }

bool BGSTerrainUpdateManager::RequestExistence(BGSTerrainNode *apNode, const BGSTerrainNode::CONTENT_TYPE &aeContentType) {
    if (aeContentType == BGSTerrainNode::LAND)
        return RequestTerrainExistence(apNode);
    if (aeContentType == BGSTerrainNode::OBJECTS)
        return RequestObjectExistence(apNode);
    return false;
}

BGSQueuedObjectDowngrade::BGSQueuedObjectDowngrade(BGSTerrainNode *apNode) {
    SetContentType(BGSTerrainNode::OBJECTS);
    SetNode(apNode);
    BGSBtoDB::Request(NewBlock, apNode, apNode->GetLevel(), apNode->GetX(), apNode->GetY());
}
