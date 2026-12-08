#pragma once
class Editor final : public juce::AudioProcessorEditor {
 using Attachment=juce::AudioProcessorValueTreeState::SliderAttachment;
 Processor& p;
 juce::TextButton about{"ABOUT"}; juce::ComboBox band; juce::Label status;
 std::array<juce::Slider,3> eq; std::array<std::unique_ptr<Attachment>,3> eqLinks;
 std::array<juce::Slider,12> controls; std::array<std::unique_ptr<Attachment>,12> links;
 std::array<juce::Label,12> labels; std::array<juce::Label,3> eqLabels;
 juce::LookAndFeel_V4 theme;
 const char* names[12]={"Input","Output","Mix","Gate","Threshold","Ratio","Attack","Release","Makeup","DeEss","Drive","Ceiling"};
 void bindBand(){for(auto& a:eqLinks)a.reset();int i=band.getSelectedId()-1;if(i<0)return;juce::String ids[]={"Freq"+juce::String(i),i<8?juce::String(Processor::ids[i]):"Gain"+juce::String(i),"Q"+juce::String(i)};for(int j=0;j<3;++j)eqLinks[j]=std::make_unique<Attachment>(p.state,ids[j],eq[j]);}
 void setup(juce::Slider& s,juce::Label& l,juce::String name){s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,78,20);addAndMakeVisible(s);l.setText(name,juce::dontSendNotification);l.setJustificationType(juce::Justification::centred);addAndMakeVisible(l);}
public:
 Editor(Processor& proc):AudioProcessorEditor(proc),p(proc){theme.setColour(juce::Slider::rotarySliderFillColourId,juce::Colour(0xffcccccc));theme.setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colour(0xff383838));theme.setColour(juce::Slider::thumbColourId,juce::Colours::white);setLookAndFeel(&theme);for(int i=0;i<12;++i){setup(controls[i],labels[i],names[i]);links[i]=std::make_unique<Attachment>(p.state,names[i],controls[i]);}const char* e[]={"Frequency (Hz)","Gain (dB)","Q"};for(int i=0;i<3;++i)setup(eq[i],eqLabels[i],e[i]);for(int i=1;i<=24;++i)band.addItem("Band "+juce::String(i),i);addAndMakeVisible(band);band.onChange=[this]{bindBand();};band.setSelectedId(1,juce::dontSendNotification);bindBand();addAndMakeVisible(about);about.onClick=[] {juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::InfoIcon,"DISSONANCE 1.2 ALPHA","Developer: эти разногласия\nRelease Channel: 1.2 ALPHA\nVST3 / x64 | JUCE / C++\nCopyright © 2026 РАЗНОГЛАСИЯ\n\nПри поддержке ТЁМНАЯ ТРИАДА, ДЕЛИКЕЙТ, hnoea");};status.setText("LOW LATENCY | 0 samples (DSP) | ROOM CLEAN: LOCKED",juce::dontSendNotification);addAndMakeVisible(status);setSize(1240,400);}
 ~Editor() override {setLookAndFeel(nullptr);}
 void paint(juce::Graphics& g) override {g.fillAll(juce::Colour(0xff101010));g.setColour(juce::Colour(0xffeeeeee));g.setFont(24.f);g.drawText("DISSONANCE",20,8,300,32,juce::Justification::centredLeft);g.setFont(13.f);g.drawText("1.2 ALPHA / BLACK EDITION",310,8,300,32,juce::Justification::centredLeft);g.setColour(juce::Colour(0xff181818));g.fillRoundedRectangle(12,48,350,304,6);g.fillRoundedRectangle(374,48,854,304,6);g.setColour(juce::Colours::lightgrey);g.drawText("PRECISION EQ / BELL",24,55,320,25,juce::Justification::centredLeft);}
 void resized() override {about.setBounds(1120,10,100,28);band.setBounds(24,85,320,28);for(int i=0;i<3;++i){eqLabels[i].setBounds(22+i*110,125,108,22);eq[i].setBounds(22+i*110,148,108,130);}for(int i=0;i<12;++i){int x=382+(i%6)*140,y=55+(i/6)*145;labels[i].setBounds(x,y,136,22);controls[i].setBounds(x,y+22,136,115);}status.setBounds(20,360,1200,28);}
};
