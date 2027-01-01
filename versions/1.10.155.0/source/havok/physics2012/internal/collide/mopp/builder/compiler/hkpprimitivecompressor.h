#pragma once

class hkpPrimitiveCompressor {
public:
    virtual ~hkpPrimitiveCompressor();
    virtual int calcPrimitivesSize(const unsigned int *, int) const = 0;
    virtual void storePrimitives(const unsigned int *, int, unsigned char *) const = 0;
};
