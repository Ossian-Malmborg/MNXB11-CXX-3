#include <TFile.h>
#include <TTree.h>
#include <TRandom.h>
#include "MyClass.h"

void write() {
    const Int_t nEvents = 1000;

    TFile *f = new TFile("tree_file.root", "RECREATE");

    TTree *tree = new TTree("tree", "Tree of MyClass objects");

    MyClass *obj = new MyClass();

    tree->Branch("myBranch", "MyClass", &obj);

    for (Int_t i = 0; i < nEvents; i++) {
        Double_t px = gRandom->Gaus(0, 0.02);
        Double_t py = gRandom->Gaus(0, 0.02);
        Double_t pz = gRandom->Gaus(0, 0.02);

        obj->SetMomentum(px, py, pz);

        obj->SetVariable(i);

        tree->Fill();
    }

    tree->Write();

    delete obj;
    f->Close();

    std::cout << "Tree written with " << nEvents << " entries." << std::endl;
}
