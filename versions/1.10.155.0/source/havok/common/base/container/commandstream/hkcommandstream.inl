#pragma once

inline hkCommand::hkCommand(PrimaryType type, unsigned short subType, int sizeInBytes) {
    m_sizePaddedTo16 = static_cast<unsigned short>((sizeInBytes + 15) & ~15);
    m_filterBits = 0;
    m_primaryType = type;
    m_secondaryType = subType;
}
