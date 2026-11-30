#ifndef DETECTOR_HH
#define DETECTOR_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4GenericMessenger.hh"
#include "G4SystemOfUnits.hh"

class G4VPhysicalVolume;

class Detector : public G4VUserDetectorConstruction {
    
    public:
    Detector();
        G4VPhysicalVolume* Construct() override;

    private:
        G4double tissueSizeX = 3.0;
        G4double tissueSizeY = 3.0;
        G4double tissueSizeZ = 3.0;

        G4double bloodSizeX = 2.0;
        G4double bloodSizeY = 2.0;
        G4double bloodSizeZ = 2.0;

        G4double boneSizeX = 1.0;
        G4double boneSizeY = 1.0;
        G4double boneSizeZ = 1.0;

        G4GenericMessenger* messenger = nullptr;
    
};
#endif