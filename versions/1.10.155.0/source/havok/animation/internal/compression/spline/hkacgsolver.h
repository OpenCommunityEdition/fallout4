#pragma once

template <class T> class hkaMatrix;

template <class T>
class hkaCGSolver {
    // TODO Solve: hkBool Solve(const hkaSparseLSQMatrix<T> &, hkaMatrix<T> &, const hkaMatrix<T> &, DEPENDENT, T)
    // TODO SolveOneColumn: hkBool SolveOneColumn(const hkaSparseLSQMatrix<T> &, hkaMatrix<T> &, const hkaMatrix<T> &, DEPENDENT, T)
    static T InnerProduct(const hkaMatrix<T> &, const hkaMatrix<T> &);
    // TODO ScaleAdd: DEPENDENT ScaleAdd(hkaMatrix<T> &, const hkaMatrix<T> &, const T &, const hkaMatrix<T> &)
    // TODO ScaleAdd: DEPENDENT ScaleAdd(hkaMatrix<T> &, const T &, const hkaMatrix<T> &)
    // TODO CopyNegative: DEPENDENT CopyNegative(hkaMatrix<T> &, const hkaMatrix<T> &)
    // TODO Negate: DEPENDENT Negate(hkaMatrix<T> &)
};
