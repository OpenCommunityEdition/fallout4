#pragma once
#include <functional>
#include "bscompanion/bsbytebuffer.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bssemaphore.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstlist.h"

template <class T> class BSTEventSink;
template <class T> class BSTListHeapAllocator;
namespace Json { class Value; }
namespace OnCompanionDisconnected { struct Event; }

namespace OnCompanionDisconnected {

struct Event {
};

}  // namespace OnCompanionDisconnected

class BSCompanionConnection {
public:
    enum MESSAGE_TYPE : unsigned char {
        KEEP_ALIVE,
        CONNECTION_ACCEPTED,
        CONNECTION_REFUSED,
        DATA_UPDATE,
        LOCAL_MAP_UPDATE,
        COMMAND,
        COMMAND_RESULT,
        COUNT,
    };
    class BSCompanionMessage {
    public:
        BSCompanionMessage(const unsigned char * apData, unsigned __int64 aLenght, BSCompanionConnection::MESSAGE_TYPE aType, bool aDeleteOnConsume);
        BSCompanionMessage();
        const unsigned char * QData() const { return pData; }
        unsigned __int64 QLength() const { return Length; }
        BSCompanionConnection::MESSAGE_TYPE QType() const { return Type; }
        bool QDeleteOnConsume() const { return DeleteOnConsume; }
    private:
        const unsigned char * pData;  // 0x0
        unsigned __int64 Length;  // 0x8
        BSCompanionConnection::MESSAGE_TYPE Type;  // 0x10
        bool DeleteOnConsume;  // 0x11
    };
    virtual ~BSCompanionConnection();
    virtual bool IsConnected() const = 0;
    virtual void Disconnect() = 0;
    virtual void RegisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *) = 0;
    virtual void UnregisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *) = 0;
protected:
    virtual void SendCore(const unsigned char *, unsigned __int64) = 0;
    virtual void ReceiveCore(unsigned char *, unsigned __int64, unsigned __int64 &) = 0;
    virtual bool RequiresKeepAlive() const = 0;
public:
    BSCompanionConnection();
    void End();
    void ReceiveRoutine();
    void SendRoutine();
    void QueueMessage(const unsigned char * apMessage, unsigned __int64 aSize, BSCompanionConnection::MESSAGE_TYPE aType);
    void QueueMessageNoCopy(const unsigned char * apMessage, unsigned __int64 aSize, BSCompanionConnection::MESSAGE_TYPE aType);
    void SyncSendMessage(const unsigned char * apMessage, unsigned __int64 aSize, BSCompanionConnection::MESSAGE_TYPE aType);
    bool IsReceptionQueueEmpty();
    Json::Value UnqueueReceivedMessage();
    void ClearReceptionQueue();
private:
    void PrepareHeader(BSCompanionConnection::MESSAGE_TYPE aMessageType, unsigned __int64 aMessageSize, unsigned char * apHeaderArray);
    void ParseHeader(const unsigned char * apHeaderArray, unsigned __int64 & arLength, BSCompanionConnection::MESSAGE_TYPE & arMessageFormat) const;
    void QueueReceivedMessage(const unsigned char * apMessageStart, const unsigned char * apMessageEnd);
    void Receive();
    void Send();
    bool IsSendQueueEmpty();
public:
    static const unsigned int HEADER_LENGTH;
    static const unsigned int HEADER_FORMAT_OFFSET;
    static const unsigned int HEADER_LENGHT_OFFSET;
    static const unsigned __int64 MAX_QUEUED_MESSAGES;
private:
    BSPrecisionTimer KeepAliveReceiveTimer;  // 0x8
    BSSpinLock SendQueueLock;  // 0x18
    BSTList<BSCompanionConnection::BSCompanionMessage, BSTListHeapAllocator> SendQueue;  // 0x20
    BSSpinLock ReceptionQueueLock;  // 0x28
    BSTList<Json::Value, BSTListHeapAllocator> ReceptionQueue;  // 0x30
    BSSemaphore SendSemaphore;  // 0x38
    unsigned char * pSendMessageHeader;  // 0x40
    BSByteBuffer ReceiveBuffer;  // 0x48
    std::function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)> ReceiveCoreFunc;  // 0x78
};
