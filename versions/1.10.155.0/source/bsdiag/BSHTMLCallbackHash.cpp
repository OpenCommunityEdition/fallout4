#include "bscore/bsassert.h"
#include "bsdiag/bshtmlcallbackhash.h"
#include "bsdiag/bshtmlcallbackhash.local.h"
#include "bsdiag/mongoose/mongoose.h"

namespace { int MongoosePrintF(const char *, ...); }
namespace { void RegisterHandler_Priv(const char *, const void *(*)(int (*)(const char *, ...), unsigned int (*)(char *, unsigned int), const char *), bool); }
#undef BS_FILE
#define BS_FILE "BSHTMLCallbackHash.cpp"
extern __declspec(thread) mg_connection *pCurrConn;
namespace { extern HTMLCallbackHash::HandlerNode *pHeadOfList; }

namespace {

CallbackEntry::CallbackEntry() : pCallback(0), bQueued(false) {}

CallbackEntry::CallbackEntry(const void *(*apC)(int (*)(const char *, ...), unsigned int (*)(char *, unsigned int), const char *),
                             bool abQ) : pCallback(apC), bQueued(abQ) {}

AutoConnection::AutoConnection(mg_connection *apConn) {
    BSASSERT(137, !pCurrConn, "Connection still active");
    pCurrConn = apConn;
}

AutoConnection::~AutoConnection() {
    pCurrConn = 0;
}

void StreamHTTPHeaderData() {
    MongoosePrintF("HTTP/1.1 200 OK\r\nCache: no-cache\r\nAccess-Control-Allow-Origin: *\r\nContent-Type: application/json \r\n\r\n");
}

ConnectionParams::ConnectionParams(mg_connection *apConn, const mg_request_info *apInfo) : pConn(apConn), pInfo(apInfo) {}

}  // namespace

namespace HTMLCallbackHash {

void RegisterHandler(const char *apCmd, const void *(*apCallback)(int (*)(const char *, ...), unsigned int (*)(char *, unsigned int),
                     const char *)) {
    RegisterHandler_Priv(apCmd, apCallback, false);
}

void RegisterQueuedHandler(const char *apCmd, const void *(*apCallback)(int (*)(const char *, ...), unsigned int (*)(char *, unsigned int),
                           const char *)) {
    RegisterHandler_Priv(apCmd, apCallback, true);
}

HandlerNode::HandlerNode(void (*apFn)()) : pFn(apFn), pNext(pHeadOfList) {
    pHeadOfList = this;
}

}  // namespace HTMLCallbackHash
