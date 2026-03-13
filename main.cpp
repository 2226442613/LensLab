---

## main.cpp
```cpp
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>

using namespace std;

class LensLab {
private:
    static constexpr double FULL_FRAME_SENSOR_WIDTH_MM = 36.0;

    static double log2custom(double x) {
        return log(x) / log(2.0);
    }

public:
    static double computeEV100(double aperture, double shutterSeconds) {
        return log2custom((aperture * aperture) / shutterSeconds);
    }

    static double computeEquivalentFocalLength(double focalLength, double cropFactor) {
        return focalLength * cropFactor;
    }

    static double computeSensorWidth(double cropFactor) {
        return FULL_FRAME_SENSOR_WIDTH_MM / cropFactor;
    }

    static double computeHorizontalFOV(double focalLength, double sensorWidth) {
        double radians = 2.0 * atan(sensorWidth / (2.0 * focalLength));
        return radians * 180.0 / M_PI;
    }

    static string exposureAdvice(double ev100, double iso) {
        double effectiveExposure = ev100 - log2custom(iso / 100.0);

        if (effectiveExposure < 5.0) {
            return "Low-light setup. Good for dim scenes, but watch out for blur and noise.";
        } else if (effectiveExposure < 10.0) {
            return "Balanced exposure range. Suitable for many indoor and overcast scenes.";
        } else if (effectiveExposure < 15.0) {
            return "Bright-scene setup. Suitable for daylight and well-lit environments.";
        } else {
            return "Very bright-scene setup. You may need ND filtering or faster shutter control outdoors.";
        }
    }

    static void runSimulation() {
        double aperture = 0.0;
        double shutterSeconds = 0.0;
        double iso = 0.0;
        double focalLength = 0.0;
        double cropFactor = 1.0;

        cout << "\n===== LensLab Camera Exposure / Lens Simulator =====\n";

        cout << "Enter aperture f-number (example 2.8): ";
        cin >> aperture;
        if (cin.fail() || aperture <= 0.0) {
            throw runtime_error("Invalid aperture.");
        }

        cout << "Enter shutter time in seconds (example 0.008 for 1/125): ";
        cin >> shutterSeconds;
        if (cin.fail() || shutterSeconds <= 0.0) {
            throw runtime_error("Invalid shutter speed.");
        }

        cout << "Enter ISO (example 100, 400, 800): ";
        cin >> iso;
        if (cin.fail() || iso <= 0.0) {
            throw runtime_error("Invalid ISO.");
        }

        cout << "Enter focal length in mm: ";
        cin >> focalLength;
        if (cin.fail() || focalLength <= 0.0) {
            throw runtime_error("Invalid focal length.");
        }

        cout << "Enter crop factor (1.0 for full frame, 1.5 APS-C, 2.0 Micro Four Thirds): ";
        cin >> cropFactor;
        if (cin.fail() || cropFactor <= 0.0) {
            throw runtime_error("Invalid crop factor.");
        }

        double ev100 = computeEV100(aperture, shutterSeconds);
        double equivFocal = computeEquivalentFocalLength(focalLength, cropFactor);
        double sensorWidth = computeSensorWidth(cropFactor);
        double hfov = computeHorizontalFOV(focalLength, sensorWidth);

        cout << fixed << setprecision(2);
        cout << "\n----- Results -----\n";
        cout << "Aperture: f/" << aperture << "\n";
        cout << "Shutter speed: " << shutterSeconds << " s\n";
        cout << "ISO: " << iso << "\n";
        cout << "Focal length: " << focalLength << " mm\n";
        cout << "Crop factor: " << cropFactor << "\n";
        cout << "EV100 estimate: " << ev100 << "\n";
        cout << "Full-frame equivalent focal length: " << equivFocal << " mm\n";
        cout << "Approximate sensor width: " << sensorWidth << " mm\n";
        cout << "Horizontal field of view: " << hfov << " degrees\n";
        cout << "Exposure advice: " << exposureAdvice(ev100, iso) << "\n";
        cout << "-------------------\n";
    }

    static void showReferenceGuide() {
        cout << "\n===== Quick Reference =====\n";
        cout << "Common apertures: f/1.4, f/2, f/2.8, f/4, f/5.6, f/8, f/11\n";
        cout << "Common shutters: 1/1000, 1/500, 1/125, 1/60, 1/30, 1 sec\n";
        cout << "Common ISO: 100, 200, 400, 800, 1600, 3200\n";
        cout << "Crop factor examples:\n";
        cout << "  Full Frame = 1.0\n";
        cout << "  APS-C      = 1.5 or 1.6\n";
        cout << "  Micro 4/3  = 2.0\n";
        cout << "===========================\n";
    }
};

int main() {
    int choice = 0;

    while (true) {
        cout << "\n========== LensLab ==========\n";
        cout << "1. Run camera simulation\n";
        cout << "2. Show quick reference guide\n";
        cout << "3. Quit\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            continue;
        }

        try {
            if (choice == 1) {
                LensLab::runSimulation();
            } else if (choice == 2) {
                LensLab::showReferenceGuide();
            } else if (choice == 3) {
                cout << "Goodbye.\n";
                break;
            } else {
                cout << "Please choose a valid option.\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    return 0;
}
