
#include <iostream>

#include "TFile.h"
#include "TTree.h"
#include "TClonesArray.h"
#include "TVector3.h"
#include "TRandom2.h"
#include "TH1D.h"
#include "TCanvas.h"

using namespace std;

// STEP 1: Create and save 3D vectors
void write_vectors()
{
    TFile file("outputs/tclones_array.root", "RECREATE");

    if (file.IsZombie()) {
        cout << "Error: Cannot create ROOT file." << endl;
        return;
    }

    TTree tree("tcl", "TClonesArray of TVector3");

    TClonesArray *arr = new TClonesArray("TVector3", 1000);

    tree.Branch("array", &arr, 32000, 99);

    TRandom2 random(1);

    // Create 100 events
    for (int i = 0; i < 100; i++)
    {
        arr->Clear();

        // Create 1000 vectors per event
        for (int j = 0; j < 1000; j++)
        {
            double x = random.Rndm();
            double y = random.Rndm();
            double z = random.Rndm();

            new ((*arr)[j]) TVector3(x, y, z);
        }

        tree.Fill();
    }

    tree.Write();

    cout << "ROOT file created successfully!" << endl;
    cout << "Events written: " << tree.GetEntries() << endl;

    file.Close();
    delete arr;
}

// STEP 2: Read stored vectors
void read_vectors()
{
    TFile file("outputs/tclones_array.root", "READ");

    if (file.IsZombie()) {
        cout << "Error: Cannot open ROOT file." << endl;
        return;
    }

    TTree *tree = nullptr;
    file.GetObject("tcl", tree);

    if (!tree) {
        cout << "Error: TTree not found." << endl;
        return;
    }

    TClonesArray *arr = new TClonesArray("TVector3", 1000);

    if (tree->SetBranchAddress("array", &arr) < 0) {
        cout << "Error: Cannot read array branch." << endl;
        delete arr;
        return;
    }

    TH1D hx("hx", "X Distribution;X;Entries", 50, 0, 1);
    TH1D hphi("hphi", "Azimuth Angle;Phi (rad);Entries",
             60, 0, 1.6);
    TH1D hcos("hcos", "Cosine of Polar Angle;Cos(theta);Entries",
             50, 0, 1);
    TH1D hperp("hperp", "Transverse Magnitude Squared;Perp2;Entries",
              60, 0, 2);

    hx.SetDirectory(nullptr);
    hphi.SetDirectory(nullptr);
    hcos.SetDirectory(nullptr);
    hperp.SetDirectory(nullptr);

    Long64_t events = tree->GetEntries();
    Long64_t totalVectors = 0;

    // Loop over all stored events
    for (Long64_t i = 0; i < events; i++)
    {
        tree->GetEntry(i);

        int nVectors = arr->GetEntriesFast();

        // Loop over vectors in each event
        for (int j = 0; j < nVectors; j++)
        {
            TVector3 *vec = static_cast<TVector3*>(arr->At(j));

            if (!vec) continue;

            hx.Fill(vec->X());
            hphi.Fill(vec->Phi());
            hcos.Fill(vec->CosTheta());
            hperp.Fill(vec->Perp2());

            // Print first five vectors only
            if (i == 0 && j < 5)
            {
                cout << "Vector " << j + 1
                     << ": X=" << vec->X()
                     << " Y=" << vec->Y()
                     << " Z=" << vec->Z()
                     << endl;
            }

            totalVectors++;
        }
    }

    cout << "\n=== Validation ===" << endl;
    cout << "Total events: " << events << endl;
    cout << "Total vectors: " << totalVectors << endl;

    // STEP 3: Save histograms
    TCanvas canvas("canvas", "TClonesArray Results", 900, 600);

    hx.Draw("HIST");
    canvas.SaveAs("outputs/01_x_distribution.png");

    canvas.Clear();
    hphi.Draw("HIST");
    canvas.SaveAs("outputs/02_phi_distribution.png");

    canvas.Clear();
    hcos.Draw("HIST");
    canvas.SaveAs("outputs/03_cos_theta_distribution.png");

    canvas.Clear();
    hperp.Draw("HIST");
    canvas.SaveAs("outputs/04_perp2_distribution.png");

    tree->ResetBranchAddresses();
    delete arr;

    cout << "All histograms saved successfully!" << endl;
}

// Main function
void tclones_array()
{
    write_vectors();
    read_vectors();
}
