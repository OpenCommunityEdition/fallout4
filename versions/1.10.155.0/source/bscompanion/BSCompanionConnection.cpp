#include "bscompanion/bscompanionconnection.h"

BSCompanionConnection::BSCompanionMessage::BSCompanionMessage() : pData(0), Length(0), Type(BSCompanionConnection::COUNT),
                                                              DeleteOnConsume(false) {}

BSCompanionConnection::BSCompanionMessage::BSCompanionMessage(const unsigned char *apData, unsigned __int64 aLenght,
                                                              BSCompanionConnection::MESSAGE_TYPE aType, bool aDeleteOnConsume) :
                                                              pData(apData), Length(aLenght), Type(aType),
                                                              DeleteOnConsume(aDeleteOnConsume) {}
