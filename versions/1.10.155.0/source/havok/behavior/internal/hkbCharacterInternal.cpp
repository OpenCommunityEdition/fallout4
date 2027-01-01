#include "havok/behavior/behavior/generator/script/lua/hkbluabase.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

void hkbCharacter::clearLuaState() {
    if (m_characterLuaState)
        hkbLuaBase::closeLua(m_characterLuaState);
    m_characterLuaState = 0;
}

void hkbCharacter::disconnectLuaDebugger() {
    if (m_characterLuaState)
        hkbLuaBase::closeLuaDebugger(m_characterLuaState);
}

bool hkbCharacter::isLuaDebuggerConnected() const {
    if (m_characterLuaState)
        return hkbLuaBase::isLuaDebuggerConnected(m_characterLuaState);
    return false;
}
