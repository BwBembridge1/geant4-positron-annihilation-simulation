#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "FTFP_BERT.hh"

#include "Detector.hh"
#include "ActionInitialization.hh"

/*
Main method for our project, controls the Run manager initializtions,
 Detector construction, physics simulation model, and GUI visual initialization.
This class then configures the environnment to remove some clutter from the output,
Finally this class then starts the GUI session.
*/
int main(int argc, char** argv) {

    auto runManager = G4RunManagerFactory::CreateRunManager();

    runManager->SetUserInitialization(new ActionInitialization()); //initialize the Action constructor
    runManager->SetUserInitialization(new Detector()); //initialize our detector constructor
    runManager->SetUserInitialization(new FTFP_BERT()); //initialize the physics simulation model constructor
    runManager->Initialize(); //initialize the runManager
    
    auto visManager = new G4VisExecutive(); //Create our GUI 
    visManager->Initialize(); //initialize the GUI manager
    
    
    auto ui = new G4UIExecutive(argc, argv, "Win32"); //Create the functionailty of the GUI


    G4UImanager::GetUIpointer()->ApplyCommand("/run/verbose 0"); //Remove the extra clutter on output
    G4UImanager::GetUIpointer()->ApplyCommand("/process/em/verbose 0"); //"                          "
    // Initialize simulation
    G4UImanager::GetUIpointer()->ApplyCommand("/control/execute vis.mac"); //execute the macro file, and run all macros

    ui->SessionStart(); //starts the GUI

    //deletes GUI, visManager, and runManager to avoid memory leaks
    delete ui;
    delete visManager;
    delete runManager;

    return 0; //exits main 
}