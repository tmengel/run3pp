#ifndef TreeWriter_H
#define TreeWriter_H

#include <fun4all/SubsysReco.h>

#include <fun4all/Fun4AllReturnCodes.h>

#include <string>
#include <vector>


class PHCompositeNode;
class TTree;

class TreeWriter : public SubsysReco
{
 public:

  // super simple tree maker
  TreeWriter( const std::string & outputfile = "output.root" ); 
  ~TreeWriter() override;

  int Init( PHCompositeNode * /*topNode*/) override;
  int process_event( PHCompositeNode * topNode ) override;
  int End( PHCompositeNode * /*topNode*/ ) override;
  int ResetEvent( PHCompositeNode * /*topNode*/ ) override;
  
  void add_gl1_node ( const std::string & name = "GL1Packet"){  m_gl1_node = name; }

  void add_zvtx_node ( const std::string & name = "GlobalVertexMap" ){ m_zvtx_node = name; }
  
  void add_mbdout_node ( const std::string & name = "MbdOut" ) { m_mbdout_node = name; }
  void add_mbdpmt_node ( const std::string & name = "MbdPmtContainer" ) { m_mbdpmt_node = name; }

  void add_sepd_node( const std::string &name = "TOWERINFO_CALIB_SEPD" ) { m_sepd_node = name; }

  void add_cemc_node ( const std::string & name = "TOWERINFO_CALIB_CEMC_RETOWER" ) { m_cemc_node = name; }
  void add_hcalin_node ( const std::string & name = "TOWERINFO_CALIB_HCALIN" ) { m_hcalin_node = name; }
  void add_hcalout_node ( const std::string & name = "TOWERINFO_CALIB_HCALOUT" ) { m_hcalout_node = name; }
   
  void add_jet_node ( const std::string & name ) { m_jet_nodes.push_back(name); }

  void add_zdc_node ( const std::string &name = "TOWERS_ZDC" ) { m_zdc_node = name; }
  void add_zdcinfo_node ( const std::string &name = "ZdcInfo" ) { m_zdcinfo_node = name; }

 private:

 
  int Init_Trees();
  int Reset_Vars();
  int Fill_Vars( PHCompositeNode * topNode );
    
  // output file name
  std::string m_output_filename { "" };

  // trees
  TTree * m_run_tree {nullptr};
  TTree * m_tree {nullptr};
  int m_event_id {-1};

  // gl1
  std::string m_gl1_node {""};
  int m_scaled_triggervec[64] = {0};
  int m_live_triggervec[64] = {0};
  void Reset_GL1();
  void Init_GL1_Branches();
  int Get_GL1( PHCompositeNode *topNode );

  // z vertex info
  std::string m_zvtx_node { "" };
  float m_zvtx { 0.0 };
  void Reset_Zvtx();
  void Init_Zvtx_Branches();
  int Get_Zvtx( PHCompositeNode *topNode );

  // sepd
  std::string m_sepd_node { "" };
  std::vector< float >  m_sepd_energy {};
  std::vector< int  >   m_sepd_isgood {};
  std::vector< int  >   m_sepd_arm {};
  std::vector< float >  m_sepd_radius {};
  std::vector< float >  m_sepd_phi {};
  void Reset_sEPD();
  void Init_sEPD_Branches();
  int Get_sEPD( PHCompositeNode *topNode );


  // mbd
  std::string m_mbdout_node { "" };
  std::string m_mbdpmt_node { "" };
  float m_mbdout_sumq_N { 0 };
  float m_mbdout_sumq_S { 0 };
  float m_mbdout_avgt_N { 0 };
  float m_mbdout_avgt_S { 0 };
  int m_mbdout_n_N { 0 };
  int m_mbdout_n_S { 0 };
  float m_mbdout_q_N[64] = {0};
  float m_mbdout_q_S[64] = {0};
  float m_mbdout_t_N[64] = {0};
  float m_mbdout_t_S[64] = {0};
  float m_mbdout_r_N[64] = {0};
  float m_mbdout_r_S[64] = {0};
  float m_mbdout_phi_N[64] = {0};
  float m_mbdout_phi_S[64] = {0};
  float m_mbdpmt_avgt_S { 0.0 };
  float m_mbdpmt_avgt_N { 0.0 };
  float m_mbdpmt_sumq_S { 0.0 };
  float m_mbdpmt_sumq_N { 0.0 };
  void Reset_MBD();
  void Init_MBD_Branches();
  int Get_MBD( PHCompositeNode *topNode );

  // zdc
  std::string m_zdc_node { "" };
  std::string m_zdcinfo_node { "" };
  float m_zdc_E_S[4] = {0};
  float m_zdc_E_N[4] = {0};
  float m_zdc_t_S[4] = {0};
  float m_zdc_t_N[4] = {0};
  float m_zdcinfo_vtx{0.0};
  float m_zdcinfo_sumE_S{0.0};
  float m_zdcinfo_sumE_N{0.0};
  void Reset_ZDC();
  void Init_ZDC_Branches();
  int Get_ZDC( PHCompositeNode *topNode );

  // calo info
  std::string m_cemc_node { "" };
  std::string m_hcalin_node { "" };
  std::string m_hcalout_node { "" };
  float m_cemc_E[24][64] {};
  float m_hcalin_E[24][64] {};
  float m_hcalout_E[24][64] {};
  float m_cemc_isgood[24][64] {};
  float m_hcalin_isgood[24][64] {};
  float m_hcalout_isgood[24][64] {};
  float m_cemc_time[24][64] {};
  float m_hcalin_time[24][64] {};
  float m_hcalout_time[24][64] {};
  float m_cemc_eta[24][64] {};
  float m_hcalin_eta[24][64] {};
  float m_hcalout_eta[24][64] {};
  float m_cemc_phi[24][64] {};
  float m_hcalin_phi[24][64] {};
  float m_hcalout_phi[24][64] {};

  void Reset_Calo( const std::string & node );
  void Init_Calo_Branches();
  int Get_Calo( PHCompositeNode *topNode , const std::string & node );

  // raw jet info
  std::vector< std::string > m_jet_nodes {};
  TTree * m_jet_trees[16] = { nullptr };
  std::vector < float > m_jet_E {};
  std::vector < float > m_jet_phi {};
  std::vector < float > m_jet_eta {};
  std::vector < float > m_jet_pT {};
  std::vector < std::vector < int > > m_jet_comp_ieta {};
  std::vector < std::vector < int > > m_jet_comp_iphi {};
  std::vector < std::vector < int > > m_jet_comp_layerid {};
  std::vector < std::vector < float > > m_jet_comp_E {};
  std::vector < std::vector < float > > m_jet_comp_eta {};
  std::vector < std::vector < float > > m_jet_comp_phi {};
  void Reset_Jets();
  void Init_Jet_Tree( const int idx );
  int Get_Jets( PHCompositeNode *topNode , const int idx );


 
 
};


#endif
