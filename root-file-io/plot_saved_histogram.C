#include <TFile.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <iostream>

void plot_saved_histogram()
{
    // STEP 1: Open the saved ROOT file
    TFile *file = TFile::Open("outputs/histogram.root", "READ");

    if (!file || file->IsZombie()) {
        std::cout << "Error opening ROOT file!" << std::endl;
        return;
    }

    // STEP 2: Retrieve the saved histogram
    TH1F *hist = nullptr;
    file->GetObject("hist", hist);

    if (!hist) {
        std::cout << "Histogram not found!" << std::endl;
        file->Close();
        delete file;
        return;
    }

    // STEP 3: Detach histogram before closing the file
    hist->SetDirectory(nullptr);

    file->Close();
    delete file;

    // STEP 4: Create a canvas
    TCanvas *c1 = new TCanvas("c_saved", "Restored Histogram", 800, 600);

    // STEP 5: Draw the restored histogram
    hist->Draw();

    hist->GetXaxis()->SetTitle("Value");
    hist->GetYaxis()->SetTitle("Entries");

    c1->Modified();
    c1->Update();

    // STEP 6: Save the restored histogram
    c1->SaveAs("outputs/02_restored_histogram.png");

    std::cout << "Histogram restored successfully!" << std::endl;
}