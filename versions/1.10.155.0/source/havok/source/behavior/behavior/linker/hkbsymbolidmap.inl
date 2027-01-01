#pragma once

inline int hkbSymbolIdMap::getExternal(int internal) const {
    if (internal < 0)
        return internal;
    return m_internalToExternalMap[internal];
}

inline int hkbSymbolIdMap::getInternal(int external) const {
    if (external < 0)
        return external;
    return m_externalToInternalMap.getWithDefault(external, -1);
}
