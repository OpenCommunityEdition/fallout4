#pragma once

struct hkpSimpleContactConstraintAtom;
template <class T> class hkPadSpu;

class hkpSimpleContactConstraintAtomUtil {
public:
    static hkpSimpleContactConstraintAtom *expandOne(hkpSimpleContactConstraintAtom *, hkPadSpu<bool> &);
    static void removeAtAndCopy(hkpSimpleContactConstraintAtom *, int);
    static hkpSimpleContactConstraintAtom *optimizeCapacity(hkpSimpleContactConstraintAtom *, int, hkPadSpu<bool> &);
    static hkpSimpleContactConstraintAtom *allocateAtom(int, int, int, int);
    static void copyContents(hkpSimpleContactConstraintAtom *, const hkpSimpleContactConstraintAtom *);
    static void deallocateAtom(hkpSimpleContactConstraintAtom *);
    static int calculateAtomSize(int, int);
};
