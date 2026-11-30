#include "DataStream.hh"

#include "G4Event.hh"
#include "G4Gamma.hh"
#include "G4Positron.hh"
#include "G4RunManager.hh"
#include "G4Step.hh"
#include "G4StepPoint.hh"
#include "G4SystemOfUnits.hh"
#include "G4Track.hh"
#include "G4VProcess.hh"
#include "G4ios.hh"
#include "G4PrimaryVertex.hh"

#include <mutex>

std::ofstream DataStream::positronOutputFile; //init positronRange .csv
std::ofstream DataStream::comptonOutputFile; //init comptonScattering .csv
std::mutex DataStream::outputMutex; //init mutex
G4bool DataStream::fileInitialized = false; //declare fileInitialized to false

/*
This class controls our data output, with specific function to prevent Geant4's multithreading approach from
overwriting or rewriting data if multiple threads attempt to interact with the same row in our csv file
*/
DataStream::DataStream()
{
    std::lock_guard<std::mutex> lock(outputMutex);

    if (!fileInitialized) { //checks if the file is not initialized
        positronOutputFile.open("positron_range_data.csv"); //opens the positronRange.csv
        comptonOutputFile.open("compton_return_data.csv"); //opens the compton return data.csv

        if (positronOutputFile.is_open()) { //checks if the positron Range .csv was opened
            positronOutputFile //Writes the headers for each column
                << "EventID,TrackID,InitialEnergy_keV,"
                << "Displacement_mm,Tracklength_mm\n";
        }

        if (comptonOutputFile.is_open()) { //checks if the compton return .csv is open
            comptonOutputFile //writes the headers for each column
                << "EventID,TrackID,EnergyBefore_keV,EnergyAfter_keV,"
                << "relativePositionX_mm,relativePositionY_mm,relativePositionZ_mm,"
                << "ScatteringAngle_deg,"
                << "PositionAngle_deg,"
                << "outgoingDirectionAngle_deg\n";
        }

        fileInitialized = true; //after the initializing is complete, update value to true
    }
}

DataStream::~DataStream() = default;

void DataStream::UserSteppingAction(const G4Step* step)
{
    if (!step) {
        return;
    }

    RecordComptonData(step);
    RecordPositronData(step);
}

void DataStream::RecordComptonData(const G4Step* step)
{
    auto track = step->GetTrack(); //gets our track for the step
    auto prePoint = step->GetPreStepPoint(); //gets our pre step point
    auto postPoint = step->GetPostStepPoint(); //gets our post step point

    if (track->GetDefinition() != G4Gamma::Definition()) { //checks if our tracked step is a positron
        return;
    }

    auto process = postPoint->GetProcessDefinedStep();

    if (!process || process->GetProcessName() != "compt") {
        return;
    }

    G4ThreeVector incomingDirection = prePoint->GetMomentumDirection();
    G4ThreeVector outgoingDirection = postPoint->GetMomentumDirection();

    // Only record photons travelling in the negative x direction after
    // the Compton interaction.
    if (outgoingDirection.x() >= 0) {
        return;
    }

    auto event = G4RunManager::GetRunManager()->GetCurrentEvent();

    if (!event) {
        return;
    }


    auto primaryVertex = event->GetPrimaryVertex();

    if(!primaryVertex){
        return;
    }
    G4ThreeVector sourcePosition = primaryVertex->GetPosition();

    G4ThreeVector relativePosition = postPoint->GetPosition() -sourcePosition;

    G4ThreeVector sourceDirection(1.0, 0.0, 0.0);

    G4double scatteringAngle = incomingDirection.angle(outgoingDirection);

    G4double positionAngle = 0.0;

    if(relativePosition.mag2() > 0.0){
        positionAngle = sourceDirection.angle(relativePosition);
    }

    G4double outgoingDirectionAngle = sourceDirection.angle(outgoingDirection);

    G4int eventID = event->GetEventID();

    std::lock_guard<std::mutex> lock(outputMutex);

    if (comptonOutputFile.is_open()) {
        comptonOutputFile
            << eventID << ","
            << track->GetTrackID() << ","
            << prePoint->GetKineticEnergy() / keV << ","
            << postPoint->GetKineticEnergy() / keV << ","
            << relativePosition.x() / mm << ","
            << relativePosition.y()/ mm << ","
            << relativePosition.z() / mm << ","
            << scatteringAngle / deg << ","
            << positionAngle / deg << ","
            << outgoingDirectionAngle / deg
            << "\n";
    }
}

void DataStream::RecordPositronData(const G4Step* step)
{
    auto track = step->GetTrack();
    auto postPoint = step->GetPostStepPoint();
    auto process = postPoint->GetProcessDefinedStep();

    if (!process || process->GetProcessName() != "annihil") {
        return;
    }

    if (track->GetDefinition() != G4Positron::Definition()) {
        return;
    }

    auto event = G4RunManager::GetRunManager()->GetCurrentEvent();

    if (!event) {
        return;
    }

    G4int eventID = event->GetEventID();

    G4ThreeVector initialPos = track->GetVertexPosition();
    G4ThreeVector annihilationPos = postPoint->GetPosition();

    G4double positronRange = (annihilationPos - initialPos).mag();
    G4double tracklength = track->GetTrackLength();
    G4double initialEnergy = track->GetVertexKineticEnergy();

    G4cout << "\n ----- POSITRON RANGE -----" << G4endl;
    G4cout << "Annihilation Detected" << G4endl;

    G4cout << " Track ID: "
           << track->GetTrackID() << G4endl;

    G4cout << " Initial Energy: "
           << initialEnergy / keV << " keV" << G4endl;

    G4cout << " Positron displacement: "
           << positronRange / mm << " mm" << G4endl;

    G4cout << " Total Track Length: "
           << tracklength / mm << " mm" << G4endl;

    std::lock_guard<std::mutex> lock(outputMutex);

    if (positronOutputFile.is_open()) {
        positronOutputFile
            << eventID << ","
            << track->GetTrackID() << ","
            << initialEnergy / keV << ","
            << positronRange / mm << ","
            << tracklength / mm
            << "\n";
    }
}
