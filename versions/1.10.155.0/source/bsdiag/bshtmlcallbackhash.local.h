#pragma once

struct mg_connection;
struct mg_request_info;

namespace {

struct CallbackEntry {
    CallbackEntry(const void * (*)(int (*)(const char *, ...), unsigned int (*)(char *, unsigned int), const char *), bool);
    CallbackEntry();
    const void * (*pCallback)(int (*)(const char *, ...), unsigned int (*)(char *, unsigned int), const char *);
    bool bQueued;
};

struct AutoConnection {
    AutoConnection(mg_connection *);
    ~AutoConnection();
};

struct ConnectionParams {
    ConnectionParams(mg_connection *, const mg_request_info *);
    mg_connection *pConn;
    const mg_request_info *pInfo;
};

}  // namespace
