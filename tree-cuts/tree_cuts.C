
#include "TFile.h"
#include "TTree.h"
#include "TCut.h"
#include "TRandom2.h"
#include "TCanvas.h"
#include <iostream>

// STEP 1: Create a ROOT file with 1 million entries
void write_tree()
{
    TFile output("outputs/tree_cuts.root", "RECREATE");

    TTree tree("tree", "X and Y Data");

    double x, y;

    tree.Branch("x", &x, "x/D");
    tree.Branch("y", &y, "y/D");

    TRandom2 random(10);

    for (int i = 0; i < 1000000; i++)
    {
        x = 1 + random.Rndm() * 9;
        y = x * 2;

        tree.Fill();
    }

    output.cd();
    tree.Write();
    output.Close();

    std::cout << "TTree created: 1000000 entries"
              << std::endl;
}


// STEP 2: Read data and apply TCut selections
void apply_cuts()
{
    TFile input("outputs/tree_cuts.root", "READ");

    if (input.IsZombie())
    {
        std::cout << "Error opening ROOT file"
                  << std::endl;
        return;
    }

    TTree *tree = nullptr;
    input.GetObject("tree", tree);

    if (!tree)
    {
        std::cout << "TTree not found" << std::endl;
        return;
    }

    // Define selection conditions
    TCut less5 = "x < 5";
    TCut greater5 = "x > 5";
    TCut less6 = "x < 6";
    TCut greater6 = "x > 6";


    // STEP 3: Original Y distribution
    TCanvas c1("c1", "All Data", 900, 600);

    Long64_t n1 = tree->Draw("y", "");

    c1.SaveAs("outputs/01_original_distribution.png");

    std::cout << "All entries: " << n1
              << std::endl;


    // STEP 4: Filter X < 5
    TCanvas c2("c2", "X Less Than 5", 900, 600);

    Long64_t n2 = tree->Draw("y", less5);

    c2.SaveAs("outputs/02_x_less_than_5.png");

    std::cout << "X < 5: " << n2
              << std::endl;


    // STEP 5: AND condition: 5 < X < 6
    TCanvas c3("c3", "AND Selection", 900, 600);

    TCut andCut = greater5 && less6;

    Long64_t n3 = tree->Draw("y", andCut);

    c3.SaveAs("outputs/03_and_selection.png");

    std::cout << "5 < X < 6: " << n3
              << std::endl;


    // STEP 6: OR condition: X < 5 OR X > 6
    TCanvas c4("c4", "OR Selection", 900, 600);

    TCut orCut = less5 || greater6;

    Long64_t n4 = tree->Draw("y", orCut);

    c4.SaveAs("outputs/04_or_selection.png");

    std::cout << "X < 5 OR X > 6: " << n4
              << std::endl;

    input.Close();

    std::cout << "All graphs saved successfully!"
              << std::endl;
}


// STEP 7: Main function
void tree_cuts()
{
    write_tree();
    apply_cuts();
}
