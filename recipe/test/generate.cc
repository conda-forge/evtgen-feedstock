// Generate a few Upsilon(4S) decays with Pythia8, Photos++ and Tauola++ enabled
#include "EvtGen/EvtGen.hh"
#include "EvtGenBase/EvtAbsRadCorr.hh"
#include "EvtGenBase/EvtDecayBase.hh"
#include "EvtGenBase/EvtHepMCEvent.hh"
#include "EvtGenBase/EvtMTRandomEngine.hh"
#include "EvtGenBase/EvtPDL.hh"
#include "EvtGenBase/EvtParticle.hh"
#include "EvtGenBase/EvtParticleFactory.hh"
#include "EvtGenBase/EvtRandom.hh"
#include "EvtGenExternal/EvtExternalGenList.hh"

#include <cstdlib>
#include <iostream>
#include <list>
#include <string>

int main()
{
    const std::string data = std::getenv( "EVTGEN_ROOT" );
    EvtMTRandomEngine eng;
    EvtRandom::setRandomEngine( &eng );

    EvtExternalGenList genList( false, "", "gamma", true );
    EvtAbsRadCorr* radCorrEngine = genList.getPhotosModel();
    std::list<EvtDecayBase*> extraModels = genList.getListOfModels();

    EvtGen generator( data + "/DECAY.DEC", data + "/evt.pdl", &eng,
                      radCorrEngine, &extraModels );

    EvtId ups4 = EvtPDL::getId( "Upsilon(4S)" );
    for ( int i = 0; i < 20; i++ ) {
        EvtVector4R pInit( EvtPDL::getMass( ups4 ), 0.0, 0.0, 0.0 );
        EvtParticle* parent = EvtParticleFactory::particleFactory( ups4, pInit );
        parent->setVectorSpinDensity();
        generator.generateDecay( parent );
        EvtHepMCEvent event;
        event.constructEvent( parent );
        if ( event.getEvent()->particles().size() < 3 ) {
            return 1;
        }
        parent->deleteTree();
    }
    // Tauola's Fortran initialisation can STOP the process with status 0
    // before any event is generated, so the test checks for this line
    std::cout << "generated 20 events" << std::endl;
    return 0;
}
