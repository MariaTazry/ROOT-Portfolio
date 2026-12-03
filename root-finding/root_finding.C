
#include "TF1.h"
#include "TCanvas.h"
#include "TLine.h"
#include "Math/RootFinder.h"

#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

void root_finding()
{
    // 1. Define the function
    TF1 *f = new TF1("f", "[0]*cos([1]+x)", -5, 5);

    f->SetParameter(0, 1);
    f->SetParameter(1, 1);
    f->SetTitle("Finding Roots of cos(1+x);x;f(x)");
    f->SetLineColor(kRed+1);
    f->SetLineWidth(3);
    f->SetNpx(1000);
    f->SetMinimum(-1.25);
    f->SetMaximum(1.25);

    // 2. Create canvas
    TCanvas *c1 = new TCanvas("c1", "Root Finding", 900, 600);

    f->Draw();
    c1->SaveAs("outputs/01_function_only.png");

    // 3. Draw horizontal y = 0 line
    TLine *baseline = new TLine(-5, 0, 5, 0);
    baseline->SetLineStyle(2);
    baseline->Draw();

    // 4. Initialize root finder
    ROOT::Math::RootFinder finder;

    // 5. Find the first root
    if (!finder.Solve(*f, -5, 0)) {
        cout << "First root search failed!" << endl;
        return;
    }

    double root1 = finder.Root();
    cout << "First root = " << root1 << endl;

    TLine *l1 = new TLine(root1, -1.2, root1, 1.2);
    l1->SetLineColor(kBlue);
    l1->SetLineWidth(2);
    l1->Draw();

    c1->SaveAs("outputs/02_first_root.png");

    // 6. Find the second root
    if (!finder.Solve(*f, 0, 2)) {
        cout << "Second root search failed!" << endl;
        return;
    }

    double root2 = finder.Root();
    cout << "Second root = " << root2 << endl;

    TLine *l2 = new TLine(root2, -1.2, root2, 1.2);
    l2->SetLineColor(kBlue);
    l2->SetLineWidth(2);
    l2->Draw();

    c1->SaveAs("outputs/03_two_roots.png");

    // 7. Find the third root
    if (!finder.Solve(*f, 3, 5)) {
        cout << "Third root search failed!" << endl;
        return;
    }

    double root3 = finder.Root();
    cout << "Third root = " << root3 << endl;

    TLine *l3 = new TLine(root3, -1.2, root3, 1.2);
    l3->SetLineColor(kBlue);
    l3->SetLineWidth(2);
    l3->Draw();

    c1->SaveAs("outputs/04_all_roots.png");
    c1->SaveAs("outputs/04_all_roots.pdf");

    // 8. Save numerical results
    ofstream out("outputs/root_results.txt");

    out << fixed << setprecision(8);
    out << "Function: cos(1+x)" << endl;
    out << "Search domain: [-5, 5]" << endl;
    out << "First root:  " << root1 << endl;
    out << "Second root: " << root2 << endl;
    out << "Third root:  " << root3 << endl;

    out << "\nNumerical validation:" << endl;
    out << "f(root1) = " << f->Eval(root1) << endl;
    out << "f(root2) = " << f->Eval(root2) << endl;
    out << "f(root3) = " << f->Eval(root3) << endl;

    out.close();

    cout << "All roots calculated successfully!" << endl;
    cout << "Results saved in outputs/" << endl;
}
