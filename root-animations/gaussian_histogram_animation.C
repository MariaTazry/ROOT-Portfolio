
#include "TCanvas.h"
#include "TH1F.h"
#include "TRandom3.h"
#include "TSystem.h"

void gaussian_histogram_animation()
{
    // Step 1: Create canvas
    TCanvas *c1 = new TCanvas(
        "c_gauss", "Gaussian Histogram Animation", 800, 600
    );

    // Step 2: Create histogram
    TH1F *hist = new TH1F(
        "hist",
        "Gaussian Distribution;Value;Entries",
        100, -5, 5
    );

    // Step 3: Save the empty histogram
    hist->Draw();
    c1->Update();
    c1->SaveAs("outputs/04_empty_histogram.png");

    // Step 4: Random number generator
    TRandom3 r1(3);

    // Step 5: Remove any previous GIF
    gSystem->Unlink("outputs/02_gaussian_growth.gif");

    // Step 6: Fill and animate
    for (int i = 1; i <= 100000; i++)
    {
        double val = r1.Gaus(0, 1);
        hist->Fill(val);

        // Save one frame for every 1000 entries
        if (i % 1000 == 0)
        {
            hist->Fit("gaus", "Q");
            hist->Draw();

            c1->Modified();
            c1->Update();

            c1->Print("outputs/02_gaussian_growth.gif+10");

            // Save an early histogram image
            if (i == 1000)
            {
                c1->SaveAs("outputs/05_histogram_early.png");
            }
        }
    }

    // Step 7: Save final histogram
    c1->SaveAs("outputs/06_histogram_final.png");
}
