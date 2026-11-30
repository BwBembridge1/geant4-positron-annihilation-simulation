positron-particle-simulation

Overview:
This project was made to model the interaction of a positron and a soft tissue medium. It includes the simulation, rendering, and calculations of the particle interactions.

Technology
- C++
- Geant 11.4
- Make 4.5.1
- Visual Studio 2026 (ver 18.x)
- MSVC compiler
- Powershell for Developers

Features:
- 3D environnment, containing air and soft tissue.
- General Particle Source (GPS), configuring primary particles
- Configurable starting particle location
- Visualization of particle Trajectories
- Calculation, and report on positron annhilation incidents

Physics:
- FTFP_BERT physics dataset

Requirements:
- Geant4 11.4, or other compatible install
- CMake 4.5.1 or other compatible version
- C++ compiler (Visual Studio 2026)

Configuration:

- Configure CMake : >>> cmake -S . -B build
- Compile : >>> cmake --build build --config Release
- Run : >>> .\build\Release\GeantIV.exe

Useful Commands (Use in G4 terminal):
- /run/beamOn n (Fires n particles from particle source)
- /gps/pos/centre x y z mm (Changes the position of particle source to these coordinates, mm forces units in millimeteres)


Structure:
- main.cpp -> Simulation initialization and runManager
- Detector.cpp/hh -> Geometry and Material creation
- Generator.cpp/hh -> Particle generation
- SteppingAction.cpp/hh ->  Particle Tracking -> Defunct, now is handled by Datastream.cpp/hh
- ActionInitialization.cpp/hh -> Registration of simulation
- vis.mac -> macro configuration and visual configuration

Status:
- Project is in an early release state, fundamentals work however codebase is not clean or well organized. Also missing comments and proper documentation.
- Will be updated semi regularly

Updates:
- New Release 2.0:
- adds DataStrean.cpp / DataStream.hh -> Consolidates the data output into a singular file, adds compton scattering return
- adds comments to files
- adds geometry.txt -> allows configurable medium sizes
- adds blood_contrast medium -> custom built from G4_blood_ICRP and a custom flourine-18 isotope
- Configured blood medium to look like blood
- adds bone medium -> built from G4_bone_ICRP
- configured bone medium to have a white outline of its medium space
- added configurable sizes for new mediums
- Cleaned up code, and made more readable
- removed SteppingAction.cpp and SteppingAction.hh and consolidated into DataStream.cpp / DataStream.hh
- DataStream.cpp now outputs two .csv files of name positron_range_data.csv & compton_return_data.csv

License:
- This projet utilizes the Geant4 software is is licensed for open source use under the Geant4 Software License, which can be found here:
 https://geant4.web.cern.ch/download/license.

 - We greatly appreciate the dedication and indivudals who contributed to the creation of Geant4. Without them this project would not have been possible.

 - This project is licensed under the MIT license, free for open source use.