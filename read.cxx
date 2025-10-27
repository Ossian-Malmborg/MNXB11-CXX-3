#include <TFile.h>
#include <TTree.h>
#include <TH2D.h>
#include <TCanvas.h>
#include "MyClass.h"

void read() {
    TFile *f = TFile::Open("tree_file.root");
    if (!f || f->IsZombie()) {
        std::cout << "Error: cannot open tree_file.root" << std::endl;
        return;
    }

    TTree *tree = (TTree*)f->Get("tree");
    if (!tree) {
        std::cout << "Error: tree not found in file" << std::endl;
        return;
    }

    MyClass *obj = nullptr;
    tree->SetBranchAddress("myBranch", &obj);

    TH2D *h2 = new TH2D("h2", "px vs py;px;py", 100, -0.1, 0.1, 100, -0.1, 0.1);
    TH2D *h2scatter = new TH2D("h2scatter", "px*py vs pz;px*py;pz", 100, -0.001, 0.001, 100, -0.1, 0.1);

    TCanvas *c1 = new TCanvas("c1", "px vs py", 800, 600);
    TCanvas *c2 = new TCanvas("c2", "px*py vs pz", 800, 600);

    Long64_t nEntries = tree->GetEntries();
    for (Long64_t i = 0; i < nEntries; i++) {
        tree->GetEntry(i);

        h2->Fill(obj->GetPx(), obj->GetPy());

        if (obj->GetPmag() < 0.1) {
            h2scatter->Fill(obj->GetPx()*obj->GetPy(), obj->GetPz());
        }
    }

    c1->cd();
    h2->Draw("COLZ");

    c2->cd();
    h2scatter->Draw("COLZ");

    f->Close();
}
