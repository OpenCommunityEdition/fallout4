#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bstevent.h"
#include <memory>

enum WARNING_TYPES {
    WARN_DEFAULT,
    WARN_SYSTEM,
    WARN_COMBAT,
    WARN_ANIMATION,
    WARN_AI,
    WARN_SCRIPTS,
    WARN_SAVELOAD,
    WARN_DIALOGUE,
    WARN_QUESTS,
    WARN_PACKAGES,
    WARN_EDITOR,
    WARN_MODELS,
    WARN_TEXTURES,
    WARN_PLUGINS,
    WARN_MASTERFILE,
    WARN_FORMS,
    WARN_MAGIC,
    WARN_SHADERS,
    WARN_RENDERING,
    WARN_PATHFINDING,
    WARN_MENUS,
    WARN_AUDIO,
    WARN_CELLS,
    WARN_HAVOK,
    WARN_FACEGEN,
    WARN_WATER,
    WARN_INGAME_MESSAGE,
    WARN_MEMORY,
    WARN_PERFORMANCE,
    WARN_LOOTJOY,
    WARN_VATS,
    WARN_DISMEMBER,
    WARN_COMPANION,
    WARN_WORKSHOP,
    MAX_WARNING_TYPES,
};

namespace BSCoreMessage {

void Warning(WARNING_TYPES aeType, const char *pFormat, ...);

enum MessageEventType {
    MET_ASSERT,
    MET_WARNING,
    MET_PROGFLOW,
    MET_INITFLOW,
    MET_DEBUGSTRING,
    MET_CRASHTRACE,
    MET_USER1,
    MET_USER2,
    MET_ERROR,
    MET_CMD,
    MET_COUNT,
};

struct Event {
    union ParamType {
        union {
            unsigned __int64 ui;
            const void *p;
        };
    };
private:
    Event(const BSCoreMessage::Event &);
public:
    Event(BSCoreMessage::MessageEventType aeType, const char *apMessage) :
        eType(aeType),
        pMessage(apMessage) {
        ParamA[0].ui = 0;
        ParamA[1].ui = 0;
        ParamA[2].ui = 0;
    }
    void SetParam(unsigned int auiIndex, const void *apValue);
    void SetParam(unsigned int auiIndex, unsigned __int64 apValue) { ParamA[auiIndex].ui = apValue; }
    BSCoreMessage::MessageEventType QType() const { return eType; }
    const char *QMessage() const { return pMessage; }
    void SetMessage(const char *apMessage) { pMessage = apMessage; }
    unsigned __int64 QParam(unsigned int auiIndex) const { return ParamA[auiIndex].ui; }
    const void *QParamAsVP(unsigned int auiIndex) const { return reinterpret_cast<const void *>(ParamA[auiIndex].ui); }
private:
    BSCoreMessage::Event &operator=(const BSCoreMessage::Event &);
    const BSCoreMessage::MessageEventType eType;
    const char *pMessage;
    BSCoreMessage::Event::ParamType ParamA[3];
};

#ifdef BETAVERSION
void DebugString(const char *apFormat, ...);
#endif

}  // namespace BSCoreMessage

// Messages are sent where a spin lock could block for long.
template <>
struct BSTEventSourceLockTypeTraits<BSCoreMessage::Event> {
    typedef BSCriticalSection LockType;
};

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSCoreMessage.h"

// mustDeref(p) is *p. The beta first looks if the pointer is null or a pattern that debug heaps write into memory.
#ifdef BETAVERSION
namespace mustDerefHelper {

inline bool PassesPatternTest(unsigned __int64 auiAddress) {
    return (auiAddress != 0xABABABABABABABABULL) & (auiAddress != 0) & (auiAddress != 0xEFEFEFEFEFEFEFEFULL) &
           (auiAddress != 0xABADCAFEABADCAFEULL) & (auiAddress != 0xBAADF00DBAADF00DULL) & (auiAddress != 0xCCCCCCCCCCCCCCCCULL) &
           (auiAddress != 0xCDCDCDCDCDCDCDCDULL) & (auiAddress != 0xFDFDFDFDFDFDFDFDULL) & (auiAddress != 0xFEEEFEEEFEEEFEEEULL);
}

inline void TestPointer(const void *p, const char *szVarName) {
    BSASSERT(389, PassesPatternTest(reinterpret_cast<unsigned __int64>(p)), "Attempting to Dereference Bad Pointer [0x%p] for [%s]!", p, szVarName);
}

template <class T>
inline T &mustDerefT(T *p, const char *szVarName) {
    TestPointer(p, szVarName);
    return *p;
}

template <class T>
inline const T &mustDerefT(const T *p, const char *szVarName) {
    TestPointer(p, szVarName);
    return *p;
}

// The smart pointers: std::unique_ptr, and BSTSmartPointer
template <class T>
inline typename T::element_type &mustDerefT(const T &p, const char *szVarName) {
    return mustDerefT(p.get(), szVarName);
}

template <class T>
inline typename T::ObjectType &mustDerefT(const T &p, const char *szVarName) {
    return mustDerefT(p.GetPtr(), szVarName);
}

}  // namespace mustDerefHelper

#define mustDeref(p) mustDerefHelper::mustDerefT(p, #p)
#else
#define mustDeref(p) (*(p))
#endif
