# LensLab

LensLab is a C++ console project that simulates basic camera exposure and lens behavior.

## Features
- Enter aperture, shutter speed, ISO, focal length, and sensor crop factor
- Estimate exposure value (EV at ISO 100)
- Compute full-frame equivalent focal length
- Compute horizontal field of view
- Give simple exposure feedback
- Clean menu-driven terminal interface

## Concepts used
- input validation
- mathematical formulas
- modular programming
- user interface design
- practical engineering-style calculations

## Build
Using g++:
```bash
g++ -std=c++17 -O2 -o LensLab main.cpp
./LensLab
