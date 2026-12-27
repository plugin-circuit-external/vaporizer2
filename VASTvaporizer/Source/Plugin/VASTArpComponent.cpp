/*
  ==============================================================================

  This is an automatically generated GUI class created by the Projucer!

  Be careful when adding custom code to these files, as only the code within
  the "//[xyz]" and "//[/xyz]" sections will be retained when the file is loaded
  and re-saved.

  Created with Projucer version: 7.0.9

  ------------------------------------------------------------------------------

  The Projucer is part of the JUCE library.
  Copyright (c) 2020 - Raw Material Software Limited.

  ==============================================================================
*/

//[Headers] You can add your own extra header files here...
#include "VASTUtils/VASTIcons.h"
#include "../Engine/VASTEngineHeader.h"
#include "VASTAudioProcessor.h"
#include "VASTAudioProcessorEditor.h"
#include "VASTControls/VASTComboBrev.h"
#include "VASTControls/VASTComboBox.h"
#include "VASTControls/VASTImageButton.h"
#include "VASTMSEGEditor/VASTMSEGEditor.h"
#include "VASTMSEGEditor/VASTMSEGEditorPane.h"
#include "VASTMSEGEditor/VASTARPEditorPane.h"
#include "VASTMSEGEditor/VASTStepSeqEditor.h"
#include "VASTMSEGEditor/VASTStepSeqEditorPane.h"
#include "VASTMSEGEditor/VASTLFOEditor.h"
#include "VASTMSEGEditor/VASTLFOEditorPane.h"
//[/Headers]

#include "VASTArpComponent.h"


//[MiscUserDefs] You can add your own user definitions and misc code here...
//[/MiscUserDefs]

//==============================================================================
VASTArpComponent::VASTArpComponent (AudioProcessorEditor *editor, AudioProcessor* processor)
    : myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor)
{
    //[Constructor_pre] You can add your own custom stuff here..
    //[/Constructor_pre]

    c_stepseqTab.reset (new VASTTabbedSTEPSEQComponent (myProcessor,
                                                        myEditor, juce::TabbedButtonBar::TabsAtTop));
    addAndMakeVisible (c_stepseqTab.get());
    c_stepseqTab->setName ("c_stepseqTab");

    c_arpTab.reset (new juce::TabbedComponent (juce::TabbedButtonBar::TabsAtTop));
    addAndMakeVisible (c_arpTab.get());
    c_arpTab->setTabBarDepth (30);
    c_arpTab->addTab (TRANS ("ARP"), juce::Colour (0xff002a32), new VASTARPEditorPane (myEditor, myProcessor, &myProcessor->m_pVASTXperience.m_Set.m_ARPData_changed, &myProcessor->m_pVASTXperience.m_Set.m_ARPData), true);
    c_arpTab->setCurrentTabIndex (0);

    c_iconMaximizeEditor.reset (new VASTDrawableButton ("c_iconMaximize", arrow_right_corner_svg, arrow_right_corner_svgSize, "Maximize area"));
    addAndMakeVisible (c_iconMaximizeEditor.get());
    c_iconMaximizeEditor->setName ("c_iconMaximizeEditor");


    //[UserPreSize]
	c_stepseqTab->setTabBarDepth(30);
	c_stepseqTab->addTab(TRANS("STEPSEQ1"), juce::Colour(0x90bc6445), new VASTStepSeqEditorPane(myEditor, myProcessor, &myProcessor->m_pVASTXperience.m_Set.m_StepSeqData_changed[0], &myProcessor->m_pVASTXperience.m_Set.m_StepSeqData[0], "STEPSEQ1", 0), true);
	c_stepseqTab->addTab(TRANS("STEPSEQ2"), juce::Colour(0x80bc6445), new VASTStepSeqEditorPane(myEditor, myProcessor, &myProcessor->m_pVASTXperience.m_Set.m_StepSeqData_changed[1], &myProcessor->m_pVASTXperience.m_Set.m_StepSeqData[1], "STEPSEQ2", 1), true);
	c_stepseqTab->addTab(TRANS("STEPSEQ3"), juce::Colour(0x70bc6445), new VASTStepSeqEditorPane(myEditor, myProcessor, &myProcessor->m_pVASTXperience.m_Set.m_StepSeqData_changed[2], &myProcessor->m_pVASTXperience.m_Set.m_StepSeqData[2], "STEPSEQ3", 2), true);
	c_stepseqTab->setCurrentTabIndex(0);

	//manage parameter bindings -> set ComponentID = Name and processor
	Array<Component*> children = this->getChildren();
	for (auto child : children) {
		if (child->getName().startsWith("m_")) {
			auto* aSlider = dynamic_cast<VASTParameterSlider*> (child);
			if (aSlider != nullptr) {
				aSlider->setAudioProcessor(*myProcessor);
				aSlider->bindParameter(myEditor, aSlider->getName(), VASTGUIRuntimeModel::GUIComponents::ARPComponent, 0);
			}
			auto* aCombobox = dynamic_cast<VASTParameterComboBox*> (child);
			if (aCombobox != nullptr) {
				aCombobox->setAudioProcessor(*myProcessor);
				aCombobox->bindParameter(myEditor, aCombobox->getName(), VASTGUIRuntimeModel::GUIComponents::ARPComponent, 0);
			}
			auto* aButton = dynamic_cast<VASTParameterButton*> (child);
			if (aButton != nullptr) {
				aButton->setAudioProcessor(*myProcessor);
				aButton->bindParameter(myEditor, aButton->getName(), VASTGUIRuntimeModel::GUIComponents::ARPComponent, 0);
			}
		}
	}
	c_iconMaximizeEditor->addListener(this);

	c_stepseqTab->getTabbedButtonBar().setColour(TabbedButtonBar::tabTextColourId, juce::Colour::fromFloatRGBA(0.f, 0.f, 0.f, 1.f));
	c_stepseqTab->getTabbedButtonBar().setColour(TabbedButtonBar::frontTextColourId, juce::Colour::fromFloatRGBA(1.f, 1.f, 1.f, 1.f));
	c_stepseqTab->setOutline(0);
	c_arpTab->getTabbedButtonBar().setColour(TabbedButtonBar::tabTextColourId, juce::Colour::fromFloatRGBA(0.f, 0.f, 0.f, 1.f));
	c_arpTab->getTabbedButtonBar().setColour(TabbedButtonBar::frontTextColourId, juce::Colour::fromFloatRGBA(1.f, 1.f, 1.f, 1.f));
	c_arpTab->setOutline(0);
	lastMouseWheelEvent = juce::Time::getCurrentTime();
	setOpaque(true);

    return; //dont call setSize
    //[/UserPreSize]

    setSize (800, 575);


    //[Constructor] You can add your own custom stuff here..
    //[/Constructor]
}

VASTArpComponent::~VASTArpComponent()
{
    //[Destructor_pre]. You can add your own custom destruction code here..
    VDBG("Destructing VASTArpComponent");
	this->setLookAndFeel(nullptr);
    //[/Destructor_pre]

    c_stepseqTab = nullptr;
    c_arpTab = nullptr;
    c_iconMaximizeEditor = nullptr;


    //[Destructor]. You can add your own custom destruction code here..
    //[/Destructor]
}

//==============================================================================
void VASTArpComponent::paint (juce::Graphics& g)
{
    //[UserPrePaint] Add your own custom painting code here..
    //[/UserPrePaint]

    g.fillAll (juce::Colour (0xff323e44));

    {
        int x = 0, y = 0, width = getWidth() - 0, height = getHeight() - 0;
        juce::Colour fillColour1 = juce::Colour (0xbd1d0727), fillColour2 = juce::Colour (0x4301151d);
        //[UserPaintCustomArguments] Customize the painting arguments here..
        fillColour1 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colArpComponentBackgroundGradientFrom);
        fillColour2 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colArpComponentBackgroundGradientTo);
        //[/UserPaintCustomArguments]
        g.setGradientFill (juce::ColourGradient (fillColour1,
                                             static_cast<float> (proportionOfWidth (0.1000f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (0.3448f)) - 0.0f + y,
                                             fillColour2,
                                             static_cast<float> (proportionOfWidth (0.4667f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (0.8615f)) - 0.0f + y,
                                             false));
        g.fillRect (x, y, width, height);
    }

    //[UserPaint] Add your own custom painting code here..
    //[/UserPaint]
}

void VASTArpComponent::resized()
{
    //[UserPreResize] Add your own custom resize code here..
    //[/UserPreResize]

    c_stepseqTab->setBounds (proportionOfWidth (0.0000f), proportionOfHeight (0.0000f), proportionOfWidth (1.0000f), proportionOfHeight (0.4991f));
    c_arpTab->setBounds (proportionOfWidth (0.0000f), proportionOfHeight (0.5009f), proportionOfWidth (1.0000f), proportionOfHeight (0.4991f));
    c_iconMaximizeEditor->setBounds (getWidth() - 1 - proportionOfWidth (0.0150f), 1, proportionOfWidth (0.0150f), proportionOfHeight (0.0209f));
    //[UserResized] Add your own custom resize handling here..
	c_stepseqTab->setTabBarDepth(c_stepseqTab->getHeight() * 0.08f);
	c_arpTab->setTabBarDepth(c_arpTab->getHeight() * 0.08f);
    //[/UserResized]
}



//[MiscUserCode] You can add your own definitions of your custom methods or any other code here...

void VASTArpComponent::initAll() {
	VASTARPEditorPane* tab1 = dynamic_cast<VASTARPEditorPane*>(c_arpTab->getTabContentComponent(0));
	if (tab1!=nullptr)
        tab1->initAll();
}

void VASTArpComponent::updateAll() {
	VASTStepSeqEditorPane* tab1 = dynamic_cast<VASTStepSeqEditorPane*>(c_stepseqTab->getTabContentComponent(0));
	if (tab1 != nullptr)
        tab1->updateAll();
	VASTStepSeqEditorPane* tab2 = dynamic_cast<VASTStepSeqEditorPane*>(c_stepseqTab->getTabContentComponent(1));
	if (tab2 != nullptr)
        tab2->updateAll();
	VASTStepSeqEditorPane* tab3 = dynamic_cast<VASTStepSeqEditorPane*>(c_stepseqTab->getTabContentComponent(2));
	if (tab3 != nullptr)
        tab3->updateAll();
}

void VASTArpComponent::lookAndFeelChanged() {

	c_stepseqTab->getTabbedButtonBar().setTabBackgroundColour(0, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colArpComponentTabBarSTEPSEQ1));
	c_stepseqTab->getTabbedButtonBar().setTabBackgroundColour(1, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colArpComponentTabBarSTEPSEQ2));
	c_stepseqTab->getTabbedButtonBar().setTabBackgroundColour(2, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colArpComponentTabBarSTEPSEQ3));

	c_stepseqTab->getTabbedButtonBar().setColour(TabbedButtonBar::tabTextColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colVaporizerComponentTabBarText));
	c_stepseqTab->getTabbedButtonBar().setColour(TabbedButtonBar::frontTextColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colVaporizerComponentTabBarTextSelected));

	c_arpTab->getTabbedButtonBar().setTabBackgroundColour(0, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colArpComponentTabBarARP1));

	c_arpTab->getTabbedButtonBar().setColour(TabbedButtonBar::tabTextColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colVaporizerComponentTabBarText));
	c_arpTab->getTabbedButtonBar().setColour(TabbedButtonBar::frontTextColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colVaporizerComponentTabBarTextSelected));

}

void VASTArpComponent::startAutoUpdate() {
	if (isShowing()) grabKeyboardFocus();
	c_stepseqTab->currentTabChanged(c_stepseqTab->getCurrentTabIndex(), "");

	VASTARPEditorPane* tabarp = dynamic_cast<VASTARPEditorPane*>(c_arpTab->getTabContentComponent(0));
	if (tabarp != nullptr)
        tabarp->startAutoUpdate();
}
void VASTArpComponent::stopAutoUpdate() {
	VASTStepSeqEditorPane* tab1 = dynamic_cast<VASTStepSeqEditorPane*>(c_stepseqTab->getTabContentComponent(0));
	if (tab1 != nullptr)
        tab1->stopAutoUpdate();
	VASTStepSeqEditorPane* tab2 = dynamic_cast<VASTStepSeqEditorPane*>(c_stepseqTab->getTabContentComponent(1));
	if (tab2 != nullptr)
        tab2->stopAutoUpdate();
	VASTStepSeqEditorPane* tab3 = dynamic_cast<VASTStepSeqEditorPane*>(c_stepseqTab->getTabContentComponent(2));
	if (tab3 != nullptr)
        tab3->stopAutoUpdate();
	VASTARPEditorPane* tabarp = dynamic_cast<VASTARPEditorPane*>(c_arpTab->getTabContentComponent(0));
	if (tabarp != nullptr)
        tabarp->stopAutoUpdate();
}

void VASTArpComponent::buttonClicked(Button* buttonThatWasClicked)
{
	if (buttonThatWasClicked == c_iconMaximizeEditor.get()) {
		if (!myEditor->vaporizerComponent->isTabConcertinaMaximized()) {
			myEditor->vaporizerComponent->maximizeTabConcertina();
		}
		else {
			myEditor->vaporizerComponent->defaultConcertina();
		}
		return;
	}
}

void VASTArpComponent::mouseWheelMove(const MouseEvent &event, const MouseWheelDetails &wheel) {
	if (dynamic_cast<TabBarButton*>(event.originalComponent) == 0)
		return;
	if (abs(lastMouseWheelEvent.getMilliseconds() - event.eventTime.getMilliseconds()) < 50)
		return;
	lastMouseWheelEvent = event.eventTime;
	if ((c_stepseqTab->getTabbedButtonBar().getScreenBounds().contains(event.getScreenPosition()))) {
		int curidx = c_stepseqTab->getTabbedButtonBar().getCurrentTabIndex();
		int numidx = c_stepseqTab->getTabbedButtonBar().getNumTabs();
		if (wheel.deltaY > 0.f)
			curidx = (curidx + 1) % numidx;
		else if (wheel.deltaY < 0.f)
			curidx = ((curidx - 1) + numidx) % numidx;
		c_stepseqTab->getTabbedButtonBar().setCurrentTabIndex(curidx);
	}
	/*
	else if ((c_arpTab->getTabbedButtonBar().getScreenBounds().contains(event.getScreenPosition()))) {
		int curidx = c_arpTab->getTabbedButtonBar().getCurrentTabIndex();
		int numidx = c_arpTab->getTabbedButtonBar().getNumTabs();
		if (wheel.deltaY > 0.f)
			curidx = (curidx + 1) % numidx;
		else if (wheel.deltaY < 0.f)
			curidx = ((curidx - 1) + numidx) % numidx;
		c_arpTab->getTabbedButtonBar().setCurrentTabIndex(curidx);
	}
	*/
}
//[/MiscUserCode]


//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="VASTArpComponent" componentName=""
                 parentClasses="public Component, public Button::Listener" constructorParams="AudioProcessorEditor *editor, AudioProcessor* processor"
                 variableInitialisers="myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor)"
                 snapPixels="8" snapActive="1" snapShown="1" overlayOpacity="0.330"
                 fixedSize="1" initialWidth="800" initialHeight="575">
  <BACKGROUND backgroundColour="ff323e44">
    <RECT pos="0 0 0M 0M" fill="linear: 10% 34.483%, 46.667% 86.154%, 0=bd1d0727, 1=4301151d"
          hasStroke="0"/>
  </BACKGROUND>
  <GENERICCOMPONENT name="c_stepseqTab" id="9f443531cfa42ce5" memberName="c_stepseqTab"
                    virtualName="VASTTabbedSTEPSEQComponent" explicitFocusOrder="0"
                    pos="0% 0% 100% 49.913%" class="VASTTabbedSTEPSEQComponent" params="myProcessor,&#10;myEditor, juce::TabbedButtonBar::TabsAtTop"/>
  <TABBEDCOMPONENT name="c_arpTab" id="b6cb6483520d3fbf" memberName="c_arpTab" virtualName=""
                   explicitFocusOrder="0" pos="0% 50.087% 100% 49.913%" orientation="top"
                   tabBarDepth="30" initialTab="0">
    <TAB name="ARP" colour="ff002a32" useJucerComp="0" contentClassName="VASTARPEditorPane"
         constructorParams="myEditor, myProcessor, &amp;myProcessor-&gt;m_pVASTXperience.m_Set.m_ARPData_changed, &amp;myProcessor-&gt;m_pVASTXperience.m_Set.m_ARPData"
         jucerComponentFile=""/>
  </TABBEDCOMPONENT>
  <GENERICCOMPONENT name="c_iconMaximizeEditor" id="ded548631676712b" memberName="c_iconMaximizeEditor"
                    virtualName="" explicitFocusOrder="0" pos="1Rr 1 1.5% 2.087%"
                    class="VASTDrawableButton" params="&quot;c_iconMaximize&quot;, arrow_right_corner_svg, arrow_right_corner_svgSize, &quot;Maximize area&quot;"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif

//==============================================================================
// Binary resources - be careful not to edit any of these sections!

VAST_ICON(VASTArpComponent, arrow_right_corner)
//[EndFile] You can add extra defines here...
//[/EndFile]

