#pragma once

inline float hknpCompressedHeightFieldShape::decompress(unsigned short comp) const {
    return comp * m_scale + m_offset;
}

inline unsigned short hknpCompressedHeightFieldShape::compress(float uncomp) const {
    return static_cast<unsigned short>((uncomp - m_offset) / m_scale);
}
