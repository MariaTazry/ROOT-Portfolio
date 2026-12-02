
import ROOT

# Tutorial 28: PyROOT - Gaussian Histogram

# Run without requiring a graphical display
ROOT.gROOT.SetBatch(True)

# STEP 1: Create a histogram
h1 = ROOT.TH1F(
    "h1",
    "Random Numbers;X;Entries",
    200,
    -5,
    5
)

# STEP 2: Fill with 5000 Gaussian random values
h1.FillRandom("gaus", 5000)

# STEP 3: Create a canvas
c1 = ROOT.TCanvas("c1", "PyROOT Gaussian Histogram", 900, 600)

# STEP 4: Draw the histogram
h1.Draw()
c1.Update()

# STEP 5: Save histogram as PNG
c1.SaveAs("outputs/01_gaussian_histogram.png")

# STEP 6: Save histogram as PDF
c1.Print("outputs/02_gaussian_histogram.pdf")

# STEP 7: Save the histogram in a ROOT file
output_file = ROOT.TFile(
    "outputs/03_gaussian_histogram.root",
    "RECREATE"
)

h1.Write()
output_file.Close()

print("Histogram entries:", int(h1.GetEntries()))
print("PNG, PDF and ROOT files saved successfully!")
