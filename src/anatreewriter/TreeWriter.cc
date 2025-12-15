#include "TreeWriter.h"

#include <fun4all/PHTFileServer.h>
#include <fun4all/Fun4AllServer.h>

#include <phool/PHCompositeNode.h>
#include <phool/PHIODataNode.h>
#include <phool/PHNode.h>
#include <phool/PHNodeIterator.h>
#include <phool/PHObject.h>
#include <phool/getClass.h>
#include <phool/phool.h>
#include <phool/recoConsts.h>

#include <globalvertex/GlobalVertex.h>
#include <globalvertex/GlobalVertexMapv1.h>

#include <calobase/RawTower.h>
#include <calobase/RawTowerContainer.h>
#include <calobase/RawTowerDefs.h>
#include <calobase/RawTowerGeom.h>
#include <calobase/RawTowerGeomContainer.h>
#include <calobase/TowerInfo.h>
#include <calobase/TowerInfoContainer.h>
#include <calobase/TowerInfoDefs.h>

#include <epd/EpdGeom.h>

#include <mbd/MbdOutV2.h>
#include <mbd/MbdPmtHit.h>
#include <mbd/MbdPmtContainerV1.h>
#include <mbd/MbdGeomV1.h>

#include <ffarawobjects/Gl1Packetv2.h>

#include <jetbase/Jetv2.h>
#include <jetbase/JetContainerv1.h>

#include <zdcinfo/Zdcinfov2.h>

#include <TTree.h>
#include <iostream>

TreeWriter::TreeWriter( const std::string & outputfile )
  : SubsysReco("TreeWriter")
  , m_output_filename( outputfile )
{
}

TreeWriter::~TreeWriter()
{
  if ( Verbosity() > 0 ) 
  {
    std::cout << "TreeWriter::~TreeWriter - done" << std::endl;
  }
  return;
}

int TreeWriter::ResetEvent( PHCompositeNode * /*topNode*/ )
{
  return Reset_Vars( );
}

int TreeWriter::Init( PHCompositeNode * /*topNode*/ )
{
  
  // create output file
  PHTFileServer::get().open( m_output_filename, "RECREATE" );

  if ( Verbosity () > 0 ) 
  {
    std::cout << "TreeWriter::Init - opening file " << m_output_filename << std::endl;
  } 

  m_event_id = -1;
  Reset_Vars();
  Init_Trees();

  if ( Verbosity () > 0 )
  {
    std::cout << "TreeWriter::Init - done" << std::endl;
  }

  return Fun4AllReturnCodes::EVENT_OK;
}

int TreeWriter::process_event( PHCompositeNode * topNode )
{

  m_event_id++; 

  if( Verbosity() > 1 ) 
  {
    std::cout << "TreeWriter::process_event - Process event " << m_event_id << std::endl;
  }

  // fill variables
  Reset_Vars();
  Fill_Vars( topNode );

  // fill tree
  m_tree->Fill();

  if ( Verbosity() > 1 ) 
  {
    std::cout << "TreeWriter::process_event - Filled tree for event " << m_event_id << std::endl;
  }
  
  return Fun4AllReturnCodes::EVENT_OK;

}

int TreeWriter::End( PHCompositeNode * /*topNode*/ )
{
  
  if( Verbosity() > 0 ) 
  {
    std::cout << "TreeWriter::EndRun - End run " << std::endl;
    std::cout << "TreeWriter::EndRun - Writing to " << m_output_filename << std::endl;
  }

  PHTFileServer::get().cd(m_output_filename); 

  m_tree -> Write();
  m_run_tree -> Fill();
  m_run_tree -> Write();
  for ( unsigned int i = 0; i < m_jet_nodes.size(); ++i )
  {
    m_jet_trees[i] -> Write();
  }

  std::cout << "TreeWriter::EndRun - Done writing to " << m_output_filename << std::endl;

  PHTFileServer::get().close( );

  return Fun4AllReturnCodes::EVENT_OK;
}

int TreeWriter::Reset_Vars() 
{   
  Reset_GL1();
  Reset_Zvtx();
  Reset_sEPD();
  Reset_ZDC();
  Reset_MBD();
  Reset_ZDC();
  Reset_Calo( m_cemc_node );
  Reset_Calo( m_hcalin_node );
  Reset_Calo( m_hcalout_node );
  Reset_Jets();
  return Fun4AllReturnCodes::EVENT_OK;
}

int TreeWriter::Init_Trees()
{
  
  std::cout << "TreeWriter::Init_Trees - Initializing trees" << std::endl;
  m_run_tree = new TTree( "run", "run" );
  m_run_tree -> Branch( "nevents", &m_event_id, "nevents/I" );
  
  std::cout << "TreeWriter::Init_Trees - Initializing event tree" << std::endl;
  m_tree = new TTree( "T", "T" );
  m_tree -> Branch( "event_id", &m_event_id, "event_id/I" );
  Init_GL1_Branches();
  Init_Zvtx_Branches();
  Init_sEPD_Branches();
  Init_MBD_Branches();
  Init_ZDC_Branches();
  Init_Calo_Branches();
  for ( unsigned int i = 0; i < m_jet_nodes.size(); ++i ) 
  {
    Init_Jet_Tree( i );
  }
  std::cout << "TreeWriter::Init_Trees - Done initializing trees" << std::endl;
  return Fun4AllReturnCodes::EVENT_OK;

}

int TreeWriter::Fill_Vars( PHCompositeNode * topNode ) 
{
  if ( !m_gl1_node.empty() ) 
  { // get gl1 info
    auto res = Get_GL1(topNode);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  if ( !m_zvtx_node.empty() ) 
  { // get zvtx info
    auto res = Get_Zvtx(topNode);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  if ( !m_sepd_node.empty() ) 
  { // get sepd info
    auto res = Get_sEPD(topNode);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  if ( !m_mbdout_node.empty() || !m_mbdpmt_node.empty() ) 
  { // get mbd info
    auto res = Get_MBD(topNode);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  if ( !m_zdc_node.empty() || !m_zdcinfo_node.empty() ) 
  { // get zdc info
    auto res = Get_ZDC(topNode);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  if ( !m_cemc_node.empty() )
  { // get calo info
    auto res = Get_Calo(topNode, m_cemc_node);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  if ( !m_hcalin_node.empty() )
  { // get calo info
    auto res = Get_Calo(topNode, m_hcalin_node);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  if ( !m_hcalout_node.empty() )
  { // get calo info
    auto res = Get_Calo(topNode, m_hcalout_node);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  for ( unsigned int i = 0; i < m_jet_nodes.size(); ++i ) 
  { // get jet info
    auto res = Get_Jets(topNode, i);
    if ( res != Fun4AllReturnCodes::EVENT_OK ) { return res; }
  }
  return Fun4AllReturnCodes::EVENT_OK;
}

void TreeWriter::Reset_GL1()
{
  memset(m_scaled_triggervec, 0, sizeof(m_scaled_triggervec));
  memset(m_live_triggervec, 0, sizeof(m_live_triggervec));
}

void TreeWriter::Init_GL1_Branches()
{
  if ( m_gl1_node.empty() ) { return; }
  m_tree->Branch("gl1_scaled_triggervec", m_scaled_triggervec, "gl1_scaled_triggervec[64]/I");
  m_tree->Branch("gl1_live_triggervec",   m_live_triggervec,   "gl1_live_triggervec[64]/I");
  std::cout << "GL1 branches initialized" << std::endl;
}

int TreeWriter::Get_GL1( PHCompositeNode * topNode )
{

  Reset_GL1();
  auto gl1 = findNode::getClass< Gl1Packetv2 >( topNode, m_gl1_node );
  if( !gl1 ) 
  {
    std::cout << PHWHERE << " No GL1 packet found! Abort." << std::endl;
    return Fun4AllReturnCodes::ABORTRUN;
  }

  // get GL1 trigger vectors
  auto s_triggervec = gl1->getScaledVector();
  auto l_triggervec = gl1->getLiveVector();
  for ( int i = 0; i < 64; ++i ) 
  {
    m_scaled_triggervec[i] = (s_triggervec >> i) & 0x1;
    m_live_triggervec[i]   = (l_triggervec >> i) & 0x1;
  }

  if ( Verbosity() > 1 ) 
  {
    std::cout << PHWHERE << " - s_triggervec = " << std::hex << s_triggervec << ", l_triggervec = " << l_triggervec << std::dec << std::endl;
  }
  
  return Fun4AllReturnCodes::EVENT_OK;
}

void TreeWriter::Reset_Zvtx()
{
  m_zvtx = -999;
}

void TreeWriter::Init_Zvtx_Branches()
{
  if ( m_zvtx_node.empty() ) { return; }
  m_tree->Branch("zvtx", &m_zvtx, "zvtx/F");
  std::cout << "Zvtx branch initialized" << std::endl;
}

int TreeWriter::Get_Zvtx( PHCompositeNode * topNode )
{
  if ( Verbosity() > 0 )
  {
    std::cout << PHWHERE \
     << "Getting Z vertex from GlobalVertexMap node" << std::endl;
  }

  Reset_Zvtx();

  m_zvtx = 0.0;

  auto vrtxmap = findNode::getClass< GlobalVertexMap >( topNode, m_zvtx_node );
  if ( !vrtxmap )
  {
    std::cerr << PHWHERE \
      << "GlobalVertexMap node not found, fatal error, exiting." << std::endl;
    return Fun4AllReturnCodes::ABORTRUN;
  }

  if ( vrtxmap->empty() && Verbosity() > 0 )
  {
    std::cout << PHWHERE \
      << "empty vertex map, continuing as if zvtx = 0" << std::endl;
    return Fun4AllReturnCodes::EVENT_OK;
  }

  auto vrtx = vrtxmap -> get_gvtxs_with_type( { GlobalVertex::MBD } );
  if ( vrtx.empty() && Verbosity() > 0 )
  {
    std::cout << PHWHERE \
      << "GlobalVertex is null, continuing as if zvtx = 0" << std::endl;
    return Fun4AllReturnCodes::EVENT_OK;
  }

  if ( !vrtx.empty() )
  {
    if ( vrtx.at(0) )
    {
      m_zvtx = vrtx.at(0) -> get_z();
    }
    else if ( Verbosity() > 0 )
    {
      std::cout << PHWHERE \
        << "GlobalVertex pointer within vector is null, continuing as if zvtx = 0" << std::endl;
    }
    
    
    if ( vrtx.size() > 1 && Verbosity() > 0 )
    {
      std::cout << PHWHERE \
        << "WARNING: more than one GlobalVertex with type " << GlobalVertex::MBD \
        << " found, using first one only." << std::endl;
    }

  }
  
  if ( std::isnan( m_zvtx) )
  {
    static bool once = true;
    if ( once )
    {
      std::cout << PHWHERE \
        << "WARNING: retrieved NaN z vertex, resetting to 0" << std::endl;
      once = false;
    }
    m_zvtx = 0.0;
  }

  if ( std::abs( m_zvtx ) > 1e3 )
  {
    static bool once = true;
    if ( once )
    {
      std::cout << PHWHERE \
        << "WARNING: retrieved large z vertex = " << m_zvtx \
        << ", resetting to 0" << std::endl;
      once = false;
    }
    m_zvtx = 0.0;
  }
   
  if ( Verbosity() > 1 )
  {
    std::cout << PHWHERE << " - Zvtx: " << m_zvtx << std::endl;
  }

  return Fun4AllReturnCodes::EVENT_OK;
}

void TreeWriter::Reset_sEPD()
{
  m_sepd_energy.clear();
  m_sepd_isgood.clear();
  m_sepd_arm.clear();
  m_sepd_radius.clear();
  m_sepd_phi.clear();
}

void TreeWriter::Init_sEPD_Branches()
{
  if ( m_sepd_node.empty() ) { return; }
  m_tree->Branch("sepd_energy", &m_sepd_energy);
  m_tree->Branch("sepd_isgood", &m_sepd_isgood);
  m_tree->Branch("sepd_arm",    &m_sepd_arm);
  m_tree->Branch("sepd_radius", &m_sepd_radius);
  m_tree->Branch("sepd_phi",    &m_sepd_phi);
  std::cout << "sEPD branches initialized" << std::endl;
}

int TreeWriter::Get_sEPD( PHCompositeNode * topNode )
{
  // reset sEPD info
  Reset_sEPD();
  if ( Verbosity() > 0 )
  {
    std::cout << PHWHERE \
     << "Getting sEPD info from TowerInfoContainer node" << std::endl;
  }

  
  auto sepd = findNode::getClass<TowerInfoContainer>(topNode, m_sepd_node );

  if ( !sepd ) 
  {
    std::cout << PHWHERE << m_sepd_node << " node missing, doing nothing." << std::endl;
    return Fun4AllReturnCodes::ABORTRUN;
  }



  int num_sepd = sepd->size();
  auto epdgeom = findNode::getClass<EpdGeom>(topNode, "TOWERGEOM_EPD");
  for ( int i = 0; i < num_sepd; ++i ) {
    auto tower = sepd->get_tower_at_channel(i);

    if ( !tower ) {
      std::cout << PHWHERE << "sEPD tower at channel " << i << " is missing, skipping." << std::endl;
      continue;
    }
    unsigned int key = TowerInfoDefs::encode_epd(i);
    int epd_isgood = (tower->get_isGood()?1:0);
    float epd_e = tower->get_energy();
    int epd_arm = TowerInfoDefs::get_epd_arm(key);
	  float epd_phi = epdgeom->get_phi(key);
	  float epd_r = epdgeom->get_r(key);
	
	
    m_sepd_energy.push_back(epd_e);
    m_sepd_isgood.push_back(epd_isgood);
    m_sepd_arm.push_back(epd_arm);
    m_sepd_radius.push_back(epd_r);
    m_sepd_phi.push_back(epd_phi);

  }
  if ( Verbosity() > 1 ) 
  {
    std::cout << PHWHERE << " - Retrieved " << num_sepd << " sEPD towers." << std::endl;
  }

  return Fun4AllReturnCodes::EVENT_OK;
}

void TreeWriter::Reset_MBD()
{
  m_mbdout_sumq_N = -999;
  m_mbdout_sumq_S = -999;
  m_mbdout_avgt_N = -999;
  m_mbdout_avgt_S = -999;
  m_mbdout_n_N = 0;
  m_mbdout_n_S = 0;
  memset(m_mbdout_q_N, -999, sizeof(m_mbdout_q_N));
  memset(m_mbdout_q_S, -999, sizeof(m_mbdout_q_S));
  memset(m_mbdout_t_N, -999, sizeof(m_mbdout_t_N));
  memset(m_mbdout_t_S, -999, sizeof(m_mbdout_t_S));
  memset(m_mbdout_r_N, -999, sizeof(m_mbdout_r_N));
  memset(m_mbdout_r_S, -999, sizeof(m_mbdout_r_S));
  memset(m_mbdout_phi_N, -999, sizeof(m_mbdout_phi_N));
  memset(m_mbdout_phi_S, -999, sizeof(m_mbdout_phi_S));
  m_mbdpmt_avgt_S = -999;
  m_mbdpmt_avgt_N = -999;
  m_mbdpmt_sumq_S = -999;
  m_mbdpmt_sumq_N = -999;
}

void TreeWriter::Init_MBD_Branches()
{
  if ( m_mbdout_node.empty() && m_mbdpmt_node.empty() ) { return; }
  if ( !m_mbdout_node.empty() ) 
  {
    m_tree->Branch("mbdout_sumq_N", &m_mbdout_sumq_N, "mbdout_sumq_N/F");
    m_tree->Branch("mbdout_sumq_S", &m_mbdout_sumq_S, "mbdout_sumq_S/F");
    m_tree->Branch("mbdout_avgt_N", &m_mbdout_avgt_N, "mbdout_avgt_N/F");
    m_tree->Branch("mbdout_avgt_S", &m_mbdout_avgt_S, "mbdout_avgt_S/F");
    m_tree->Branch("mbdout_n_N",    &m_mbdout_n_N,    "mbdout_n_N/I");
    m_tree->Branch("mbdout_n_S",    &m_mbdout_n_S,    "mbdout_n_S/I");
    m_tree->Branch("mbdout_q_N",    m_mbdout_q_N,    "mbdout_q_N[64]/F");
    m_tree->Branch("mbdout_q_S",    m_mbdout_q_S,    "mbdout_q_S[64]/F");
    m_tree->Branch("mbdout_t_N",    m_mbdout_t_N,    "mbdout_t_N[64]/F");
    m_tree->Branch("mbdout_t_S",    m_mbdout_t_S,    "mbdout_t_S[64]/F");
    m_tree->Branch("mbdout_r_N",    m_mbdout_r_N,    "mbdout_r_N[64]/F");
    m_tree->Branch("mbdout_r_S",    m_mbdout_r_S,    "mbdout_r_S[64]/F");
    m_tree->Branch("mbdout_phi_N",  m_mbdout_phi_N,  "mbdout_phi_N[64]/F");
    m_tree->Branch("mbdout_phi_S",  m_mbdout_phi_S,  "mbdout_phi_S[64]/F");
  }
  if ( !m_mbdpmt_node.empty() )
  {
    m_tree->Branch("mbdpmt_avgt_S", &m_mbdpmt_avgt_S, "mbdpmt_avgt_S/F");
    m_tree->Branch("mbdpmt_avgt_N", &m_mbdpmt_avgt_N, "mbdpmt_avgt_N/F");
    m_tree->Branch("mbdpmt_sumq_S", &m_mbdpmt_sumq_S, "mbdpmt_sumq_S/F");
    m_tree->Branch("mbdpmt_sumq_N", &m_mbdpmt_sumq_N, "mbdpmt_sumq_N/F");
  }
  std::cout << "MBD branches initialized" << std::endl;
}

int TreeWriter::Get_MBD( PHCompositeNode * topNode )
{
  
  // get MBD info
  Reset_MBD();
  if ( Verbosity() > 0 )
  {
    std::cout << PHWHERE \
     << "Getting MBD info from MbdOutV2 node" << std::endl;
  }
  if ( !m_mbdout_node.empty() )
  {  
    auto mbd = findNode::getClass<MbdOutV2>( topNode, m_mbdout_node );
    if ( !mbd ) 
    {
      static bool once = true;
      if ( once ) 
      {
        std::cout << PHWHERE << m_mbdout_node << " node missing, supressing further warnings." << std::endl;
        once = false;
      }
    }
    else 
    {

      m_mbdout_sumq_N = mbd->get_q(1);
      m_mbdout_sumq_S = mbd->get_q(0);
      m_mbdout_avgt_N = mbd->get_time(1);
      m_mbdout_avgt_S = mbd->get_time(0);
      m_mbdout_n_N   = mbd->get_npmt(1);
      m_mbdout_n_S   = mbd->get_npmt(0);
    }
  }
  if ( !m_mbdpmt_node.empty() )
  {
    if ( Verbosity() > 0 )
    {
      std::cout << PHWHERE \
       << "Getting MBD PMT info from MbdPmtContainerV1 node" << std::endl;
    }
  
    auto mbdpmt = findNode::getClass<MbdPmtContainerV1>( topNode, m_mbdpmt_node );
    if ( !mbdpmt ) 
    {
      static bool once = true;
      if ( once ) 
      {
        std::cout << PHWHERE << m_mbdpmt_node << " node missing, supressing further warnings." << std::endl;
        once = false;
      }
    }
    else 
    {
      auto mbdgeom = findNode::getClass<MbdGeom>( topNode, "MbdGeom" );
      if ( !mbdgeom ) 
      {
        std::cout << PHWHERE << "MbdGeom node missing, doing nothing." << std::endl;
        return Fun4AllReturnCodes::EVENT_OK;
      }
      float t_north = 0, t_south = 0;
      int t_count_north = 0, t_count_south = 0;
      for ( int ipmt = 0; ipmt < mbdpmt->get_npmt(); ++ipmt ) 
      {
        float q = mbdpmt->get_pmt(ipmt)->get_q();
        float t = mbdpmt->get_pmt(ipmt)->get_time();
        if (ipmt < 64 )
        {
          m_mbdout_q_S[ipmt] = q;
          m_mbdout_t_S[ipmt] = t;
          m_mbdout_r_S[ipmt] = mbdgeom->get_r(ipmt);
          m_mbdout_phi_S[ipmt] = mbdgeom->get_phi(ipmt);
          if ( q > 0.4 && !std::isnan(t) )
          {
            m_mbdpmt_sumq_S += q;
            t_south += t;
            t_count_south++;
          }
        }
        else if (ipmt >= 64 )
        {
          int north_ipmt = ipmt - 64;
          m_mbdout_q_N[north_ipmt] = q;
          m_mbdout_t_N[north_ipmt] = t;
          m_mbdout_r_N[north_ipmt] = mbdgeom->get_r(north_ipmt);
          m_mbdout_phi_N[north_ipmt] = mbdgeom->get_phi(north_ipmt);
          if ( q > 0.4 && !std::isnan(t) )
          {
            m_mbdpmt_sumq_N += q;
            t_north += t;
            t_count_north++;
          }
        }
      
        m_mbdpmt_avgt_S = (t_count_south > 0) ? t_south / t_count_south : -999;
        m_mbdpmt_avgt_N = (t_count_north > 0) ? t_north / t_count_north : -999;
      }// end loop over pmts

    }  
  }

  if ( Verbosity() > 1 ) 
  {
    std::cout << PHWHERE << " - MBD info: sumq_N = " << m_mbdout_sumq_N << ", sumq_S = " << m_mbdout_sumq_S
      << ", avgt_N = " << m_mbdout_avgt_N << ", avgt_S = " << m_mbdout_avgt_S << std::endl;
  }

  return Fun4AllReturnCodes::EVENT_OK;

}

void TreeWriter::Reset_ZDC()
{
  memset(m_zdc_E_S, 0, sizeof(m_zdc_E_S));
  memset(m_zdc_E_N, 0, sizeof(m_zdc_E_N));
  memset(m_zdc_t_S, 0, sizeof(m_zdc_t_S));
  memset(m_zdc_t_N, 0, sizeof(m_zdc_t_N));
  m_zdcinfo_vtx = 0.0;
  m_zdcinfo_sumE_S = 0.0;
  m_zdcinfo_sumE_N = 0.0;
}

void TreeWriter::Init_ZDC_Branches()
{
  if ( m_zdc_node.empty() && m_zdcinfo_node.empty() ) { return; }
  if ( !m_zdc_node.empty() )
  {
    m_tree->Branch("zdc_E_S", m_zdc_E_S, "zdc_E_S[4]/F");
    m_tree->Branch("zdc_E_N", m_zdc_E_N, "zdc_E_N[4]/F");
    m_tree->Branch("zdc_t_S", m_zdc_t_S, "zdc_t_S[4]/F");
    m_tree->Branch("zdc_t_N", m_zdc_t_N, "zdc_t_N[4]/F");
  }
  if ( !m_zdcinfo_node.empty() )
  {
    m_tree->Branch("zdcinfo_vtx",    &m_zdcinfo_vtx,    "zdcinfo_vtx/F");
    m_tree->Branch("zdcinfo_sumE_S", &m_zdcinfo_sumE_S, "zdcinfo_sumE_S/F");
    m_tree->Branch("zdcinfo_sumE_N", &m_zdcinfo_sumE_N, "zdcinfo_sumE_N/F");
  }
  std::cout << "ZDC branches initialized" << std::endl;
}

int TreeWriter::Get_ZDC( PHCompositeNode * topNode )
{

  Reset_ZDC();

  if ( Verbosity() > 0 )
  {
    std::cout << PHWHERE \
     << "Getting ZDC info from ZDC node" << std::endl;
  }
  if ( !m_zdcinfo_node.empty() )
  {  
    auto zdcinfo = findNode::getClass<Zdcinfov2>( topNode, m_zdcinfo_node );
    if ( !zdcinfo ) 
    {
      std::cout << PHWHERE << m_zdc_node << " node missing, doing nothing." << std::endl;
      return Fun4AllReturnCodes::ABORTRUN; // fatal error
    }

    m_zdcinfo_sumE_S = zdcinfo->get_zdc_energy(0);
    m_zdcinfo_sumE_N = zdcinfo->get_zdc_energy(1);
    m_zdcinfo_vtx = zdcinfo->get_zvertex();
    
  }

  if ( !m_zdc_node.empty() )
  {  
    auto zdc = findNode::getClass<TowerInfoContainer>( topNode, m_zdc_node );
    if ( !zdc ) 
    {
      std::cout << PHWHERE << m_zdc_node << " node missing, doing nothing." << std::endl;
      return Fun4AllReturnCodes::ABORTRUN; // fatal error
    }

    unsigned int ntowers = zdc->size();
    std::vector<float> en {};
    std::vector<float> time {};
    for (unsigned int ichan = 0; ichan < ntowers; ichan++) 
    {
      auto tower = zdc->get_tower_at_channel(ichan);
      float zdc_e = tower->get_energy();
      float zdc_time = tower->get_time();
      if (TowerInfoDefs::isZDC(ichan)) 
      {
        en.push_back(zdc_e);
        time.push_back(zdc_time);
      }
    }

    m_zdc_E_S[0] = en[0];
    m_zdc_E_S[1] = en[2];
    m_zdc_E_S[2] = en[4];
    m_zdc_E_S[3] = en[6];
    m_zdc_E_N[0] = en[8];
    m_zdc_E_N[1] = en[10];
    m_zdc_E_N[2] = en[12];
    m_zdc_E_N[3] = en[14];
    m_zdc_t_S[0] = time[0];
    m_zdc_t_S[1] = time[2];
    m_zdc_t_S[2] = time[4];
    m_zdc_t_S[3] = time[6];
    m_zdc_E_N[0] = time[8];
    m_zdc_E_N[1] = time[10];
    m_zdc_E_N[2] = time[12];
    m_zdc_E_N[3] = time[14];
  }

  if ( Verbosity() > 1 ) 
  {
    std::cout << PHWHERE << " - ZDC info: zdcinfo_vtx = " << m_zdcinfo_vtx
      << ", zdcinfo_sumE_S = " << m_zdcinfo_sumE_S << ", zdcinfo_sumE_N = " << m_zdcinfo_sumE_N << std::endl;
  }

  return Fun4AllReturnCodes::EVENT_OK;
}

void TreeWriter::Reset_Calo( const std::string & node )
{
  if ( node == m_cemc_node )
  {
    memset(m_cemc_E, 0, sizeof(m_cemc_E));
    memset(m_cemc_isgood, 0, sizeof(m_cemc_isgood));
    memset(m_cemc_time, 0, sizeof(m_cemc_time));
    memset(m_cemc_eta, 0, sizeof(m_cemc_eta));
    memset(m_cemc_phi, 0, sizeof(m_cemc_phi));
  }
  else if ( node == m_hcalin_node )
  {
    memset(m_hcalin_E, 0, sizeof(m_hcalin_E));
    memset(m_hcalin_isgood, 0, sizeof(m_hcalin_isgood));
    memset(m_hcalin_time, 0, sizeof(m_hcalin_time));
    memset(m_hcalin_eta, 0, sizeof(m_hcalin_eta));
    memset(m_hcalin_phi, 0, sizeof(m_hcalin_phi));
  }
  else if ( node == m_hcalout_node )
  {
    memset(m_hcalout_E, 0, sizeof(m_hcalout_E));
    memset(m_hcalout_isgood, 0, sizeof(m_hcalout_isgood));
    memset(m_hcalout_time, 0, sizeof(m_hcalout_time));
    memset(m_hcalout_eta, 0, sizeof(m_hcalout_eta));
    memset(m_hcalout_phi, 0, sizeof(m_hcalout_phi));
  }
}

void TreeWriter::Init_Calo_Branches()
{
  if ( m_cemc_node.empty() && m_hcalin_node.empty() && m_hcalout_node.empty() ) { return; }
  if ( !m_cemc_node.empty() )
  {
    std::cout << "Initializing CEMC branches" << std::endl;
    m_tree->Branch("cemc_E",      m_cemc_E,      "cemc_E[24][64]/F");
    m_tree->Branch("cemc_isgood", m_cemc_isgood, "cemc_isgood[24][64]/F");
    m_tree->Branch("cemc_time",   m_cemc_time,   "cemc_time[24][64]/F");
    m_run_tree->Branch("cemc_eta",    m_cemc_eta,    "cemc_eta[24][64]/F");
    m_run_tree->Branch("cemc_phi",    m_cemc_phi,   "cemc_phi[24][64]/F");
  }
  if ( !m_hcalin_node.empty() )
  {
    std::cout << "Initializing HCALIN branches" << std::endl;
    m_tree->Branch("hcalin_E",      m_hcalin_E,      "hcalin_E[24][64]/F");
    m_tree->Branch("hcalin_isgood", m_hcalin_isgood, "hcalin_isgood[24][64]/F");
    m_tree->Branch("hcalin_time",   m_hcalin_time,   "hcalin_time[24][64]/F");
    m_run_tree->Branch("hcalin_eta",   m_hcalin_eta,   "hcalin_eta[24][64]/F");
    m_run_tree->Branch("hcalin_phi",   m_hcalin_phi,   "hcalin_phi[24][64]/F");
  }
  if ( !m_hcalout_node.empty() )
  {
    std::cout << "Initializing HCALOUT branches" << std::endl;
    m_tree->Branch("hcalout_E",      m_hcalout_E,      "hcalout_E[24][64]/F");
    m_tree->Branch("hcalout_isgood", m_hcalout_isgood, "hcalout_isgood[24][64]/F");
    m_tree->Branch("hcalout_time",   m_hcalout_time,   "hcalout_time[24][64]/F");
    m_run_tree->Branch("hcalout_eta",  m_hcalout_eta,  "hcalout_eta[24][64]/F");
    m_run_tree->Branch("hcalout_phi",  m_hcalout_phi,  "hcalout_phi[24][64]/F");
  }
  std::cout << "Calo branches initialized" << std::endl;
}

int TreeWriter::Get_Calo( PHCompositeNode * topNode , const std::string & node )
{

  Reset_Calo( node );

  if ( Verbosity() > 0 )
  {
    std::cout << PHWHERE \
     << "Getting Calo info from TowerInfoContainer node: " << node << std::endl;
  }

  auto towerinfos = findNode::getClass< TowerInfoContainer >( topNode, node);
  if( !towerinfos )
  {
    std::cout << PHWHERE << " TowerInfoContainer for " << node << " is missing, doing nothing." << std::endl;
    return Fun4AllReturnCodes::ABORTRUN; // fatal error
  }

  std::string calo_geo_node = "TOWERGEOM_HCALIN";
  if( std::string::npos != node.find("HCALOUT") )
  {
    calo_geo_node = "TOWERGEOM_HCALOUT";
  }
  else if ( std::string::npos != node.find("CEMC") && std::string::npos == node.find("RETOWER") )
  {
    calo_geo_node = "TOWERGEOM_CEMC";
  }

  if ( Verbosity() > 1 )
  {
    std::cout << PHWHERE \
     << "Getting Calo geometry from RawTowerGeomContainer node: " << calo_geo_node << std::endl;
  }

  auto geom = findNode::getClass<RawTowerGeomContainer>(topNode, calo_geo_node);
  if ( !geom )
  {
    std::cout << PHWHERE << " RawTowerGeomContainer for " << calo_geo_node << " is missing, doing nothing." << std::endl;
    return Fun4AllReturnCodes::ABORTRUN; // fatal error
  }

  auto ntowers = towerinfos->size();
  for ( unsigned int ichannel = 0; ichannel < ntowers; ichannel++ ) 
  {
    auto tower = towerinfos->get_tower_at_channel(ichannel);
    assert(tower);
    
    unsigned int key = towerinfos->encode_key(ichannel);
    int ieta = towerinfos->getTowerEtaBin(key);
    int iphi = towerinfos->getTowerPhiBin(key);
    float this_eta = geom->get_etacenter(ieta);
    float this_phi = geom->get_phicenter(iphi);
    int this_isgood = tower->get_isGood();
    float this_E = tower->get_energy();
    float this_time = tower->get_time();

    if ( node == m_cemc_node )
    {
      m_cemc_E[ieta][iphi] = this_E;
      m_cemc_isgood[ieta][iphi] = this_isgood;
      m_cemc_time[ieta][iphi] = this_time;
      m_cemc_eta[ieta][iphi] = this_eta;
      m_cemc_phi[ieta][iphi] = this_phi;
    }
    else if ( node == m_hcalin_node )
    {
      m_hcalin_E[ieta][iphi] = this_E;
      m_hcalin_isgood[ieta][iphi] = this_isgood;
      m_hcalin_time[ieta][iphi] = this_time;
      m_hcalin_eta[ieta][iphi] = this_eta;
      m_hcalin_phi[ieta][iphi] = this_phi;
    }
    else if ( node == m_hcalout_node )
    {
      m_hcalout_E[ieta][iphi] = this_E;
      m_hcalout_isgood[ieta][iphi] = this_isgood;
      m_hcalout_time[ieta][iphi] = this_time;
      m_hcalout_eta[ieta][iphi] = this_eta;
      m_hcalout_phi[ieta][iphi] = this_phi;
    }
  
  }
 
  if ( Verbosity() > 1 ) 
  {
    std::cout << PHWHERE << " - Retrieved " << ntowers << " towers for node " << node << std::endl;
  }

  return Fun4AllReturnCodes::EVENT_OK;

}

void TreeWriter::Reset_Jets()
{
  m_jet_E.clear();
  m_jet_phi.clear();
  m_jet_eta.clear();
  m_jet_pT.clear();
  m_jet_comp_ieta.clear();
  m_jet_comp_iphi.clear();
  m_jet_comp_layerid.clear();
  m_jet_comp_E.clear();
  m_jet_comp_eta.clear();
  m_jet_comp_phi.clear();
}

void TreeWriter::Init_Jet_Tree( const int idx )
{
  std::cout << "Initializing jet branches for node " << m_jet_nodes[idx] << std::endl;
  m_jet_trees[idx] = new TTree( Form("%s", m_jet_nodes[idx].c_str()), Form("%s", m_jet_nodes[idx].c_str()) );
  m_jet_trees[idx]->Branch("event_id",  &m_event_id, "event_id/I");
  m_jet_trees[idx]->Branch("jet_E",      &m_jet_E);
  m_jet_trees[idx]->Branch("jet_phi",    &m_jet_phi);
  m_jet_trees[idx]->Branch("jet_eta",    &m_jet_eta);
  m_jet_trees[idx]->Branch("jet_pT",     &m_jet_pT);
  m_jet_trees[idx]->Branch("jet_comp_ieta",   &m_jet_comp_ieta);
  m_jet_trees[idx]->Branch("jet_comp_iphi",   &m_jet_comp_iphi);
  m_jet_trees[idx]->Branch("jet_comp_layerid", &m_jet_comp_layerid);
  m_jet_trees[idx]->Branch("jet_comp_E",     &m_jet_comp_E);
  m_jet_trees[idx]->Branch("jet_comp_eta",   &m_jet_comp_eta);
  m_jet_trees[idx]->Branch("jet_comp_phi",   &m_jet_comp_phi);
  std::cout << "Jet branches initialized for node " << m_jet_nodes[idx] << std::endl;
}

int TreeWriter::Get_Jets( PHCompositeNode *topNode , const int idx)
{

  const std::string & node_name = m_jet_nodes[idx];
 
  Reset_Jets();

  // get tower info containers
  auto towerinfosEM3 = findNode::getClass< TowerInfoContainer >( topNode, "TOWERINFO_CALIB_CEMC_RETOWER");
  auto towerinfosIH3 = findNode::getClass< TowerInfoContainer >( topNode, "TOWERINFO_CALIB_HCALIN" );
  auto towerinfosOH3 = findNode::getClass< TowerInfoContainer >( topNode,  "TOWERINFO_CALIB_HCALOUT" );
  if( !towerinfosIH3 || !towerinfosOH3 || !towerinfosEM3 )
  {
    std::cout
      << PHWHERE
      << " One of the following nodes is missing: "
      << "TOWERINFO_CALIB_CEMC_RETOWER, "
      << "TOWERINFO_CALIB_HCALIN, "
      << "TOWERINFO_CALIB_HCALOUT."
      << " Skipping calo filling."
      << std::endl;
    return Fun4AllReturnCodes::ABORTRUN; // fatal error
  }
  
  // get geometry containers
  auto geomIH = findNode::getClass<RawTowerGeomContainer>(topNode, "TOWERGEOM_HCALIN");
  auto geomOH = findNode::getClass<RawTowerGeomContainer>(topNode, "TOWERGEOM_HCALOUT"); 
  if ( !geomIH || !geomOH ) 
  {
    std::cout << PHWHERE << " RawTowerGeomContainer for HCALIN or HCALOUT is missing, doing nothing." << std::endl;
    return Fun4AllReturnCodes::ABORTRUN; // fatal error
  }
  
  // get raw jets
  auto jets = findNode::getClass<JetContainer>( topNode, node_name );
  if ( !jets )
  {
    std::cout << PHWHERE << " Input node " << node_name << " Node missing, doing nothing." << std::endl;
    return Fun4AllReturnCodes::ABORTEVENT; 
  }

  for ( auto jet : *jets )
  {

    float this_pt = jet->get_pt();
    float this_eta = jet->get_eta();
    float this_phi = jet->get_phi();
    float this_e = jet->get_e();

    std::vector<int> tower_ieta {};
    std::vector<int> tower_iphi {};
    std::vector<int> tower_caloid {};
    std::vector<float> tower_E {};
    std::vector<float> tower_eta {};
    std::vector<float> tower_phi {};

    for ( const auto &comp : jet->get_comp_vec() )
    {
      int this_comp_ieta = -999;
      int this_comp_iphi = -999;
      float this_comp_E = 0;
      float this_comp_eta = 0;
      float this_comp_phi = 0;
      int this_comp_caloid = comp.first;
      int this_comp_status = -1;

      bool is_hcalin = ( comp.first == Jet::SRC::HCALIN_TOWERINFO || comp.first == Jet::SRC::HCALIN_TOWERINFO_SUB1 );
      bool is_hcalout = ( comp.first == Jet::SRC::HCALOUT_TOWERINFO || comp.first == Jet::SRC::HCALOUT_TOWERINFO_SUB1 );
      bool is_cemc = ( comp.first == Jet::SRC::CEMC_TOWERINFO || comp.first == Jet::SRC::CEMC_TOWERINFO_RETOWER || comp.first == Jet::SRC::CEMC_TOWERINFO_SUB1);
      if ( is_cemc )
      {
        auto tower = towerinfosEM3->get_tower_at_channel( comp.second );
        assert(tower);
        unsigned int towerkey = towerinfosEM3->encode_key( comp.second );
        this_comp_ieta = towerinfosEM3->getTowerEtaBin(towerkey);
        this_comp_iphi = towerinfosEM3->getTowerPhiBin(towerkey);
        const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid( RawTowerDefs::CalorimeterId::HCALIN,  this_comp_ieta,  this_comp_iphi);
        auto geom = geomIH->get_tower_geometry(key);
        if ( geom )
        {
          this_comp_eta = geom->get_eta();
          this_comp_phi = geom->get_phi();
        }
        this_comp_E = tower->get_energy();
        this_comp_status = tower->get_isGood();
      }
      else if ( is_hcalin )
      {
        auto tower = towerinfosIH3->get_tower_at_channel( comp.second );
        assert(tower);
        unsigned int towerkey = towerinfosIH3->encode_key( comp.second );
        this_comp_ieta = towerinfosIH3->getTowerEtaBin(towerkey);
        this_comp_iphi = towerinfosIH3->getTowerPhiBin(towerkey);
        const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid( RawTowerDefs::CalorimeterId::HCALIN,  this_comp_ieta,  this_comp_iphi);
        auto geom = geomIH->get_tower_geometry(key);
        if ( geom )
        {
          this_comp_eta = geom->get_eta();
          this_comp_phi = geom->get_phi();
        }
        this_comp_E = tower->get_energy();
        this_comp_status = tower->get_isGood();
      }
      else if ( is_hcalout )
      {
        auto tower = towerinfosOH3->get_tower_at_channel( comp.second );
        assert(tower);
        unsigned int towerkey = towerinfosOH3->encode_key( comp.second );
        this_comp_ieta = towerinfosOH3->getTowerEtaBin(towerkey);
        this_comp_iphi = towerinfosOH3->getTowerPhiBin(towerkey);
        const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid( RawTowerDefs::CalorimeterId::HCALOUT,  this_comp_ieta,  this_comp_iphi);
        auto geom = geomOH->get_tower_geometry(key);
        if ( geom )
        {
          this_comp_eta = geom->get_eta();
          this_comp_phi = geom->get_phi();
        }
        this_comp_E = tower->get_energy();
        this_comp_status = tower->get_isGood();
      }
      else
      {
        std::cout << PHWHERE << " Warning: jets constituent caloid " << comp.first << " not recognized, skipping." << std::endl;
        continue;
      }

      if ( this_comp_status != 1 ) 
      {
        continue; // skip bad towers
      }


      tower_ieta.push_back(this_comp_ieta);
      tower_iphi.push_back(this_comp_iphi);
      tower_caloid.push_back(this_comp_caloid);
      tower_E.push_back(this_comp_E);
      tower_eta.push_back(this_comp_eta);
      tower_phi.push_back(this_comp_phi);
      
    } // end loop over constituents


    m_jet_E.push_back(this_e);
    m_jet_eta.push_back(this_eta);
    m_jet_phi.push_back(this_phi);
    m_jet_pT.push_back(this_pt);
    m_jet_comp_ieta.push_back(tower_ieta);
    m_jet_comp_iphi.push_back(tower_iphi);
    m_jet_comp_layerid.push_back(tower_caloid);
    m_jet_comp_E.push_back(tower_E);
    m_jet_comp_eta.push_back(tower_eta);
    m_jet_comp_phi.push_back(tower_phi);

  } // end loop over jets

  if ( Verbosity() > 0 ) 
  {
    std::cout << PHWHERE << " - Found " << jets->size() << " raw jets in node " << node_name << std::endl;
  }

  m_jet_trees[idx]->Fill();

  
  return Fun4AllReturnCodes::EVENT_OK;

}








   