
#include "TVector3.h"
#include "TMath.h"
#include <iostream>
#include <iomanip>

using namespace std;

void vector_operations()
{
    const double radToDeg = 180.0 / TMath::Pi();
    const double degToRad = TMath::Pi() / 180.0;

    cout << fixed << setprecision(4);

    // 1. Create a 3D vector
    TVector3 v1(1, 2, 3);

    cout << "=== Cartesian Coordinates ===" << endl;
    cout << "X = " << v1.X() << endl;
    cout << "Y = " << v1.Y() << endl;
    cout << "Z = " << v1[2] << endl;
    v1.Print();

    // 2. Spherical coordinates
    cout << "\n=== Spherical Coordinates ===" << endl;

    double rho = v1.Mag();
    double theta = v1.Theta() * radToDeg;
    double phi = v1.Phi() * radToDeg;

    cout << "Magnitude = " << rho << endl;
    cout << "Theta (degrees) = " << theta << endl;
    cout << "Phi (degrees) = " << phi << endl;

    // 3. Rotate vector around Z-axis by 90 degrees
    cout << "\n=== Rotation Around Z-axis ===" << endl;

    v1.RotateZ(90.0 * degToRad);
    v1.Print();

    // 4. Create another vector using SetX, SetY, SetZ
    cout << "\n=== Second Vector ===" << endl;

    TVector3 v2;
    v2.SetX(4);
    v2.SetY(5);
    v2.SetZ(6);

    v2.Print();

    // 5. Create a vector using spherical coordinates
    cout << "\n=== Vector from Spherical Coordinates ===" << endl;

    TVector3 v3;
    v3.SetZ(10);
    v3.SetTheta(10.0 * degToRad);
    v3.SetPhi(45.0 * degToRad);

    v3.Print();

    // 6. Vector addition
    cout << "\n=== Vector Addition ===" << endl;

    TVector3 v4 = v1 + v2;
    v4.Print();

    // 7. Dot product
    cout << "\n=== Dot Product ===" << endl;

    double dotProduct = v1.Dot(v2);
    cout << "Dot Product = " << dotProduct << endl;

    // 8. Angle between two vectors
    cout << "\n=== Angle Between Vectors ===" << endl;

    double angleRad = v1.Angle(v2);
    double angleDeg = angleRad * radToDeg;

    cout << "Angle (radians) = " << angleRad << endl;
    cout << "Angle (degrees) = " << angleDeg << endl;
}
