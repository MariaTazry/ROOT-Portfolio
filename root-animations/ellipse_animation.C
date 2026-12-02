
#include "TCanvas.h"
#include "TEllipse.h"
#include "TSystem.h"

void ellipse_animation()
{
    // Step 1: Create a square canvas
    TCanvas *c1 = new TCanvas("c1", "Moving Ellipse", 500, 500);

    // Step 2: Create an ellipse at the centre
    TEllipse *el = new TEllipse(0.5, 0.5, 0.1, 0.1);

    // Step 3: Draw an outline
    el->SetFillStyle(0);
    el->Draw();
    c1->Update();
    c1->SaveAs("outputs/01_ellipse_outline.png");

    // Step 4: Fill the ellipse with black
    el->SetFillColor(kBlack);
    el->SetFillStyle(1001);
    c1->Modified();
    c1->Update();
    c1->SaveAs("outputs/02_ellipse_filled.png");

    // Step 5: Remove an existing GIF
    gSystem->Unlink("outputs/01_moving_ellipse.gif");

    // Step 6: Animate the ellipse
    for (int i = 0; i < 50; i++)
    {
        el->SetX1(0.20 + i * 0.012);

        c1->Modified();
        c1->Update();

        // Add each frame to the GIF
        c1->Print("outputs/01_moving_ellipse.gif+10");
    }

    // Step 7: Save the final position
    c1->SaveAs("outputs/03_ellipse_final.png");
}
