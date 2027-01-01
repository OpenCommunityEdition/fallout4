#pragma once
#include <windows.h>
#include <objidl.h>
#include "sdk/directx/include/d3d9types.h"

struct D3DXCOLOR;
struct D3DXFLOAT16;
struct D3DXMATRIX;
struct D3DXPLANE;
struct D3DXQUATERNION;
struct D3DXVECTOR2;
struct D3DXVECTOR2_16F;
struct D3DXVECTOR3;
struct D3DXVECTOR3_16F;
struct D3DXVECTOR4;
struct D3DXVECTOR4_16F;
struct _D3DCOLORVALUE;
struct _D3DMATRIX;
struct _D3DVECTOR;

struct D3DXFLOAT16 {
    D3DXFLOAT16(const D3DXFLOAT16 &);
    D3DXFLOAT16(float);
    D3DXFLOAT16();
    operator float();
    int operator==(const D3DXFLOAT16 &) const;
    int operator!=(const D3DXFLOAT16 &) const;
protected:
    unsigned short value;  // 0x0
};

struct D3DXVECTOR2 {
    D3DXVECTOR2(float, float);
    D3DXVECTOR2(const D3DXFLOAT16 *);
    D3DXVECTOR2(const float *);
    D3DXVECTOR2();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    D3DXVECTOR2 & operator+=(const D3DXVECTOR2 &);
    D3DXVECTOR2 & operator-=(const D3DXVECTOR2 &);
    D3DXVECTOR2 & operator*=(float);
    D3DXVECTOR2 & operator/=(float);
    D3DXVECTOR2 operator+(const D3DXVECTOR2 &) const;
    D3DXVECTOR2 operator+() const;
    D3DXVECTOR2 operator-(const D3DXVECTOR2 &) const;
    D3DXVECTOR2 operator-() const;
    D3DXVECTOR2 operator*(float) const;
    D3DXVECTOR2 operator/(float) const;
    int operator==(const D3DXVECTOR2 &) const;
    int operator!=(const D3DXVECTOR2 &) const;
    float x;  // 0x0
    float y;  // 0x4
};

struct D3DXVECTOR2_16F {
    D3DXVECTOR2_16F(const D3DXFLOAT16 &, const D3DXFLOAT16 &);
    D3DXVECTOR2_16F(const D3DXFLOAT16 *);
    D3DXVECTOR2_16F(const float *);
    D3DXVECTOR2_16F();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    int operator==(const D3DXVECTOR2_16F &) const;
    int operator!=(const D3DXVECTOR2_16F &) const;
    D3DXFLOAT16 x;  // 0x0
    D3DXFLOAT16 y;  // 0x2
};

struct D3DXVECTOR3 : public _D3DVECTOR {
    D3DXVECTOR3(float fx, float fy, float fz);
    D3DXVECTOR3(const D3DXFLOAT16 *);
    D3DXVECTOR3(const _D3DVECTOR &);
    D3DXVECTOR3(const float *);
    D3DXVECTOR3();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    D3DXVECTOR3 & operator+=(const D3DXVECTOR3 &);
    D3DXVECTOR3 & operator-=(const D3DXVECTOR3 & v);
    D3DXVECTOR3 & operator*=(float);
    D3DXVECTOR3 & operator/=(float f);
    D3DXVECTOR3 operator+(const D3DXVECTOR3 &) const;
    D3DXVECTOR3 operator+() const;
    D3DXVECTOR3 operator-(const D3DXVECTOR3 &) const;
    D3DXVECTOR3 operator-() const;
    D3DXVECTOR3 operator*(float) const;
    D3DXVECTOR3 operator/(float) const;
    int operator==(const D3DXVECTOR3 &) const;
    int operator!=(const D3DXVECTOR3 &) const;
};

struct D3DXVECTOR3_16F {
    D3DXVECTOR3_16F(const D3DXFLOAT16 &, const D3DXFLOAT16 &, const D3DXFLOAT16 &);
    D3DXVECTOR3_16F(const D3DXFLOAT16 *);
    D3DXVECTOR3_16F(const _D3DVECTOR &);
    D3DXVECTOR3_16F(const float *);
    D3DXVECTOR3_16F();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    int operator==(const D3DXVECTOR3_16F &) const;
    int operator!=(const D3DXVECTOR3_16F &) const;
    D3DXFLOAT16 x;  // 0x0
    D3DXFLOAT16 y;  // 0x2
    D3DXFLOAT16 z;  // 0x4
};

struct D3DXVECTOR4 {
    D3DXVECTOR4(float, float, float, float);
    D3DXVECTOR4(const _D3DVECTOR &, float);
    D3DXVECTOR4(const D3DXFLOAT16 *);
    D3DXVECTOR4(const float *);
    D3DXVECTOR4();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    D3DXVECTOR4 & operator+=(const D3DXVECTOR4 &);
    D3DXVECTOR4 & operator-=(const D3DXVECTOR4 &);
    D3DXVECTOR4 & operator*=(float);
    D3DXVECTOR4 & operator/=(float);
    D3DXVECTOR4 operator+(const D3DXVECTOR4 &) const;
    D3DXVECTOR4 operator+() const;
    D3DXVECTOR4 operator-(const D3DXVECTOR4 &) const;
    D3DXVECTOR4 operator-() const;
    D3DXVECTOR4 operator*(float) const;
    D3DXVECTOR4 operator/(float) const;
    int operator==(const D3DXVECTOR4 &) const;
    int operator!=(const D3DXVECTOR4 &) const;
    float x;  // 0x0
    float y;  // 0x4
    float z;  // 0x8
    float w;  // 0xc
};

struct D3DXVECTOR4_16F {
    D3DXVECTOR4_16F(const D3DXFLOAT16 &, const D3DXFLOAT16 &, const D3DXFLOAT16 &, const D3DXFLOAT16 &);
    D3DXVECTOR4_16F(const D3DXVECTOR3_16F &, const D3DXFLOAT16 &);
    D3DXVECTOR4_16F(const D3DXFLOAT16 *);
    D3DXVECTOR4_16F(const float *);
    D3DXVECTOR4_16F();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    int operator==(const D3DXVECTOR4_16F &) const;
    int operator!=(const D3DXVECTOR4_16F &) const;
    D3DXFLOAT16 x;  // 0x0
    D3DXFLOAT16 y;  // 0x2
    D3DXFLOAT16 z;  // 0x4
    D3DXFLOAT16 w;  // 0x6
};

struct D3DXMATRIX : public _D3DMATRIX {
    D3DXMATRIX(float f11, float f12, float f13, float f14, float f21, float f22, float f23, float f24, float f31, float f32, float f33, float f34, float f41, float f42, float f43, float f44);
    D3DXMATRIX(const D3DXFLOAT16 *);
    D3DXMATRIX(const _D3DMATRIX &);
    D3DXMATRIX(const float *);
    D3DXMATRIX();
    float operator()(unsigned int, unsigned int) const;
    float & operator()(unsigned int, unsigned int);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    D3DXMATRIX & operator*=(float);
    D3DXMATRIX & operator*=(const D3DXMATRIX &);
    D3DXMATRIX & operator+=(const D3DXMATRIX &);
    D3DXMATRIX & operator-=(const D3DXMATRIX &);
    D3DXMATRIX & operator/=(float);
    D3DXMATRIX operator+(const D3DXMATRIX &) const;
    D3DXMATRIX operator+() const;
    D3DXMATRIX operator-(const D3DXMATRIX &) const;
    D3DXMATRIX operator-() const;
    D3DXMATRIX operator*(float) const;
    D3DXMATRIX operator*(const D3DXMATRIX &) const;
    D3DXMATRIX operator/(float) const;
    int operator==(const D3DXMATRIX &) const;
    int operator!=(const D3DXMATRIX &) const;
};

struct _D3DXMATRIXA16 : public D3DXMATRIX {
    _D3DXMATRIXA16(float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
    _D3DXMATRIXA16(const D3DXFLOAT16 *);
    _D3DXMATRIXA16(const _D3DMATRIX &);
    _D3DXMATRIXA16(const float *);
    _D3DXMATRIXA16();
    static void * operator new(unsigned __int64);
    static void * operator new[](unsigned __int64);
    static void operator delete(void *);
    static void operator delete[](void *);
};

struct D3DXQUATERNION {
    D3DXQUATERNION(float, float, float, float);
    D3DXQUATERNION(const D3DXFLOAT16 *);
    D3DXQUATERNION(const float *);
    D3DXQUATERNION();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    D3DXQUATERNION & operator+=(const D3DXQUATERNION &);
    D3DXQUATERNION & operator-=(const D3DXQUATERNION &);
    D3DXQUATERNION & operator*=(float);
    D3DXQUATERNION & operator*=(const D3DXQUATERNION &);
    D3DXQUATERNION & operator/=(float);
    D3DXQUATERNION operator+(const D3DXQUATERNION &) const;
    D3DXQUATERNION operator+() const;
    D3DXQUATERNION operator-(const D3DXQUATERNION &) const;
    D3DXQUATERNION operator-() const;
    D3DXQUATERNION operator*(float) const;
    D3DXQUATERNION operator*(const D3DXQUATERNION &) const;
    D3DXQUATERNION operator/(float) const;
    int operator==(const D3DXQUATERNION &) const;
    int operator!=(const D3DXQUATERNION &) const;
    float x;  // 0x0
    float y;  // 0x4
    float z;  // 0x8
    float w;  // 0xc
};

struct D3DXPLANE {
    D3DXPLANE(float, float, float, float);
    D3DXPLANE(const D3DXFLOAT16 *);
    D3DXPLANE(const float *);
    D3DXPLANE();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    D3DXPLANE & operator*=(float);
    D3DXPLANE & operator/=(float);
    D3DXPLANE operator+() const;
    D3DXPLANE operator-() const;
    D3DXPLANE operator*(float) const;
    D3DXPLANE operator/(float) const;
    int operator==(const D3DXPLANE &) const;
    int operator!=(const D3DXPLANE &) const;
    float a;  // 0x0
    float b;  // 0x4
    float c;  // 0x8
    float d;  // 0xc
};

struct D3DXCOLOR {
    D3DXCOLOR(float, float, float, float);
    D3DXCOLOR(const _D3DCOLORVALUE &);
    D3DXCOLOR(const D3DXFLOAT16 *);
    D3DXCOLOR(const float *);
    D3DXCOLOR(unsigned long);
    D3DXCOLOR();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    D3DXCOLOR & operator+=(const D3DXCOLOR &);
    D3DXCOLOR & operator-=(const D3DXCOLOR &);
    D3DXCOLOR & operator*=(float);
    D3DXCOLOR & operator/=(float);
    D3DXCOLOR operator+(const D3DXCOLOR &) const;
    D3DXCOLOR operator+() const;
    D3DXCOLOR operator-(const D3DXCOLOR &) const;
    D3DXCOLOR operator-() const;
    D3DXCOLOR operator*(float) const;
    D3DXCOLOR operator/(float) const;
    int operator==(const D3DXCOLOR &) const;
    int operator!=(const D3DXCOLOR &) const;
    float r;  // 0x0
    float g;  // 0x4
    float b;  // 0x8
    float a;  // 0xc
};

struct ID3DXMatrixStack : public IUnknown {
    virtual long Pop() = 0;
    virtual long Push() = 0;
    virtual long LoadIdentity() = 0;
    virtual long LoadMatrix(const D3DXMATRIX *) = 0;
    virtual long MultMatrix(const D3DXMATRIX *) = 0;
    virtual long MultMatrixLocal(const D3DXMATRIX *) = 0;
    virtual long RotateAxis(const D3DXVECTOR3 *, float) = 0;
    virtual long RotateAxisLocal(const D3DXVECTOR3 *, float) = 0;
    virtual long RotateYawPitchRoll(float, float, float) = 0;
    virtual long RotateYawPitchRollLocal(float, float, float) = 0;
    virtual long Scale(float, float, float) = 0;
    virtual long ScaleLocal(float, float, float) = 0;
    virtual long Translate(float, float, float) = 0;
    virtual long TranslateLocal(float, float, float) = 0;
    virtual D3DXMATRIX * GetTop() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};
