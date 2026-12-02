
#include "TROOT.h"
#include "TSystem.h"
#include "TRandom.h"
#include "TH1F.h"
#include "THStack.h"
#include "TCanvas.h"

void histogram_stacking()
{
    gROOT->SetBatch(kTRUE);
    gSystem->mkdir("outputs", kTRUE);
    gRandom->SetSeed(24);

    // Create two histograms
    TH1F *hist = new TH1F(
        "hist", "Histogram;X value;Entries", 100, -10, 10
    );

    TH1F *hist2 = new TH1F(
        "hist2", "Histogram 2;X value;Entries", 100, -10, 10
    );

    hist->SetLineColor(kBlue + 1);
    hist2->SetLineColor(kRed + 1);

    // 01 - Empty histogram
    TCanvas *c1 = new TCanvas("c1", "Empty", 900, 650);
    hist->Draw();
    c1->SaveAs("outputs/01_empty_histogram.png");

    // 02 - Gaussian with 5000 entries
    hist->FillRandom("gaus", 5000);

    TCanvas *c2 = new TCanvas("c2", "Gaussian 5000", 900, 650);
    hist->Draw();
    c2->SaveAs("outputs/02_gaussian_5000.png");

    // 03 - Gaussian with 10000 entries
    hist->FillRandom("gaus", 5000);

    TCanvas *c3 = new TCanvas("c3", "Gaussian 10000", 900, 650);
    hist->Draw();
    c3->SaveAs("outputs/03_gaussian_10000.png");

    // 04 - Two histograms with equal entries
    hist2->FillRandom("gaus", 10000);

    TCanvas *c4 = new TCanvas("c4", "Equal Entries", 900, 650);
    hist->Draw();
    hist2->Draw("same");
    c4->SaveAs("outputs/04_overlay_equal_entries.png");

    // 05 - The second histogram exceeds the Y-axis
    hist2->Reset();
    hist2->FillRandom("gaus", 100000);

    TCanvas *c5 = new TCanvas("c5", "Clipped Axis", 900, 650);
    hist->Draw();
    hist2->Draw("same");
    c5->SaveAs("outputs/05_overlay_clipped_axis.png");

    // 06 - Larger histogram drawn first
    hist->Reset();
    hist2->Reset();

    hist->FillRandom("gaus", 100000);
    hist2->FillRandom("gaus", 10000);

    TCanvas *c6 = new TCanvas("c6", "Correct Order", 900, 650);
    hist->Draw();
    hist2->Draw("same");
    c6->SaveAs("outputs/06_overlay_correct_order.png");

    // Prepare histograms for THStack
    hist->Reset();
    hist2->Reset();

    hist->FillRandom("gaus", 10000);
    hist2->FillRandom("gaus", 100000);

    THStack *hstack = new THStack(
        "hstack", "Histogram Stack;X value;Entries"
    );

    hstack->Add(hist);
    hstack->Add(hist2);

    // 07 - Default stacked drawing
    TCanvas *c7 = new TCanvas("c7", "Default Stack", 900, 650);
    hstack->Draw();
    c7->SaveAs("outputs/07_default_stack.png");

    // 08 - Overlap without adding bin contents
    TCanvas *c8 = new TCanvas("c8", "No Stack", 900, 650);
    hstack->Draw("nostack");
    c8->SaveAs("outputs/08_nostack_overlay.png");

    // 09 - Final presentation with descriptive axes
    THStack *finalStack = new THStack(
        "finalStack",
        "Histogram Stack;X value;Entries"
    );

    finalStack->Add(hist);
    finalStack->Add(hist2);

    TCanvas *c9 = new TCanvas("c9", "Final Stack", 900, 650);
    finalStack->SetTitle("Final Histogram Stack");
    finalStack->Draw("nostack");
    c9->SaveAs("outputs/09_final_histogram_stack.png");
}
