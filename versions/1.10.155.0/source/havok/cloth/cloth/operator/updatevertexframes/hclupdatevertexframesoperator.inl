#pragma once

class hkVector4f;
struct hclVectorBuffer;

class SimdVertexFrameUpdateInput {
public:
    static void getVector(unsigned short, hkVector4f &, const hclVectorBuffer &);
};

class SimdVertexFrameUpdateOutput {
public:
    static void setVector(void *, const hkVector4f &, const hclVectorBuffer &);
    static void setVector(unsigned short, const hkVector4f &, const hclVectorBuffer &);
};

class FloatVertexFrameUpdateInput {
public:
    static void getVector(unsigned short, hkVector4f &, const hclVectorBuffer &);
};

class FloatVertexFrameUpdateOutput {
public:
    static void setVector(void *, const hkVector4f &, const hclVectorBuffer &);
    static void setVector(unsigned short, const hkVector4f &, const hclVectorBuffer &);
};
