#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/bseventflags.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bssystemfilestreamer.local.h"

namespace BSSystemFileStreamer {

Entry::~Entry() {}

}  // namespace BSSystemFileStreamer

namespace BSSystemFileStreamer { namespace ControlRequestTree {

void Node::SetBlack(bool abBlack) {
    if (abBlack)
        ParentAndBlack |= 1;
    else
        ParentAndBlack &= ~0x1;
}

void Node::SetRed(bool abRed) {
    if (abRed)
        ParentAndBlack &= ~0x1;
    else
        ParentAndBlack |= 1;
}

ControlRequest *Node::QParent() const {
    return reinterpret_cast<ControlRequest *>(ParentAndBlack & ~0x1);
}

ControlRequest *Node::QLeftChild() const {
    return pLeft;
}

ControlRequest *Node::QRightChild() const {
    return pRight;
}

void Node::SetLeftChild(ControlRequest *apChild) {
    pLeft = apChild;
}

void Node::SetRightChild(ControlRequest *apChild) {
    pRight = apChild;
}

ControlRequest **Node::QRootPtr() const {
    return ppRoot;
}

void Node::SetRootPtr(ControlRequest **appRoot) {
    ppRoot = appRoot;
}

const Node &PrioAccessNode::QNode(const ControlRequest *apReq) {
    return *reinterpret_cast<const Node *>(apReq);
}

Node &PrioAccessNode::QNode(ControlRequest *apReq) {
    return *reinterpret_cast<Node *>(apReq);
}

FileKey::FileKey(unsigned int aFileID, unsigned __int64 aOffset) : Offset(aOffset), FileID(aFileID) {}

const FileKey &FileKey::operator=(const FileKey &aRhs) {
    Offset = aRhs.Offset;
    FileID = aRhs.FileID;
    return *this;
}

const Node &FileAccessNode::QNode(const ControlRequest *apReq) {
    return apReq->TRFile;
}

Node &FileAccessNode::QNode(ControlRequest *apReq) {
    return apReq->TRFile;
}

}}  // namespace BSSystemFileStreamer::ControlRequestTree

BSSystemFileStreamer::Streamer::StreamerThread::StreamerThread() {
    pThis = 0;
    bRunning = false;
}

namespace BSSystemFileStreamer {

Streamer::StreamerThread::~StreamerThread() {}

void Streamer::StreamerThread::SetOwner(Streamer *apThis) {
    pThis = apThis;
}

}  // namespace BSSystemFileStreamer

BSSystemFileStreamer::Streamer::ControlThread::ControlThread() {
}

BSSystemFileStreamer::Streamer::PhysicalReadThread::PhysicalReadThread() {
}

BSEventFlag * BSSystemFileStreamer::Streamer::GetThreadEventFlag() {
    return static_cast<BSEventFlag *>(TlsGetValue(ThreadEventTls));
}

BSEventFlag * BSSystemFileStreamer::Streamer::SetThreadEventFlag(BSEventFlag *apEventFlag) {
    BSEventFlag * presult = static_cast<BSEventFlag *>(TlsGetValue(ThreadEventTls));
    TlsSetValue(ThreadEventTls, apEventFlag);
    return presult;
}

namespace BSSystemFileStreamer {

void Streamer::QueryHitMissStats(unsigned __int64 &aHit, unsigned __int64 &aMiss, unsigned __int64 &aPinHit, unsigned __int64 &aPinMiss) {
    aHit = ServicedFromCache - Misses;
    aMiss = Misses;
    aPinHit = PinHits.Get();
    aPinMiss = PinMisses.Get();
}

void Streamer::Signal() {
    ControlHasWork.Signal();
}

void Streamer::SetThreadAffinityEnabled(bool aEnabled) {}

}  // namespace BSSystemFileStreamer

unsigned int BSSystemFileStreamer::Streamer::ControlThread::ThreadProc() {
    if (pThis) {
        bRunning = true;
        pThis->RunControl();
        bRunning = false;
    }
    return 0;
}

unsigned int BSSystemFileStreamer::Streamer::PhysicalReadThread::ThreadProc() {
    if (pThis) {
        bRunning = true;
        pThis->RunPhysicalRead();
        bRunning = false;
    }
    return 0;
}

BSSystemFileStreamer::ID::~ID() {
}

namespace BSSystemFileStreamer {

void Enable(bool abEnable) {
    BSTSingletonImplicit<BSSystemFileStreamer::Streamer>::QInstance().Enable(abEnable);
}

void UncacheAll(bool abBlock) {
    BSTSingletonImplicit<BSSystemFileStreamer::Streamer>::QInstance().RequestUncache(abBlock);
}

void EnableBulkLoading(bool abEnable) {
}

}  // namespace BSSystemFileStreamer
