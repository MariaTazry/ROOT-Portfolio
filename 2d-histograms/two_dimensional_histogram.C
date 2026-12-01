
#include <TCanvas.h>
#include <TH2F.h>
#include <TRandom.h>
#include <TStyle.h>
#include <TColor.h>
#include <TAxis.h>
#include <TSystem.h>
#include <iostream>

void two_dimensional_histogram()
{
    // Create output directory
    gSystem->mkdir("outputs", kTRUE);

    // STEP 1: Create canvas
    TCanvas *c1 = new TCanvas(
        "c1", "2D Gaussian Histogram", 950, 720
    );

    c1->SetLeftMargin(0.13);
    c1->SetRightMargin(0.20);
    c1->SetBottomMargin(0.12);

    // STEP 2: Create a 2D histogram
    TH2F *hist = new TH2F(
        "hist", "Histogram",
        100, -1, 1,
        100, -1, 1
    );

    // Save empty histogram
    hist->Draw();
    c1->Update();
    c1->SaveAs("outputs/01_empty_histogram.png");

    // STEP 3: Hide statistics box
    hist->SetStats(0);

    // STEP 4: Generate Gaussian random numbers
    TRandom rng(10);

    // Generate 1 million events
    for (int i = 0; i < 1000000; i++)
    {
        double x = rng.Gaus();
        double y = rng.Gaus();

        hist->Fill(x, y);
    }

    // STEP 5: Draw scatter plot
    c1->Clear();
    hist->Draw("SCAT");
    c1->Update();
    c1->SaveAs("outputs/02_scatter_1M.png");

    // STEP 6: Draw colored histogram
    gStyle->SetPalette(kBird);

    c1->Clear();
    hist->Draw("COLZ");
    c1->Update();
    c1->SaveAs("outputs/03_colz_histogram.png");

    // STEP 7: Apply rainbow palette
    gStyle->SetPalette(kRainBow);

    c1->Clear();
    hist->Draw("COLZ");
    c1->Update();
    c1->SaveAs("outputs/04_rainbow_palette.png");

    // STEP 8: Increase contour levels
    hist->SetContour(1000);

    c1->Clear();
    hist->Draw("COLZ");
    c1->Update();
    c1->SaveAs("outputs/05_smooth_contours.png");

    // STEP 9: Increase total events to 10 million
    for (int i = 1000000; i < 10000000; i++)
    {
        double x = rng.Gaus();
        double y = rng.Gaus();

        hist->Fill(x, y);
    }

    c1->Clear();
    hist->Draw("COLZ");
    c1->Update();
    c1->SaveAs("outputs/06_gaussian_10M.png");

    // STEP 10: Set axis titles
    hist->GetXaxis()->SetTitle("x [cm]");
    hist->GetYaxis()->SetTitle("y [cm]");
    hist->GetZaxis()->SetTitle("Entries");

    hist->GetXaxis()->SetTitleOffset(1.2);
    hist->GetYaxis()->SetTitleOffset(1.4);
    hist->GetZaxis()->SetTitleOffset(1.3);

    // STEP 11: Save final histogram
    c1->Clear();
    hist->Draw("COLZ");
    c1->Modified();
    c1->Update();

    c1->SaveAs("outputs/07_final_2d_histogram.png");

    std::cout << "Total events generated: "
              << hist->GetEntries() << std::endl;

    std::cout << "All 7 PNG files saved successfully!"
              << std::endl;
}
