#pragma once

class ICommandLineHandler;

class ICommandLineHandler {
public:
    virtual ~ICommandLineHandler() {}
    virtual void Process(const char *) = 0;
    ICommandLineHandler();
    static void CallCommandLineHandlers(const char * apCmdLine);
    static void SetWarningsDisabled(bool abDisable);
    static bool GetWarningsDisabled();
private:
    ICommandLineHandler * pNext;  // 0x8
};
