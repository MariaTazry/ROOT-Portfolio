
#include <iostream>

#include "TFile.h"
#include "TTree.h"
#include "TChain.h"
#include "TH1F.h"
#include "TCanvas.h"
#include "TRandom2.h"

// STEP 1: Create a ROOT file containing 1 million entries
void create_data_file(const char* filename, unsigned int seed)
{
    TFile output(filename, "RECREATE");

    if (output.IsZombie()) {
        std::cout << "Error creating file: " << filename << std::endl;
        return;
    }

    TTree tree("tree", "X and Y coordinates");

    double x, y;

    tree.Branch("x", &x, "x/D");
    tree.Branch("y", &y, "y/D");

    TRandom2 random(seed);

    for (Long64_t i = 0; i < 1000000; i++) {
        x = 1.0 + random.Rndm() * 9.0;
        y = x * 2.0;

        tree.Fill();
    }

    tree.Write();
    output.Close();

    std::cout << "Created: " << filename << std::endl;
}

// STEP 2: Combine ROOT files and plot the X distribution
void plot_combined_data(int numberOfFiles, const char* imageName)
{
    TChain chain("tree");

    chain.Add("outputs/tchain_a.root");
    chain.Add("outputs/tchain_b.root");

    // Add the second file again for the 3-million-entry test
    if (numberOfFiles == 3) {
        chain.Add("outputs/tchain_b.root");
    }

    Long64_t entries = chain.GetEntries();

    std::cout << "Combined entries: " << entries << std::endl;

    if (entries != numberOfFiles * 1000000LL) {
        std::cout << "Error: unexpected number of entries." 
                  << std::endl;
        return;
    }

    double x = 0.0;

    if (chain.SetBranchAddress("x", &x) < 0) {
        std::cout << "Error: X branch not found." << std::endl;
        return;
    }

    TH1F hist("hist", "Combined X Distribution;X;Entries",
              100, 1, 10);

    hist.SetDirectory(nullptr);

    // STEP 3: Read every entry in the TChain
    for (Long64_t i = 0; i < entries; i++) {
        chain.GetEntry(i);
        hist.Fill(x);
    }

    // STEP 4: Draw and export the histogram
    TCanvas canvas("c1", "TChain Data Analysis", 900, 600);

    hist.Draw();

    canvas.SaveAs(imageName);

    std::cout << "Saved: " << imageName << std::endl;
}

// MAIN FUNCTION
void tchain_multiple_files()
{
    // Create two independent ROOT files
    create_data_file("outputs/tchain_a.root", 12345);
    create_data_file("outputs/tchain_b.root", 67890);

    // Analyse 2 million entries
    plot_combined_data(
        2,
        "outputs/01_two_files_2M_entries.png"
    );

    // Analyse 3 million entries
    plot_combined_data(
        3,
        "outputs/02_three_files_3M_entries.png"
    );

    std::cout << "All analyses completed successfully!"
              << std::endl;
}
