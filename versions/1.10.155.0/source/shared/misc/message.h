#pragma once

class Message {
public:
    char * GetMessageA();
    char * GetMessage2();
private:
    char cMessage[512];  // 0x0
    char cMessage2[512];  // 0x200
};
