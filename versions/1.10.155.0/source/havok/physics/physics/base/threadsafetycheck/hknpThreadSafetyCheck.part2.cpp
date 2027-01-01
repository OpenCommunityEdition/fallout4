#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1414b2630
// hknpThreadSafetyCheck::releaseReadAccess   hknpthreadsafetycheck.cpp:60
namespace f4m_1414b2640 {
class hkCriticalSection
{
public:
    CRITICAL_SECTION section;               // the Windows lock (name is a guess)
};

class hknpThreadSafetyCheck
{
public:
    struct State
    {
        union
        {
            struct
            {
                hkUint32 numReaders : 5;    // read locks held (name is a guess)
                hkUint32 uiUnknownBits : 3; // meaning unknown
                hkUint32 threadId : 24;     // thread id checked by acquireReadAccess (name is a guess)
            };
            hkUint32 uiValue;               // the whole state word (name is a guess)
        };

        // the game's own State::operator=, a single word copy
        State& operator=(const volatile State& other) { uiValue = other.uiValue; return *this; }
    };

    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void releaseReadAccess();
};

// src: PC_PDB_2019 0x1414b2640
void hknpThreadSafetyCheck::releaseReadAccess()
{
    if (m_enabled)
    {
        EnterCriticalSection(&m_criticalSection.section);
        State oldState;
        oldState = m_state;
        m_state.numReaders--;
        if (m_state.numReaders >= oldState.numReaders)
        {
            char assertBuf[512];            // message buffer the error stream writes into
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Reader underflow. Mismatched acquireReadAccess()/releaseReadAccess()?";
            if (hkError::messageError(0x731c1473, assertBuf, "Base\\ThreadSafetyCheck\\hknpThreadSafetyCheck.cpp", 75))
            {
                __debugbreak();
            }
        }
        LeaveCriticalSection(&m_criticalSection.section);
    }
}
}   // namespace f4m_1414b2640
