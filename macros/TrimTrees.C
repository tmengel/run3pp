int TrimTrees(const std::string& infile = "/sphenix/tg/tg01/jets/tmengel/run3pp/new_newcdbtag_v008/79309/AnaTree_run3pp_new_newcdbtag_v008-00079309-00000.root", const std::string& outfile = "test.root")
{
    // get list of files in data_dir
    std::vector<std::string> files = {infile};

    int event_id = 0;
    int gl1_scaled_triggervec[64];
    int gl1_live_triggervec[64];
    float zvtx_mbd;
    float mbdout_sumq_N, mbdout_sumq_S;
    float mbdout_avgt_N, mbdout_avgt_S;
    int mbdout_n_N, mbdout_n_S;
    float mbdout_q_N[64], mbdout_q_S[64];
    float mbdout_t_N[64], mbdout_t_S[64];
    float mbdout_r_N[64], mbdout_r_S[64];
    float mbdout_phi_N[64], mbdout_phi_S[64];
    float zdc_E_S[4], zdc_E_N[4];
    float zdc_t_S[4], zdc_t_N[4];
    float zvtx_zdc;
    float zdcinfo_sumE_S, zdcinfo_sumE_N;
    float cemc_E[24][64];
    float hcalin_E[24][64];
    float hcalout_E[24][64];
    int cemc_isgood[24][64];
    float hcalin_isgood[24][64];
    float hcalout_isgood[24][64];

    auto fout = TFile::Open( outfile.c_str(), "RECREATE" );
    float cemc_sum_E, hcalin_sum_E, hcalout_sum_E;
    int event_id_merged = 0;
    auto outtree = new TTree("T", "T");
    outtree->Branch("event_id", &event_id_merged, "event_id/I");
    outtree->Branch("gl1_scaled_triggervec", gl1_scaled_triggervec, "gl1_scaled_triggervec[64]/I");
    outtree->Branch("gl1_live_triggervec", gl1_live_triggervec, "gl1_live_triggervec[64]/I");
    outtree->Branch("zvtx_mbd", &zvtx_mbd, "zvtx_mbd/F");
    outtree->Branch("mbdout_sumq_N", &mbdout_sumq_N, "mbdout_sumq_N/F");
    outtree->Branch("mbdout_sumq_S", &mbdout_sumq_S, "mbdout_sumq_S/F");
    outtree->Branch("mbdout_avgt_N", &mbdout_avgt_N, "mbdout_avgt_N/F");
    outtree->Branch("mbdout_avgt_S", &mbdout_avgt_S, "mbdout_avgt_S/F");
    outtree->Branch("mbdout_n_N", &mbdout_n_N, "mbdout_n_N/I");
    outtree->Branch("mbdout_n_S", &mbdout_n_S, "mbdout_n_S/I");
    outtree->Branch("mbdout_q_N", mbdout_q_N, "mbdout_q_N[64]/F");
    outtree->Branch("mbdout_q_S", mbdout_q_S, "mbdout_q_S[64]/F");
    outtree->Branch("mbdout_t_N", mbdout_t_N, "mbdout_t_N[64]/F");
    outtree->Branch("mbdout_t_S", mbdout_t_S, "mbdout_t_S[64]/F");
    outtree->Branch("mbdout_r_N", mbdout_r_N, "mbdout_r_N[64]/F");
    outtree->Branch("mbdout_r_S", mbdout_r_S, "mbdout_r_S[64]/F");
    outtree->Branch("mbdout_phi_N", mbdout_phi_N, "mbdout_phi_N[64]/F");
    outtree->Branch("mbdout_phi_S", mbdout_phi_S, "mbdout_phi_S[64]/F");
    outtree->Branch("zdc_E_S", zdc_E_S, "zdc_E_S[4]/F");
    outtree->Branch("zdc_E_N", zdc_E_N, "zdc_E_N[4]/F");
    outtree->Branch("zdc_t_S", zdc_t_S, "zdc_t_S[4]/F");
    outtree->Branch("zdc_t_N", zdc_t_N, "zdc_t_N[4]/F");
    outtree->Branch("zvtx_zdc", &zvtx_zdc, "zvtx_zdc/F");
    outtree->Branch("zdcinfo_sumE_S", &zdcinfo_sumE_S, "zdcinfo_sumE_S/F");
    outtree->Branch("zdcinfo_sumE_N", &zdcinfo_sumE_N, "zdcinfo_sumE_N/F");
    outtree->Branch("cemc_sum_E", &cemc_sum_E, "cemc_sum_E/F");
    outtree->Branch("hcalin_sum_E", &hcalin_sum_E, "hcalin_sum_E/F");
    outtree->Branch("hcalout_sum_E", &hcalout_sum_E, "hcalout_sum_E/F");

    std::cout << "Processing files..." << std::endl;
    event_id_merged = 0;
    int ifile = 0;
    for ( const auto& file : files ) {
        std::cout << "\tProcessing file: " << ifile << " / " << files.size() << "\r" << std::flush;
        ifile++;

        auto fin = TFile::Open( file.c_str(), "READ" );
        if ( !fin || fin->IsZombie() ) {
            std::cerr << "Error opening file: " << file << std::endl;
            continue;
        }
        auto intree = (TTree*)fin->Get("T");
        if ( !intree ) {
            std::cerr << "Error: TTree 'T' not found in file: " << file << std::endl;
            fin->Close();
            continue;
        }
        // set branches
        intree -> SetBranchStatus("*", false); // disable all branches  
        intree->SetBranchStatus("gl1_scaled_triggervec", true);
        intree->SetBranchStatus("gl1_live_triggervec", true);
        intree->SetBranchStatus("zvtx", true);
        intree->SetBranchStatus("mbdout_sumq_N", true);
        intree->SetBranchStatus("mbdout_sumq_S", true);
        intree->SetBranchStatus("mbdout_avgt_N", true);
        intree->SetBranchStatus("mbdout_avgt_S", true);
        intree->SetBranchStatus("mbdout_n_N", true);
        intree->SetBranchStatus("mbdout_n_S", true);
        intree->SetBranchStatus("mbdout_q_N", true);
        intree->SetBranchStatus("mbdout_q_S", true);
        intree->SetBranchStatus("mbdout_t_N", true);
        intree->SetBranchStatus("mbdout_t_S", true);
        intree->SetBranchStatus("mbdout_r_N", true);
        intree->SetBranchStatus("mbdout_r_S", true);
        intree->SetBranchStatus("mbdout_phi_N", true);
        intree->SetBranchStatus("mbdout_phi_S", true);
        intree->SetBranchStatus("zdc_E_S", true);
        intree->SetBranchStatus("zdc_E_N", true);
        intree->SetBranchStatus("zdc_t_S", true);
        intree->SetBranchStatus("zdc_t_N", true);
        intree->SetBranchStatus("zdcinfo_vtx", true);
        intree->SetBranchStatus("zdcinfo_sumE_S", true);
        intree->SetBranchStatus("zdcinfo_sumE_N", true);
        intree->SetBranchStatus("cemc_E", true);
        intree->SetBranchStatus("hcalin_E", true);
        intree->SetBranchStatus("hcalout_E", true);
        intree->SetBranchStatus("cemc_isgood", true);
        intree->SetBranchStatus("hcalin_isgood", true);
        intree->SetBranchStatus("hcalout_isgood", true);
        
        intree->SetBranchAddress("event_id", &event_id);
        intree->SetBranchAddress("gl1_scaled_triggervec", gl1_scaled_triggervec);
        intree->SetBranchAddress("gl1_live_triggervec", gl1_live_triggervec);
        intree->SetBranchAddress("zvtx", &zvtx_mbd);
        intree->SetBranchAddress("mbdout_sumq_N", &mbdout_sumq_N);
        intree->SetBranchAddress("mbdout_sumq_S", &mbdout_sumq_S);
        intree->SetBranchAddress("mbdout_avgt_N", &mbdout_avgt_N);
        intree->SetBranchAddress("mbdout_avgt_S", &mbdout_avgt_S);
        intree->SetBranchAddress("mbdout_n_N", &mbdout_n_N);
        intree->SetBranchAddress("mbdout_n_S", &mbdout_n_S);
        intree->SetBranchAddress("mbdout_q_N", mbdout_q_N);
        intree->SetBranchAddress("mbdout_q_S", mbdout_q_S);
        intree->SetBranchAddress("mbdout_t_N", mbdout_t_N);
        intree->SetBranchAddress("mbdout_t_S", mbdout_t_S);
        intree->SetBranchAddress("mbdout_r_N", mbdout_r_N);
        intree->SetBranchAddress("mbdout_r_S", mbdout_r_S);
        intree->SetBranchAddress("mbdout_phi_N", mbdout_phi_N);
        intree->SetBranchAddress("mbdout_phi_S", mbdout_phi_S);
        intree->SetBranchAddress("zdc_E_S", zdc_E_S);
        intree->SetBranchAddress("zdc_E_N", zdc_E_N);
        intree->SetBranchAddress("zdc_t_S", zdc_t_S);
        intree->SetBranchAddress("zdc_t_N", zdc_t_N);
        intree->SetBranchAddress("zdcinfo_vtx", &zvtx_zdc);
        intree->SetBranchAddress("zdcinfo_sumE_S", &zdcinfo_sumE_S);
        intree->SetBranchAddress("zdcinfo_sumE_N", &zdcinfo_sumE_N);
        intree->SetBranchAddress("cemc_E", cemc_E);
        intree->SetBranchAddress("hcalin_E", hcalin_E);
        intree->SetBranchAddress("hcalout_E", hcalout_E);
        intree->SetBranchAddress("cemc_isgood", cemc_isgood);
        intree->SetBranchAddress("hcalin_isgood", hcalin_isgood);
        intree->SetBranchAddress("hcalout_isgood", hcalout_isgood);
        int nentries = intree->GetEntries();
        // std::cout << "Processing file: " << file << " with " << nentries << " entries." << std::endl;

        for ( int i=0; i<nentries; ++i ) {
            if (i % (nentries/10) == 0) {
                std::cout << "\t\tProcessing entry " << i << " / " << nentries << "\n\r" << std::flush;
            }

            intree->GetEntry(i);
            
            cemc_sum_E = 0.0f;
            hcalin_sum_E = 0.0f;
            hcalout_sum_E = 0.0f;
            for ( int ix=0; ix<24; ++ix ) {
                for ( int iy=0; iy<64; ++iy ) {
                    if (cemc_isgood[ix][iy])
                        cemc_sum_E += cemc_E[ix][iy];   
                    if (hcalin_isgood[ix][iy])
                        hcalin_sum_E += hcalin_E[ix][iy];   
                    if (hcalout_isgood[ix][iy])
                        hcalout_sum_E += hcalout_E[ix][iy];
                }
            }
            outtree->Fill();
            event_id_merged++;
            std::cout << "\r" << std::flush;

        } // end of entries loop
        std::cout << "Finished processing file: " << file << std::endl;
        fin->Close();
    } // end of files loop
    std::cout << "Writing output file..." << std::endl;
    fout->cd();
    outtree->Write();
    fout->Close();
    std::cout << "Done. Output written to " << outfile << std::endl;

    return 0;
}