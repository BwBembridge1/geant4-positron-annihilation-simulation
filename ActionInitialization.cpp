#include "ActionInitialization.hh"
#include "Generator.hh"
#include "DataStream.hh"

/*
Builds our actions, ie the particle construction and the stepping action
*/
void ActionInitialization::Build() const {

    SetUserAction(new Generator()); //make generator object
    SetUserAction(new DataStream()); //make steppingaction object
}