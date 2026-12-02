
#include "TCanvas.h"
#include "TProfile.h"
#include "TRandom2.h"
#include <iostream>

void profile_histograms()
{
    // STEP 1: Single data point
    TCanvas *c1 = new TCanvas("c1", "Single Entry", 900, 600);

    TProfile *p1 = new TProfile(
        "p1", "Single Entry Profile", 100, 0, 10
    );

    p1->Fill(1, 4);
    p1->Draw();

    c1->SaveAs("outputs/01_single_entry.png");


    // STEP 2: Two values in the same X bin
    TCanvas *c2 = new TCanvas("c2", "Mean Calculation", 900, 600);

    TProfile *p2 = new TProfile(
        "p2", "Mean of Two Values", 100, 0, 10
    );

    p2->Fill(1, 4);
    p2->Fill(1, 6);

    p2->Draw();

    c2->SaveAs("outputs/02_mean_calculation.png");


    // STEP 3: Generate 100 random Y values
    TRandom2 rng(10);

    TProfile *p3 = new TProfile(
        "p3", "Standard Error of Mean", 100, 0, 10
    );

    TProfile *p4 = new TProfile(
        "p4", "Standard Deviation", 100, 0, 10, "s"
    );

    for (int i = 0; i < 100; i++)
    {
        double y = rng.Rndm();

        p3->Fill(1, y);
        p4->Fill(1, y);
    }

    // Default error bars
    TCanvas *c3 = new TCanvas(
        "c3", "Standard Error", 900, 600
    );

    p3->Draw();
    c3->SaveAs("outputs/03_standard_error.png");


    // STEP 4: Standard deviation error bars
    TCanvas *c4 = new TCanvas(
        "c4", "Standard Deviation", 900, 600
    );

    p4->Draw();
    c4->SaveAs("outputs/04_standard_deviation.png");


    // STEP 5: Random data across the X axis
    TCanvas *c5 = new TCanvas(
        "c5", "Distributed Profile", 900, 600
    );

    TProfile *p5 = new TProfile(
        "p5", "Random Data Profile", 100, 0, 10, "s"
    );

    for (int i = 0; i < 1000; i++)
    {
        double x = rng.Rndm() * 10;
        double y = rng.Rndm();

        p5->Fill(x, y);
    }

    p5->GetXaxis()->SetTitle("X");
    p5->GetYaxis()->SetTitle("Mean Y");

    p5->Draw();

    c5->SaveAs("outputs/05_distributed_profile.png");


    // STEP 6: Print results
    std::cout << "TProfile analysis completed." << std::endl;
    std::cout << "Two-value mean: 5" << std::endl;
    std::cout << "All five graphs saved." << std::endl;
}
