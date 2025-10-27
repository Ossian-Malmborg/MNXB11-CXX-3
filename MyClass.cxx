#include "MyClass.h"
#include <cmath>  

ClassImp(MyClass)

MyClass::MyClass()
    : fVariable(0), fPx(0), fPy(0), fPz(0), fPmag(0)
{
}

MyClass::MyClass(Int_t variable)
    : fVariable(variable), fPx(0), fPy(0), fPz(0), fPmag(0)
{
}

MyClass::~MyClass() {}

Double_t MyClass::CalcPmag() {
    fPmag = std::sqrt(fPx*fPx + fPy*fPy + fPz*fPz);
    return fPmag;
}
