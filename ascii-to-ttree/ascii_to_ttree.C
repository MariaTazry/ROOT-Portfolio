
#include <TFile.h>
#include <TTree.h>
#include <fstream>
#include <iostream>

void ascii_to_ttree()
{
    // STEP 1: Open the ASCII data file
    std::ifstream input("data4.txt");

    if (!input.is_open()) {
        std::cerr << "Error: Cannot open data4.txt" << std::endl;
        return;
    }

    // STEP 2: Create ROOT output file
    TFile output("outputs/data4.root", "RECREATE");

    if (output.IsZombie()) {
        std::cerr << "Error: Cannot create ROOT file" << std::endl;
        return;
    }

    // STEP 3: Define variables
    double x, y;

    // STEP 4: Create TTree
    TTree tree("tree", "X and Y coordinates");

    // STEP 5: Create branches
    tree.Branch("x", &x, "x/D");
    tree.Branch("y", &y, "y/D");

    // STEP 6: Read ASCII data and fill TTree
    while (input >> x >> y) {
        tree.Fill();

        std::cout << x << " " << y << std::endl;
    }

    // STEP 7: Save the tree
    output.cd();
    tree.Write();

    std::cout << "Total entries: "
              << tree.GetEntries() << std::endl;

    // STEP 8: Close files
    output.Close();
    input.close();

    std::cout << "TTree saved successfully!"
              << std::endl;
}
