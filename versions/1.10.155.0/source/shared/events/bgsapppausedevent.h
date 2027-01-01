#pragma once

struct BGSAppPausedEvent;

struct BGSAppPausedEvent {
private:
    BGSAppPausedEvent(const BGSAppPausedEvent & aPaused);
public:
    BGSAppPausedEvent(bool aPaused) : Paused(aPaused) {}
    bool QAppPaused() const { return Paused; }
private:
    BGSAppPausedEvent & operator=(const BGSAppPausedEvent &);
    bool Paused;  // 0x0
};
