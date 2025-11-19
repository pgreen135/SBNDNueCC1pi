#include "../include/StackedHistTool.h"


// -------------------------- Constructor -------------------------- //
// Intended to be very general so you can make histograms of whatever you like
StackedHistTool::StackedHistTool(std::string histname, std::string title, int nbins, double lowlimit, double highlimit, const Utility &utility, std::string mode): _utility{ utility }
{

  // Check mode configuration
  if (mode != "Topology" && mode != "Interaction") {
    std::cout << "Error [StackedHistTool]: Invalid mode configured." << std::endl;
    exit(1);
  }
  else {
    configMode = mode;
  }

  InstantiateHistOrder();
    
  stack = new THStack(histname.c_str(),title.c_str());
  for (int i_hist=0; i_hist < nHists; i_hist++){
    std::string histname_i = std::string(histname)+std::string("_")+std::to_string(i_hist);
    hists[i_hist] = new TH1F(histname_i.c_str(),"",nbins,lowlimit,highlimit);
  }

  dataHist = new TH1F("dataHist", "", nbins, lowlimit, highlimit);

  // Style the histograms
  StyleHistsStack();

  invalid_total_x = 0.;

  // set event counts to zero 
  eventCount = std::vector<double>(nHists, 0.0);
  dataCount = 0;
}
// Alternative constructor with user defined bin edges
StackedHistTool::StackedHistTool(std::string histname, std::string title, int nbins, double *bin_edges, const Utility &utility, std::string mode): _utility{ utility }
{

  // Check mode configuration
  if (mode != "Topology" && mode != "Interaction") {
    std::cout << "Error [StackedHistTool]: Invalid mode configured." << std::endl;
    exit(1);
  }
  else {
    configMode = mode;
  }

  InstantiateHistOrder();

  stack = new THStack(histname.c_str(),title.c_str());
  for (int i_hist=0; i_hist < nHists; i_hist++){
    std::string histname_i = std::string(histname)+std::string("_")+std::to_string(i_hist);
    hists[i_hist] = new TH1F(histname_i.c_str(),"",nbins, bin_edges);
  }

  dataHist = new TH1F("dataHist", "", nbins, bin_edges);

  // Style the histograms
  StyleHistsStack();

  invalid_total_x = 0.;

  // set event counts to zero 
  eventCount = std::vector<double>(nHists, 0.0);
  dataCount = 0;

}

// Set histogram order (moved to be in a separate function from the constructor to allow for overload of constructor for 1D or 2D histograms)
void StackedHistTool::InstantiateHistOrder(){
    
  if (configMode == "Topology" ) {
    // Topology categories for the histograms
    hist_order.push_back(_utility.kCCNue1piXp);
    hist_order.push_back(_utility.kCCNueNpi);
    hist_order.push_back(_utility.kCCNuepi0);
    hist_order.push_back(_utility.kCCNueNp0pi);
    hist_order.push_back(_utility.kCCNueOther);
    hist_order.push_back(_utility.kCCNumupi0);
    hist_order.push_back(_utility.kCCNumuOther);
    hist_order.push_back(_utility.kNCpi0);
    hist_order.push_back(_utility.kNCOther);
    hist_order.push_back(_utility.kOutFV);
    hist_order.push_back(_utility.kCosmic);

    nHists = hist_order.size();
  }
  else if (configMode == "Interaction") {
    hist_order_interaction.push_back(_utility.kQE);
    hist_order_interaction.push_back(_utility.kCOH);
    hist_order_interaction.push_back(_utility.kRES);
    hist_order_interaction.push_back(_utility.kDIS);
    hist_order_interaction.push_back(_utility.kMEC);
    hist_order_interaction.push_back(_utility.kOther);

    nHists = hist_order_interaction.size();
  }
}

// -------------------------- Function to fill the correct histogram -------------------------- //
void StackedHistTool::Fill(Utility::ClassificationEnums topology, double value)
{  
  unsigned int n_hist = StackedHistTool::GetHistN(topology);
  hists[n_hist]->Fill(value);
  eventCount[n_hist] += 1;
}
void StackedHistTool::Fill(Utility::InteractionEnums interaction, double value)
{
  unsigned int n_hist = StackedHistTool::GetHistN(interaction);
  hists[n_hist]->Fill(value);
  eventCount[n_hist] += 1;
}

// -------------------------- Function to fill the correct histogram -------------------------- //
// Overloaded to allow for weights
void StackedHistTool::Fill(Utility::ClassificationEnums topology, double value, double weight)
{
  if (topology == _utility.kBeamOn) {
    dataHist->Fill(value);
    dataCount += weight; // Increment the data histogram count
    return;
  }
  else {
    unsigned int n_hist = StackedHistTool::GetHistN(topology);
    hists[n_hist]->Fill(value, weight);
    eventCount[n_hist] += weight;
  }
}
void StackedHistTool::Fill(Utility::InteractionEnums interaction, double value, double weight)
{
  unsigned int n_hist = StackedHistTool::GetHistN(interaction);
  hists[n_hist]->Fill(value, weight);
  eventCount[n_hist] += weight;
}

// -------------------------- Function to draw the histograms -------------------------- //
void StackedHistTool::DrawStack(TCanvas *c1, Utility::PlotVariableEnums plotvariable)
{
  
  // Next: add histograms to the stack and make TLegend
	// Only do this for histograms that have entries
	TLegend *leg = new TLegend(0.1,0.88,0.9,0.99);
	// leg->SetTextFont(132);
	leg->SetLineColor(kWhite);
	leg->SetTextAlign(12);
	leg->SetNColumns(6);

	TPaveText *pt = new TPaveText(0.4,0.88,0.90,0.91,"NDC NB");
	//pt->SetLineColor(kWhite);
	//pt->SetFillColor(kWhite);
  pt->SetFillStyle(0);
  pt->SetBorderSize(0);
	pt->SetTextAlign(12);

	double underflow_total = 0.;
	double overflow_total = 0.;

	for (int i_hist = 0; i_hist < nHists; i_hist++) {
	  if (hists[i_hist]->GetEntries() == 0)
		continue;

	  stack->Add(hists[i_hist]);
    if (configMode == "Topology") {
	   Utility::ClassificationEnums topology_for_legend = StackedHistTool::GetTopologyFromHistN((unsigned int)i_hist);
	   leg->AddEntry(hists[i_hist], topologyenum2str(topology_for_legend).c_str(), "f");
    }
    else if (configMode == "Interaction") {
     Utility::InteractionEnums interaction_for_legend = StackedHistTool::GetInteractionFromHistN((unsigned int)i_hist);
     leg->AddEntry(hists[i_hist], interactionenum2str(interaction_for_legend).c_str(), "f");
    }

	  underflow_total += hists[i_hist]->GetBinContent(0);
	  overflow_total += hists[i_hist]->GetBinContent(hists[i_hist]->GetXaxis()->GetNbins()+1);
	}

	//pt->AddText(TString::Format("Underflow (Invalid): %.2f (%.2f) \t Overflow: %.2f",underflow_total,invalid_total_x, overflow_total).Data());
	//pt->AddText(TString::Format("Overflow: %.2f",overflow_total).Data());

	c1->cd();
	c1->SetTopMargin(0.14);

  // FRAME
  // Before drawing the stack, create and draw a dummy histogram to set the axis range
  TH1F* frame = new TH1F("frame", "", 1, hists[0]->GetXaxis()->GetXmin(), hists[0]->GetXaxis()->GetXmax());
  frame->SetMinimum(0.0);
  frame->SetMaximum(stack->GetMaximum() * 1.4); // Set a maximum for the y-axis, adjust as needed
  frame->SetStats(0);
  frame->SetLineColor(0);
  frame->SetXTitle(PlotVariableEnum2str(plotvariable).c_str());
  frame->SetYTitle("Events");
  frame->GetXaxis()->SetTitleSize(0.045);
  frame->GetYaxis()->SetTitleSize(0.045);

  frame->Draw("hist"); // Draw the frame first

  stack->Draw("hist same"); // Draw the stack on top
  
  c1->Update();
  c1->Modified();

  // add data if present
  if (dataCount > 0) {
    dataHist->SetLineColor(kBlack);
    dataHist->SetLineWidth(2);
    dataHist->SetMarkerStyle(20);
    dataHist->SetMarkerSize(0.8);
    dataHist->SetMarkerColor(kBlack);
    dataHist->Draw("same E1");
  }

  c1->Modified();

	leg->Draw();
	pt->Draw();

}

// -------------------------- Function to style the histograms -------------------------- //
// Private: only called by DrawStack function in this file
void StackedHistTool::StyleHistsStack()
{ 
  if (configMode == "Topology") {
    // set fill colour
    hists[0] ->SetFillColor(kCyan+3); // CC nue 1pi Xp
    hists[1] ->SetFillColor(kCyan-3); // CC nue Npi
    hists[2] ->SetFillColor(kRed+2); // CC nue pi0
    hists[3] ->SetFillColor(kRed+1); // CC nue Np0pi
    hists[4] ->SetFillColor(kRed); // CC nue other
    hists[5] ->SetFillColor(kBlue-3); // CC numu pi0
    hists[6] ->SetFillColor(kBlue-6); // CC numu other
    hists[7] ->SetFillColor(kMagenta+3); // NC pi0
    hists[8] ->SetFillColor(kMagenta+1); // NC other
    hists[9] ->SetFillColor(kGray+1); // OutFV
    hists[10] ->SetFillColor(kGray+3); // Cosmic

    // set line color for all histograms
    hists[0] ->SetLineColor(kCyan+3); // CC nue 1pi Xp
    hists[1] ->SetLineColor(kCyan-3); // CC nue Npi
    hists[2] ->SetLineColor(kRed+2); // CC nue pi0
    hists[3] ->SetLineColor(kRed+1); // CC nue Np0pi
    hists[4] ->SetLineColor(kRed); // CC nue other
    hists[5] ->SetLineColor(kBlue-3); // CC numu pi0
    hists[6] ->SetLineColor(kBlue-6); // CC numu other
    hists[7] ->SetLineColor(kMagenta+3); // NC pi0
    hists[8] ->SetLineColor(kMagenta+1); // NC other
    hists[9] ->SetLineColor(kGray+1); // OutFV
    hists[10] ->SetLineColor(kGray+3); // Cosmic

    // Set fill style
    hists[10]->SetFillStyle(3005); // Cosmic
  }
  else if (configMode == "Interaction") {
    hists[0] ->SetFillColor(kBlue); // QE
    hists[1] ->SetFillColor(kMagenta); // COH
    hists[2] ->SetFillColor(kGreen); // RES
    hists[3] ->SetFillColor(kRed); // DIS
    hists[4] ->SetFillColor(kOrange); // MEC
    hists[5] ->SetFillColor(kGray); // Other
  }
  
}


// ---------------------- Function to get histogram number for given topology ---------------------- //
// Private: only called by functions in this class
unsigned int StackedHistTool::GetHistN(Utility::ClassificationEnums topology)
{
  unsigned int HistN;
  bool found_hist=false;

  for (int i=0; i<nHists; i++){
    if (hist_order.at(i) == topology){
      HistN = i;
      found_hist = true;
      break;
    }
  }

  if (!found_hist){
    std::cout << "[ERROR: StackedHistTool.h] Could not find histogram for topology " << topology << std::endl;
    HistN = nHists-1;
  }

  return HistN;
}
unsigned int StackedHistTool::GetHistN(Utility::InteractionEnums interaction)
{
  unsigned int HistN;
  bool found_hist=false;

  for (int i=0; i<nHists; i++){
    if (hist_order_interaction.at(i) == interaction){
      HistN = i;
      found_hist = true;
      break;
    }
  }

  if (!found_hist){
    std::cout << "[ERROR: StackedHistTool.h] Could not find histogram for interaction " << interaction << std::endl;
    HistN = nHists-1;
  }

  return HistN;
}


// ---------------------- Function to get topology code for given histogram number ---------------------- //
// Private: only called by functions in this class
Utility::ClassificationEnums StackedHistTool::GetTopologyFromHistN(unsigned int hist_n)
{
  return hist_order.at(hist_n);
}
Utility::InteractionEnums StackedHistTool::GetInteractionFromHistN(unsigned int hist_n)
{
  return hist_order_interaction.at(hist_n);
}

// ---------------------- Function to get histogram integrals ---------------------- //
void StackedHistTool::PrintHistIntegrals()
{
  // Calculate and print out relative integrals (percentage of events that are each topology)
    // Compute total integral
    double total_integral = 0;
    for (int i_hist=0; i_hist < nHists; i_hist++){
      if (hists[i_hist]->GetEntries() == 0) continue;

      double integral = hists[i_hist]->Integral();
      total_integral += integral;
    }
    std::cout << "Total number of slices: " << total_integral << std::endl;
    for (int i_hist=0; i_hist < nHists; i_hist++){
      if (hists[i_hist]->GetEntries() == 0) continue;

      double integral = hists[i_hist]->Integral();

      if (configMode == "Topology") {
        Utility::ClassificationEnums topology = StackedHistTool::GetTopologyFromHistN((unsigned int)i_hist);
        std::cout << "Number of slices for toplogy " << topologyenum2str(topology) << ": " << integral << std::endl;// << "\t\t Fraction of total: " << integral/total_integral << std::endl;
      }
      else if (configMode == "Interaction") {
        Utility::InteractionEnums interaction = StackedHistTool::GetInteractionFromHistN((unsigned int)i_hist);
        std::cout << "Number of slices for interaction type " << interactionenum2str(interaction) << ": " << integral << std::endl;// << "\t\t Fraction of total: " << integral/total_integral << std::endl;
      }

    }
}
void StackedHistTool::PrintEventIntegrals()
{
  // Calculate and print out relative integrals (percentage of events that are each topology)
	// Compute total integral
	double total_integral = 0;
	for (int i_hist=0; i_hist < nHists; i_hist++){
	  total_integral += eventCount[i_hist];
	}
	std::cout << "Total number of events: " << total_integral << std::endl;
	for (int i_hist=0; i_hist < nHists; i_hist++){
	  
    if (configMode == "Topology") {
      Utility::ClassificationEnums topology = StackedHistTool::GetTopologyFromHistN((unsigned int)i_hist);
  	  std::cout << "Number of events for toplogy " << topologyenum2str(topology) << ": " << eventCount[i_hist] << std::endl;// << "\t\t Fraction of total: " << integral/total_integral << std::endl;
    }
    else if (configMode == "Interaction") {
      Utility::InteractionEnums interaction = StackedHistTool::GetInteractionFromHistN((unsigned int)i_hist);
      std::cout << "Number of events for interaction type " << interactionenum2str(interaction) << ": " << eventCount[i_hist] << std::endl;// << "\t\t Fraction of total: " << integral/total_integral << std::endl;
    }
	}
}

// ---------------------- Function to get histogram integrals ---------------------- //
double StackedHistTool::GetTotalIntegral()
{
  // Compute total integral
  double total_integral = 0;
  for (int i_hist=0; i_hist < nHists; i_hist++){
    if (hists[i_hist]->GetEntries() == 0) continue;

    double integral = hists[i_hist]->Integral();
    total_integral += integral;
  }
  return total_integral; 
}
double StackedHistTool::GetSignalIntegral()
{
 // Compute signal integral
  double signal_integral = 0;
  for (int i_hist=0; i_hist < 1; i_hist++){
    if (hists[i_hist]->GetEntries() == 0) continue;

    double integral = hists[i_hist]->Integral();
    signal_integral += integral;
  }
  return signal_integral; 
}
double StackedHistTool::GetBinValue(const int true_idx, const int reco_idx) const
{
  return hists[true_idx-1]->GetBinContent(reco_idx);
} 

std::string StackedHistTool::topologyenum2str(Utility::ClassificationEnums topology)
{
  std::string returnString = "";

  switch(topology){

  case Utility::kCCNue1piXp:
    returnString = "#nu_{e} CC 1#pi^{#pm} Xp (signal)";
    break;
  case Utility::kCCNueNpi:
    returnString = "#nu_{e} CC N#pi^{#pm}";
    break;
  case Utility::kCCNuepi0:
    returnString = "#nu_{e} CC #pi^{0}";
    break;
  case Utility::kCCNueNp0pi:
    returnString = "#nu_{e} CC Np 0#pi";
    break;
  case Utility::kCCNueOther:
    returnString = "#nu_{e} CC Other";
    break;
  case Utility::kCCNumupi0:
    returnString = "#nu_{#mu} CC 1#pi^{0}";
    break;
  case Utility::kCCNumuOther:
    returnString = "#nu_{#mu} CC other";
    break;
  case Utility::kNCpi0:
    returnString = "NC 1#pi^{0}";
    break;
  case Utility::kNCOther:
    returnString = "NC Other";
    break;
  case Utility::kOutFV:
    returnString = "Out of FV";
    break;
  case Utility::kCosmic:
    returnString = "Cosmic";
    break;
  case Utility::kUnclassified:
    returnString = "Unclassified";
    break;
  default:
    std::cout << "[ERROR: StackedHistTool] Could not find string conversion for " << topology << std::endl;
    returnString = "Unknown";
    break;
  }

  return returnString;
}

std::string StackedHistTool::interactionenum2str(Utility::InteractionEnums interaction)
{
  std::string returnString = "";

  switch(interaction){

  case Utility::kQE:
    returnString = "QE";
    break;
  case Utility::kCOH:
    returnString = "COH";
    break;
  case Utility::kRES:
    returnString = "RES";
    break;
  case Utility::kDIS:
    returnString = "DIS";
    break;
  case Utility::kMEC:
    returnString = "MEC";
    break;
  case Utility::kOther:
    returnString = "Other";
    break;
  default:
    std::cout << "[ERROR: StackedHistTool] Could not find string conversion for " << interaction << std::endl;
    returnString = "Unknown";
    break;
  }

  return returnString;
}

std::string StackedHistTool::PlotVariableEnum2str(Utility::PlotVariableEnums plotvariable)
{
  std::string returnString = "";

  switch(plotvariable){

  case Utility::kSingleBin:
    returnString = "Single Bin";
    break;
  case Utility::kNuScore:
    returnString = "Pandora Neutrino Score";
    break;
  case Utility::kFMatchTime:
    returnString = "Flash Match Time [#mus]";
    break;
  case Utility::kFMatchScore:
    returnString = "Flash Match Score";
    break;
  case Utility::kOpt0Time:
    returnString = "Opt0 Finder Time";
    break;
  case Utility::kOpt0Score:
    returnString = "Opt0 Finder Score";
    break;
  case Utility::kNTracks:
    returnString = "Number of Tracks";
    break;
  case Utility::kNShowers:
    returnString = "Number of Showers";
    break;
  case Utility::kPrimaryTrackLength:
    returnString = "Primary Track Length [cm]";
    break;
  case Utility::kPrimaryTrackDistance:
    returnString = "Primary Track Distance to Vertex [cm]";
    break;
  case Utility::kPrimaryTrackBestPlane:
    returnString = "Primary Track Best Plane";
    break;
  case Utility::kPrimaryTrackChi2Pid2Muon:
    returnString = "Primary Track Chi2 PID Plane 2 Muon";
    break;
  case Utility::kPrimaryTrackChi2Pid2Proton:
    returnString = "Primary Track Chi2 PID Plane 2 Proton";
    break;
  case Utility::kPrimaryTrackChi2Pid2Pion:
    returnString = "Primary Track Chi2 PID Plane 2 Pion";
    break;
  case Utility::kPrimaryShowerEnergy:
    returnString = "Primary Shower Energy [GeV]";
    break; 
  case Utility::kPrimaryShowerdEdx:
    returnString = "Primary Shower dE/dx [MeV/cm]";
    break;
  case Utility::kPrimaryShowerConversionGap:
    returnString = "Primary Shower Conversion Gap [cm]";
    break;
  case Utility::kPrimaryShowerOpenAngle:
    returnString = "Primary Shower Open Angle [rad]";
    break;
  case Utility::kPrimaryRazzledMuonScore:
    returnString = "Primary Track Razzled Muon Score";
    break;
  case Utility::kPrimaryRazzledProtonScore:
    returnString = "Primary Track Razzled Proton Score";
    break;
  case Utility::kPrimaryRazzledPionScore:
    returnString = "Primary Track Razzled Pion Score";
    break;
  case Utility::kPrimaryRazzledElectronScore:
    returnString = "Primary Shower Razzled Electron Score";
    break;
  case Utility::kPrimaryRazzledPhotonScore:
    returnString = "Primary Shower Razzled Photon Score";
    break;
  case Utility::kSecondaryRazzledElectronScore:
    returnString = "Secondary Shower Razzled Electron Score";
    break;
  case Utility::kSecondaryRazzledPhotonScore:
    returnString = "Secondary Shower Razzled Photon Score";
    break;
  case Utility::kSecondaryShowerEnergy:
    returnString = "Secondary Shower Energy [GeV]";
    break;
  case Utility::kNPionTracks:
    returnString = "Number Pion Candidate Tracks";
    break;
  case Utility::kOpeningAngle:
    returnString = "Candidate Opening Angle [deg]";
    break;
 
  default:
    std::cout << "[ERROR: StackedHistTool] Could not find string conversion for enum " << plotvariable << std::endl;
    returnString = "Unknown";
    break;
  }
  return returnString;
}

void StackedHistTool::SaveHistStack() {
  // TO DO
}