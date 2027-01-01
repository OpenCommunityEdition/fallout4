#pragma once
#include "bscore/bstarray.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/distantterrain/bgsterrainnode.h"
#include "shared/sharedenums.h"

class BGSDistantObjectBlock;
class BGSQueuedTerrainUpdate;
class BGSTerrainChunk;
class BGSTerrainNode;
class BSTArrayHeapAllocator;
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBtrDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate() {}
    virtual bool QReady() = 0;
    virtual void Perform() = 0;
    virtual bool CheckValid() = 0;
    virtual void Cancel() = 0;
    virtual BGSTerrainUpdateType::Type QUpdateType() = 0;
    BGSQueuedTerrainUpdate() : bCancelled(false) {}
    BGSTerrainNode *QNode() { return pNode; }
    BGSTerrainNode::CONTENT_TYPE QContentType() { return eContentType; }
protected:
    void SetNode(BGSTerrainNode *apNode) { pNode = apNode; }
    void SetCancelled() { bCancelled = true; }
    void SetContentType(const BGSTerrainNode::CONTENT_TYPE aeType) { eContentType = aeType; }
    bool QCancelled() { return bCancelled; }
private:
    BGSTerrainNode * pNode;  // 0x8
    BGSTerrainNode::CONTENT_TYPE eContentType;  // 0x10
    bool bCancelled;  // 0x14
};

class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedTerrainUpgrade(BGSTerrainNode * apNode);
    virtual bool QReady();
    virtual void Perform();
    virtual bool CheckValid();
    virtual void Cancel();
    virtual BGSTerrainUpdateType::Type QUpdateType() { return BGSTerrainUpdateType::LAND_UPGRADE; }
private:
    bool CheckPreconditions();
    BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > NewChunks[4];  // 0x18
};

class BGSQueuedTerrainDowngrade : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedTerrainDowngrade(BGSTerrainNode * apNode);
    virtual bool QReady();
    virtual void Perform();
    virtual bool CheckValid() { return QNode()->QState(BGSTerrainNode::LAND_SPLIT) && !QCancelled(); }
    virtual void Cancel();
    virtual BGSTerrainUpdateType::Type QUpdateType() { return BGSTerrainUpdateType::LAND_DOWNGRADE; }
private:
    bool CheckPreconditions();
    BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > NewChunk;  // 0x18
};

class BGSQueuedTerrainInitialLoad : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedTerrainInitialLoad(BGSTerrainNode * apNode);
    virtual bool QReady();
    virtual void Perform();
    void SetChunk(BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &arNewChunk) {
        NewChunk = arNewChunk;
    }
    virtual bool CheckValid();
    virtual void Cancel() { NewChunk = 0; }
    virtual BGSTerrainUpdateType::Type QUpdateType() { return BGSTerrainUpdateType::LAND_INITIAL_LOAD; }
private:
    bool CheckPreconditions();
    BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > NewChunk;  // 0x18
};

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedObjectUpgrade(BGSTerrainNode * apNode);
    virtual bool QReady();
    virtual void Perform();
    virtual bool CheckValid();
    virtual void Cancel();
    virtual BGSTerrainUpdateType::Type QUpdateType() { return BGSTerrainUpdateType::OBJECT_UPGRADE; }
private:
    bool CheckPreconditions();
    BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > NewBlocks[4];  // 0x18
    bool bBlockExists[4];  // 0x38
};

class BGSQueuedObjectDowngrade : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedObjectDowngrade(BGSTerrainNode * apNode);
    virtual bool QReady();
    virtual void Perform();
    virtual bool CheckValid() { return QNode()->QState(BGSTerrainNode::OBJECTS_SPLIT) && !QCancelled(); }
    virtual void Cancel();
    virtual BGSTerrainUpdateType::Type QUpdateType() { return BGSTerrainUpdateType::OBJECT_DOWNGRADE; }
private:
    bool CheckPreconditions();
    BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > NewBlock;  // 0x18
};

class BGSQueuedObjectInitialLoad : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedObjectInitialLoad(BGSTerrainNode * apNode);
    virtual bool QReady();
    virtual void Perform();
    void SetBlock(BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &arNewBlock) {
        NewBlock = arNewBlock;
    }
    virtual bool CheckValid();
    virtual void Cancel() { NewBlock = 0; }
    virtual BGSTerrainUpdateType::Type QUpdateType() { return BGSTerrainUpdateType::OBJECT_INITIAL_LOAD; }
private:
    bool CheckPreconditions();
    BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > NewBlock;  // 0x18
};

class BGSTerrainUpdateManager {
public:
    bool RequestExistence(BGSTerrainNode * apNode, const BGSTerrainNode::CONTENT_TYPE & aeContentType);
    void ProcessUpdates();
    void CancelAllUpdates();
    bool QPendingLoads() const { return PendingUpdates.QSize() > 0; }
private:
    bool RequestTerrainExistence(BGSTerrainNode * apNode);
    bool RequestObjectExistence(BGSTerrainNode * apNode);
    bool CheckForRedundantUpdates(BGSTerrainNode * apNode, const BGSTerrainNode::CONTENT_TYPE & eContentType);
    BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator> PendingUpdates;  // 0x0
};
