#ifndef __PLOT_MBD_C__
#define __PLOT_MBD_C__

#include <sPhenixStyle.C>

#include <fun4all/Fun4AllUtils.h>

R__LOAD_LIBRARY( libfun4all.so )


int draw_MBD_sigmaQ( const std::string & plotfile = "test.root" , const std::string & prefix = "" )
{
    auto fin = TFile::Open( plotfile.c_str(), "READ" );
    if ( !fin || fin -> IsZombie() ) {
        std::cerr << "Error: could not open plot file " << plotfile << std::endl;
        return 1;
    }
    std::cout << "Opened plot file: " << plotfile << std::endl;
    auto t = (TTree*)fin->Get("T");
    if ( !t ) {
        std::cerr << "Error: could not retrieve tree T from plot file " << plotfile << std::endl;
        return 1;
    }
    int nevents, run_number, run_segment;
    t -> SetBranchAddress( "nevents", &nevents );
    t -> SetBranchAddress( "run_number", &run_number );
    t -> SetBranchAddress( "run_segment", &run_segment );
    t -> GetEntry(0);

    std::vector<std::string > tags = 
    {
        "#bf{#it{sPHENIX}}#kern[0.1]{#it{Internal}}",
        Form("2025#kern[0.1]{#it{p + p}}, Run %d-%05d", run_number, run_segment),
        Form("N_{events} = %d", nevents)
    };

    TCanvas * c;

    std::vector<std::string> histNames1D = {
        "h_mbdout_sumq_N",
        "h_mbdout_sumq_S",
    };
    std::vector<std::string> labs = {
        "North",
        "South"
    };
    
    int colors[] = { kAzure+2, kRed, kRed };
    int lineStyles[] = { 1, 1, 1, 2 };

    {
        c = new TCanvas("c", "c", 1200, 800);
        c -> cd();
        c -> SetLogy();
        gPad -> SetLeftMargin(0.12);
        gPad -> SetBottomMargin(0.12);
        gPad -> SetTopMargin(0.05);
        gPad -> SetRightMargin(0.05);
        auto tex = new TLatex();
        tex -> SetNDC();
        tex -> SetTextSize(0.04);

        for ( const auto & histName : histNames1D ) {
            auto h = (TH1F*)fin->Get( histName.c_str() );
            if ( !h ) {
                std::cerr << "Error: could not retrieve histogram " << histName << " from file " << plotfile << std::endl;
                continue;
            }
            h -> SetLineColor( colors[ &histName - &histNames1D[0] ] );
            h -> SetLineStyle( lineStyles[ &histName - &histNames1D[0] ] );
            h -> SetLineWidth( 2 );
            h -> GetXaxis() -> SetTitle( "#Sigma Q" );
            h -> GetYaxis() -> SetTitle( "Counts" );
            h -> GetYaxis() -> SetTitleOffset( 1.2 );
            h -> GetXaxis() -> SetTitleOffset( 1.1 );
            h -> GetXaxis() -> SetNdivisions(505);
            h -> GetXaxis() -> SetRangeUser(0, 100);
            h -> SetTitle( "" );
            if ( &histName == &histNames1D[0] ) {
                h -> Draw("HIST");
            } else {
                h -> Draw("HIST SAME");
            }
        }
        for ( unsigned int i = 0; i < tags.size(); ++i ) {
            tex -> DrawLatex( 0.55, 0.85 - i * 0.05, tags[i].c_str() );
        }
        for ( const auto & histName : histNames1D ) {
            tex -> SetTextColor( colors[ &histName - &histNames1D[0] ] );
            tex -> DrawLatex( 0.55, 0.7 - (&histName - &histNames1D[0]) * 0.04, labs[ &histName - &histNames1D[0] ].c_str() );
        }
        c -> Update();
        c -> SaveAs( Form("%smbd_1D_plots.pdf", prefix.c_str() ) );
        delete c;
        delete tex;
    }
    
    fin -> Close();
    return 0;
}
int draw_MBD_avgTime( const std::string & plotfile = "test.root" , const std::string & prefix = "" )
{
    auto fin = TFile::Open( plotfile.c_str(), "READ" );
    if ( !fin || fin -> IsZombie() ) {
        std::cerr << "Error: could not open plot file " << plotfile << std::endl;
        return 1;
    }
    std::cout << "Opened plot file: " << plotfile << std::endl;
    auto t = (TTree*)fin->Get("T");
    if ( !t ) {
        std::cerr << "Error: could not retrieve tree T from plot file " << plotfile << std::endl;
        return 1;
    }
    int nevents, run_number, run_segment;
    t -> SetBranchAddress( "nevents", &nevents );
    t -> SetBranchAddress( "run_number", &run_number );
    t -> SetBranchAddress( "run_segment", &run_segment );
    t -> GetEntry(0);

    std::vector<std::string > tags = 
    {
        "#bf{#it{sPHENIX}}#kern[0.1]{#it{Internal}}",
        Form("2025#kern[0.1]{#it{p + p}}, Run %d-%05d", run_number, run_segment),
        Form("N_{events} = %d", nevents)
    };

    TCanvas * c;

    std::vector<std::string> histNames1D = {
        "h_mbdout_avgt_N",
        "h_mbdout_avgt_S",
        "h_mbdpmt_avgt_N",
        "h_mbdpmt_avgt_S",
    };
    std::vector<std::string> labs = {
        "North - Raw",
        "South - Raw",
        "North",
        "South"
    };
    
    int colors[] = { kAzure+2, kRed, kBlue, kMagenta };
    int lineStyles[] = { 1, 1, 1, 1 };

    {
        c = new TCanvas("c", "c", 1200, 800);
        c -> cd();
        c -> SetLogy();
        gPad -> SetLeftMargin(0.12);
        gPad -> SetBottomMargin(0.12);
        gPad -> SetTopMargin(0.05);
        gPad -> SetRightMargin(0.05);
        auto tex = new TLatex();
        tex -> SetNDC();
        tex -> SetTextSize(0.04);

        for ( const auto & histName : histNames1D ) {
            auto h = (TH1F*)fin->Get( histName.c_str() );
            if ( !h ) {
                std::cerr << "Error: could not retrieve histogram " << histName << " from file " << plotfile << std::endl;
                continue;
            }
            h -> SetLineColor( colors[ &histName - &histNames1D[0] ] );
            h -> SetLineStyle( lineStyles[ &histName - &histNames1D[0] ] );
            h -> SetLineWidth( 2 );
            h -> GetXaxis() -> SetTitle( "<t> (ns)" );
            h -> GetYaxis() -> SetTitle( "Counts" );
            h -> GetYaxis() -> SetTitleOffset( 1.2 );
            h -> GetXaxis() -> SetTitleOffset( 1.1 );
            h -> GetXaxis() -> SetNdivisions(505);
            h -> SetTitle( "" );
            if ( &histName == &histNames1D[0] ) {
                h -> Draw("HIST");
            } else {
                h -> Draw("HIST SAME");
            }
        }
        for ( unsigned int i = 0; i < tags.size(); ++i ) {
            tex -> DrawLatex( 0.15, 0.85 - i * 0.05, tags[i].c_str() );
        }
        for ( const auto & histName : histNames1D ) {
            tex -> SetTextColor( colors[ &histName - &histNames1D[0] ] );
            tex -> DrawLatex( 0.15, 0.7 - (&histName - &histNames1D[0]) * 0.04, labs[ &histName - &histNames1D[0] ].c_str() );
        }
        c -> Update();
        c -> SaveAs( Form("%smbd_avgT_plots.pdf", prefix.c_str() ) );
        delete c;
        delete tex;
    }
    
    fin -> Close();
    return 0;
}
int draw_MBD_R( const std::string & plotfile = "test.root" , const std::string & prefix = "" )
{
    auto fin = TFile::Open( plotfile.c_str(), "READ" );
    if ( !fin || fin -> IsZombie() ) {
        std::cerr << "Error: could not open plot file " << plotfile << std::endl;
        return 1;
    }
    std::cout << "Opened plot file: " << plotfile << std::endl;
    auto t = (TTree*)fin->Get("T");
    if ( !t ) {
        std::cerr << "Error: could not retrieve tree T from plot file " << plotfile << std::endl;
        return 1;
    }
    int nevents, run_number, run_segment;
    t -> SetBranchAddress( "nevents", &nevents );
    t -> SetBranchAddress( "run_number", &run_number );
    t -> SetBranchAddress( "run_segment", &run_segment );
    t -> GetEntry(0);

    std::vector<std::string > tags = 
    {
        "#bf{#it{sPHENIX}}#kern[0.1]{#it{Internal}}",
        Form("2025#kern[0.1]{#it{p + p}}, Run %d-%05d", run_number, run_segment),
        Form("N_{events} = %d", nevents)
    };

    TCanvas * c;

    std::vector<std::string> histNames1D = {
        "h_mbdout_r_N",
        "h_mbdout_r_S",
    };
    std::vector<std::string> labs = {
        "North",
        "South",
    };
    
    int colors[] = { kAzure+2, kRed, kBlue, kMagenta };
    int lineStyles[] = { 1, 2, 1, 1 };

    {
        c = new TCanvas("c", "c", 1200, 800);
        c -> cd();
        gPad -> SetLeftMargin(0.12);
        gPad -> SetBottomMargin(0.12);
        gPad -> SetTopMargin(0.05);
        gPad -> SetRightMargin(0.05);
        auto tex = new TLatex();
        tex -> SetNDC();
        tex -> SetTextSize(0.04);

        for ( const auto & histName : histNames1D ) {
            auto h = (TH1F*)fin->Get( histName.c_str() );
            if ( !h ) {
                std::cerr << "Error: could not retrieve histogram " << histName << " from file " << plotfile << std::endl;
                continue;
            }
            h -> SetLineColor( colors[ &histName - &histNames1D[0] ] );
            h -> SetLineStyle( lineStyles[ &histName - &histNames1D[0] ] );
            h -> SetLineWidth( 2 );
            h -> GetXaxis() -> SetTitle( "R (cm)" );
            h -> GetYaxis() -> SetTitle( "Counts" );
            h -> GetYaxis() -> SetTitleOffset( 1.2 );
            h -> GetXaxis() -> SetTitleOffset( 1.1 );
            h -> GetXaxis() -> SetNdivisions(505);
            h -> SetTitle( "" );
            if ( &histName == &histNames1D[0] ) {
                h -> Draw("HIST");
            } else {
                h -> Draw("HIST SAME");
            }
        }
        for ( unsigned int i = 0; i < tags.size(); ++i ) {
            tex -> DrawLatex( 0.55, 0.85 - i * 0.05, tags[i].c_str() );
        }
        for ( const auto & histName : histNames1D ) {
            tex -> SetTextColor( colors[ &histName - &histNames1D[0] ] );
            tex -> DrawLatex( 0.55, 0.7 - (&histName - &histNames1D[0]) * 0.04, labs[ &histName - &histNames1D[0] ].c_str() );
        }
        c -> Update();
        c -> SaveAs( Form("%smbd_R_plots.pdf", prefix.c_str() ) );
        delete c;
        delete tex;
    }
    
    fin -> Close();
    return 0;
}
int draw_MBD_phi( const std::string & plotfile = "test.root" , const std::string & prefix = "" )
{
    auto fin = TFile::Open( plotfile.c_str(), "READ" );
    if ( !fin || fin -> IsZombie() ) {
        std::cerr << "Error: could not open plot file " << plotfile << std::endl;
        return 1;
    }
    std::cout << "Opened plot file: " << plotfile << std::endl;
    auto t = (TTree*)fin->Get("T");
    if ( !t ) {
        std::cerr << "Error: could not retrieve tree T from plot file " << plotfile << std::endl;
        return 1;
    }
    int nevents, run_number, run_segment;
    t -> SetBranchAddress( "nevents", &nevents );
    t -> SetBranchAddress( "run_number", &run_number );
    t -> SetBranchAddress( "run_segment", &run_segment );
    t -> GetEntry(0);

    std::vector<std::string > tags = 
    {
        "#bf{#it{sPHENIX}}#kern[0.1]{#it{Internal}}",
        Form("2025#kern[0.1]{#it{p + p}}, Run %d-%05d", run_number, run_segment),
        Form("N_{events} = %d", nevents)
    };

    TCanvas * c;

    std::vector<std::string> histNames1D = {
        "h_mbdout_phi_N",
        "h_mbdout_phi_S",
    };
    std::vector<std::string> labs = {
        "North",
        "South",
    };
    
    int colors[] = { kAzure+2, kRed, kBlue, kMagenta };
    int lineStyles[] = { 1, 2, 1, 1 };

    {
        c = new TCanvas("c", "c", 1200, 800);
        c -> cd();
        gPad -> SetLeftMargin(0.12);
        gPad -> SetBottomMargin(0.12);
        gPad -> SetTopMargin(0.05);
        gPad -> SetRightMargin(0.05);
        auto tex = new TLatex();
        tex -> SetNDC();
        tex -> SetTextSize(0.04);
        for ( const auto & histName : histNames1D ) {
            auto h = (TH1F*)fin->Get( histName.c_str() );
            if ( !h ) {
                std::cerr << "Error: could not retrieve histogram " << histName << " from file " << plotfile << std::endl;
                continue;
            }
            h -> SetLineColor( colors[ &histName - &histNames1D[0] ] );
            h -> SetLineStyle( lineStyles[ &histName - &histNames1D[0] ] );
            h -> SetLineWidth( 2 );
            h -> GetXaxis() -> SetTitle( "#phi (rad)" );
            h -> GetYaxis() -> SetTitle( "Counts" );
            h -> GetYaxis() -> SetTitleOffset( 1.2 );
            h -> GetXaxis() -> SetTitleOffset( 1.1 );
            h -> GetXaxis() -> SetNdivisions(505);
            h -> SetTitle( "" );
            if ( &histName == &histNames1D[0] ) {
                h -> Draw("HIST");
            } else {
                h -> Draw("HIST SAME");
            }
        }
        for ( unsigned int i = 0; i < tags.size(); ++i ) {
            tex -> DrawLatex( 0.55, 0.85 - i * 0.05, tags[i].c_str() );
        }
        for ( const auto & histName : histNames1D ) {
            tex -> SetTextColor( colors[ &histName - &histNames1D[0] ] );
            tex -> DrawLatex( 0.55, 0.7 - (&histName - &histNames1D[0]) * 0.04, labs[ &histName - &histNames1D[0] ].c_str() );
        }
        c -> Update();
        c -> SaveAs( Form("%smbd_phi_plots.pdf", prefix.c_str() ) );
        delete c;
        delete tex;
    }

    fin -> Close();
    return 0;
}
int draw_MBD_polar_Rphi( const std::string & infile, const std::string & prefix = "" )
{

    auto fin = TFile::Open( infile.c_str(), "READ" );
    if ( !fin || fin -> IsZombie() ) {
        std::cerr << "Error: could not open input file " << infile << std::endl;
        return 1;
    }
    std::vector<std::string> histnames = {
        "h_mbdout_polar_N",
        "h_mbdout_polar_S",
    };
   
    // draw polar R vs phi distributions 
    for ( const auto & histname : histnames )
    {
        auto c = new TCanvas("c", "c", 1200, 1200);
        c -> cd();
        // gPad -> SetLeftMargin(0.12);
        // gPad -> SetBottomMargin(0.12);
        // gPad -> SetTopMargin(0.05);
        // gPad -> SetRightMargin(0.25);
        auto h = (TH2F*)fin->Get( histname.c_str() );
        if ( !h ) {
            std::cerr << "Error: could not retrieve histogram " << histname << " from file " << infile << std::endl;
            continue;
        }
        // draw in polar coordinates
        // h -> GetXaxis() -> SetTitle( "#phi (rad)" );
        // h -> GetYaxis() -> SetTitle( "R (cm)" );
        // h -> GetYaxis() -> SetTitleOffset( 1.2 );
        // h -> GetXaxis() -> SetTitleOffset( 1.1 );
        h -> SetTitle( "" );
        h -> Draw("COLZ POLAR");
        h -> GetXaxis() -> SetRangeUser(-1000, 1000 );
        h -> GetYaxis() -> SetRangeUser(-1000, 1000 );
        h -> GetXaxis() -> SetTitle( "#phi (rad)" );

        h -> GetZaxis() -> SetTitle( "Counts" );
        // make it fit in the canvas

        
        c -> SaveAs( Form("%smbd_polar_Rphi.pdf", prefix.c_str() ) );
        // c -> Clear();
        // delete c;

    }
    fin -> Close();
    return 0;
}

int plot_MBD(const std::string & infile="/sphenix/tg/tg01/jets/tmengel/run3pp/new_newcdbtag_v008/79317/AnaTree_run3pp_new_newcdbtag_v008-00079309-00001.root", const std::string & outfile = "test.root")
{
    // std::cout << "Starting MBD plotting with input file: " << infile << std::endl;

    // // get run number a
    // std::pair<int, int> runseg = Fun4AllUtils::GetRunSegment( infile );
    // int run_number = runseg.first;
    // int run_segment = runseg.second;
    // std::cout << "Run number: " << run_number << ", Run segment: " << run_segment << std::endl;

    // SetsPhenixStyle();
    // gStyle->SetOptStat(0);
    // gStyle->SetOptTitle(0);
    // gStyle->SetPalette(kBird);

    // auto fin = TFile::Open( infile.c_str(), "READ" );
    // if ( !fin || fin -> IsZombie() ) {
    //     std::cerr << "Error: could not open input file " << infile << std::endl;
    //     return 1;
    // }
    // auto t = (TTree*)fin->Get("T");
    // auto run = (TTree*)fin->Get("run");
    // if ( !t || !run ) {
    //     std::cerr << "Error: could not retrieve trees from input file " << infile << std::endl;
    //     return 1;
    // }
    // std::cout << "Successfully opened input file and retrieved trees." << std::endl;

    // int nevents;
    // float mbdout_sumq_N, mbdout_sumq_S, mbdout_avgt_N, mbdout_avgt_S;
    // int mbdout_n_N, mbdout_n_S;
    // float mbdout_q_N[64], mbdout_q_S[64];
    // float mbdout_t_N[64], mbdout_t_S[64];
    // float mbdout_r_N[64], mbdout_r_S[64];
    // float mbdout_phi_N[64], mbdout_phi_S[64];
    // float mbdpmt_avgt_S, mbdpmt_avgt_N, mbdpmt_sumq_S, mbdpmt_sumq_N;
    // t -> SetBranchStatus( "*", false );
    // run -> SetBranchStatus( "*", false );
    // std::vector<std::string> branchNames = {
    //     "mbdout_sumq_N", "mbdout_sumq_S", 
    //     "mbdout_avgt_N", "mbdout_avgt_S",
    //     "mbdout_n_N", "mbdout_n_S",
    //     "mbdout_q_N", "mbdout_q_S",
    //     "mbdout_t_N", "mbdout_t_S",
    //     "mbdout_r_N", "mbdout_r_S",
    //     "mbdout_phi_N", "mbdout_phi_S",
    //     "mbdpmt_avgt_S", "mbdpmt_avgt_N",
    //     "mbdpmt_sumq_S", "mbdpmt_sumq_N"
    // };
    // for ( const auto & branchName : branchNames ) {
    //     t -> SetBranchStatus( branchName.c_str(), true );
    // }
    // run -> SetBranchStatus( "nevents", true );

    // run -> SetBranchAddress( "nevents", &nevents );
    // t -> SetBranchAddress( "mbdout_sumq_N", &mbdout_sumq_N );
    // t -> SetBranchAddress( "mbdout_sumq_S", &mbdout_sumq_S );
    // t -> SetBranchAddress( "mbdout_avgt_N", &mbdout_avgt_N );
    // t -> SetBranchAddress( "mbdout_avgt_S", &mbdout_avgt_S );
    // t -> SetBranchAddress( "mbdout_n_N", &mbdout_n_N );
    // t -> SetBranchAddress( "mbdout_n_S", &mbdout_n_S );
    // t -> SetBranchAddress( "mbdout_q_N", mbdout_q_N );
    // t -> SetBranchAddress( "mbdout_q_S", mbdout_q_S );
    // t -> SetBranchAddress( "mbdout_t_N", mbdout_t_N );
    // t -> SetBranchAddress( "mbdout_t_S", mbdout_t_S );
    // t -> SetBranchAddress( "mbdout_r_N", mbdout_r_N );
    // t -> SetBranchAddress( "mbdout_r_S", mbdout_r_S );
    // t -> SetBranchAddress( "mbdout_phi_N", mbdout_phi_N );
    // t -> SetBranchAddress( "mbdout_phi_S", mbdout_phi_S );
    // t -> SetBranchAddress( "mbdpmt_avgt_S", &mbdpmt_avgt_S );
    // t -> SetBranchAddress( "mbdpmt_avgt_N", &mbdpmt_avgt_N );
    // t -> SetBranchAddress( "mbdpmt_sumq_S", &mbdpmt_sumq_S );
    // t -> SetBranchAddress( "mbdpmt_sumq_N", &mbdpmt_sumq_N );
    // int nentries = t -> GetEntries();
    // run -> GetEntry(0);
    // std::cout << "Number of events in tree: " << nentries << std::endl;
    // std::cout << "Number of events in run tree: " << nevents << std::endl;
    

    // // create histrograms from TTree branches
    // TH1F * h_mbdout_sumq_N = new TH1F( "h_mbdout_sumq_N", "h_mbdout_sumq_N;#Sigma Q_{N}; Counts", 200, 0, 200 );
    // TH1F * h_mbdout_sumq_S = new TH1F( "h_mbdout_sumq_S", "h_mbdout_sumq_S;#Sigma Q_{S}; Counts", 200, 0, 200 );
    // TH1F * h_mbdout_avgt_N = new TH1F( "h_mbdout_avgt_N", "h_mbdout_avgt_N;<t>_{N}; Counts", 50, -15, 15 );
    // TH1F * h_mbdout_avgt_S = new TH1F( "h_mbdout_avgt_S", "h_mbdout_avgt_S;<t>_{S}; Counts", 50, -15, 15 );
    // TH1F * h_mbdout_n_N = new TH1F( "h_mbdout_n_N", "h_mbdout_n_N;N_{N}; Counts", 65, -0.5, 64.5 );
    // TH1F * h_mbdout_n_S = new TH1F( "h_mbdout_n_S", "h_mbdout_n_S;N_{S}; Counts", 65, -0.5, 64.5 );
    // TH1F * h_mbdpmt_sumq_N = new TH1F( "h_mbdpmt_sumq_N", "h_mbdpmt_sumq_N;#Sigma Q_{N}; Counts", 200, 0, 200 );
    // TH1F * h_mbdpmt_sumq_S = new TH1F( "h_mbdpmt_sumq_S", "h_mbdpmt_sumq_S;#Sigma Q_{S}; Counts", 200, 0, 200 );
    // TH1F * h_mbdpmt_avgt_N = new TH1F( "h_mbdpmt_avgt_N", "h_mbdpmt_avgt_N;<t>_{N}; Counts", 50, -15, 15 );
    // TH1F * h_mbdpmt_avgt_S = new TH1F( "h_mbdpmt_avgt_S", "h_mbdpmt_avgt_S;<t>_{S}; Counts", 50, -15, 15 );
    // TH1F * h_mbdout_q_N = new TH1F( "h_mbdout_q_N", "h_mbdout_q_N;Q_{N} per PMT; Counts", 100, 0, 10 );
    // TH1F * h_mbdout_q_S = new TH1F( "h_mbdout_q_S", "h_mbdout_q_S;Q_{S} per PMT; Counts", 100, 0, 10 );
    // TH1F * h_mbdout_t_N = new TH1F( "h_mbdout_t_N", "h_mbdout_t_N;t_{N} per PMT; Counts", 100, -15, 15 );
    // TH1F * h_mbdout_t_S = new TH1F( "h_mbdout_t_S", "h_mbdout_t_S;t_{S} per PMT; Counts", 100, -15, 15 );
    // TH1F * h_mbdout_r_N = new TH1F( "h_mbdout_r_N", "h_mbdout_r_N;r_{N} per PMT; Counts", 10, 7, 14 );
    // TH1F * h_mbdout_r_S = new TH1F( "h_mbdout_r_S", "h_mbdout_r_S;r_{S} per PMT; Counts", 10, 7, 14 );
    // TH1F * h_mbdout_phi_N = new TH1F( "h_mbdout_phi_N", "h_mbdout_phi_N;#phi_{N} per PMT; Counts", 50, -TMath::Pi(), TMath::Pi() );
    // TH1F * h_mbdout_phi_S = new TH1F( "h_mbdout_phi_S", "h_mbdout_phi_S;#phi_{S} per PMT; Counts", 50, -TMath::Pi(), TMath::Pi() );
    
    // // polar (r, phi) histograms
    // TH2F * h_mbdout_polar_N = new TH2F( "h_mbdout_polar_N", "h_mbdout_polar_N;r_{N} vs #phi_{N};#phi_{N};r_{N}", 50, -TMath::Pi(), TMath::Pi(), 50, 7, 14 );
    // TH2F * h_mbdout_polar_S = new TH2F( "h_mbdout_polar_S", "h_mbdout_polar_S;r_{S} vs #phi_{S};#phi_{S};r_{S}", 50, -TMath::Pi(), TMath::Pi(), 50, 7, 14 );
    // TProfile2D * p_mbdout_polar_N = new TProfile2D( "p_mbdout_polar_N", "p_mbdout_polar_N;<t>_{N} vs r_{N} and #phi_{N};#phi_{N};r_{N}", 50, -TMath::Pi(), TMath::Pi(), 50, 7, 14 );
    // TProfile2D * p_mbdout_polar_S = new TProfile2D( "p_mbdout_polar_S", "p_mbdout_polar_S;<t>_{S} vs r_{S} and #phi_{S};#phi_{S};r_{S}", 50, -TMath::Pi(), TMath::Pi(), 50, 7, 14 );
    
    // TH2F * h_mbdout_channel_q_N = new TH2F( "h_mbdout_channel_q_N", "h_mbdout_channel_q_N;PMT Channel;Q_{N}", 64, -0.5, 63.5, 100, 0, 10 );
    // TH2F * h_mbdout_channel_q_S = new TH2F( "h_mbdout_channel_q_S", "h_mbdout_channel_q_S;PMT Channel;Q_{S}", 64, -0.5, 63.5, 100, 0, 10 );
    // TH2F * h_mbdout_channel_t_N = new TH2F( "h_mbdout_channel_t_N", "h_mbdout_channel_t_N;PMT Channel;t_{N}", 64, -0.5, 63.5, 100, -15, 15 );
    // TH2F * h_mbdout_channel_t_S = new TH2F( "h_mbdout_channel_t_S", "h_mbdout_channel_t_S;PMT Channel;t_{S}", 64, -0.5, 63.5, 100, -15, 15 );

    // // loop over events
    // int nevents_processed = 0;
    // int nevents_skipped = 0;
    // int npmts_skipped = 0;
    // for ( int i = 0; i < nentries; ++i ) {

    //     // skip first 1000 events (on the fly calibration)
    //     if ( i < 1000 ) {
    //         nevents_skipped++;
    //         continue;
    //     }
        
    //     t -> GetEntry(i);
    //     nevents_processed++;
    //     if ( i % (nentries / 10) == 0 ) {
    //         std::cout << "Processing event " << i << " / " << nentries << "\r" << std::flush;
    //     }

    //     if ( mbdout_sumq_N == -999.0f || mbdout_sumq_S == -999.0f 
    //         || mbdout_avgt_N == -999.0f || mbdout_avgt_S == -999.0f 
    //         || mbdout_n_N == 0 || mbdout_n_S == 0
    //         || mbdpmt_sumq_N == -999.0f || mbdpmt_sumq_S == -999.0f
    //         || mbdpmt_avgt_N == -999.0f || mbdpmt_avgt_S == -999.0f
    //     ) {
    //         nevents_skipped++;
    //         continue;
    //     }
    //     h_mbdout_sumq_N -> Fill( mbdout_sumq_N );
    //     h_mbdout_sumq_S -> Fill( mbdout_sumq_S );
    //     h_mbdout_avgt_N -> Fill( mbdout_avgt_N );
    //     h_mbdout_avgt_S -> Fill( mbdout_avgt_S );
    //     h_mbdout_n_N -> Fill( mbdout_n_N );
    //     h_mbdout_n_S -> Fill( mbdout_n_S );
    //     h_mbdpmt_sumq_N -> Fill( mbdpmt_sumq_N );
    //     h_mbdpmt_sumq_S -> Fill( mbdpmt_sumq_S );
    //     h_mbdpmt_avgt_N -> Fill( mbdpmt_avgt_N );
    //     h_mbdpmt_avgt_S -> Fill( mbdpmt_avgt_S );
    //     for ( int j = 0; j < 64; ++j ) {
    //         if ( mbdout_q_N[j] == -999.0f || mbdout_q_S[j] == -999.0f
    //             || mbdout_t_N[j] == -999.0f || mbdout_t_S[j] == -999.0f
    //             || mbdout_r_N[j] == -999.0f || mbdout_r_S[j] == -999.0f
    //             || mbdout_phi_N[j] == -999.0f || mbdout_phi_S[j] == -999.0f
    //         ) {
    //             npmts_skipped++;
    //             continue;
    //         }
    //         h_mbdout_q_N -> Fill( mbdout_q_N[j] );
    //         h_mbdout_q_S -> Fill( mbdout_q_S[j] );
    //         h_mbdout_t_N -> Fill( mbdout_t_N[j] );
    //         h_mbdout_t_S -> Fill( mbdout_t_S[j] );
    //         h_mbdout_r_N -> Fill( mbdout_r_N[j] );
    //         h_mbdout_r_S -> Fill( mbdout_r_S[j] );
    //         h_mbdout_phi_N -> Fill( mbdout_phi_N[j] );
    //         h_mbdout_phi_S -> Fill( mbdout_phi_S[j] );

    //         h_mbdout_polar_N -> Fill( mbdout_phi_N[j], mbdout_r_N[j] );
    //         h_mbdout_polar_S -> Fill( mbdout_phi_S[j], mbdout_r_S[j] );
    //         p_mbdout_polar_N -> Fill( mbdout_phi_N[j], mbdout_r_N[j], mbdout_q_N[j] );
    //         p_mbdout_polar_S -> Fill( mbdout_phi_S[j], mbdout_r_S[j], mbdout_q_S[j] );

    //         h_mbdout_channel_q_N -> Fill( j,  mbdout_q_N[j] );
    //         h_mbdout_channel_q_S -> Fill( j,  mbdout_q_S[j] );
    //         h_mbdout_channel_t_N -> Fill( j,  mbdout_t_N[j] );
    //         h_mbdout_channel_t_S -> Fill( j,  mbdout_t_S[j] );
    //     }


    // }// end loop over events
    // std::cout << std::endl << "Finished processing events." << std::endl;
    // std::cout << "Number of events processed: " << nevents_processed << std::endl;
    // std::cout << "Number of events skipped: " << nevents_skipped << std::endl;
    // std::cout << "Number of PMTs skipped: " << npmts_skipped << std::endl;
    // // save histograms to output file

    // auto fout = new TFile( outfile.c_str(), "RECREATE" );
    // auto tout = new TTree( "T", "T" );
    // nevents = nevents_processed - nevents_skipped;
    // tout -> Branch( "nevents", &nevents, "nevents/I" );
    // tout -> Branch( "run_number", &run_number, "run_number/I" );
    // tout -> Branch( "run_segment", &run_segment, "run_segment/I" );
    // tout -> Fill();
    // fout -> cd();
    // tout -> Write();
    
    // h_mbdout_sumq_N -> Write();
    // h_mbdout_sumq_S -> Write();
    // h_mbdout_avgt_N -> Write();
    // h_mbdout_avgt_S -> Write();
    // h_mbdout_n_N -> Write();
    // h_mbdout_n_S -> Write();
    // h_mbdpmt_sumq_N -> Write();
    // h_mbdpmt_sumq_S -> Write();
    // h_mbdpmt_avgt_N -> Write();
    // h_mbdpmt_avgt_S -> Write();
    // h_mbdout_q_N -> Write();
    // h_mbdout_q_S -> Write();
    // h_mbdout_t_N -> Write();
    // h_mbdout_t_S -> Write();
    // h_mbdout_r_N -> Write();
    // h_mbdout_r_S -> Write();
    // h_mbdout_phi_N -> Write();
    // h_mbdout_phi_S -> Write();
    // h_mbdout_polar_N -> Write();
    // h_mbdout_polar_S -> Write();
    // p_mbdout_polar_N -> Write();
    // p_mbdout_polar_S -> Write();
    // h_mbdout_channel_q_N -> Write();
    // h_mbdout_channel_q_S -> Write();
    // h_mbdout_channel_t_N -> Write();
    // h_mbdout_channel_t_S -> Write();
    // fout -> Close();
    // std::cout << "Saved histograms to output file: " << outfile << std::endl;
    // fin -> Close();

    std::cout << "Now drawing MBD plots..." << std::endl;
    draw_MBD_sigmaQ( outfile, "" );
    draw_MBD_avgTime( outfile, "" );
    draw_MBD_R( outfile, "" );
    draw_MBD_phi( outfile, "" );
    draw_MBD_polar_Rphi( outfile, "" );
    std::cout << "MBD plotting completed." << std::endl;

    return 0;
}

#endif // __PLOT_MBD_C__