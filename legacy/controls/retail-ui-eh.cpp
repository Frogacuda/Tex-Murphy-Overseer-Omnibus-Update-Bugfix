// Window and dialog routines whose retail bodies carry C++ exception frames.
// Compile with /GX in addition to the usual VC++ 4.2 flags.
#include "window-layout.h"

Dialog::~Dialog()
{
}

class Radio : public Window {
public:
    virtual ~Radio();
};

class Checkbox : public Window {
public:
    virtual ~Checkbox();
};

Radio::~Radio()
{
}

Checkbox::~Checkbox()
{
}
