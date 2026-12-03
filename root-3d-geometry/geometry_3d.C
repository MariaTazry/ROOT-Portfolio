
#include <TCanvas.h>
#include <TGeoManager.h>
#include <TGeoMaterial.h>
#include <TGeoMedium.h>
#include <TGeoMatrix.h>
#include <TGLViewer.h>
#include <TPolyLine3D.h>
#include <TSystem.h>
#include <TPad.h>
#include <TString.h>
#include <iostream>

using namespace std;

void geometry_3d(Int_t stage = 5, Bool_t use_ogl = kTRUE)
{
    if (stage < 1 || stage > 5) {
        cout << "Choose a stage from 1 to 5." << endl;
        return;
    }

    gSystem->mkdir("outputs", kTRUE);

    // Create ROOT canvas
    TCanvas *c1 = new TCanvas(
        "c1", "3D Geometry Visualization", 900, 700
    );

    // Create geometry manager
    TGeoManager *man = new TGeoManager(
        "geometry", "ROOT 3D Geometry"
    );

    // Define a simple medium
    TGeoMaterial *mat =
        new TGeoMaterial("Vacuum", 0, 0, 0);

    TGeoMedium *medium =
        new TGeoMedium("Vacuum", 1, mat);

    // Stage 1: World volume
    TGeoVolume *top =
        man->MakeBox("TOP", medium, 10, 10, 10);

    man->SetTopVolume(top);

    top->SetVisibility(stage == 1 ? kTRUE : kFALSE);

    // Stage 2: First box
    if (stage >= 2) {
        TGeoVolume *box =
            man->MakeBox("BOX", medium, 1, 1, 0.2);

        box->SetLineColor(kGreen + 1);

        top->AddNode(box, 0);

        // Stage 3: Rotated and translated box
        if (stage >= 3) {
            TGeoHMatrix *trans_rot =
                new TGeoHMatrix("TRANSROT");

            trans_rot->RotateX(45.0);
            trans_rot->SetDz(2.0);

            top->AddNode(box, 1, trans_rot);
        }
    }

    // Stage 4: Add a hollow tube
    if (stage >= 4) {
        TGeoVolume *tube =
            man->MakeTube(
                "TUBE", medium, 0.5, 1.0, 1.0
            );

        tube->SetLineColor(kOrange + 2);

        top->AddNode(tube, 2);
    }

    // Finalize geometry
    man->CloseGeometry();

    // Draw wireframe geometry
    top->Draw();

    TPolyLine3D *line = nullptr;

    // Stage 5: Add a 3D trajectory
    if (stage >= 5) {
        line = new TPolyLine3D(3);

        line->SetPoint(0, 0, 0, 0);
        line->SetPoint(1, 1, 1, 1);
        line->SetPoint(2, 0, 0, 2);

        line->SetLineColor(kRed);
        line->SetLineWidth(3);

        line->Draw("same");
    }

    c1->Modified();
    c1->Update();

    const char *names[] = {
        "",
        "world_volume",
        "single_box",
        "rotated_box",
        "box_and_tube",
        "final_trajectory"
    };

    TString base = Form(
        "outputs/%02d_%s", stage, names[stage]
    );

    // Save wireframe image
    TString wirefile = base + "_wireframe.png";

    c1->SaveAs(wirefile.Data());

    cout << "Saved: " << wirefile << endl;

    // Draw and save OpenGL image
    if (use_ogl && stage >= 2) {
        c1->cd();

        top->Draw("ogl");

        if (line) {
            line->Draw("same");
        }

        c1->Modified();
        c1->Update();

        gSystem->ProcessEvents();

        TGLViewer *viewer =
            dynamic_cast<TGLViewer*>(
                gPad->GetViewer3D("ogl")
            );

        if (viewer) {
            TString glfile = base + "_opengl.png";

            if (viewer->SavePicture(glfile)) {
                cout << "Saved: "
                     << glfile << endl;
            } else {
                cout << "OpenGL image save failed."
                     << endl;
            }
        } else {
            cout << "OpenGL viewer unavailable."
                 << endl;
        }
    }

    cout << "Stage " << stage
         << " completed." << endl;
}
