
#include <TFile.h>
#include <TTree.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <iostream>

void read_ttree()
{
    // STEP 1: Open the ROOT file
    TFile *input = TFile::Open(
        "../ascii-to-ttree/outputs/data4.root", "READ"
    );

    if (!input || input->IsZombie()) {
        std::cerr << "Error: Cannot open ROOT file!" << std::endl;
        delete input;
        return;
    }

    // STEP 2: Retrieve the saved TTree
    TTree *tree = nullptr;
    input->GetObject("tree", tree);

    if (!tree) {
        std::cerr << "Error: TTree not found!" << std::endl;
        input->Close();
        delete input;
        return;
    }

    // STEP 3: Define variables
    double x = 0.0;
    double y = 0.0;

    // STEP 4: Connect variables to branches
    tree->SetBranchAddress("x", &x);
    tree->SetBranchAddress("y", &y);

    // STEP 5: Count the entries
    Long64_t entries = tree->GetEntries();

    std::cout << "Total entries: "
              << entries << std::endl;

    // STEP 6: Create a histogram
    TH1F *hist = new TH1F(
        "hist",
        "Histogram;X coordinate;Entries",
        20, 0, 20
    );

    // Keep histogram independent of input file
    hist->SetDirectory(nullptr);

    // STEP 7: Read entries and fill histogram
    for (Long64_t i = 0; i < entries; i++) {
        tree->GetEntry(i);

        std::cout << x << " " << y << std::endl;

        hist->Fill(x);
    }

    // STEP 8: Close the input file safely
    input->Close();
    delete input;

    // STEP 9: Draw the histogram
    TCanvas *c1 = new TCanvas(
        "c1", "TTree Histogram", 800, 600
    );

    hist->SetLineColor(kBlue);
    hist->SetLineWidth(2);
    hist->Draw();

    // STEP 10: Export histogram
    c1->SaveAs("outputs/01_x_histogram_from_tree.png");

    std::cout << "Histogram created successfully!"
              << std::endl;
}
