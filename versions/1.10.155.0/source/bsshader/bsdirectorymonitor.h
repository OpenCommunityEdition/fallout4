#pragma once

class BSThread;

class BSDirectoryMonitor {
public:
    class NotificationReceiver {
    public:
        virtual ~NotificationReceiver();
        virtual void OnFileChanged(const char * apFilePath) {}
    };
    BSDirectoryMonitor();
    ~BSDirectoryMonitor();
    bool StartMonitoring(const char * apDirectoryPath, BSDirectoryMonitor::NotificationReceiver & arNotificationReceiver);
    void StopMonitoring();
private:
    BSThread * pThread;  // 0x0
};
