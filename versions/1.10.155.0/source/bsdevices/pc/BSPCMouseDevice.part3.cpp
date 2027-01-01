#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b2f370
// BSPCMouseDevice::Poll   bspcmousedevice.cpp:33
namespace f4m_141b2f380 {
// src: PC_PDB_2019 0x141b2f380
class BSInputEventQueue {
public:
    void AddMouseMoveEvent(int deviceId, int dx, int dy);
    void AddCursorMoveEvent(int deviceId, int x, int y);
};

extern "C" BSInputEventQueue* DAT_145a5fa60;

class BSInputDevice {
public:
    virtual ~BSInputDevice();
    int m_deviceType;
    int m_deviceId;

protected:
    void CreateButtonEvent(int keyCode, float dt, bool down, bool prevDown);
    void CreateButtonEvent(int keyCode, float dt, float val, float prevVal);
};

class BSPCMouseDevice : public BSInputDevice {
public:
    unsigned char m_f10[0x60];
    unsigned char m_prevButtons;
    unsigned char m_curButtons;
    short m_wheel;
    int m_dx;
    int m_dy;
    int m_cursorX;
    int m_cursorY;

    virtual void Poll(float dt);
};

void BSPCMouseDevice::Poll(float dt) {
    if (m_dx != 0 || m_dy != 0) {
        DAT_145a5fa60->AddMouseMoveEvent(m_deviceId, m_dx, m_dy);
    }
    unsigned int mask = 1;
    for (int i = 0; i < 5; ++i) {
        bool down = (m_prevButtons & mask) != 0;
        bool cur = (m_curButtons & mask) != 0;
        if (down || cur) {
            CreateButtonEvent(i, dt, down, cur);
        }
        mask = (mask << 1) | (mask >> 31);
    }
    if (m_wheel != 0) {
        CreateButtonEvent(m_wheel > 0 ? 0x800 : 0x900, dt, 0.0f, (float)m_wheel);
        CreateButtonEvent(m_wheel > 0 ? 0x800 : 0x900, dt, (float)m_wheel, 0.0f);
    }
    if (m_cursorX != -1 && m_cursorY != -1) {
        DAT_145a5fa60->AddCursorMoveEvent(m_deviceId, m_cursorX, m_cursorY);
    }
    m_wheel = 0;
    m_dx = 0;
    m_dy = 0;
    m_cursorX = -1;
    m_cursorY = -1;
    m_prevButtons = m_curButtons;
}
}   // namespace f4m_141b2f380
