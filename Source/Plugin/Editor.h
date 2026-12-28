#include "SpectrumRenderer.h"
#if JUCE_MAC
#define DISSONANCE_UI_FONT "Helvetica Neue"
#define DISSONANCE_PLATFORM_TEXT "VST3 / AU | macOS Universal | JUCE / C++"
#define DISSONANCE_REVISION_TEXT "HARMONIC ENGINE UPDATE"
#define DISSONANCE_UNDO_HINT "Undo (Cmd+Z)"
#define DISSONANCE_REDO_HINT "Redo (Cmd+Shift+Z)"
#else
#define DISSONANCE_UI_FONT "Segoe UI"
#define DISSONANCE_PLATFORM_TEXT "VST3 / x64 | JUCE / C++"
#define DISSONANCE_REVISION_TEXT "HARMONIC ENGINE UPDATE"
#define DISSONANCE_UNDO_HINT "Undo (Ctrl+Z)"
#define DISSONANCE_REDO_HINT "Redo (Ctrl+Shift+Z)"
#endif
#include "AboutCat.h"
#include "PreviewResponse.h"
#include "PresetStorage.h"
#pragma once
class Editor final : public juce::AudioProcessorEditor, private juce::Timer {
 using Attachment=juce::AudioProcessorValueTreeState::SliderAttachment;
 Processor& p;
 juce::TextButton undoButton{"UNDO_ICON"}, redoButton{"REDO_ICON"};
 struct HistoryState {juce::ValueTree params, baseline; juce::String identity;};
 struct HistoryEntry {HistoryState before,after;};
 std::vector<HistoryEntry> undoStack,redoStack;
 HistoryState pendingHistory; bool historyPending=false;
 HistoryState historyState(){HistoryState h;h.params=p.snapshot();const juce::ScopedLock lock(p.presetLock);h.identity=p.presetIdentity;h.baseline=p.presetBaseline.createCopy();return h;}
 void updateHistoryButtons(){undoButton.setEnabled(!undoStack.empty());redoButton.setEnabled(!redoStack.empty());}
 void beginHistory(){if(!historyPending){pendingHistory=historyState();historyPending=true;}}
 void endHistory(){if(!historyPending)return;historyPending=false;auto after=historyState();if(!pendingHistory.params.isEquivalentTo(after.params)||pendingHistory.identity!=after.identity){undoStack.push_back({pendingHistory,after});if(undoStack.size()>100)undoStack.erase(undoStack.begin());redoStack.clear();}updateHistoryButtons();}
 struct HistoryScope {Editor& e;bool owner;explicit HistoryScope(Editor& ed):e(ed),owner(!ed.historyPending){if(owner)e.beginHistory();}~HistoryScope(){if(owner)e.endHistory();}};
 void applyHistory(const HistoryState& from,const HistoryState& to){for(int i=0;i<to.params.getNumChildren();++i){auto t=to.params.getChild(i);auto id=t.getProperty("id");auto f=from.params.getChildWithProperty("id",id);if(f.isValid()&&f.getProperty("value")!=t.getProperty("value"))p.setValue(id.toString(),float(t.getProperty("value")));}if(from.params.getProperty("roomEnabled")!=to.params.getProperty("roomEnabled"))p.setRoom(bool(to.params.getProperty("roomEnabled")));if(from.params.getProperty("roomAdaptive")!=to.params.getProperty("roomAdaptive"))p.roomAdaptive.store(bool(to.params.getProperty("roomAdaptive")));if(from.identity!=to.identity||!from.baseline.isEquivalentTo(to.baseline)){const juce::ScopedLock lock(p.presetLock);p.presetIdentity=to.identity;p.presetBaseline=to.baseline.createCopy();}displayedIdentity="__refresh__";syncPreset();repaint();}
 void historyStep(bool redo){endHistory();auto& src=redo?redoStack:undoStack;auto& dst=redo?undoStack:redoStack;if(src.empty())return;auto entry=src.back();src.pop_back();if(redo)applyHistory(entry.before,entry.after);else applyHistory(entry.after,entry.before);dst.push_back(entry);updateHistoryButtons();}
 bool keyPressed(const juce::KeyPress& k)override{if(library.isVisible()&&k.getKeyCode()==juce::KeyPress::escapeKey){showLibrary(false);return true;}if(!p.activated.load()||aboutOpen)return false;if(k.getModifiers().isCommandDown()&&(k.getKeyCode()=='Z'||k.getKeyCode()=='z')){historyStep(k.getModifiers().isShiftDown());return true;}return false;}

 struct Theme:juce::LookAndFeel_V4 {
 bool special=false;
 void drawTooltip(juce::Graphics& g,const juce::String& text,int w,int h) override {g.fillAll(tint(0xff171717));g.setColour(tint(0xff555555));g.drawRect(0,0,w,h);g.setColour(juce::Colours::white);g.setFont(juce::Font(juce::FontOptions(DISSONANCE_UI_FONT,13.f,juce::Font::plain)));g.drawFittedText(text,6,3,w-12,h-6,juce::Justification::centred,3);}
 juce::Colour tint(juce::uint32 c) const { if(!special)return juce::Colour(c); switch(c){case 0xff101010: return juce::Colour(0xff10191b);case 0xff181818: return juce::Colour(0xff172326);case 0xff080808: return juce::Colour(0xff0b1416);case 0xff0b0b0b: return juce::Colour(0xff0b1416);case 0xff202020: return juce::Colour(0xff1b2b2e);case 0xff242424: return juce::Colour(0xff203235);case 0xff484848: return juce::Colour(0xff17665f);case 0xff444444: return juce::Colour(0xff24544f);case 0xff292929: return juce::Colour(0xff24383b);case 0xff333333: return juce::Colour(0xff294448);case 0xff151515: return juce::Colour(0xff101b1d);case 0xffaaaaaa: return juce::Colour(0xff29e5cd);case 0xff454545: return juce::Colour(0xff345457);case 0xff383838: return juce::Colour(0xff294448);case 0xff555555: return juce::Colour(0xff36565a);case 0xff777777: return juce::Colour(0xff527d80);case 0xff303030: return juce::Colour(0xff243c40);case 0xffbbbbbb: return juce::Colour(0xff25dfc5);case 0xff999999: return juce::Colour(0xff36b6a8);case 0xffeeeeee: return juce::Colour(0xff30e4cf);case 0xff191919: return juce::Colour(0xff172326);case 0xff171717: return juce::Colour(0xff142326);case 0xffa5c4af: return juce::Colour(0xff2ae3c8);default:return juce::Colour(c);}}
 void refresh(bool enabled){special=enabled;setColour(juce::ComboBox::backgroundColourId,tint(0xff202020));setColour(juce::TextButton::buttonColourId,tint(0xff242424));setColour(juce::TextButton::buttonOnColourId,tint(0xff484848));setColour(juce::PopupMenu::backgroundColourId,tint(0xff202020));}

 Theme(){setColour(juce::ComboBox::backgroundColourId,tint(0xff202020));setColour(juce::TextButton::buttonColourId,tint(0xff242424));setColour(juce::TextButton::buttonOnColourId,tint(0xff484848));setColour(juce::PopupMenu::backgroundColourId,tint(0xff202020));setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);}
 juce::Font getTextButtonFont(juce::TextButton&,int h) override {return juce::Font(juce::FontOptions(DISSONANCE_UI_FONT,juce::jlimit(10.f,14.f,h*.46f),juce::Font::bold));}
 void drawButtonBackground(juce::Graphics& g,juce::Button& b,const juce::Colour&,bool hover,bool down) override {auto r=b.getLocalBounds().toFloat().reduced(2);bool on=b.getToggleState();g.setColour(juce::Colours::white.withAlpha(on?.08f:hover?.05f:0.f));g.fillRoundedRectangle(r.expanded(1),5);g.setGradientFill(juce::ColourGradient(tint(on?0xff444444:0xff292929),0,0,tint(down?0xff333333:0xff151515),0,r.getBottom(),false));g.fillRoundedRectangle(r,4);g.setColour(tint(on?0xffaaaaaa:0xff454545));g.drawRoundedRectangle(r,4,1);}
 void drawButtonText(juce::Graphics& g,juce::TextButton& b,bool hover,bool down) override {if(b.getButtonText()=="TRASH_ICON"){auto r=b.getLocalBounds().toFloat();float x=r.getCentreX(),y=r.getCentreY();g.setColour(juce::Colours::white);g.drawRect(x-5,y-4,10.f,12.f,1.3f);g.drawLine(x-8,y-7,x+8,y-7,1.5f);g.drawLine(x-3,y-9,x+3,y-9,1.5f);}else if(b.getButtonText()=="RESET_ICON"){auto r=b.getLocalBounds().toFloat();float x=r.getCentreX(),y=r.getCentreY();juce::Path a;a.addCentredArc(x,y,7,7,0,.7f,5.9f,true);a.startNewSubPath(x-6,y-8);a.lineTo(x-3,y-6);a.lineTo(x-8,y-4);g.setColour(juce::Colours::white.withAlpha(b.isEnabled()?.85f:.22f));g.strokePath(a,juce::PathStrokeType(1.7f));}else if(b.getButtonText()=="UNDO_ICON"||b.getButtonText()=="REDO_ICON"){auto r=b.getLocalBounds().toFloat();float x=r.getCentreX(),y=r.getCentreY(),d=b.getButtonText()=="UNDO_ICON"?1.f:-1.f;g.setColour(juce::Colours::white.withAlpha(b.isEnabled()?.85f:.22f));juce::Path a;a.startNewSubPath(x-8*d,y-1);a.cubicTo(x-1*d,y-9,x+9*d,y-5,x+8*d,y+6);a.startNewSubPath(x-3*d,y-7);a.lineTo(x-8*d,y-1);a.lineTo(x-1*d,y+2);g.strokePath(a,juce::PathStrokeType(1.7f));}else if(b.getButtonText()=="HEADPHONES"){auto r=b.getLocalBounds().toFloat();float x=r.getCentreX(),y=r.getCentreY();g.setColour((special?juce::Colour(0xff29e5cd):juce::Colours::white).withAlpha(b.getToggleState()?1.f:.55f));juce::Path a;a.addCentredArc(x,y,7,7,0,-1.57f,1.57f,true);g.strokePath(a,juce::PathStrokeType(1.6f));g.fillRoundedRectangle(x-8,y-1,4,8,1);g.fillRoundedRectangle(x+4,y-1,4,8,1);}else if(b.getButtonText()=="POWER"){auto r=b.getLocalBounds().toFloat();float x=r.getCentreX(),y=r.getCentreY();g.setColour((special?juce::Colour(0xff29e5cd):juce::Colours::white).withAlpha(b.getToggleState()?1.f:.25f));juce::Path a;a.addCentredArc(x,y,7,7,0,.65f,5.63f,true);g.strokePath(a,juce::PathStrokeType(1.7f));g.drawLine(x,y-9,x,y,1.8f);}else juce::LookAndFeel_V4::drawButtonText(g,b,hover,down);}
 void drawRotarySlider(juce::Graphics& g,int x,int y,int w,int h,float pos,float start,float end,juce::Slider&) override {float r=std::min(w,h)*.38f,cx=x+w*.5f,cy=y+h*.5f;for(int j=5;j>0;--j){g.setColour(juce::Colours::white.withAlpha(.012f));g.drawEllipse(cx-r-j,cy-r-j,2*(r+j),2*(r+j),2);}for(int j=0;j<=27;++j){float t=start+(end-start)*j/27.f;g.setColour(tint(j/27.f<=pos?0xffaaaaaa:0xff444444));g.drawLine(cx+std::sin(t)*(r+4),cy-std::cos(t)*(r+4),cx+std::sin(t)*(r+7),cy-std::cos(t)*(r+7),1);}juce::Path a;a.addCentredArc(cx,cy,r,r,0,start,end,true);g.setColour(tint(0xff383838));g.strokePath(a,juce::PathStrokeType(3));a.clear();a.addCentredArc(cx,cy,r,r,0,start,start+pos*(end-start),true);g.setColour((special?juce::Colour(0xff29e5cd):juce::Colours::lightgrey));g.strokePath(a,juce::PathStrokeType(3));r-=7;g.setGradientFill(juce::ColourGradient(tint(0xff555555),cx,cy-r,tint(0xff151515),cx,cy+r,false));g.fillEllipse(cx-r,cy-r,r*2,r*2);g.setColour(tint(0xff777777));g.drawEllipse(cx-r,cy-r,r*2,r*2,1);float t=start+pos*(end-start);g.setColour(juce::Colours::white);g.drawLine(cx+std::sin(t)*(r-12),cy-std::cos(t)*(r-12),cx+std::sin(t)*(r-3),cy-std::cos(t)*(r-3),2);}
 } theme;
 juce::TextButton compClean{"CLEAN"},compFet{"FET"},compDissonance{"DM"}; juce::Label dissonanceInfo;juce::TextButton legacyLimiter{"LEGACY"},truePeakButton{"TRUE PEAK"};juce::TextButton transientPage{"TRANSIENT SHAPER"},transientPower{"POWER"};std::array<juce::Slider,3> transientKnobs;std::array<juce::Label,3> transientLabels;bool transientOpen=false; std::array<juce::TextButton,7> satModes; juce::Slider satBalanceKnob; juce::Label satBalanceLabel; bool satSync=false; std::array<juce::TextButton,5> fetRatios; std::array<juce::Slider,5> fetKnobs; std::array<juce::Label,5> fetLabels; std::array<std::unique_ptr<Attachment>,5> fetLinks; bool lastFet=false,lastOpto=false,lastDissonance=false,dynamics=false; juce::TextButton compOpto{"OPTO"},optoCompress{"COMPRESS"},optoLimit{"LIMIT"},spectrumButton{"SPECTRUM"},dynamicsButton{"DYNAMICS"}; std::array<juce::Slider,3> optoKnobs; std::array<juce::Label,3> optoLabels; std::array<std::unique_ptr<Attachment>,3> optoLinks; std::array<float,150> grHistory{}; int grIndex=0;
 juce::TooltipWindow tips{this, 350}; std::array<juce::Label,27> help; juce::TextButton changeLicense{"CHANGE LICENSE"}, adaptive{"ADAPTIVE ANALYSIS ACTIVE"}, roomOn{"ROOM OFF"}, learn{"LEARN NOISE"}, resetNoise{"RESET_ICON"}, listen{"HEADPHONES"}; juce::TextButton essAdaptive{"ADAPTIVE ACTIVE"},essSplit{"SPLIT BAND"},essWide{"WIDE BAND"},essListen{"HEADPHONES"}; juce::ComboBox eqType,eqSlope; juce::Label catHover; juce::TextButton eqBypass{"BYPASS"},eqClose{"X"}; bool eqPanel=false,eqDragging=false; juce::TextButton eqDelete{"TRASH_ICON"},eqSoloButton{"HEADPHONES"}; int essEdge=0; bool changing=false; float quoteOffset=0; double quoteTime=0; std::array<juce::TextButton,3> roomModes; int roomMode=-1;
 // Preset library overlay: all disk operations run on the message thread.
 struct LibraryPanel:juce::Component{
   void paint(juce::Graphics& g) override{
     g.fillAll(juce::Colour(0xff101010));
     g.setColour(juce::Colour(0xff1a1a1a));
     g.fillRoundedRectangle(862.f,65.f,354.f,310.f,6.f);
     g.setColour(juce::Colour(0xffddbc85));g.setFont(19.f);
     g.drawText("PRESET LIBRARY",24,12,230,38,juce::Justification::centredLeft);
     g.setFont(13.f);g.drawText("CURRENT PRESET",880,77,320,22,juce::Justification::centredLeft);
     g.setColour(juce::Colours::lightgrey);
     g.drawText("Double-click or press Enter to load",266,354,566,24,juce::Justification::centredLeft);
   }
 } library;
 struct PresetRows:juce::ListBoxModel{
   juce::StringArray titles;
   std::function<void(int)> load;
   int getNumRows()override{return titles.size();}
   void paintListBoxItem(int row,juce::Graphics& g,int w,int h,bool selectedRow)override{
     if(row<0||row>=titles.size())return;
     g.fillAll(juce::Colour(selectedRow?0xff443929:row%2?0xff191919:0xff151515));
     g.setColour(selectedRow?juce::Colour(0xffffd990):juce::Colours::lightgrey);
     g.setFont(14.f);
     g.drawText(titles[row],14,0,w-28,h,juce::Justification::centredLeft);
   }
   void listBoxItemDoubleClicked(int row,const juce::MouseEvent&)override{load(row);}
   void returnKeyPressed(int row)override{load(row);}
 } rows;
 juce::ListBox browser;
 std::array<juce::TextButton,10> presetFilters;
 juce::Label activeName;
 juce::TextEditor searchPreset,presetName;
 juce::ComboBox category,results;
 juce::TextButton libraryButton{"PRESETS"}, saveNew{"SAVE AS"}, overwrite{"SAVE"}, renamePreset{"RENAME"}, deletePreset{"DELETE"}, favoritePreset{"FAVORITE"}, closeLibrary{"CLOSE"}, importPreset{"IMPORT"}, exportPreset{"EXPORT"};
 juce::Label presetStatus; juce::String currentUser, displayedIdentity; bool displayedDirty=false;  juce::StringArray visibleUsers; juce::Array<int> visibleFactory; std::unique_ptr<juce::FileChooser> presetChooser;
 PresetStorage<Processor> presetStorage{p};
 juce::File presetDir(){return presetStorage.presetDir();}
 juce::File userFile(juce::String n){return presetStorage.userFile(n);}
 bool validName(juce::String n){return presetStorage.validName(n);}
 void status(juce::String t){presetStatus.setText(t,juce::dontSendNotification);}
 bool writePreset(juce::File f){return presetStorage.writePreset(f);}
 bool readPreset(juce::File f){return presetStorage.readPreset(f);}
 juce::File favoritesFile(){return presetStorage.favoritesFile();}
 juce::String factoryName(int id){for(int i=0;i<presets.getNumItems();++i)if(presets.getItemId(i)==id)return presets.getItemText(i);return {};}
 bool changeFavorite(juce::String n,bool on){return presetStorage.changeFavorite(n,on);}
 bool duplicate(juce::String n){return presetStorage.duplicate(n);}
 bool favorite(juce::String n){return presetStorage.favorite(n);}
 void refreshLibrary(){results.clear(juce::dontSendNotification);visibleUsers.clear();visibleFactory.clear();auto q=searchPreset.getText().trim();int c=category.getSelectedId();if(!hideFactory)for(int i=0;i<presets.getNumItems();++i){auto n=presets.getItemText(i);if((c==1||c==2||(c==4&&favorite("F:"+n))||(c>=5&&i/5==c-5))&&n.containsIgnoreCase(q)){visibleFactory.add(presets.getItemId(i));results.addItem(n+" [FACTORY]",visibleFactory.size());}}auto files=presetDir().findChildFiles(juce::File::findFiles,false,"*.dspreset");for(auto f:files){auto n=f.getFileNameWithoutExtension();if((c==1||c==3||(c==4&&favorite("U:"+n)))&&n.containsIgnoreCase(q)){visibleUsers.add(n);results.addItem(n+" [USER]",1000+visibleUsers.size());}}
   rows.titles.clear();
   for(int i=0;i<results.getNumItems();++i)rows.titles.add(results.getItemText(i));
   browser.deselectAllRows();browser.updateContent();browser.repaint();
   if(results.getNumItems())browser.selectRow(0);
   for(int i=0;i<10;++i){
     presetFilters[i].setToggleState(c==i+1,juce::dontSendNotification);
     presetFilters[i].setEnabled(!hideFactory||(i!=1&&i<4));
   }
   status(juce::String(results.getNumItems())+" matches");
 }
 void showLibrary(bool on){library.setVisible(on&&p.activated.load()&&!aboutOpen);if(library.isVisible()){p.eqSolo=-1;syncFactoryPreference();refreshLibrary();library.toFront(true);searchPreset.grabKeyboardFocus();}}
 void setupLibrary(){addChildComponent(library);library.setOpaque(true);library.setFocusContainerType(juce::Component::FocusContainerType::keyboardFocusContainer);library.setBounds(0,0,1240,400);for(auto* c:std::initializer_list<juce::Component*>{&searchPreset,&presetName,&browser,&activeName,&saveNew,&overwrite,&renamePreset,&deletePreset,&favoritePreset,&closeLibrary,&importPreset,&exportPreset,&presetStatus})library.addAndMakeVisible(c);addAndMakeVisible(libraryButton);libraryButton.onClick=[this]{showLibrary(!library.isVisible());};closeLibrary.onClick=[this]{showLibrary(false);};searchPreset.setTextToShowWhenEmpty("Search presets",juce::Colours::grey);presetName.setTextToShowWhenEmpty("User preset name",juce::Colours::grey);category.addItem("ALL",1);category.addItem("FACTORY",2);category.addItem("USER",3);category.addItem("FAVORITES",4);const char* cats[]={"Trap","Dark / Underground","Rap","Melodic","Pop / R&B","Utility"};for(int i=0;i<6;++i)category.addItem(cats[i],5+i);category.setSelectedId(1,juce::dontSendNotification);
 for(int i=0;i<10;++i){
   auto& f=presetFilters[i];library.addAndMakeVisible(f);
   f.setBounds(24,65+i*31,213,27);f.setButtonText(category.getItemText(i));
   f.onClick=[this,i]{category.setSelectedId(i+1,juce::dontSendNotification);refreshLibrary();};
 }
 rows.load=[this](int row){
   if(row<0||row>=results.getNumItems()||!library.isVisible())return;
   results.setSelectedItemIndex(row,juce::dontSendNotification);
   if(results.onChange)results.onChange();
   syncPreset();
 };
 for(auto* field:{&searchPreset,&presetName}){
   field->setColour(juce::TextEditor::backgroundColourId,juce::Colour(0xff111111));
   field->setColour(juce::TextEditor::outlineColourId,juce::Colour(0xff454545));
   field->setColour(juce::TextEditor::focusedOutlineColourId,juce::Colour(0xffc5a36d));
   field->setColour(juce::TextEditor::textColourId,juce::Colour(0xffeeeeee));
   field->setColour(juce::TextEditor::highlightColourId,juce::Colour(0xff685438));
   field->setColour(juce::TextEditor::highlightedTextColourId,juce::Colours::white);
   field->setColour(juce::CaretComponent::caretColourId,juce::Colour(0xffdfbb7d));
   field->setFont(juce::Font(14.f));
   field->setJustification(juce::Justification::centredLeft);
   field->setIndents(10,0);
 }
 auto& scroll=browser.getVerticalScrollBar();
 scroll.setColour(juce::ScrollBar::thumbColourId,juce::Colour(0xffc5a36d));
 scroll.setColour(juce::ScrollBar::backgroundColourId,juce::Colour(0xff191919));
 scroll.setColour(juce::ScrollBar::trackColourId,juce::Colour(0xff191919));
 browser.setModel(&rows);browser.setRowHeight(32);
 browser.setColour(juce::ListBox::backgroundColourId,juce::Colour(0xff141414));
 category.onChange=[this]{refreshLibrary();};searchPreset.onTextChange=[this]{refreshLibrary();};searchPreset.onReturnKey=[this]{rows.load(browser.getSelectedRow());};results.onChange=[this]{HistoryScope history(*this);int id=results.getSelectedId();if(id>=1001&&id-1001<visibleUsers.size()){auto n=visibleUsers[id-1001];if(readPreset(userFile(n))){currentUser=n;p.markPreset("U:"+n);displayedIdentity="__refresh__";presets.setText(n,juce::dontSendNotification);presetName.setText(n);status("Loaded "+n);}else status("Invalid preset");}else if(!hideFactory&&id>0&&id<=visibleFactory.size()){currentUser.clear();presets.setSelectedId(visibleFactory[id-1],juce::dontSendNotification);applyPreset(visibleFactory[id-1]);p.markPreset("F:"+juce::String(visibleFactory[id-1]));presetName.clear();status("Factory preset loaded");}};
 saveNew.onClick=[this]{auto n=presetName.getText().trim();if(!validName(n)||duplicate(n)){status("Invalid name or already exists");return;}if(writePreset(userFile(n))){currentUser=n;p.markPreset("U:"+n);displayedIdentity="__refresh__";presets.setText(n,juce::dontSendNotification);refreshLibrary();status("Saved "+n);}else status("Save failed");};
 overwrite.onClick=[this]{if(currentUser.isEmpty()){status("Select a user preset first");return;}if(presetName.getText()!=currentUser){status("Enter current name to confirm overwrite");return;}if(writePreset(userFile(currentUser))){p.markPreset("U:"+currentUser);status("Saved");}else status("Save failed");};
 renamePreset.onClick=[this]{auto n=presetName.getText().trim();if(currentUser.isEmpty()||!validName(n)||duplicate(n)||!userFile(currentUser).moveFileTo(userFile(n))){status("Rename failed");return;}auto old=currentUser;if(favorite("U:"+old)){changeFavorite("U:"+old,false);changeFavorite("U:"+n,true);}currentUser=n;p.renameIdentity("U:"+n);presets.setText(n,juce::dontSendNotification);refreshLibrary();status("Renamed");};
 deletePreset.onClick=[this]{if(currentUser.isEmpty()){status("Select a user preset first");return;}auto n=currentUser;juce::Component::SafePointer<Editor> safe(this);juce::AlertWindow::showOkCancelBox(juce::MessageBoxIconType::WarningIcon,"Delete preset","Delete "+n+" permanently?","DELETE","CANCEL",this,juce::ModalCallbackFunction::create([safe,n](int ok){if(auto* e=safe.getComponent()){if(!ok)return;if(e->userFile(n).deleteFile()){e->changeFavorite("U:"+n,false);if(e->currentUser==n){e->currentUser.clear();e->p.markPreset({});e->presetName.clear();}e->refreshLibrary();e->status("Deleted");}else e->status("Delete failed");}}));};
 favoritePreset.onClick=[this]{auto id=p.selectedPreset();auto n=id.startsWith("U:")?id:id.startsWith("F:")?"F:"+factoryName(id.substring(2).getIntValue()):juce::String();if(n.isEmpty()){status("Select a preset first");return;}bool on=!favorite(n);if(changeFavorite(n,on)){refreshLibrary();status(on?"Added to favorites":"Removed from favorites");}else status("Favorites save failed");};
 importPreset.onClick=[this]{juce::Component::SafePointer<Editor> safe(this);presetChooser=std::make_unique<juce::FileChooser>("Import preset",presetDir(),"*.dspreset");presetChooser->launchAsync(juce::FileBrowserComponent::openMode|juce::FileBrowserComponent::canSelectFiles,[safe](const juce::FileChooser& fc){if(auto* e=safe.getComponent()){auto f=fc.getResult();auto n=f.getFileNameWithoutExtension();if(f.existsAsFile()&&e->validName(n)&&!e->duplicate(n)&&e->readPreset(f)&&e->writePreset(e->userFile(n))){e->currentUser=n;e->p.markPreset("U:"+n);e->displayedIdentity="__refresh__";e->presets.setText(n,juce::dontSendNotification);e->presetName.setText(n);e->refreshLibrary();e->status("Imported");}else e->status("Import cancelled or failed");}});};
 exportPreset.onClick=[this]{juce::Component::SafePointer<Editor> safe(this);presetChooser=std::make_unique<juce::FileChooser>("Export preset",userFile(currentUser.isEmpty()?juce::String("Custom"):currentUser),"*.dspreset");presetChooser->launchAsync(juce::FileBrowserComponent::saveMode|juce::FileBrowserComponent::canSelectFiles|juce::FileBrowserComponent::warnAboutOverwriting,[safe](const juce::FileChooser& fc){if(auto* e=safe.getComponent()){auto f=fc.getResult();if(f!=juce::File{})e->status(e->writePreset(f.withFileExtension(".dspreset"))?"Exported":"Export failed");}});};
 searchPreset.setBounds(257,16,587,34);
 closeLibrary.setBounds(1104,16,112,34);
 browser.setBounds(257,65,587,285);
 activeName.setBounds(875,100,326,28);
 presetName.setBounds(880,136,318,32);
 int j=0;
 for(auto* b:{&saveNew,&overwrite,&renamePreset,&deletePreset,&favoritePreset,&importPreset,&exportPreset}){
   b->setBounds(880+(j%2)*162,181+(j/2)*37,j==6?318:156,31);++j;
 }
 presetStatus.setBounds(875,328,336,42);
 }
 void signature(juce::Graphics& g,juce::Rectangle<float> r){juce::Path a;a.startNewSubPath(60,10);a.lineTo(112,102);a.lineTo(8,102);a.closeSubPath();a.startNewSubPath(60,10);a.lineTo(44,51);a.lineTo(76,43);a.lineTo(52,102);a.startNewSubPath(44,51);a.lineTo(8,102);a.startNewSubPath(76,43);a.lineTo(112,102);a.applyTransform(juce::AffineTransform::scale(r.getWidth()/120.f,r.getHeight()/120.f).translated(r.getX(),r.getY()));g.setColour(juce::Colours::lightgrey);g.strokePath(a,juce::PathStrokeType(juce::jmax(.8f,r.getWidth()/80.f)));}
using Response=dissonance_ui::Response;
 struct PreviewThread final:juce::Thread{
   PreviewThread():Thread("DISSONANCE response"){}
   ~PreviewThread() override {signalThreadShouldExit();notify();waitForThreadToExit(-1);}
   juce::CriticalSection lock;
   triada::Params pending;
   int requested=-1,ready=-1;
   Response output;
   void run() override{
     while(!threadShouldExit()){
       wait(-1);
       if(threadShouldExit())break;
       triada::Params copy;
       int page;
       {juce::ScopedLock guard(lock);page=requested;copy=pending;}
       if(page<0)continue;
       auto result=Response::render(copy,page);
       {juce::ScopedLock guard(lock);output=result;ready=page;}
     }
   }
 } preview;
 std::vector<float> lastResponse, responseKey;
 bool responseView=false,dragPreview=false;
 juce::TextButton responseButton{"RESPONSE"};
 bool showingResponse()const{return responseView&&module>=2&&module<=6;}
 int responsePage()const{return module==2&&transientOpen?8:module;}
 void previewDrag(bool active){
   if(active)beginHistory();else endHistory();
   if(active&&module>=2&&module<=6&&!responseView){dragPreview=true;updateResponse();}
   if(!active&&dragPreview){dragPreview=false;repaint();}
 }
 void updateResponse(){
   if(!isShowing()||(!showingResponse()&&!dragPreview)||module<2||module>6||aboutOpen||library.isVisible()||!p.activated.load())return;
   const int page=responsePage();
   responseKey.clear();
   responseKey.push_back(float(page));
   auto readParam=[this](juce::String id){float v=value(id);responseKey.push_back(v);return v;};
   triada::Params q;
 q.dissonanceMode=readParam("DissonanceMode")>.5f;
 q.optoMode=readParam("OptoMode")>.5f;
 q.optoReduction=readParam("OptoReduction");
 q.optoGain=readParam("OptoGain");
 q.optoMix=readParam("OptoMix");
 q.optoLimit=readParam("OptoLimit")>.5f;
 q.fetMode=readParam("FetMode")>.5f;
 q.fetRatio=int(std::round(readParam("FetRatio")));
 q.fetInput=readParam("FetInput");
 q.fetOutput=readParam("FetOutput");
 q.fetAttack=readParam("FetAttack");
 q.fetRelease=readParam("FetRelease");
 q.fetMix=readParam("FetMix");
 q.input=readParam("Input");
 q.output=readParam("Output");
 q.mix=readParam("Mix");
 q.gate=readParam("Gate");
 q.threshold=readParam("Threshold");
 q.ratio=readParam("Ratio");
 q.attack=readParam("Attack");
 q.release=readParam("Release");
 q.makeup=readParam("Makeup");
 q.deess=readParam("DeEss");
 q.drive=readParam("Drive");
 q.transientEnabled=readParam("TransientEnabled")>.5f;
 q.transientAttack=readParam("TransientAttack")*.01f;
 q.transientSustain=readParam("TransientSustain")*.01f;
 q.transientMix=readParam("TransientMix")*.01f;
 q.satMode=int(std::round(readParam("SatMode")));
 q.satBalance=readParam("SatBalance");
 q.truePeakMode=readParam("TruePeakMode")>.5f;
 q.ceiling=readParam("Ceiling");
 if(page==6)for(int i=0;i<24;++i){q.gain[i]=readParam(Processor::gainId(i));
 q.frequency[i]=readParam(juce::String("Freq")+juce::String(i));
 q.q[i]=readParam(juce::String("Q")+juce::String(i));
 q.type[i]=int(readParam("EqType"+juce::String(i)));
 q.slope[i]=int(readParam("EqSlope"+juce::String(i)));
 q.bypass[i]=readParam("EqBypass"+juce::String(i))>.5f;
 }q.gateAttack=readParam("GateAttack");
 q.gateRelease=readParam("GateRelease");
 q.gateRange=readParam("GateRange");
 q.compMix=readParam("CompMix");
 q.knee=readParam("Knee");
 q.essFreq=readParam("EssFreq");
 q.essQ=readParam("EssQ");
 q.essRange=readParam("EssRange");
 q.essAttack=readParam("EssAttack");
 q.essRelease=readParam("EssRelease");
 q.essAdaptive=readParam("EssAdaptive")>.5f;
 q.essWide=readParam("EssWide")>.5f;
 q.essListen=false;
 q.satMix=readParam("SatMix");
 q.satOutput=readParam("SatOutput");
 q.limRelease=readParam("LimRelease");
 for(int i=0;i<6;++i)q.enabled[i]=readParam("Enabled"+juce::String(i))>.5f;
 q.enabled[0]=false;
 
   if(lastResponse==responseKey)return;
   if(!preview.isThreadRunning()&&!preview.startThread())return;
   lastResponse=responseKey;
   {juce::ScopedLock guard(preview.lock);preview.pending=q;preview.requested=page;}
   preview.notify();
 }
 void drawResponse(juce::Graphics& g,bool compact=false){
   const int page=responsePage();
   Response data;
   {juce::ScopedLock guard(preview.lock);if(preview.ready!=page)return;data=preview.output;}
   if(compact){g.fillAll(juce::Colour(0xed101010));}
   g.saveState();g.reduceClipRegion(graph.toNearestInt());
   g.setColour(theme.tint(0xff303030));
   for(int i=1;i<10;++i)g.drawVerticalLine(24+59*i,94.f,288.f);
   for(int i=1;i<6;++i)g.drawHorizontalLine(94+32*i,24.f,614.f);
   const bool optical=page==2&&value("OptoMode")>.5f&&value("DissonanceMode")<.5f;
   const float span=optical?78.f:66.f;
   float peak=1.1f;
   for(float v:data.wet)peak=std::max(peak,std::abs(v));
   for(int k=0;k<2;++k){
     juce::Path line;
     for(int i=0;i<480;++i){
       float v=k?data.wet[i]:data.dry[i];
       float y=page==4?191.f-88.f*v/peak:280.f-176.f*std::clamp((triada::level(v)+54.f)/span,0.f,1.f);
       if(!i)line.startNewSubPath(24.f,y);else line.lineTo(24.f+589.f*i/479.f,y);
     }
     g.setColour(k?theme.tint(0xffdfbb7d):juce::Colour(0xff858585));
     g.strokePath(line,juce::PathStrokeType(k?1.8f:1.2f));
   }
   if(page==4&&!compact){
     g.setColour(juce::Colours::lightgrey);g.setFont(11.f);
     g.drawText("SCALE  +/- "+juce::String(peak,2),450,97,154,16,juce::Justification::centredRight);
   }
   g.restoreState();if(compact)return;g.setFont(10.f);g.setColour(juce::Colours::lightgrey);
   g.drawText(page==4?"TEST / 500 Hz / 10 ms    IN (grey)   OUT (gold)":optical?"OPTO TEST / 200 ms / -54 to +24 dB    IN (grey)   OUT (gold)":page==3?"TEST / 0.2 - 19.4 kHz sweep / 200 ms    IN (grey)   OUT (gold)":page==6?"CHAIN / 200 ms / -54 to +12 dB    IN (grey)   OUT (gold)":"TEST / 200 ms / -54 to +12 dB    IN (grey)   OUT (gold)",24,289,590,13,juce::Justification::centred);
 }
 void roomGraph(juce::Graphics& g){g.setColour(juce::Colour(0xff080808));g.fillRect(graph);g.setFont(10.f);for(int d=-90;d<=0;d+=15){float y=graph.getBottom()-(d+90)*graph.getHeight()/90;g.setColour(juce::Colour(0xff303030));g.drawHorizontalLine(int(y),graph.getX(),graph.getRight());g.setColour(juce::Colours::grey);g.drawText(juce::String(d),25,int(y)-10,30,12,juce::Justification::left);}float sr=float(p.getSampleRate());if(sr<=0)sr=48000.f;g.saveState();g.reduceClipRegion(graph.toNearestInt());for(int k=0;k<3;++k){juce::Path line;for(int x=0;x<590;++x){float f=20*std::pow(1000.f,x/589.f);int bin=juce::jlimit(0,1024,int(f*2048/sr));float power=(k==0?p.room.inputSpec[bin].load():k==1?p.room.outputSpec[bin].load():p.room.noiseSpec[bin].load());float db=10*std::log10(std::max(1e-12f,power/(512.f*512.f)));float y=graph.getBottom()-graph.getHeight()*juce::jlimit(0.f,1.f,(db+90)/90);if(x==0)line.startNewSubPath(graph.getX(),y);else line.lineTo(graph.getX()+x,y);}g.setColour(juce::Colour(k==0?0xff777777:k==1?0xffeeeeee:0xffb49a68));if(k<2){auto area=line;area.lineTo(graph.getRight(),graph.getBottom());area.lineTo(graph.getX(),graph.getBottom());area.closeSubPath();g.setGradientFill(juce::ColourGradient(juce::Colours::white.withAlpha(k==1?.60f:.26f),0,graph.getY(),juce::Colours::white.withAlpha(.025f),0,graph.getBottom(),false));g.fillPath(area);g.setColour(juce::Colour(k==0?0xff777777:0xffeeeeee));}g.strokePath(line,juce::PathStrokeType(1.3f));}if(module==3&&value("Enabled3")>.5f){float f=value("EssFreq"),x=fx(f),gr=p.essReduction.load();auto gold=juce::Colour(0xffc5a36d);g.setColour(gold.withAlpha(.09f));g.fillRect(juce::Rectangle<float>(fx(f*.65f),graph.getY(),fx(f*1.55f)-fx(f*.65f),graph.getHeight()));juce::Path ds;for(int i=0;i<590;++i){float hz=20.f*std::pow(1000.f,i/589.f),z=std::log(hz/f)/.55f;float y=gy(-gr*(value("EssWide")>.5f?1.f:std::exp(-z*z)));if(i==0)ds.startNewSubPath(graph.getX(),y);else ds.lineTo(graph.getX()+i*graph.getWidth()/590.f,y);}g.setColour(gold);g.strokePath(ds,juce::PathStrokeType(1.5f));g.drawVerticalLine(int(x),graph.getY()+18,graph.getBottom());g.setFont(10.f);g.drawText("DS "+juce::String(f/1000,1)+" kHz",int(x)-45,int(graph.getY()),90,18,juce::Justification::centred);}g.setColour(theme.tint(0xffdfbb7d));const float reduction=value("RoomReduction");g.drawHorizontalLine(int(graph.getY()+reduction*graph.getHeight()/90.f),graph.getX(),graph.getRight());g.drawText("REDUCTION  "+juce::String(reduction,1)+" dB",404,96,200,16,juce::Justification::centredRight);g.restoreState();g.setColour(juce::Colours::grey);for(float f:{20.f,100.f,1000.f,10000.f,20000.f})g.drawText(juce::String(int(f)),int(fx(f))-20,289,40,12,juce::Justification::centred);}
 std::array<juce::Slider,4> roomKnobs; std::array<juce::Label,4> roomLabels; std::array<std::unique_ptr<Attachment>,4> roomLinks; juce::TextButton globals{"GLOBAL"}; juce::TextEditor licenseEntry;juce::TextButton activateButton{"ACTIVATE LICENSE"};juce::Label licenseMessage;
 juce::TextButton about{"ABOUT"},close{"CLOSE"},clean{"ROOM CLEAN / LOCKED"}; juce::ComboBox band,presets,quality;
 std::array<juce::TextButton,6> tabs,powers; std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>,6> powerLinks;std::array<juce::Slider,27> knobs;std::array<juce::Label,27> labels;std::array<std::unique_ptr<Attachment>,27> links;
 const char* names[27]={"Input","Output","Mix","Gate","Threshold","Ratio","Attack","Release","Makeup","DeEss","Drive","Ceiling","Frequency","Gain","Q","GateAttack","GateRelease","GateRange","CompMix","Knee","EssFreq","EssRange","EssAttack","EssRelease","SatMix","SatOutput","LimRelease"};
 juce::TextButton preView{"PRE"},postView{"POST"},bothView{"BOTH"}; int spectrumView=2;
 void syncSpectrumView(){preView.setToggleState(spectrumView==0,juce::dontSendNotification);postView.setToggleState(spectrumView==1,juce::dontSendNotification);bothView.setToggleState(spectrumView==2,juce::dontSendNotification);repaint();}
 int module=2,selected=0;bool aboutOpen=false;juce::dsp::FFT fft{11};std::array<float,4096> work{};std::array<float,2048> samples[2]{};std::array<float,1024> spectrum[2]{};int fill[2]{};float peaks[2]{};
 juce::Rectangle<float> graph{24,94,590,194};
 float fx(float f)const{return graph.getX()+graph.getWidth()*std::log(std::max(20.f,f)/20.f)/std::log(1000.f);}float nodeX(float f)const{return juce::jlimit(graph.getX()+8.f,graph.getRight()-8.f,fx(f));}float nodeGain(int i)const{auto t=int(value("EqType"+juce::String(i)));return t>=1&&t<=4?0.f:value(Processor::gainId(i));}float gy(float d)const{return graph.getCentreY()-d*graph.getHeight()/60.f;}
 float value(juce::String id)const{return p.state.getRawParameterValue(id)->load();}
 void formatKnob(int i){auto& k=knobs[i];k.setTextValueSuffix("");k.setNumDecimalPlacesToDisplay(i==14?2:1);k.textFromValueFunction=[i](double v){if(i==2||i==18||i==24)return juce::String(v*100,1)+" %";if(i==12||i==20)return v>=1000?juce::String(v/1000,1)+" kHz":juce::String(v,0)+" Hz";return juce::String(v,i==14?2:1)+(i==5?":1":i==14?"":(i==6||i==7||i==15||i==16||i==22||i==23||i==26)?" ms":" dB");};k.valueFromTextFunction=[i](const juce::String& t){double v=t.getDoubleValue();if(i==2||i==18||i==24)return v/100;if((i==12||i==20)&&t.containsIgnoreCase("kHz"))return v*1000;return v;};k.updateText();}
 void bind(){for(int j=12;j<15;++j)links[j].reset();juce::String ids[]={"Freq"+juce::String(selected),Processor::gainId(selected),"Q"+juce::String(selected)};for(int j=0;j<3;++j){links[12+j]=std::make_unique<Attachment>(p.state,ids[j],knobs[12+j]);formatKnob(12+j);}}
 void select(int i){if(i!=selected)p.eqSolo=-1;selected=i;band.setSelectedId(i+1,juce::dontSendNotification);bind();eqType.setSelectedId(1+int(value("EqType"+juce::String(selected))),juce::dontSendNotification);repaint();}
 void wordmark(juce::Graphics& g,juce::Rectangle<int> r){juce::Font f(30.f);f.setHorizontalScale(.72f);f.setExtraKerningFactor(.24f);g.setFont(f);g.setColour(juce::Colours::white);g.drawText("DISSONANCE",r,juce::Justification::centred);}
 void showModule(int m){if(m!=1)p.eqSolo=-1;module=m;for(int i=0;i<6;++i)tabs[i].setToggleState(i==m,juce::dontSendNotification);resized();repaint();}
 void applyPreset(int id){if(id<101||id>130)return;for(auto id:{"TruePeakMode","TransientEnabled","TransientAttack","TransientSustain","TransientMix","SatMode","SatBalance","DissonanceMode","FetMode","FetRatio","FetInput","FetOutput","FetAttack","FetRelease","FetMix","OptoMode","OptoReduction","OptoGain","OptoMix","OptoLimit"}){auto* a=p.state.getParameter(id);p.setValue(id,a->convertFrom0to1(a->getDefaultValue()));}p.setValue("EssQ",.8f);p.setValue("EssAdaptive",1);p.setValue("EssWide",0);p.essListen=false;for(int i=0;i<24;++i){p.setValue(Processor::gainId(i),0);p.setValue("Freq"+juce::String(i),triada::Params{}.frequency[i]);p.setValue("Q"+juce::String(i),1);p.setValue("EqType"+juce::String(i),0);p.setValue("EqSlope"+juce::String(i),1);p.setValue("EqBypass"+juce::String(i),0);}for(int i=0;i<12;++i){auto* a=p.state.getParameter(names[i]);p.setValue(names[i],a->convertFrom0to1(a->getDefaultValue()));}for(int i=15;i<27;++i){auto* a=p.state.getParameter(names[i]);p.setValue(names[i],a->convertFrom0to1(a->getDefaultValue()));}for(int i=0;i<6;++i)p.setValue("Enabled"+juce::String(i),1);struct Profile{float mode,hp,low,lowGain,pres,presGain,air,airGain,threshold,ratio,attack,release,makeup,fetIn,drive,satOut,essFreq,essRange,satAmount,output,mask;};static constexpr Profile profiles[]={
{1.0f,75.0f,240.0f,-4.0f,3100.0f,3.0f,10000.0f,4.0f,-24.0f,4.0f,8.0f,90.0f,8.0f,4.0f,8.0f,5.0f,6500.0f,7.0f,5.0f,-2.0f,31.0f},
{1.0f,90.0f,350.0f,-5.0f,2200.0f,4.0f,12000.0f,5.0f,-26.0f,8.0f,5.0f,120.0f,10.0f,6.0f,12.0f,8.0f,7200.0f,9.0f,7.0f,-4.0f,31.0f},
{1.0f,110.0f,500.0f,-4.0f,4200.0f,5.0f,11000.0f,6.0f,-23.0f,4.0f,3.0f,70.0f,7.0f,3.0f,9.0f,4.0f,8000.0f,10.0f,4.0f,-3.0f,31.0f},
{1.0f,130.0f,300.0f,-6.0f,3500.0f,6.0f,9000.0f,3.0f,-30.0f,12.0f,2.0f,65.0f,12.0f,8.0f,16.0f,10.0f,6800.0f,12.0f,9.0f,-6.0f,31.0f},
{1.0f,95.0f,450.0f,-5.0f,1800.0f,5.0f,8500.0f,2.0f,-28.0f,8.0f,4.0f,150.0f,10.0f,7.0f,14.0f,9.0f,5800.0f,8.0f,8.0f,-5.0f,31.0f},
{1.0f,65.0f,280.0f,-3.0f,1900.0f,7.0f,7000.0f,-3.0f,-30.0f,12.0f,2.0f,75.0f,12.0f,10.0f,20.0f,12.0f,4800.0f,8.0f,10.0f,-8.0f,31.0f},
{2.0f,60.0f,220.0f,2.0f,2700.0f,2.0f,9000.0f,-4.0f,-20.0f,3.0f,20.0f,180.0f,4.0f,2.0f,6.0f,4.0f,5500.0f,5.0f,3.0f,-2.0f,31.0f},
{1.0f,80.0f,400.0f,-5.0f,2400.0f,5.0f,8000.0f,-2.0f,-27.0f,8.0f,5.0f,100.0f,9.0f,6.0f,15.0f,8.0f,5900.0f,8.0f,7.0f,-5.0f,31.0f},
{1.0f,120.0f,320.0f,-6.0f,2800.0f,6.0f,10000.0f,-2.0f,-32.0f,20.0f,1.0f,55.0f,12.0f,12.0f,22.0f,14.0f,6500.0f,12.0f,12.0f,-9.0f,31.0f},
{2.0f,45.0f,150.0f,3.0f,1800.0f,2.0f,6500.0f,-5.0f,-22.0f,3.0f,25.0f,220.0f,5.0f,2.0f,7.0f,4.0f,4200.0f,5.0f,3.0f,-3.0f,31.0f},
{1.0f,85.0f,300.0f,-4.0f,3000.0f,5.0f,11000.0f,2.0f,-25.0f,8.0f,4.0f,80.0f,8.0f,5.0f,9.0f,5.0f,6500.0f,8.0f,5.0f,-3.0f,31.0f},
{0.0f,70.0f,420.0f,-3.0f,2100.0f,4.0f,9000.0f,1.0f,-22.0f,5.0f,12.0f,110.0f,5.0f,0.0f,6.0f,3.0f,5700.0f,6.0f,4.0f,-2.0f,31.0f},
{2.0f,65.0f,250.0f,-2.0f,2800.0f,2.0f,12000.0f,4.0f,-20.0f,3.0f,20.0f,180.0f,5.0f,0.0f,5.0f,3.0f,6800.0f,6.0f,3.0f,-2.0f,31.0f},
{0.0f,60.0f,350.0f,-2.0f,1800.0f,3.0f,10000.0f,2.0f,-19.0f,3.0f,18.0f,140.0f,4.0f,0.0f,4.0f,2.0f,5800.0f,5.0f,2.0f,-1.0f,31.0f},
{1.0f,75.0f,500.0f,-4.0f,1600.0f,4.0f,8000.0f,-1.0f,-25.0f,4.0f,8.0f,130.0f,7.0f,4.0f,8.0f,5.0f,5200.0f,7.0f,4.0f,-3.0f,31.0f},
{2.0f,80.0f,320.0f,-3.0f,2500.0f,3.0f,12000.0f,5.0f,-23.0f,3.0f,15.0f,180.0f,6.0f,0.0f,7.0f,4.0f,7000.0f,8.0f,3.0f,-2.0f,31.0f},
{1.0f,90.0f,400.0f,-4.0f,3200.0f,4.0f,11000.0f,4.0f,-25.0f,4.0f,5.0f,95.0f,8.0f,4.0f,9.0f,5.0f,7300.0f,8.0f,5.0f,-3.0f,31.0f},
{2.0f,100.0f,600.0f,-4.0f,2000.0f,3.0f,8000.0f,-3.0f,-24.0f,4.0f,15.0f,200.0f,6.0f,0.0f,12.0f,7.0f,5400.0f,7.0f,6.0f,-4.0f,31.0f},
{2.0f,85.0f,280.0f,-3.0f,3500.0f,3.0f,14000.0f,6.0f,-21.0f,3.0f,20.0f,160.0f,5.0f,0.0f,5.0f,3.0f,7800.0f,9.0f,2.0f,-2.0f,31.0f},
{1.0f,95.0f,350.0f,-5.0f,2300.0f,4.0f,12000.0f,5.0f,-26.0f,8.0f,5.0f,140.0f,9.0f,5.0f,11.0f,6.0f,6900.0f,8.0f,6.0f,-4.0f,31.0f},
{2.0f,55.0f,220.0f,-2.0f,3000.0f,1.0f,13000.0f,4.0f,-17.0f,2.0f,25.0f,240.0f,3.0f,0.0f,2.0f,1.0f,6500.0f,5.0f,1.0f,-1.0f,15.0f},
{2.0f,100.0f,400.0f,-3.0f,4500.0f,3.0f,15000.0f,6.0f,-22.0f,3.0f,12.0f,130.0f,5.0f,0.0f,3.0f,2.0f,8500.0f,10.0f,2.0f,-2.0f,31.0f},
{1.0f,85.0f,300.0f,-3.0f,2800.0f,4.0f,12000.0f,3.0f,-24.0f,4.0f,6.0f,100.0f,7.0f,4.0f,8.0f,4.0f,7000.0f,7.0f,4.0f,-3.0f,31.0f},
{2.0f,70.0f,250.0f,-2.0f,2200.0f,2.0f,11000.0f,4.0f,-20.0f,3.0f,18.0f,200.0f,4.0f,0.0f,4.0f,2.0f,6200.0f,6.0f,2.0f,-1.0f,31.0f},
{2.0f,60.0f,180.0f,1.0f,2600.0f,2.0f,10000.0f,2.0f,-18.0f,2.0f,30.0f,250.0f,3.0f,0.0f,3.0f,2.0f,6000.0f,5.0f,2.0f,-1.0f,31.0f},
{0.0f,100.0f,150.0f,-4.0f,2500.0f,0.0f,10000.0f,0.0f,-18.0f,2.0f,10.0f,100.0f,0.0f,0.0f,0.0f,0.0f,120.0f,10.0f,0.0f,0.0f,1.0f},
{0.0f,20.0f,300.0f,0.0f,3000.0f,0.0f,10000.0f,0.0f,-18.0f,2.0f,10.0f,100.0f,0.0f,0.0f,0.0f,0.0f,6000.0f,12.0f,0.0f,0.0f,4.0f},
{0.0f,85.0f,350.0f,-5.0f,3000.0f,5.0f,12000.0f,3.0f,-22.0f,4.0f,10.0f,100.0f,4.0f,0.0f,0.0f,0.0f,6500.0f,6.0f,0.0f,-2.0f,23.0f},
{2.0f,55.0f,180.0f,3.0f,2500.0f,-2.0f,10000.0f,-3.0f,-20.0f,3.0f,20.0f,200.0f,4.0f,0.0f,8.0f,5.0f,5500.0f,5.0f,4.0f,-3.0f,31.0f},
{0.0f,35.0f,300.0f,-1.0f,3000.0f,1.0f,12000.0f,1.0f,-12.0f,1.5f,30.0f,200.0f,1.0f,0.0f,0.0f,0.0f,7000.0f,3.0f,0.0f,-1.0f,23.0f}
};const auto& v=profiles[id-101];
auto bandSet=[&](int i,float f,float g,float q,int type){auto n=juce::String(i);p.setValue("Freq"+n,f);p.setValue(Processor::gainId(i),g);p.setValue("Q"+n,q);p.setValue("EqType"+n,float(type));};
bandSet(0,v.hp,0,.707f,v.hp>20?1:0);bandSet(1,v.low,v.lowGain,1.2f,0);bandSet(2,v.pres,v.presGain,1.f,0);bandSet(3,v.air,v.airGain,.707f,6);
p.setValue("FetMode",v.mode==1?1.f:0.f);p.setValue("OptoMode",v.mode==2?1.f:0.f);
p.setValue("Threshold",v.threshold);p.setValue("Ratio",v.ratio);p.setValue("Attack",v.attack);p.setValue("Release",v.release);p.setValue("Makeup",v.makeup);
p.setValue("FetInput",v.fetIn);p.setValue("FetOutput",0);p.setValue("FetRatio",v.ratio>=20?3.f:v.ratio>=12?2.f:v.ratio>=8?1.f:0.f);p.setValue("FetAttack",.2f);p.setValue("FetRelease",std::max(50.f,v.release));
p.setValue("OptoReduction",juce::jlimit(0.f,100.f,-v.threshold*2.f));p.setValue("OptoGain",v.makeup);
p.setValue("EssFreq",v.essFreq);p.setValue("EssRange",v.essRange);p.setValue("DeEss",-24.f);p.setValue("Drive",v.drive);p.setValue("SatOutput",-v.satOut);p.setValue("SatMix",v.satAmount/12.f);p.setValue("Output",v.output);p.setValue("Ceiling",-1.f);p.setRoom(false);
p.setValue("Enabled0",0);for(int i=1;i<6;++i)p.setValue("Enabled"+juce::String(i),(int(v.mask)&(1<<(i-1)))?1.f:0.f);
}

 void read(juce::AbstractFifo& fifo,std::array<float,8192>& data,int ch){int a,n,b,m;fifo.prepareToRead(8192,a,n,b,m);for(int i=0;i<n+m;++i){samples[ch][fill[ch]++]=data[i<n?a+i:b+i-n];if(fill[ch]==2048){fill[ch]=0;work.fill(0);for(int j=0;j<2048;++j)work[j]=samples[ch][j]*(.5f-.5f*std::cos(6.2831853f*j/2047));fft.performFrequencyOnlyForwardTransform(work.data());for(int j=0;j<1024;++j)spectrum[ch][j]=SpectrumRenderer::smooth(spectrum[ch][j],juce::Decibels::gainToDecibels(work[j]/512.f,-90.f));}}fifo.finishedRead(n+m);}
 void syncPreset(){auto id=p.selectedPreset();bool dirty=p.presetDirty();if(id==displayedIdentity&&dirty==displayedDirty)return;displayedIdentity=id;displayedDirty=dirty;currentUser=id.startsWith("U:")?id.substring(2):juce::String();auto n=currentUser.isNotEmpty()?currentUser:id.startsWith("F:")?factoryName(id.substring(2).getIntValue()):juce::String("Custom");if(n.isEmpty())n="Custom";activeName.setText(n+(dirty?" *":""),juce::dontSendNotification);presets.setText(n+(dirty?" *":""),juce::dontSendNotification);}
 int presetTick=0;
 bool alternateFrame=false;
 void timerCallback()override{updateResponse();alternateFrame=!alternateFrame;if(alternateFrame){if((showingResponse()||dragPreview)&&!aboutOpen&&!library.isVisible())repaint(24,94,590,208);return;}auto et=int(value("EqType"+juce::String(selected)));eqSlope.setSelectedId(int(value("EqSlope"+juce::String(selected))),juce::dontSendNotification);eqSlope.setEnabled(et==1||et==2);bool gainActive=et==0||et>=5;knobs[13].setEnabled(gainActive);knobs[13].textFromValueFunction=[gainActive](double v){return gainActive?juce::String(v,1)+" dB":juce::String::fromUTF8(u8"—");};knobs[13].updateText();knobs[14].setEnabled(et!=7&&et!=8&&(!((et==1||et==2)&&eqSlope.getSelectedId()>1)));eqType.setSelectedId(1+int(value("EqType"+juce::String(selected))),juce::dontSendNotification);eqBypass.setButtonText("POWER");eqBypass.setToggleState(value("EqBypass"+juce::String(selected))<.5f,juce::dontSendNotification);if(value("Enabled1")<.5f)p.eqSolo=-1;eqSoloButton.setToggleState(p.eqSolo.load()==selected,juce::dontSendNotification);transientPower.setToggleState(value("TransientEnabled")>.5f,juce::dontSendNotification);for(int i=0;i<3;++i)transientKnobs[i].setValue(value(i==0?"TransientAttack":i==1?"TransientSustain":"TransientMix"),juce::dontSendNotification);legacyLimiter.setToggleState(value("TruePeakMode")<=.5f,juce::dontSendNotification);truePeakButton.setToggleState(value("TruePeakMode")>.5f,juce::dontSendNotification);satSync=true;const int satIndex=int(std::round(value("SatMode")));for(int i=0;i<7;++i)satModes[i].setToggleState(i==satIndex,juce::dontSendNotification);satBalanceKnob.setValue(value("SatBalance"),juce::dontSendNotification);satBalanceKnob.setEnabled((satIndex>=1&&satIndex<=4)||satIndex==6);satSync=false;bool dm=value("DissonanceMode")>.5f;bool o=!dm&&value("OptoMode")>.5f;bool f=!dm&&!o&&value("FetMode")>.5f;compDissonance.setToggleState(dm,juce::dontSendNotification);compOpto.setToggleState(o,juce::dontSendNotification);optoCompress.setToggleState(value("OptoLimit")<.5f,juce::dontSendNotification);optoLimit.setToggleState(value("OptoLimit")>.5f,juce::dontSendNotification);grHistory[grIndex]=value("Enabled2")>.5f?std::max(0.f,p.reduction.load()):0.f;grIndex=(grIndex+1)%150;compClean.setToggleState(!dm&&!f&&!o,juce::dontSendNotification);compFet.setToggleState(f,juce::dontSendNotification);for(int i=0;i<5;++i)fetRatios[i].setToggleState(i==int(std::round(value("FetRatio"))),juce::dontSendNotification);if(f!=lastFet||o!=lastOpto||dm!=lastDissonance){lastFet=f;lastOpto=o;lastDissonance=dm;resized();}if(theme.special!=p.hnoea.load()){theme.refresh(p.hnoea.load());sendLookAndFeelChange();repaint();}for(int i=0;i<6;++i)powers[i].setToggleState(value("Enabled"+juce::String(i))>.5f,juce::dontSendNotification);if(++presetTick>=6){presetTick=0;syncFactoryPreference();syncPreset();}double now=juce::Time::getMillisecondCounterHiRes();if(aboutOpen){if(!juce::Rectangle<int>(295,8,780,36).contains(getMouseXYRelative()))quoteOffset+=float(std::min(100.0,now-quoteTime)*.065);}quoteTime=now;adaptive.setToggleState(p.roomAdaptive.load(),juce::dontSendNotification);adaptive.setButtonText(p.roomAdaptive.load()?"ADAPTIVE ANALYSIS ACTIVE   [ON]":"ADAPTIVE ANALYSIS OFF   [OFF]");roomOn.setToggleState(p.roomEnabled.load(),juce::dontSendNotification);roomOn.setButtonText(p.roomEnabled.load()?"ROOM ON":"ROOM OFF");learn.setToggleState(p.roomLearn.load(),juce::dontSendNotification);listen.setToggleState(p.roomListen.load(),juce::dontSendNotification);if(value("Enabled3")<.5f)p.essListen=false;essAdaptive.setToggleState(value("EssAdaptive")>.5f,juce::dontSendNotification);essAdaptive.setButtonText(value("EssAdaptive")>.5f?"ADAPTIVE ON":"ADAPTIVE OFF");essWide.setToggleState(value("EssWide")>.5f,juce::dontSendNotification);essSplit.setToggleState(value("EssWide")<.5f,juce::dontSendNotification);essListen.setToggleState(p.essListen.load(),juce::dontSendNotification);read(p.preFifo,p.pre,0);read(p.postFifo,p.post,1);peaks[0]=std::max(p.inPeak.load(),peaks[0]*.85f);peaks[1]=std::max(p.outPeak.load(),peaks[1]*.85f);repaint();}
 void mouseDown(const juce::MouseEvent& e)override{if(!p.activated.load()||aboutOpen||showingResponse()||module==7||(module==2&&dynamics)||!graph.contains(e.position))return;beginHistory();if(module==3){float f=value("EssFreq"),q=value("EssQ");float l=fx(std::max(20.f,f/std::pow(2.f,.54f/q))),r=fx(std::min(20000.f,f*std::pow(2.f,.54f/q)));essEdge=std::abs(e.position.x-l)<9?-1:std::abs(e.position.x-r)<9?1:0;mouseDrag(e);return;}if(module!=1)return;eqDragging=false;float best=18;int hit=-1;for(int i=0;i<24;++i){if(i!=selected&&std::abs(value(Processor::gainId(i)))<.001f&&value("EqType"+juce::String(i))<.5f)continue;float d=e.position.getDistanceFrom({nodeX(value("Freq"+juce::String(i))),gy(nodeGain(i))});if(d<best){best=d;hit=i;}}if(hit>=0){select(hit);eqDragging=true;eqPanel=true;resized();}else if(e.getNumberOfClicks()>1)for(int i=0;i<24;++i)if(std::abs(value(Processor::gainId(i)))<.001f&&value("EqType"+juce::String(i))<.5f){select(i);eqDragging=true;p.setValue("EqType"+juce::String(i),0);p.setValue("EqSlope"+juce::String(i),1);p.setValue("EqBypass"+juce::String(i),0);mouseDrag(e);eqPanel=true;resized();break;}}
 void mouseDrag(const juce::MouseEvent& e)override{if(!p.activated.load()||aboutOpen||showingResponse()||module==7||(module==2&&dynamics)||!graph.contains(e.mouseDownPosition))return;if(module==3){float hz=20.f*std::pow(1000.f,juce::jlimit(0.f,1.f,(e.position.x-graph.getX())/graph.getWidth()));if(essEdge){float dist=essEdge*std::log2(hz/value("EssFreq"));p.setValue("EssQ",juce::jlimit(.25f,8.f,.54f/std::max(.0675f,dist)));}else p.setValue("EssFreq",hz);return;}if(module!=1||!eqDragging)return;p.setValue("Freq"+juce::String(selected),20.f*std::pow(1000.f,juce::jlimit(0.f,1.f,(e.position.x-graph.getX())/graph.getWidth())));auto t=int(value("EqType"+juce::String(selected)));if(t==0||t>=5)p.setValue(Processor::gainId(selected),juce::jlimit(-30.f,30.f,(graph.getCentreY()-e.position.y)*60.f/graph.getHeight()));}
 void mouseUp(const juce::MouseEvent&)override{essEdge=0;eqDragging=false;endHistory();}
 void mouseWheelMove(const juce::MouseEvent& e,const juce::MouseWheelDetails& w)override{if(p.activated.load()&&!aboutOpen&&!showingResponse()&&module!=7&&!(module==2&&dynamics)&&graph.contains(e.position)){HistoryScope history(*this);if(module==3){p.setValue("EssQ",juce::jlimit(.25f,8.f,value("EssQ")*std::pow(2.f,w.deltaY)));return;}if(module!=1)return;p.setValue("Q"+juce::String(selected),juce::jlimit(.025f,40.f,value("Q"+juce::String(selected))*std::pow(2.f,w.deltaY)));}}
public:
 void setupRussianTooltips(){
 auto tip=[](auto& c,const char* t){c.setTooltip(juce::String::fromUTF8(t));};
 tip(preView,u8"Показать входной спектр до обработки");tip(postView,u8"Показать выходной спектр после обработки");tip(bothView,u8"Показать оба спектра одновременно");
 const char* modules[]={u8"Шумовой гейт",u8"Параметрический эквалайзер",u8"Компрессор",u8"Подавление сибилянтов",u8"Насыщение",u8"Ограничитель пиков"};
 for(int i=0;i<6;++i){tip(tabs[i],modules[i]);tip(powers[i],u8"Включить или выключить модуль");}
 const char* fet[]={u8"Входное усиление FET",u8"Выходное усиление FET",u8"Атака FET в микросекундах",u8"Восстановление FET в миллисекундах",u8"Баланс компрессии FET"};
 const char* opto[]={u8"Глубина оптической компрессии",u8"Выходное усиление OPTO",u8"Баланс компрессии OPTO"};
 const char* room[]={u8"Глубина подавления шума в дБ",u8"Чувствительность к шуму",u8"Сглаживание профиля шума",u8"Баланс шумоподавления"};
 for(int i=0;i<5;++i){tip(fetKnobs[i],fet[i]);tip(fetRatios[i],u8"Выбрать степень компрессии FET");}
 for(int i=0;i<3;++i)tip(optoKnobs[i],opto[i]);
 for(int i=0;i<4;++i)tip(roomKnobs[i],room[i]);
 tip(satBalanceKnob,u8"Баланс симметричного и асимметричного насыщения");tip(transientPage,u8"Управление атакой и телом звука");tip(transientPower,u8"Включить или выключить обработку транзиентов");tip(truePeakButton,u8"Контроль межсэмпловых пиков 4x с консервативным запасом");tip(compDissonance,u8"Dissonance Mode — Автоматическая компрессия и гармоническое насыщение");tip(compClean,u8"Цифровой компрессор CLEAN");tip(compFet,u8"Компрессор с характером FET");tip(compOpto,u8"Оптический компрессор OPTO");
 tip(optoCompress,u8"Режим компрессии");tip(optoLimit,u8"Режим ограничения");tip(spectrumButton,u8"Спектр сигнала");tip(dynamicsButton,u8"История подавления усиления");
 tip(clean,u8"Открыть ROOM CLEAN");tip(roomOn,u8"Включить или выключить шумоподавление");tip(learn,u8"Обучить профиль шума");tip(resetNoise,u8"Сбросить профиль шума");resetNoise.setTitle(juce::String::fromUTF8(u8"Сброс профиля шума"));
 tip(roomModes[0],u8"Мягкое шумоподавление");tip(roomModes[1],u8"Сильное шумоподавление");tip(roomModes[2],u8"Максимальное шумоподавление");
 tip(essAdaptive,u8"Адаптивный порог де-эссера");tip(essSplit,u8"Подавление выбранной полосы");tip(essWide,u8"Широкополосное подавление");
 tip(globals,u8"Общие параметры");tip(band,u8"Выбрать полосу эквалайзера");tip(about,u8"Информация о плагине");tip(libraryButton,u8"Менеджер пресетов");
#if JUCE_MAC
 tip(undoButton,u8"Отменить (Cmd+Z)");tip(redoButton,u8"Повторить (Cmd+Shift+Z)");
#else
 tip(undoButton,u8"Отменить (Ctrl+Z)");tip(redoButton,u8"Повторить (Ctrl+Shift+Z)");
#endif
 }
 juce::TextButton hideFactoryButton{"HIDE FACTORY PRESETS"};
 bool hideFactory=false;
 juce::File factoryPreferenceFile(){return presetDir().getChildFile("hide-factory-preference.txt");}
 void syncFactoryPreference(){bool hidden=factoryPreferenceFile().loadFileAsString().trim()=="1";bool changed=hidden!=hideFactory;hideFactory=hidden;hideFactoryButton.setToggleState(hidden,juce::dontSendNotification);hideFactoryButton.setButtonText(hidden?"HIDE FACTORY PRESETS [ON]":"HIDE FACTORY PRESETS [OFF]");for(int id=2;id<=16;++id)if(id==2||id>=5)category.setItemEnabled(id,!hidden);if(hidden&&(category.getSelectedId()==2||category.getSelectedId()>=5))category.setSelectedId(1,juce::dontSendNotification);if(changed&&library.isVisible())refreshLibrary();}
 void setupFactoryPreference(){addChildComponent(hideFactoryButton);hideFactoryButton.setTooltip(juce::String::fromUTF8(u8"Скрыть заводские пресеты. Пользовательские пресеты и текущий звук не изменяются."));hideFactoryButton.onClick=[this]{syncFactoryPreference();auto f=factoryPreferenceFile();if(f.getParentDirectory().createDirectory().wasOk()&&f.replaceWithText(hideFactory?"0":"1"))syncFactoryPreference();else juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::WarningIcon,"Preferences","Unable to save preset preference.");};syncFactoryPreference();}
 std::array<juce::TextButton,4> creditLinks;
 int aboutPage=0;
 std::array<juce::TextButton,4> aboutTabs;
 void setupAboutTabs(){
   const char* titles[]={"ABOUT","CREDITS","LICENSE","SETTINGS"};
   for(int i=0;i<4;++i){
     auto& b=aboutTabs[i];addChildComponent(b);b.setButtonText(titles[i]);
     b.onClick=[this,i]{aboutPage=i;quoteOffset=0;resized();repaint();};
   }
 }
 void drawAboutPage(juce::Graphics& g){
   g.setColour(theme.tint(0xff393939));
   g.drawHorizontalLine(355,24.f,1216.f);
   g.setColour(juce::Colours::lightgrey);g.setFont(13.f);
   g.drawText(juce::String::fromUTF8(u8"© 2026 РАЗНОГЛАСИЯ"),24,362,500,28,juce::Justification::centredLeft);

   g.setFont(24.f);
   const char* headings[]={"BETA 1.0","BETA TESTERS","LICENSE CONTROL","PRESET LIBRARY"};
   g.drawText(headings[aboutPage],32,126,740,32,juce::Justification::centredLeft);
   g.setFont(15.f);
   if(aboutPage==0){
     g.setColour(theme.tint(0xffc5a36d));
     g.drawText(p.hnoea.load()?"HNOEA EDITION / VISUAL DSP UPDATE":"BLACK EDITION / VISUAL DSP UPDATE",32,174,740,26,juce::Justification::centredLeft);
     g.setColour(juce::Colours::lightgrey);
     g.drawText(juce::String::fromUTF8(u8"Developer: эти разногласия"),32,206,740,26,juce::Justification::centredLeft);
     g.drawText(DISSONANCE_PLATFORM_TEXT,32,238,740,26,juce::Justification::centredLeft);
   }else if(aboutPage==2){
     g.drawText("ACTIVATED   /   OFFLINE",270,161,540,26,juce::Justification::centredLeft);
     g.drawText(p.beta.load()?"BETA ACCESS":"STANDARD ACCESS",270,190,540,26,juce::Justification::centredLeft);
   }else if(aboutPage==3){
     g.drawText("Hide factory presets and keep your own library visible.",270,161,540,26,juce::Justification::centredLeft);
   }
   const auto portrait=juce::ImageCache::getFromMemory(AboutCat::png,int(sizeof(AboutCat::png)));
   if(portrait.isValid())g.drawImageWithin(portrait,920,99,296,235,juce::RectanglePlacement::centred);
 }
 void setupCreditLinks(){const char* names[]={u8"ДЕЛИКЕЙТ",u8"HNOEA",u8"GOTHSCARE",u8"DEVELOPER / SOUNDCLOUD"};const char* urls[]={"https://soundcloud.com/ecchisoulja","https://soundcloud.com/hnoea","https://soundcloud.com/huntedmydreams","https://soundcloud.com/hollalottahash"};for(int i=0;i<4;++i){auto& link=creditLinks[i];link.setButtonText(juce::String::fromUTF8(names[i]));link.setTooltip(urls[i]);link.onClick=[url=juce::String(urls[i])]{juce::URL(url).launchInDefaultBrowser();};addChildComponent(link);}}
 Editor(Processor& proc):AudioProcessorEditor(proc),p(proc){setupAboutTabs();setupCreditLinks();theme.refresh(p.hnoea.load());setLookAndFeel(&theme);tips.setLookAndFeel(&theme);setWantsKeyboardFocus(true);addAndMakeVisible(undoButton);addAndMakeVisible(redoButton);undoButton.setTooltip(DISSONANCE_UNDO_HINT);redoButton.setTooltip(DISSONANCE_REDO_HINT);undoButton.onClick=[this]{historyStep(false);};redoButton.onClick=[this]{historyStep(true);};updateHistoryButtons();addChildComponent(compClean);addChildComponent(compFet);addChildComponent(compDissonance);addChildComponent(dissonanceInfo);addChildComponent(legacyLimiter);legacyLimiter.setTooltip("Legacy limiter");legacyLimiter.onClick=[this]{HistoryScope h(*this);p.setValue("TruePeakMode",0.f);};addChildComponent(truePeakButton);truePeakButton.onClick=[this]{HistoryScope h(*this);p.setValue("TruePeakMode",1.f);};addChildComponent(transientPage);addChildComponent(transientPower);transientPage.onClick=[this]{transientOpen=!transientOpen;resized();repaint();};transientPower.onClick=[this]{HistoryScope h(*this);p.setValue("TransientEnabled",value("TransientEnabled")>.5f?0.f:1.f);};for(int i=0;i<3;++i){auto& k=transientKnobs[i];addChildComponent(k);addChildComponent(transientLabels[i]);transientLabels[i].setText(i==0?"ATTACK":i==1?"SUSTAIN":"MIX",juce::dontSendNotification);transientLabels[i].setJustificationType(juce::Justification::centred);k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setRange(i==2?0:-100,100,1);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,80,22);k.setTextValueSuffix("%");k.onDragStart=[this]{previewDrag(true);};k.onDragEnd=[this]{previewDrag(false);};k.onValueChange=[this,i]{p.setValue(i==0?"TransientAttack":i==1?"TransientSustain":"TransientMix",float(transientKnobs[i].getValue()));};}
 addChildComponent(satBalanceKnob);
 addChildComponent(satBalanceLabel);
 const char* satShort[]={"LEGACY","TUBE","TAPE","TRANS","SOFT","HARD","DM"};
 const char* satFull[]={"Legacy Saturation","Tube Saturation","Tape Saturation","Transistor Saturation","Soft Clipping","Hard Clipping","Dissonance Mode"};
 for(int i=0;i<7;++i){
   auto& button=satModes[i];
   addChildComponent(button);
   button.setButtonText(satShort[i]);
   button.setTooltip(satFull[i]);
   button.onClick=[this,i]{
     HistoryScope h(*this);
     p.setValue("SatMode",float(i));
   };
 }
 satBalanceKnob.setColour(juce::Slider::trackColourId,juce::Colour(0xffc7aa72));
 satBalanceKnob.setColour(juce::Slider::thumbColourId,juce::Colour(0xffe6ca94));
 satBalanceKnob.setSliderStyle(juce::Slider::LinearHorizontal);satBalanceKnob.setRange(-1,1,.01);satBalanceKnob.setTextBoxStyle(juce::Slider::TextBoxRight,false,60,22);satBalanceKnob.onDragStart=[this]{previewDrag(true);};satBalanceKnob.onDragEnd=[this]{previewDrag(false);};satBalanceKnob.onValueChange=[this]{if(!satSync)p.setValue("SatBalance",float(satBalanceKnob.getValue()));};satBalanceLabel.setText("HARMONIC BALANCE",juce::dontSendNotification);dissonanceInfo.setText("ADAPTIVE DYNAMICS / HARMONICS / AUTO GAIN",juce::dontSendNotification);dissonanceInfo.setJustificationType(juce::Justification::centred);compDissonance.onClick=[this]{if(transientOpen&&value("DissonanceMode")>.5f){transientOpen=false;resized();repaint();return;}transientOpen=false;HistoryScope h(*this);p.setValue("DissonanceMode",value("DissonanceMode")>.5f?0.f:1.f);resized();};compClean.onClick=[this]{transientOpen=false;HistoryScope h(*this);p.setValue("DissonanceMode",0);p.setValue("OptoMode",0);p.setValue("FetMode",0);resized();};compFet.onClick=[this]{transientOpen=false;HistoryScope h(*this);p.setValue("DissonanceMode",0);p.setValue("OptoMode",0);p.setValue("FetMode",1);resized();};for(auto* b:{&compOpto,&optoCompress,&optoLimit,&spectrumButton,&dynamicsButton})addChildComponent(*b);
 compOpto.onClick=[this]{transientOpen=false;HistoryScope h(*this);p.setValue("DissonanceMode",0);p.setValue("OptoMode",1);resized();};
 optoCompress.onClick=[this]{HistoryScope h(*this);p.setValue("OptoLimit",0);};optoLimit.onClick=[this]{HistoryScope h(*this);p.setValue("OptoLimit",1);};
 addChildComponent(responseButton);
 responseButton.setTooltip("48 kHz test signal / isolated effect or global chain");
 responseButton.onClick=[this]{responseView=true;dynamics=false;resized();repaint();};
 spectrumButton.onClick=[this]{responseView=false;dynamics=false;resized();repaint();};dynamicsButton.onClick=[this]{responseView=false;dynamics=true;resized();repaint();};
 for(auto* b:{&preView,&postView,&bothView})addChildComponent(*b);preView.onClick=[this]{spectrumView=0;syncSpectrumView();};postView.onClick=[this]{spectrumView=1;syncSpectrumView();};bothView.onClick=[this]{spectrumView=2;syncSpectrumView();};syncSpectrumView();
 const char* oi[]={"OptoReduction","OptoGain","OptoMix"};const char* ol[]={"Peak Reduction","Gain","Mix"};
 for(int i=0;i<3;++i){auto& k=optoKnobs[i];addChildComponent(k);addChildComponent(optoLabels[i]);optoLabels[i].setText(ol[i],juce::dontSendNotification);optoLabels[i].setJustificationType(juce::Justification::centred);k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,90,20);optoLinks[i]=std::make_unique<Attachment>(p.state,oi[i],k);k.setTextValueSuffix("");k.textFromValueFunction=[i](double v){return juce::String(i==2?v*100:v,1)+(i==1?" dB":" %");};k.valueFromTextFunction=[i](const juce::String& s){return s.getDoubleValue()/(i==2?100.:1.);};k.onDragStart=[this]{previewDrag(true);};k.onDragEnd=[this]{previewDrag(false);};k.updateText();}
 const char* fr[]={"4:1","8:1","12:1","20:1","ALL BUTTONS"};const char* fi[]={"FetInput","FetOutput","FetAttack","FetRelease","FetMix"};const char* fl[]={"Input","Output","Attack","Release","Mix"};for(int i=0;i<5;++i){addChildComponent(fetRatios[i]);fetRatios[i].setButtonText(fr[i]);fetRatios[i].onClick=[this,i]{HistoryScope h(*this);p.setValue("FetRatio",float(i));};addChildComponent(fetKnobs[i]);addChildComponent(fetLabels[i]);fetLabels[i].setText(fl[i],juce::dontSendNotification);fetLabels[i].setJustificationType(juce::Justification::centred);auto& k=fetKnobs[i];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,90,20);fetLinks[i]=std::make_unique<Attachment>(p.state,fi[i],k);k.setTextValueSuffix("");k.textFromValueFunction=[i](double v){return i==2?juce::String(v*1000,0)+" us":i==3?juce::String(v,0)+" ms":i==4?juce::String(v*100,0)+" %":juce::String(v,1)+" dB";};k.valueFromTextFunction=[i](const juce::String& t){return t.getDoubleValue()/(i==2?1000.:i==4?100.:1.);};k.onDragStart=[this]{previewDrag(true);};k.onDragEnd=[this]{previewDrag(false);};k.updateText();}for(auto& s:spectrum)s.fill(-90);for(int i=0;i<27;++i){auto& k=knobs[i];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,90,20);addAndMakeVisible(k);addAndMakeVisible(labels[i]);labels[i].setJustificationType(juce::Justification::centred);labels[i].setText(i==18||i==24?"MIX":i==25?"OUTPUT":i==26?"RELEASE":names[i],juce::dontSendNotification);const char* hints[]={u8"Входное усиление до обработки.",u8"Выходное усиление перед лимитером.",u8"Баланс исходного и обработанного звука.",u8"Порог гейта: подними для подавления тихих шумов.",u8"Порог компрессии: снижай для усиления обработки.",u8"Степень компрессии выше порога.",u8"Время срабатывания компрессора.",u8"Время восстановления компрессора.",u8"Компенсация громкости после компрессии.",u8"Порог подавления свистящих частот.",u8"Интенсивность насыщения.",u8"Максимальный уровень лимитера.",u8"Центральная частота полосы.",u8"Усиление или ослабление полосы.",u8"Добротность: больше Q — уже полоса.",u8"Время открытия гейта.",u8"Время закрытия гейта.",u8"Глубина подавления закрытого гейта.",u8"Баланс параллельной компрессии.",u8"Мягкость перехода через порог.",u8"Частота разделения де-эссера.",u8"Максимальное подавление де-эссера.",u8"Скорость подавления сибилянтов.",u8"Время восстановления де-эссера.",u8"Баланс насыщенного и исходного сигнала.",u8"Усиление после сатурации.",u8"Время восстановления лимитера."};addChildComponent(help[i]);help[i].setText("?",juce::dontSendNotification);help[i].setJustificationType(juce::Justification::centred);help[i].setColour(juce::Label::textColourId,juce::Colours::grey);help[i].setTooltip(juce::String::fromUTF8(hints[i]));k.setTooltip(juce::String::fromUTF8(hints[i]));if(i<12||i>=15)links[i]=std::make_unique<Attachment>(p.state,names[i],k);formatKnob(i);k.onDragStart=[this]{previewDrag(true);};k.onDragEnd=[this]{previewDrag(false);};}for(int i=0;i<24;++i)band.addItem("Band "+juce::String(i+1),i+1);addAndMakeVisible(band);band.onChange=[this]{select(band.getSelectedId()-1);};addChildComponent(eqType);addChildComponent(eqBypass);addChildComponent(eqClose);addChildComponent(catHover);catHover.setTooltip(juce::String::fromUTF8(u8"че ты смотришь, своди давай"));addChildComponent(eqSlope);for(int i=1;i<=4;++i)eqSlope.addItem(juce::String(i*12)+" dB/oct",i);eqSlope.onChange=[this]{HistoryScope h(*this);if(eqSlope.getSelectedId()>0)p.setValue("EqSlope"+juce::String(selected),float(eqSlope.getSelectedId()));};addChildComponent(eqDelete);addChildComponent(eqSoloButton);eqSoloButton.setTooltip(juce::String::fromUTF8(u8"Прослушать выбранную частотную область"));eqSoloButton.onClick=[this]{p.essListen=false;p.roomListen=false;p.eqSolo.store(p.eqSolo.load()==selected?-1:selected);repaint();};eqDelete.onClick=[this]{p.eqSolo=-1;HistoryScope h(*this);auto n=juce::String(selected);p.setValue(Processor::gainId(selected),0);p.setValue("EqType"+n,0);p.setValue("EqSlope"+n,1);p.setValue("EqBypass"+n,0);p.setValue("Q"+n,1);eqPanel=false;resized();repaint();};const char* types[]={"Bell","Low Cut","High Cut","Notch","Band Pass","Low Shelf","High Shelf","Tilt Shelf","Flat Tilt"};for(int i=0;i<9;++i)eqType.addItem(types[i],i+1);eqType.onChange=[this]{HistoryScope h(*this);p.setValue("EqType"+juce::String(selected),float(eqType.getSelectedId()-1));};eqBypass.onClick=[this]{HistoryScope h(*this);auto id="EqBypass"+juce::String(selected);p.setValue(id,value(id)>.5f?0.f:1.f);};eqClose.onClick=[this]{p.eqSolo=-1;eqPanel=false;resized();};select(0);const char* t[]={"GATE","EQ","COMP","DE-ESS","SATURATION","LIMITER"};for(int i=0;i<6;++i){tabs[i].setButtonText(t[i]);addAndMakeVisible(tabs[i]);tabs[i].onClick=[this,i]{showModule(i);};powers[i].setButtonText("POWER");powers[i].setClickingTogglesState(true);addAndMakeVisible(powers[i]);powers[i].onClick=[this,i]{HistoryScope history(*this);p.setValue("Enabled"+juce::String(i),powers[i].getToggleState()?1.f:0.f);};}addAndMakeVisible(clean);clean.setEnabled(p.beta.load());clean.onClick=[this]{if(p.beta.load())showModule(7);};for(auto* b:{&changeLicense,&adaptive,&roomOn,&learn,&resetNoise,&listen})addChildComponent(*b);for(auto* b:{&essAdaptive,&essSplit,&essWide,&essListen})addChildComponent(*b);essAdaptive.onClick=[this]{HistoryScope history(*this);p.setValue("EssAdaptive",value("EssAdaptive")>.5f?0:1);};essSplit.onClick=[this]{HistoryScope history(*this);p.setValue("EssWide",0);};essWide.onClick=[this]{HistoryScope history(*this);p.setValue("EssWide",1);};essListen.onClick=[this]{if(value("Enabled3")>.5f){p.roomListen=false;p.essListen.store(!p.essListen.load());}};essListen.setTooltip(juce::String::fromUTF8(u8"Прослушать удаляемые сибилянты"));labels[9].setText("Threshold",juce::dontSendNotification);labels[20].setText("Frequency",juce::dontSendNotification);labels[21].setText("Range",juce::dontSendNotification);changeLicense.onClick=[this]{changing=true;resized();repaint();};adaptive.onClick=[this]{HistoryScope history(*this);p.roomAdaptive.store(!p.roomAdaptive.load());};adaptive.setTooltip(juce::String::fromUTF8(u8"Автоматическое обновление профиля шума"));roomOn.onClick=[this]{HistoryScope history(*this);p.setRoom(!p.roomEnabled.load());};learn.onClick=[this]{if(p.roomEnabled.load()){p.roomListen=false;p.roomLearn.store(!p.roomLearn.load());}};resetNoise.onClick=[this]{p.roomReset=true;};listen.setTooltip(juce::String::fromUTF8(u8"Прослушать удаляемый шум"));listen.onClick=[this]{if(p.roomEnabled.load()&&!p.roomLearn.load()&&p.roomFrames.load()>0){p.essListen=false;p.roomListen.store(!p.roomListen.load());}};const char* ri[]={"RoomReduction","RoomSensitivity","RoomSmooth","RoomMix"};const char* rn[]={"REDUCTION","Sensitivity","Smoothing","Mix"};for(int i=0;i<4;++i){addChildComponent(roomKnobs[i]);addChildComponent(roomLabels[i]);roomLabels[i].setText(rn[i],juce::dontSendNotification);roomLabels[i].setJustificationType(juce::Justification::centred);roomKnobs[i].setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);roomKnobs[i].setTextBoxStyle(juce::Slider::TextBoxBelow,false,90,20);roomLinks[i]=std::make_unique<Attachment>(p.state,ri[i],roomKnobs[i]);roomKnobs[i].onDragStart=[this]{previewDrag(true);};roomKnobs[i].onDragEnd=[this]{previewDrag(false);};if(i==0){roomKnobs[i].setNumDecimalPlacesToDisplay(1);roomKnobs[i].setTextValueSuffix("");roomKnobs[i].textFromValueFunction=[](double v){return juce::String(v,1)+" dB";};roomKnobs[i].valueFromTextFunction=[](const juce::String& s){return s.getDoubleValue();};}}for(int i=0;i<3;++i){roomModes[i].setButtonText(i==0?"SOFT":i==1?"STRONG":"EXTREME");addChildComponent(roomModes[i]);roomModes[i].onClick=[this,i]{HistoryScope history(*this);p.setValue("RoomReduction",i==0?6.f:i==1?12.f:18.f);p.setValue("RoomSensitivity",i==0?1.f:i==1?3.f:6.f);p.setValue("RoomSmooth",i==0?.75f:i==1?.5f:.3f);p.setValue("RoomMix",1.f);};}presets.setVisible(false);const char* cats[]={"Trap","Dark / Underground","Rap","Melodic","Pop / R&B","Utility"};const char* factory[]={"Future","Travis Scott","Lil Uzi Vert","Playboi Carti","Yeat","Ghostemane","BONES","$uicideboy$","Scarlxrd","Night Lovell","Eminem","Kendrick Lamar","Drake","J. Cole","21 Savage","Post Malone","Juice WRLD","Lil Peep","The Weeknd","Don Toliver","Billie Eilish","Ariana Grande","Rihanna","SZA","Frank Ocean","De-Plosive","De-Sibilance","Vocal Clarity","Warm Vocal","Transparent Master"};for(int c=0;c<6;++c){presets.addSectionHeading(cats[c]);for(int v=0;v<5;++v)presets.addItem(factory[c*5+v],101+c*5+v);}presets.setTextWhenNothingSelected("Select preset");presets.onChange=[this]{HistoryScope history(*this);int id=presets.getSelectedId();if(!hideFactory&&id>0){currentUser.clear();applyPreset(id);p.markPreset("F:"+juce::String(id));}};setupLibrary();setupFactoryPreference();addAndMakeVisible(quality);quality.addItem("LOW LATENCY",1);quality.setSelectedId(1);quality.setEnabled(false);addAndMakeVisible(globals);globals.onClick=[this]{showModule(6);};addAndMakeVisible(about);addChildComponent(close);about.onClick=[this]{p.eqSolo=-1;showLibrary(false);aboutOpen=true;aboutPage=0;quoteOffset=0;quoteTime=juce::Time::getMillisecondCounterHiRes();resized();repaint();};close.onClick=[this]{aboutOpen=false;changing=false;resized();repaint();};addChildComponent(licenseEntry);licenseEntry.setInputRestrictions(23,"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 -");licenseEntry.setJustification(juce::Justification::centred);licenseEntry.setColour(juce::TextEditor::backgroundColourId,juce::Colour(0xff171717));licenseEntry.setTextToShowWhenEmpty("XXXX - XXXX - XXXX - XXXX",juce::Colours::grey);licenseEntry.onReturnKey=[this]{activateButton.triggerClick();};addChildComponent(activateButton);addChildComponent(licenseMessage);licenseMessage.setJustificationType(juce::Justification::centred);activateButton.onClick=[this]{if(p.activate(licenseEntry.getText())){theme.refresh(p.hnoea.load());sendLookAndFeelChange();licenseEntry.clear();changing=false;aboutOpen=false;if(!p.beta.load()){p.setRoom(false);if(module==7)module=2;}setSize(1240,400);resized();repaint();}else licenseMessage.setText(p.activationError,juce::dontSendNotification);};setupRussianTooltips();setSize(p.activated.load()?1240:592,p.activated.load()?400:459);displayedIdentity="__initial__";syncPreset();showModule(2);startTimerHz(60);}
 ~Editor()override{browser.setModel(nullptr);p.eqSolo=-1;stopTimer();tips.setLookAndFeel(nullptr);setLookAndFeel(nullptr);}
 void paint(juce::Graphics& g)override{g.fillAll(theme.tint(0xff101010));if(!p.activated.load()){g.fillAll(theme.tint(0xff0b0b0b));g.setColour(theme.tint(0xffbbbbbb));signature(g,{260,8,72,72});wordmark(g,{0,82,592,32});g.setFont(10.f);g.drawText("ADVANCED VOCAL PROCESSOR",0,115,592,18,juce::Justification::centred);g.setColour(theme.tint(0xff333333));g.drawHorizontalLine(143,8,584);g.drawHorizontalLine(351,8,584);g.setColour(juce::Colours::lightgrey);g.setFont(16.f);g.drawText("PRODUCT ACTIVATION",0,155,592,26,juce::Justification::centred);g.setFont(12.f);g.drawText("Enter your personal license key.",0,182,592,22,juce::Justification::centred);g.setFont(10.f);g.drawText("OFFLINE ACTIVATION / LIFETIME ACCESS",0,315,592,20,juce::Justification::centred);g.setFont(juce::Font(13.f,juce::Font::italic));g.drawText(juce::String::fromUTF8(u8"«Если че, похуй, на саундклауд дропну»"),0,363,592,28,juce::Justification::centred);g.setFont(10.f);g.drawText("BETA 1.0 / BUILD BETA 1.0 / BLACK EDITION",0,412,592,20,juce::Justification::centred);g.drawText(juce::String::fromUTF8(u8"Copyright © 2026 РАЗНОГЛАСИЯ"),0,435,592,20,juce::Justification::centred);return;}if(!aboutOpen){signature(g,{8,4,48,48});wordmark(g,{52,5,245,48});g.setFont(12.f);g.drawText("ADVANCED VOCAL PROCESSOR",300,8,450,40,juce::Justification::centredLeft);g.setColour(juce::Colours::grey);g.setFont(10.f);g.drawText(p.hnoea.load()?"BETA 1.0 / BUILD BETA 1.0 / HNOEA EDITION FOR WINDOWS":"BETA 1.0 / BUILD BETA 1.0 / BLACK EDITION",24,384,550,15,juce::Justification::centredLeft);if(p.beta.load())g.drawText(p.hnoea.load()?"HNOEA EDITION FOR WINDOWS":"BETA ROOM CLEAN VERSION",800,382,420,17,juce::Justification::centredRight);}if(aboutOpen){g.setColour(juce::Colours::white);wordmark(g,{24,3,245,48});g.setFont(14.f);g.drawText("BETA 1.0",1104,8,112,36,juce::Justification::centredRight);g.setFont(juce::Font(13.f,juce::Font::italic));auto quote=juce::String::fromUTF8(aboutPage==2?u8"«Контейнер на месте. Лицензия под контролем.»":aboutPage==1?u8"«Спасибо тем, кто услышал баг раньше меня.»":aboutPage==3?u8"«Я только лапой нажал. Оно само сохранилось.»":u8"«и че щас? я не коммерцию делаю бля. туда сюда накинул и готово, че мне ебаться с этим часами? ой бля кароче))»");g.setColour(juce::Colours::lightgrey);{g.saveState();g.reduceClipRegion(295,8,780,36);int qw=g.getCurrentFont().getStringWidth(quote)+80;int x=1075-int(std::fmod(quoteOffset+780.f,float(qw+780)));g.drawText(quote,x,8,qw-80,36,juce::Justification::centredLeft);g.restoreState();}if(!changing)drawAboutPage(g);else g.drawText("CHANGE LICENSE",400,190,440,36,juce::Justification::centred);return;}g.setColour(theme.tint(0xff181818));g.fillRoundedRectangle(12,65,module==1?1216.f:614.f,239,5);if(module!=1)g.fillRoundedRectangle(636,65,592,239,5);g.setColour(juce::Colours::lightgrey);g.drawText(module==7?"ROOM CLEAN / INPUT / OUTPUT / NOISE PROFILE":module==1?"PRECISION EQ":"",24,68,580,22,juce::Justification::centredLeft);g.setColour(theme.tint(0xff080808));g.fillRect(graph);if(showingResponse()){drawResponse(g);}else if(module==7){roomGraph(g);}else if(module==2&&dynamics){auto gold=theme.tint(0xffc5a36d);juce::Path line;for(int i=0;i<150;++i){float x=graph.getX()+graph.getWidth()*i/149.f,y=graph.getY()+graph.getHeight()*juce::jlimit(0.f,1.f,grHistory[(grIndex+i)%150]/30.f);if(i==0)line.startNewSubPath(x,y);else line.lineTo(x,y);}g.setColour(gold);g.strokePath(line,juce::PathStrokeType(1.7f));g.drawText("GAIN REDUCTION / 5 SEC / 0-30 dB",24,289,590,12,juce::Justification::centred);}else{for(float f:{20.f,50.f,100.f,200.f,500.f,1000.f,2000.f,5000.f,10000.f,20000.f}){g.setColour(theme.tint(0xff303030));g.drawVerticalLine(int(fx(f)),graph.getY(),graph.getBottom());g.setColour(juce::Colours::grey);g.setFont(10.f);g.drawText(juce::String(int(f)),int(fx(f))-18,int(graph.getBottom())+1,36,12,juce::Justification::centred);}for(int d=-30;d<=30;d+=10){g.setColour(theme.tint(d==0?0xff555555:0xff303030));g.drawHorizontalLine(int(gy(float(d))),graph.getX(),graph.getRight());}float sr=float(p.getSampleRate());if(sr<=0)sr=48000.f;g.saveState();g.reduceClipRegion(graph.toNearestInt());for(int ch=0;ch<2;++ch){if(spectrumView!=2&&spectrumView!=ch)continue;juce::Path path;for(int i=0;i<590;++i){float f=20*std::pow(1000.f,i/589.f);float bin=juce::jlimit(0.f,1023.f,f*2048/sr);float y=graph.getBottom()-graph.getHeight()*juce::jlimit(0.f,1.f,(SpectrumRenderer::interpolate(spectrum[ch],bin)+90)/90);if(i==0)path.startNewSubPath(graph.getX(),y);else path.lineTo(graph.getX()+i*graph.getWidth()/589.f,y);}const auto trace=juce::Colour(ch?0xffc5a36d:0xffbcbcbc);juce::Path area=path;area.lineTo(graph.getRight(),graph.getBottom());area.lineTo(graph.getX(),graph.getBottom());area.closeSubPath();g.setGradientFill(juce::ColourGradient(trace.withAlpha(ch?.60f:.26f),0,graph.getY(),trace.withAlpha(.025f),0,graph.getBottom(),false));g.fillPath(area);g.setColour(trace);g.strokePath(path,juce::PathStrokeType(ch?1.5f:1.1f));}if(module==1){std::array<triada::EqCascade,24> filters;for(int i=0;i<24;++i)filters[i].set(value("Freq"+juce::String(i)),value(Processor::gainId(i)),sr,value("Q"+juce::String(i)),int(value("EqType"+juce::String(i))),value("EqBypass"+juce::String(i))>.5f,int(value("EqSlope"+juce::String(i))));juce::Path curve;for(int i=0;i<590;++i){double w=6.283185307*20*std::pow(1000.,i/589.)/sr,d=0;for(auto& cascade:filters)for(int section=0;section<cascade.count;++section){auto& b=cascade.sections[section];double c=std::cos(w),s=std::sin(w),c2=std::cos(2*w),s2=std::sin(2*w);d+=10*std::log10(std::max(1e-20,(std::pow(b.b0+b.b1*c+b.b2*c2,2)+std::pow(b.b1*s+b.b2*s2,2))/std::max(1e-20,std::pow(1+b.a1*c+b.a2*c2,2)+std::pow(b.a1*s+b.a2*s2,2))));}if(i==0)curve.startNewSubPath(graph.getX(),gy(float(d)));else curve.lineTo(graph.getX()+i*graph.getWidth()/590.f,gy(float(d)));}g.setColour(theme.special?juce::Colour(0xff29e5cd):juce::Colours::white);g.strokePath(curve,juce::PathStrokeType(1.7f));if(module==1){g.setFont(9.f);for(int db=-24;db<=24;db+=12){g.setColour(juce::Colours::grey);g.drawText(juce::String(db)+" dB",int(graph.getRight())-45,int(gy(float(db)))-7,42,14,juce::Justification::centredRight);}}for(int i=0;i<24;++i){float d=value(Processor::gainId(i));if(module!=1||(i!=selected&&std::abs(d)<.001f&&value("EqType"+juce::String(i))<.5f))continue;float x=nodeX(value("Freq"+juce::String(i))),y=gy(nodeGain(i));g.setColour(theme.tint(0xff242424));g.fillEllipse(x-7,y-7,14,14);if(i==selected){g.setColour(juce::Colours::white.withAlpha(.12f));g.fillEllipse(x-12,y-12,24,24);}g.setColour(p.eqSolo.load()==i?juce::Colour(0xffc5a36d):juce::Colours::white.withAlpha(p.eqSolo.load()>=0?.3f:1.f));g.drawEllipse(x-7,y-7,14,14,1);g.setFont(9.f);g.drawText(juce::String(i+1),int(x)-7,int(y)-7,14,14,juce::Justification::centred);}}if(module==2){float y=gy(-std::max(0.f,p.reduction.load()));juce::Path line,dashed;line.startNewSubPath(graph.getX(),y);line.lineTo(graph.getRight(),y);const float dash[]={5.f,3.f};juce::PathStrokeType(1.5f).createDashedStroke(dashed,line,dash,2);g.setColour(theme.tint(0xffc5a36d));g.fillPath(dashed);}if(module==3){const float f=value("EssFreq"),cx=fx(f),gr=value("Enabled3")>.5f?std::max(0.f,p.essReduction.load()):0.f;const auto gold=theme.tint(0xffc5a36d);float left=fx(std::max(20.f,f/std::pow(2.f,0.54f/value("EssQ")))),right=fx(std::min(20000.f,f*std::pow(2.f,0.54f/value("EssQ"))));g.setColour(gold.withAlpha(.10f));g.fillRect(left,graph.getY(),right-left,graph.getHeight());g.setColour(gold);for(float edge:{left,right}){g.drawVerticalLine(int(edge),graph.getY(),graph.getBottom());g.fillRoundedRectangle(edge-4,graph.getCentreY()-12,8,24,2);}g.setColour(gold.withAlpha(.65f));g.drawVerticalLine(int(cx),graph.getY()+22,graph.getBottom());juce::Path ds;for(int i=0;i<=590;++i){float hz=20.f*std::pow(1000.f,i/590.f),dist=std::log2(hz/f);float depth=value("EssWide")>.5f?gr:gr*std::exp(-dist*dist*3.f*value("EssQ")*value("EssQ")/.64f);float x=graph.getX()+i*graph.getWidth()/590.f,y=gy(-depth);if(i==0)ds.startNewSubPath(x,y);else ds.lineTo(x,y);}juce::Path dashed;const float dash[]={5.f,3.f};juce::PathStrokeType(1.5f).createDashedStroke(dashed,ds,dash,2);g.setColour(gold);g.fillPath(dashed);int tx=juce::jlimit(int(graph.getX()),int(graph.getRight())-88,int(cx)-44);g.setColour(theme.tint(0xff30291f));g.fillRoundedRectangle(float(tx),graph.getY()+3,88,18,3);g.setColour(gold);g.setFont(10.f);g.drawText("DS "+juce::String(f/1000.f,1)+" kHz",tx,int(graph.getY())+3,88,18,juce::Justification::centred);}if(module==5){
  const float ceiling=value("Ceiling");
  const float y=graph.getY()-ceiling*graph.getHeight()/90.f;
  g.setColour(juce::Colour(0xffc5a36d));
  g.drawHorizontalLine(int(y),graph.getX(),graph.getRight());
  g.setFont(11.f);g.drawText("CEILING  "+juce::String(ceiling,1)+" dB",425,int(y)+2,180,16,juce::Justification::centredRight);
 }
 g.restoreState();}
 if(dragPreview&&!showingResponse()&&module>=2&&module<=6){
   juce::Graphics::ScopedSaveState state(g);
   const int x=module==3&&fx(value("EssFreq"))<319.f?309:34;
   g.reduceClipRegion(x,177,295,101);
   g.addTransform(juce::AffineTransform::scale(.5f).translated(float(x-12),130.f));
   drawResponse(g,true);
   g.setColour(juce::Colour(0xffc5a36d));g.setFont(19.f);
   g.drawText("TEST",32,99,65,21,juce::Justification::centredLeft);
 }
 if(module==1&&eqPanel){g.setColour(juce::Colour(0xff191919));g.fillRoundedRectangle(24,264,1190,40,4);g.setColour(juce::Colours::grey);g.drawRoundedRectangle(24,264,1190,40,4,1);g.drawText("BAND "+juce::String(selected+1),32,270,100,26,juce::Justification::centredLeft);}g.setColour(juce::Colours::lightgrey);g.setFont(12.f);if(module!=1)g.drawText(module==7?juce::String("ROOM CLEAN / ADAPTIVE"):module==6?juce::String("GLOBAL"):module==3?juce::String("DE-ESSER / 2.0"):tabs[module].getButtonText(),650,68,250,22,juce::Justification::centredLeft);if(module==7){g.setColour(p.roomAdaptive.load()&&p.roomEnabled.load()&&!p.roomLearn.load()?theme.tint(0xffa5c4af):juce::Colours::grey);g.fillEllipse(650,101,7,7);g.setColour(juce::Colours::lightgrey);g.drawText("A D A P T I V E   S P E C T R A L   E N G I N E",650,278,560,20,juce::Justification::centred); }if(module==3){g.setColour(juce::Colours::lightgrey);g.drawText("A D A P T I V E   S I B I L A N C E   E N G I N E",650,282,560,18,juce::Justification::centred);}if(module!=1&&module!=4)g.drawText("GR "+juce::String([](float v){return std::abs(v)<.05f?0.f:v;}(module==7?p.roomGR.load():module==0?p.gateReduction.load():module==3?p.essReduction.load():module==5?p.limReduction.load():module==2?p.reduction.load():0.f),1)+" dB",1050,68,160,22,juce::Justification::centredRight);for(int i=0;i<2;++i){int x=24+i*300;g.setColour(juce::Colours::lightgrey);g.drawText(i?"OUT":"IN",x,360,35,25,juce::Justification::centredLeft);float v=juce::jlimit(0.f,1.f,(juce::Decibels::gainToDecibels(peaks[i],-60.f)+60)/60);for(int j=0;j<32;++j){g.setColour(j<32*v?theme.tint(0xffbbbbbb):theme.tint(0xff303030));g.fillRect(x+38+j*7,367,5,12);}}g.drawText(juce::String(p.getLatencySamples())+" samples DSP",650,360,150,25,juce::Justification::centredLeft);}
 void resized()override{graph=module==1?juce::Rectangle<float>(24,94,1190,eqPanel?154.f:194.f):juce::Rectangle<float>(24,94,590,194);const bool showPages=aboutOpen&&!changing&&p.activated.load();
 for(int i=0;i<4;++i){
   aboutTabs[i].setBounds(24+i*300,55,292,34);aboutTabs[i].setVisible(showPages);
   aboutTabs[i].setToggleState(i==aboutPage,juce::dontSendNotification);
 }
 catHover.setBounds(920,99,296,235);catHover.setVisible(aboutOpen&&!changing&&p.activated.load());hideFactoryButton.setBounds(32,216,540,36);hideFactoryButton.setVisible(showPages&&aboutPage==3);for(int i=0;i<3;++i){creditLinks[i].setBounds(32+i*182,167,176,40);creditLinks[i].setVisible(showPages&&aboutPage==1);}creditLinks[3].setBounds(32,235,540,38);creditLinks[3].setVisible(showPages&&aboutPage==1);about.setBounds(1120,12,100,30);about.setVisible(!aboutOpen);close.setBounds(changing?539:1104,362,changing?162:112,28);changeLicense.setBounds(32,233,260,36);undoButton.setBounds(786,12,36,30);redoButton.setBounds(828,12,36,30);undoButton.setVisible(!aboutOpen&&p.activated.load());redoButton.setVisible(!aboutOpen&&p.activated.load());changeLicense.setVisible(showPages&&aboutPage==2);close.setVisible(aboutOpen);globals.setBounds(880,12,100,30);globals.setVisible(!aboutOpen);libraryButton.setBounds(1000,12,100,30);libraryButton.setVisible(!aboutOpen&&p.activated.load());presets.setVisible(false);quality.setBounds(1080,355,140,26);quality.setVisible(!aboutOpen);clean.setBounds(12,315,168,32);clean.setVisible(!aboutOpen);for(int i=0;i<6;++i){powers[i].setBounds(186+(i-1)*208,315,38,32);powers[i].setVisible(!aboutOpen&&i!=0);tabs[i].setBounds(226+(i-1)*208,315,162,32);tabs[i].setVisible(!aboutOpen&&i!=0);}band.setBounds(650,94,150,26);band.setVisible(false);for(int i=0;i<27;++i){knobs[i].setVisible(false);labels[i].setVisible(false);help[i].setVisible(false);}bool locked=!p.activated.load();bool transientVisible=!locked&&!aboutOpen&&module==2;bool tv=transientVisible&&transientOpen;transientPage.setBounds(650,94,180,26);transientPage.setVisible(transientVisible);transientPage.setToggleState(tv,juce::dontSendNotification);transientPower.setBounds(935,68,105,22);transientPower.setVisible(tv);for(int i=0;i<3;++i){transientLabels[i].setBounds(650+i*186,125,186,22);transientKnobs[i].setBounds(650+i*186,148,186,140);transientLabels[i].setVisible(tv);transientKnobs[i].setVisible(tv);}legacyLimiter.setBounds(650,94,277,26);legacyLimiter.setVisible(!locked&&!aboutOpen&&module==5);truePeakButton.setBounds(933,94,277,26);truePeakButton.setVisible(!locked&&!aboutOpen&&module==5);bool satVisible=!locked&&!aboutOpen&&module==4;for(int i=0;i<7;++i){satModes[i].setBounds(650+i*81,94,74,26);satModes[i].setVisible(satVisible);}satBalanceLabel.setBounds(650,125,170,24);satBalanceKnob.setBounds(820,125,390,24);satBalanceLabel.setVisible(satVisible);satBalanceKnob.setVisible(satVisible);bool cv=!locked&&!aboutOpen&&module==2&&!tv;bool dv=cv&&value("DissonanceMode")>.5f;bool ov=cv&&!dv&&value("OptoMode")>.5f;bool fv=cv&&!dv&&!ov&&value("FetMode")>.5f;compDissonance.setBounds(1120,94,90,26);compDissonance.setVisible(transientVisible);dissonanceInfo.setBounds(650,150,560,110);dissonanceInfo.setVisible(dv);compOpto.setBounds(1025,94,90,26);compOpto.setVisible(transientVisible);spectrumButton.setBounds(24,68,110,22);dynamicsButton.setBounds(140,68,110,22);const bool views=!locked&&!aboutOpen&&module>=2&&module<=6;
 responseButton.setBounds(256,68,110,22);
 responseButton.setVisible(views);spectrumButton.setVisible(views);dynamicsButton.setVisible(transientVisible);
 responseButton.setToggleState(showingResponse(),juce::dontSendNotification);
 spectrumButton.setToggleState(!showingResponse()&&!(module==2&&dynamics),juce::dontSendNotification);
 dynamicsButton.setToggleState(module==2&&dynamics,juce::dontSendNotification);bool sv=!showingResponse()&&!locked&&!aboutOpen&&module!=7&&!(module==2&&dynamics);int sx=module==1?1038:438;preView.setBounds(sx,68,54,22);postView.setBounds(sx+56,68,58,22);bothView.setBounds(sx+116,68,60,22);preView.setVisible(sv);postView.setVisible(sv);bothView.setVisible(sv);for(int i=0;i<3;++i){optoLabels[i].setBounds(650+i*186,125,186,22);optoKnobs[i].setBounds(650+i*186,148,186,120);optoLabels[i].setVisible(ov);optoKnobs[i].setVisible(ov);}optoCompress.setBounds(650,273,270,27);optoLimit.setBounds(930,273,280,27);optoCompress.setVisible(ov);optoLimit.setVisible(ov);compClean.setBounds(835,94,90,26);compFet.setBounds(930,94,90,26);compClean.setVisible(transientVisible);compFet.setVisible(transientVisible);for(int i=0;i<5;++i){fetRatios[i].setBounds(650+i*112,273,108,27);fetRatios[i].setVisible(fv);fetLabels[i].setBounds(650+i*112,125,112,22);fetLabels[i].setVisible(fv);fetKnobs[i].setBounds(650+i*112,148,112,120);fetKnobs[i].setVisible(fv);}clean.setEnabled(p.beta.load());clean.setButtonText(p.beta.load()?"ROOM CLEAN":"ROOM CLEAN / LOCKED");bool ev=!locked&&!aboutOpen&&module==3;essAdaptive.setBounds(650,94,182,26);essListen.setBounds(1182,94,28,26);essSplit.setBounds(837,94,167,26);essWide.setBounds(1009,94,168,26);for(auto* b:{&essAdaptive,&essSplit,&essWide,&essListen})b->setVisible(ev);bool rv=!locked&&!aboutOpen&&module==7&&p.beta.load();for(int i=0;i<3;++i){roomModes[i].setBounds(1090,145+i*39,120,28);roomModes[i].setVisible(rv);}for(int i=0;i<4;++i){roomLabels[i].setBounds(847+i*140,125,170,22);roomKnobs[i].setBounds(847+i*140,149,170,112);roomLabels[i].setVisible(rv&&i==0);roomKnobs[i].setVisible(rv&&i==0);}roomOn.setBounds(650,145,137,28);learn.setBounds(650,190,137,28);listen.setBounds(1182,96,28,28);adaptive.setBounds(663,94,235,22);adaptive.setVisible(rv);roomOn.setVisible(rv);learn.setVisible(rv);listen.setVisible(rv);resetNoise.setBounds(650,235,38,28);resetNoise.setVisible(rv);licenseEntry.setBounds(8,211,576,42);activateButton.setBounds(8,262,576,42);licenseMessage.setBounds(8,302,576,16);if(changing){licenseEntry.setBounds(400,254,440,28);activateButton.setBounds(400,286,440,28);licenseMessage.setBounds(400,318,440,20);}licenseEntry.setVisible(locked||changing);activateButton.setVisible(locked||changing);licenseMessage.setVisible(locked||changing);if(locked){for(auto* c:{static_cast<juce::Component*>(&globals),static_cast<juce::Component*>(&about),static_cast<juce::Component*>(&close),static_cast<juce::Component*>(&presets),static_cast<juce::Component*>(&quality),static_cast<juce::Component*>(&clean),static_cast<juce::Component*>(&band)})c->setVisible(false);for(auto& t:tabs)t.setVisible(false);for(auto& t:powers)t.setVisible(false);return;}bool ep=!locked&&!aboutOpen&&module==1&&eqPanel;eqType.setBounds(132,271,150,26);eqSlope.setBounds(790,271,125,26);eqSlope.setVisible(ep);eqSoloButton.setBounds(925,271,72,26);eqSoloButton.setVisible(ep);eqBypass.setBounds(1004,271,72,26);eqDelete.setBounds(1083,271,72,26);eqClose.setBounds(1165,271,40,26);eqDelete.setVisible(ep);eqType.setVisible(ep);eqBypass.setVisible(ep);eqClose.setVisible(ep);if(aboutOpen||module==7||fv||ov||dv||tv)return;std::vector<int> active;switch(module){case 0:active={3,15,16,17};break;case 1:if(eqPanel){for(int j=0;j<3;++j){int i=12+j;knobs[i].setSliderStyle(juce::Slider::LinearBar);knobs[i].setTextBoxStyle(juce::Slider::TextBoxLeft,false,105,24);knobs[i].setBounds(330+j*165,271,110,26);labels[i].setText(j==0?"FREQ":j==1?"GAIN":"Q",juce::dontSendNotification);labels[i].setBounds(282+j*165,271,48,26);knobs[i].setVisible(true);labels[i].setVisible(true);}}return;case 2:active={4,5,6,7,8,18,19};break;case 3:active={20,9,21};break;case 4:active={10,24,25};break;case 5:active={11,26};break;case 6:active={0,1,2};break;default:return;}int w=560/int(active.size());for(int j=0;j<int(active.size());++j){int i=active[j],x=650+j*w;const int labelY=satVisible?151:125;labels[i].setBounds(x,labelY,w-14,22);help[i].setFont(juce::Font(11.f));help[i].setBorderSize(juce::BorderSize<int>(0));help[i].setBounds(x+w-17,labelY,17,22);help[i].setVisible(true);knobs[i].setBounds(x,labelY+23,w,satVisible?114:module==3?124:140);labels[i].setVisible(true);knobs[i].setVisible(true);knobs[i].setTextBoxStyle(juce::Slider::TextBoxBelow,false,std::min(90,w-4),20);knobs[i].updateText();}}
};
