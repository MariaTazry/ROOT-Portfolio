
#include <TH1F.h>
#include <TCanvas.h>
#include <TRandom.h>
#include <TAxis.h>
#include <iostream>
#include <fstream>

using namespace std;

// Save each histogram as a separate PNG
void save_plot(TH1F *hist, const char *filename,
               const char *title)
{
    TCanvas canvas("canvas_arithmetic",
                   "Histogram Arithmetic", 850, 600);

    hist->SetTitle(title);
    hist->GetXaxis()->SetTitle("Random value");
    hist->GetYaxis()->SetTitle("Bin content");
    hist->SetLineWidth(2);

    hist->Draw("HIST");
    canvas.SaveAs(filename);
}

void histogram_arithmetic()
{
    gRandom->SetSeed(12345);

    // Create two Gaussian histograms
    TH1F hist1("hist1", "Histogram 1", 100, -10, 10);
    TH1F hist2("hist2", "Histogram 2", 100, -10, 10);

    hist1.Sumw2();
    hist2.Sumw2();

    hist1.FillRandom("gaus", 5000);
    hist2.FillRandom("gaus", 5000);

    // 1. Original Gaussian histogram
    save_plot(&hist1,
              "outputs/01_original_gaussian.png",
              "Original Gaussian Histogram");

    // 2. Positive scaling by 10
    TH1F *scaled10 = (TH1F*)hist1.Clone("scaled10");
    scaled10->Scale(10.0);

    save_plot(scaled10,
              "outputs/02_scaled_x10.png",
              "Histogram Scaled by 10");

    // 3. Negative scaling by -10
    TH1F *negative = (TH1F*)hist1.Clone("negative");
    negative->Scale(-10.0);

    save_plot(negative,
              "outputs/03_scaled_minus10.png",
              "Histogram Scaled by -10");

    // 4. Normalize by number of entries
    TH1F *normalized = (TH1F*)hist1.Clone("normalized");
    normalized->Scale(1.0 / hist1.GetEntries());

    save_plot(normalized,
              "outputs/04_normalized_entries.png",
              "Histogram Normalized by Entries");

    // 5. Normalize maximum bin height to 1
    TH1F *maxnorm = (TH1F*)hist1.Clone("maxnorm");
    maxnorm->Scale(1.0 / hist1.GetMaximum());

    save_plot(maxnorm,
              "outputs/05_normalized_maximum.png",
              "Histogram Normalized by Maximum");

    // 6. Add two histograms
    TH1F *added = (TH1F*)hist1.Clone("added");
    added->Add(&hist2);

    save_plot(added,
              "outputs/06_histogram_addition.png",
              "Addition of Two Histograms");

    // 7. Repeated addition of the same histogram
    TH1F *repeated = (TH1F*)hist1.Clone("repeated");

    for (int i = 0; i < 4; i++)
    {
        repeated->Add(&hist2);
    }

    save_plot(repeated,
              "outputs/07_repeated_addition.png",
              "Repeated Histogram Addition");

    // 8. Subtract histogram 2 from histogram 1
    TH1F *subtracted = (TH1F*)hist1.Clone("subtracted");
    subtracted->Add(&hist2, -1.0);

    save_plot(subtracted,
              "outputs/08_histogram_subtraction.png",
              "Histogram Subtraction");

    // 9. Divide histogram 1 by histogram 2
    TH1F *divided = (TH1F*)hist1.Clone("divided");
    divided->Divide(&hist2);

    save_plot(divided,
              "outputs/09_histogram_division.png",
              "Histogram Division");

    // 10. Multiply two histograms
    TH1F *multiplied = (TH1F*)hist1.Clone("multiplied");
    multiplied->Multiply(&hist2);

    save_plot(multiplied,
              "outputs/10_histogram_multiplication.png",
              "Histogram Multiplication");

    // Save numerical validation results
    ofstream report("outputs/summary.txt");

    report << "CERN ROOT - Histogram Arithmetic\n";
    report << "--------------------------------\n";
    report << "Original entries: "
           << hist1.GetEntries() << "\n";
    report << "Second histogram entries: "
           << hist2.GetEntries() << "\n";
    report << "Normalized bin sum: "
           << normalized->Integral() << "\n";
    report << "Normalized maximum: "
           << maxnorm->GetMaximum() << "\n";
    report << "Addition entries: "
           << added->GetEntries() << "\n";
    report << "Repeated addition entries: "
           << repeated->GetEntries() << "\n";
    report << "\nRepeated addition reuses histogram 2.\n";
    report << "It does not create independent data.\n";

    report.close();

    cout << "All 10 histogram plots saved!" << endl;
    cout << "Validation summary saved!" << endl;

    delete scaled10;
    delete negative;
    delete normalized;
    delete maxnorm;
    delete added;
    delete repeated;
    delete subtracted;
    delete divided;
    delete multiplied;
}
