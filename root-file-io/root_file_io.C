
#include <TFile.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <iostream>

void root_file_io()
{
    // STEP 1: Create a histogram
    TH1F *hist = new TH1F(
        "hist", "Histogram;Value;Entries",
        100, 0, 100
    );

    hist->SetDirectory(nullptr);

    // STEP 2: Fill the histogram
    hist->Fill(10);
    hist->Fill(90);

    // STEP 3: Draw and save the original histogram
    TCanvas *c1 = new TCanvas(
        "c1", "Original Histogram", 800, 600
    );

    hist->Draw();

    c1->SaveAs(
        "outputs/01_original_histogram.png"
    );

    // STEP 4: Create a ROOT file
    TFile *file = TFile::Open(
        "outputs/histogram.root", "RECREATE"
    );

    if (!file || file->IsZombie()) {
        std::cerr << "Error creating ROOT file!"
                  << std::endl;
        return;
    }

    // STEP 5: Store the histogram
    hist->Write();

    // STEP 6: Close the ROOT file
    file->Close();
    delete file;

    std::cout << "Histogram saved successfully!"
              << std::endl;

    std::cout << "Entries: "
              << hist->GetEntries()
              << std::endl;
}
