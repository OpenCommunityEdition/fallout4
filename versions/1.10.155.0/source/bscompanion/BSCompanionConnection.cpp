#include <string.h>
#include <windows.h>
#include "bscompanion/bscompanionconnection.h"
#include "bscore/bsautolock.h"
#include "bscore/bssemaphore.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstlist.h"
#include "bscore/memorymanager.h"
#include "sdk/jsoncpp/include/json/json.h"

void BSCompanionConnection::End() {
    SendSemaphore.Signal(1);
}

Json::Value BSCompanionConnection::UnqueueReceivedMessage() {
    BSAutoLock<BSSpinLock> lock(ReceptionQueueLock);
    Json::Value kValue(ReceptionQueue.GetFirst());
    ReceptionQueue.RemoveFirst();
    return kValue;
}

bool BSCompanionConnection::IsSendQueueEmpty() {
    BSAutoLock<BSSpinLock> lock(SendQueueLock);
    return SendQueue.QEmpty();
}

bool BSCompanionConnection::IsReceptionQueueEmpty() {
    BSAutoLock<BSSpinLock> lock(ReceptionQueueLock);
    return ReceptionQueue.QEmpty();
}

void BSCompanionConnection::ClearReceptionQueue() {
    BSAutoLock<BSSpinLock> lock(ReceptionQueueLock);
    ReceptionQueue.Clear();
}

void BSCompanionConnection::PrepareHeader(BSCompanionConnection::MESSAGE_TYPE aMessageType, unsigned __int64 aMessageSize,
    unsigned char *apHeaderArray) {
    apHeaderArray[4] = aMessageType;
    unsigned int length = aMessageSize;
    BSmemcpy(apHeaderArray, 5, &length, 4);
}

void BSCompanionConnection::ParseHeader(const unsigned char *apHeaderArray, unsigned __int64 &arLength,
    BSCompanionConnection::MESSAGE_TYPE &arMessageFormat) const {
    arMessageFormat = static_cast<MESSAGE_TYPE>(apHeaderArray[4]);
    unsigned int length;
    BSmemcpy(&length, 8, apHeaderArray, 4);
    arLength = length;
}

BSCompanionConnection::BSCompanionMessage::BSCompanionMessage() : pData(0), Length(0), Type(BSCompanionConnection::COUNT),
                                                              DeleteOnConsume(false) {}

BSCompanionConnection::BSCompanionMessage::BSCompanionMessage(const unsigned char *apData, unsigned __int64 aLenght,
                                                              BSCompanionConnection::MESSAGE_TYPE aType, bool aDeleteOnConsume) :
                                                              pData(apData), Length(aLenght), Type(aType),
                                                              DeleteOnConsume(aDeleteOnConsume) {}
