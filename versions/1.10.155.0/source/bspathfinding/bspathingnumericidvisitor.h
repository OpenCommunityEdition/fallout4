#pragma once

class BSPathingNumericIDVisitor;

class BSPathingNumericIDVisitor {
public:
    virtual ~BSPathingNumericIDVisitor() {}
    virtual void FixupNumericID(unsigned int &) = 0;
private:
    BSPathingNumericIDVisitor(const BSPathingNumericIDVisitor &);
public:
    BSPathingNumericIDVisitor() {}
private:
    const BSPathingNumericIDVisitor & operator=(const BSPathingNumericIDVisitor &);
};
