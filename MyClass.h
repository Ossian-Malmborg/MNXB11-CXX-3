#pragma once
#include <TObject.h>
#include <cmath>  

class MyClass : public TObject {
public:
    MyClass();                        
    MyClass(Int_t variable);          
    virtual ~MyClass();               

    void SetVariable(Int_t value) { fVariable = value; }
    Int_t GetVariable() const { return fVariable; }

    
    Double_t GetPx() const { return fPx; }
    Double_t GetPy() const { return fPy; }
    Double_t GetPz() const { return fPz; }

    void SetMomentum(Double_t px, Double_t py, Double_t pz) {
        fPx = px; fPy = py; fPz = pz;
        fPmag = std::sqrt(px*px + py*py + pz*pz);
    }

    Double_t GetPmag() const { return fPmag; }

    Double_t CalcPmag();

private:
    Int_t fVariable;  
    Double_t fPx, fPy, fPz, fPmag; 

    ClassDef(MyClass, 1);
};
