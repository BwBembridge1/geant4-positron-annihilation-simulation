#ifndef DATASTREAM_HH
#define DATASTREAM_HH

#include "G4UserSteppingAction.hh"
#include "G4Types.hh"

#include <fstream>
#include <mutex>

class G4Step;

class DataStream : public G4UserSteppingAction {
public:
    DataStream();
    ~DataStream() override;

    void UserSteppingAction(const G4Step* step) override;

private:
    void RecordComptonData(const G4Step* step);
    void RecordPositronData(const G4Step* step);

    static std::ofstream positronOutputFile;
    static std::ofstream comptonOutputFile;
    static std::mutex outputMutex;
    static G4bool fileInitialized;
};

#endif
