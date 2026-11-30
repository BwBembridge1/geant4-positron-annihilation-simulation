#include "Detector.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4Iontable.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4Isotope.hh"
#include "G4Element.hh"
#include "G4Material.hh"
#include <fstream>
#include <string>
/*
Detector Contructor, builds the defined materials list for use by the G4RunManager.
Places objects in our space, defines the object type, defines custom elements.
Allows construction of our 3d space.
*/
Detector::Detector(){
    std::ifstream config("geometry.txt"); //read in the geomtry txt file

    std::string parameter; //set the string as parameter
    G4double value; //set the number as a double as value

    while (config >> parameter >> value){ //while there is still text unread in file

        if(parameter == "tissueX") {  //check if parameter is X value, then set as tissueSize
            tissueSizeX = value * mm;
        }
        else if (parameter == "tissueY"){ //check y value repeat process as previous
            tissueSizeY = value * mm;
        }
        else if(parameter == "tissueZ"){ //check z value repeat process
            tissueSizeZ = value * mm;
        }
        else if(parameter == "blood_contrastX"){
            bloodSizeX = value * mm;
        }
        else if(parameter == "blood_contrastY"){
            bloodSizeY = value * mm;
        }
        else if(parameter == "blood_contrastZ"){
            bloodSizeZ = value * mm;
        }
        else if(parameter == "boneX"){
            boneSizeX = value * mm;
        }
        else if(parameter == "boneY"){
            boneSizeY = value * mm;
        }
        else if(parameter == "boneZ"){
            boneSizeZ = value * mm;
        }
    }
}
G4VPhysicalVolume* Detector::Construct() {
    G4cout << "DETECTOR CONSTRUCT CALLED" << G4endl; //debug line
    auto nist = G4NistManager::Instance();  //initializes the NIST manager


    //Flourine 18 (Contrast Dye)
    auto isotope = new G4Isotope("FLOURINE-18",9,18,18.000937*g/mole); //Creates a custom flourine isotope (Flourine-18)

    auto  blood = nist->FindOrBuildMaterial("G4_BLOOD_ICRP"); //Creates the blood material

    auto flourine18 = new G4Element("Flourine-18", "F18", 1); //Converts isotope to element, is needed to create a custom material within G4
        
    flourine18->AddIsotope(isotope, 100*perCent); // assigns flourine18 to be 100% of our isotope

    G4double contrastFraction = 0.01; //defines the percentage of flourine-18 within our custom material, set to default of 1%

    auto bloodContrast = new G4Material("Contrast_Blood", blood->GetDensity(), blood->GetNumberOfElements() +1); //creates the custom material

    auto elements = blood->GetElementVector(); 
    auto fractions = blood->GetFractionVector();

    for(size_t i=0; i < blood->GetNumberOfElements(); i++){ //loops for number of elements in blood to add into our custom material, essentially confirming all properties have been added

        bloodContrast->AddElement(
            const_cast<G4Element*>((*elements)[i]), //Forces G4 to recognize G4element, and add the elements appropriately
            fractions[i] * (1.0 - contrastFraction) //adds the proper proportions of each element
        );
    
    }
    bloodContrast->AddElement(flourine18, contrastFraction); //Finalize the creation of the blood with contrast dye

    auto air = nist->FindOrBuildMaterial("G4_AIR"); //initialize the air material, which serves as the bounds of our 3d space
    auto tissue = nist->FindOrBuildMaterial("G4_TISSUE_SOFT_ICRP"); //initialize the soft tissue material, which is the shell around our blood contrast
    auto bone = nist->FindOrBuildMaterial("G4_BONE_CORTICAL_ICRP");


    auto solidAir = new G4Box("Air", 10*mm, 10*mm, 10*mm); //Define the size: 20mm,20mm,20mm of air

    auto solidTissue = new G4Box("Human Tissue", tissueSizeX*mm, tissueSizeY*mm, tissueSizeZ*mm); //define soft tissue size: default 6mm,6mm,6mm
    auto solidBloodContrast = new G4Box("Blood_Contrast", bloodSizeX*mm, bloodSizeY*mm, bloodSizeZ*mm);//define blood contrast size: 4mm,4mm,4mm

    auto solidBone = new G4Box("Human Bone", boneSizeX*mm, boneSizeY*mm, boneSizeZ*mm);

    auto logicAir = new G4LogicalVolume(solidAir, air, "Air");//define the logic for the air medium
    auto logicTissue = new G4LogicalVolume(solidTissue, tissue, "Human Tissue"); //defines the logic for soft tissue medium
    auto logicBloodContrast = new G4LogicalVolume(solidBloodContrast,bloodContrast, "Blood_Contrast"); //defines the logic for the blood contrast medium
    auto logicBone = new G4LogicalVolume(solidBone, bone, "Human Bone");


    auto physAir = new G4PVPlacement( //places our air box into the space
        nullptr, G4ThreeVector(),
        logicAir, "Air",
        nullptr, false, 0
    );

    auto tissueVis = new G4VisAttributes(G4Colour(0.85,0.79,0.65, 0.5)); //cosmetic to help identify the soft tissue medium in the visual
    tissueVis->SetVisibility(true);
    tissueVis->SetForceWireframe(true);
    logicTissue->SetVisAttributes(tissueVis);


    new G4PVPlacement(// Places the soft tissue medium inside the air box
        nullptr, G4ThreeVector(0*mm, 0*mm, 3*mm),
        logicTissue, "Human Soft Tissue",
        logicAir, false, 0
    );
    
    auto bloodVis = new G4VisAttributes(// cosmetic to identify the blood contrast in our space
        G4Colour(1.0, 0.0, 0.0, 0.4)
    );
    bloodVis->SetVisibility(true);
    bloodVis->SetForceSolid(true);
    logicBloodContrast->SetVisAttributes(bloodVis);

    new G4PVPlacement(// places the blood contrast inside the soft tissue medum, creating a nested medium
        nullptr, G4ThreeVector(),
        logicBloodContrast,
        "Blood With Contrast",
        logicTissue, false, 0
    );
    new G4PVPlacement(
        nullptr, G4ThreeVector(),
        logicBone,
        "Human Bone",
        logicBloodContrast, false , 0
    );
    
    return physAir; //returns the space defined as all air with nested mediums
}