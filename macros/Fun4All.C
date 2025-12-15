#ifndef FUN4ALL_C
#define FUN4ALL_C

#include "Calo_Calib.C"
#include <HIJetReco.C>
#include <QA.C>

#include <ffamodules/CDBInterface.h>

#include <fun4all/Fun4AllServer.h>
#include <fun4all/Fun4AllDstInputManager.h>
#include <fun4all/Fun4AllRunNodeInputManager.h>
#include <fun4all/Fun4AllUtils.h>

#include <phool/recoConsts.h>

#include <mbd/MbdReco.h>
#include <epd/EpdReco.h>
#include <zdcinfo/ZdcReco.h>
#include <globalvertex/GlobalVertexReco.h>


#include <anatreewriter/TreeWriter.h>


R__LOAD_LIBRARY( libfun4all.so )
R__LOAD_LIBRARY( libffamodules.so )
R__LOAD_LIBRARY( libcalotrigger.so )
R__LOAD_LIBRARY( libmbd.so )
R__LOAD_LIBRARY( libepd.so )
R__LOAD_LIBRARY( libzdcinfo.so )
R__LOAD_LIBRARY( libglobalvertex.so )
R__LOAD_LIBRARY( libanatreewriter.so )

namespace HIJETS
{ 
    // additional params 
    
    std::vector< float > Rs = { 0.2, 0.3, 0.4, 0.5 }; 
    TowerJetInput * TowerInput (Jet::SRC src) {   
        auto input = new TowerJetInput(src, HIJETS::tower_prefix);
        input->set_GlobalVertexType(HIJETS::vertex_type);
        return input;
    };

    std::vector< Jet::SRC > raw_tower_inputs = {
        Jet::CEMC_TOWERINFO_RETOWER,
        Jet::HCALIN_TOWERINFO,
        Jet::HCALOUT_TOWERINFO
    };

    
    std::string JetNode( const float R, const bool sub = true){
        if (sub) {
            return Form("%s_TowerInfo_r0%d_Sub1", HIJETS::algo_prefix.c_str(), static_cast<int>(R * 10));
        } else {
            return Form("%s_TowerInfo_r0%d", HIJETS::algo_prefix.c_str(), static_cast<int>(R * 10));
        }
    };


};

namespace SETTINGS
{
    bool IS_SIM = false;
    bool IS_DATA = false;
    bool FIT_WAVEFORMS = false;
    bool CALIBRATE_CALO = false;
};


void Fun4All ( 
    const int nEvents = 2000,
    const std::string & infile = "/sphenix/lustre01/sphnxpro/production2/run3pp/physics/calofitting/new_newcdbtag_v008/run_00079300_00079400/DST_CALOFITTING_run3pp_new_newcdbtag_v008-00079309-00000.root",
    const std::string & outfile = "AnaTree_run3pp_new_newcdbtag_v008-00079309-00000.root",
    const std::string & cdbtag = "ProdA_2024"
)
{
    std::cout << "Fun4All" << std::endl;
    std::pair<int, int> runseg = Fun4AllUtils::GetRunSegment( infile );
    int run_number = runseg.first;

    // settings
    Enable::VERBOSITY = 0;
    Enable::HIJETS_VERBOSITY = 0;

    SETTINGS::IS_SIM = false;
    SETTINGS::IS_DATA = true;
    SETTINGS::CALIBRATE_CALO = true; // always calibrate calo

    HIJETS::do_vertex_type = true;
    HIJETS::vertex_type = GlobalVertex::MBD;

    HIJETS::Rs = { 0.2, 0.3, 0.4 };
    std::cout << "Fun4All: Verbosity set to " << Enable::VERBOSITY << std::endl;
    std::cout << "IS_SIM = " << SETTINGS::IS_SIM << ", IS_DATA = " << SETTINGS::IS_DATA << std::endl;

    // Fun4All
    auto se = Fun4AllServer::instance();
    se -> Verbosity( Enable::VERBOSITY  );

    auto rc = recoConsts::instance();
    rc -> set_StringFlag( "CDB_GLOBALTAG", cdbtag );
    rc -> set_uint64Flag( "TIMESTAMP", run_number );
    CDBInterface::instance( ) -> Verbosity( Enable::VERBOSITY );

    auto input = new Fun4AllDstInputManager( "DSTINPUT" );
    std::cout << "\tAdding input file: " << infile << std::endl;
    input -> AddFile( infile );
    input -> Verbosity( Enable::VERBOSITY );
    se -> registerInputManager( input );
    
    // reco
    CaloTowerDefs::BuilderType buildertype = CaloTowerDefs::kPRDFTowerv4;
    auto ingeom = new Fun4AllRunNodeInputManager( "DST_GEO" );
    auto geoLocation = CDBInterface::instance() -> getUrl( "calo_geo" );
    ingeom -> AddFile( geoLocation );
    se -> registerInputManager( ingeom );

    if ( SETTINGS::CALIBRATE_CALO ) 
    {
        Process_Calo_Calib();
    }

    auto mbdreco = new MbdReco();
    se -> registerSubsystem( mbdreco );

    auto epdreco = new EpdReco();
    epdreco -> Verbosity( Enable::VERBOSITY );
    se -> registerSubsystem(epdreco);

    auto gvertex = new GlobalVertexReco();
    se -> registerSubsystem( gvertex );

    auto zdcreco = new ZdcReco();
    zdcreco -> set_zdc1_cut(0.0);
    zdcreco -> set_zdc2_cut(0.0);
    se -> registerSubsystem( zdcreco );

    auto rcemc = new RetowerCEMC(); 
    rcemc -> Verbosity( Enable::VERBOSITY );
    rcemc -> set_towerinfo( true );
    rcemc -> set_frac_cut( 0.5 ); //fraction of retower that must be masked to mask the full retower
    rcemc -> set_towerNodePrefix( HIJETS::tower_prefix );
    se -> registerSubsystem( rcemc );

    auto towerjetreco = new JetReco( );
    for ( const auto & src : HIJETS::raw_tower_inputs ) { towerjetreco -> add_input( HIJETS::TowerInput( src ) ); }
    for ( const auto &R : HIJETS::Rs ) { towerjetreco -> add_algo( HIJETS::GetFJAlgo(R), HIJETS::JetNode(R, false) ); }
    towerjetreco -> set_algo_node( HIJETS::jet_node );
    towerjetreco -> set_input_node( "TOWER" );
    towerjetreco -> Verbosity( Enable::HIJETS_VERBOSITY );
    se -> registerSubsystem( towerjetreco );

           
    auto anaout = new TreeWriter( outfile );
    anaout -> add_gl1_node ( "14001" );
    anaout -> add_zvtx_node ("GlobalVertexMap" );
    anaout -> add_mbdout_node ( "MbdOut" );
    anaout -> add_mbdpmt_node ( "MbdPmtContainer" );
    anaout -> add_sepd_node ( "TOWERINFO_CALIB_SEPD" );
    anaout -> add_zdc_node ( "TOWERS_ZDC" );
    anaout -> add_zdcinfo_node ( "Zdcinfo" );
    anaout -> add_cemc_node ( "TOWERINFO_CALIB_CEMC_RETOWER" );
    anaout -> add_hcalin_node ( "TOWERINFO_CALIB_HCALIN" );
    anaout -> add_hcalout_node ( "TOWERINFO_CALIB_HCALOUT" );
    anaout -> add_jet_node ( "AntiKt_TowerInfo_r02" );
    anaout -> add_jet_node ( "AntiKt_TowerInfo_r03" );
    anaout -> add_jet_node ( "AntiKt_TowerInfo_r04" );
    anaout -> Verbosity ( Enable::VERBOSITY  );
    se -> registerSubsystem( anaout );

    std::cout << "Run4All" << std::endl;

    se -> run( nEvents );
    se -> End( );   
    se -> PrintTimer( );
    delete se;

    std::cout << "Done4All" << std::endl;
    gSystem -> Exit( 0 );


}

#endif // FUN4ALL_C
