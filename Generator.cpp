#include "Generator.hh"

#include "G4GeneralParticleSource.hh"
#include "G4Event.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"

/*
The Generator Constructor provides the particle source.
We can modify the direction, initial velocity, type of particle, and mass of each particle we fire.
**Provided ability to modify these values within the G4 terminal, modifying this code is redundant.
*/
Generator::Generator() {
    particleSource = new G4GeneralParticleSource(); //creates the particle source
}

Generator::~Generator() {
    delete particleSource; //deletes the source to avoid memory leaks
}

void Generator::GeneratePrimaries(G4Event* event) {

    G4ThreeVector start = particleSource->GetCurrentSource()->GetPosDist()->GetCentreCoords(); //finds the starting position of our particle
    G4ThreeVector target(0*mm, 0*mm, 3*mm); //finds the center of our mediums
    G4ThreeVector direction = (target - start).unit(); //calculates the vector needed to always fire towards the center of our mediums

    particleSource->GetCurrentSource()->GetAngDist()->SetParticleMomentumDirection(direction); //sets the particle source to fire the particle at the calculated vector relative to its position
    particleSource->GeneratePrimaryVertex(event); //Generates the starting vertex, and passes the information to the G4 run manager
}