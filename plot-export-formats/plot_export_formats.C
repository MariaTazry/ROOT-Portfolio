
#include <TCanvas.h>
#include <TF1.h>
#include <TMath.h>
#include <TAxis.h>

void plot_export_formats()
{
    // Create the original canvas
    TCanvas *c1 = new TCanvas(
        "c1", "Function Export", 800, 600
    );

    // Damped sine wave from Tutorial 12
    TF1 *func = new TF1(
        "func",
        "exp(-[1]*x)*[0]*sin(x)",
        0,
        10*TMath::Pi()
    );

    func->SetParameter(0, 1);
    func->SetParameter(1, 0.1);

    // Remove title and set axis labels
    func->SetTitle("");
    func->GetXaxis()->SetTitle("Time (a.u.)");
    func->GetYaxis()->SetTitle("Amplitude");

    func->SetLineColor(kRed);
    func->SetLineWidth(2);
    func->SetNpx(1000);

    // Draw the function
    func->Draw();
    c1->Update();

    // Export original canvas
    c1->Print("outputs/01_function.png");
    c1->Print("outputs/02_function.pdf");
    c1->Print("outputs/03_function.tex");

    // Resize canvas to 400 x 400
    c1->SetCanvasSize(400, 400);

    // Increase left margin
    c1->SetLeftMargin(0.15);
    c1->Modified();
    c1->Update();

    // Export resized canvas
    c1->Print("outputs/04_square_canvas.png");
    c1->Print("outputs/05_square_canvas.pdf");
    c1->Print("outputs/06_square_canvas.tex");
}
