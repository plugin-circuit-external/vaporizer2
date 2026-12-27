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
#include "../Engine/VASTSampler.h"
#include "VASTControls/VASTButton.h"
#include "VASTControls/VASTSlider.h"
#include "VASTScopeDisplay/VASTOscilloscope.h"
#include "VASTWTEditor/VASTSamplerViewport.h"
#include "VASTWaveTableEditorComponent.h"
#include <thread>
//[/Headers]

#include "VASTSamplerEditorComponentHeader.h"


//[MiscUserDefs] You can add your own user definitions and misc code here...
//[/MiscUserDefs]

//==============================================================================
VASTSamplerEditorComponentHeader::VASTSamplerEditorComponentHeader (VASTAudioProcessorEditor *editor, VASTAudioProcessor* processor, VASTWaveTableEditorComponent *wteditor)
    : myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor), myWTEditor(wteditor)
{
    //[Constructor_pre] You can add your own custom stuff here..
    //[/Constructor_pre]

    m_iWAVScale.reset (new VASTParameterSlider ("m_iWAVScale"));
    addAndMakeVisible (m_iWAVScale.get());
    m_iWAVScale->setTooltip (TRANS ("Display scaling of wav file"));
    m_iWAVScale->setRange (1, 256, 1);
    m_iWAVScale->setSliderStyle (juce::Slider::IncDecButtons);
    m_iWAVScale->setTextBoxStyle (juce::Slider::TextBoxLeft, false, 28, 20);
    m_iWAVScale->addListener (this);

    c_wavName.reset (new juce::TextEditor ("c_wavName"));
    addAndMakeVisible (c_wavName.get());
    c_wavName->setMultiLine (false);
    c_wavName->setReturnKeyStartsNewLine (false);
    c_wavName->setReadOnly (false);
    c_wavName->setScrollbarsShown (false);
    c_wavName->setCaretVisible (true);
    c_wavName->setPopupMenuEnabled (true);
    c_wavName->setText (juce::String());

    label14.reset (new juce::Label ("new label",
                                    TRANS ("WAV")));
    addAndMakeVisible (label14.get());
    label14->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain).withTypefaceStyle ("Regular"));
    label14->setJustificationType (juce::Justification::centredRight);
    label14->setEditable (false, false, false);
    label14->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label14->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label14->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    m_iWavWTPos.reset (new VASTParameterSlider ("m_iWavWTPos"));
    addAndMakeVisible (m_iWavWTPos.get());
    m_iWavWTPos->setTooltip (TRANS ("Number of positions to create from wav file"));
    m_iWavWTPos->setRange (1, 256, 1);
    m_iWavWTPos->setSliderStyle (juce::Slider::IncDecButtons);
    m_iWavWTPos->setTextBoxStyle (juce::Slider::TextBoxLeft, false, 28, 20);
    m_iWavWTPos->addListener (this);

    label16.reset (new juce::Label ("new label",
                                    TRANS ("FIT")));
    addAndMakeVisible (label16.get());
    label16->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain).withTypefaceStyle ("Regular"));
    label16->setJustificationType (juce::Justification::centredLeft);
    label16->setEditable (false, false, false);
    label16->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label16->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label16->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_iconLoadWav.reset (new VASTDrawableButton ("c_iconLoadWav",load_svg, load_svgSize, "Load wav file to sampler"));
    addAndMakeVisible (c_iconLoadWav.get());
    c_iconLoadWav->setName ("c_iconLoadWav");

    c_iconToEditor.reset (new VASTDrawableButton ("c_iconToEditor", to_editor_svg, to_editor_svgSize, "Resample wav to wavetables"));
    addAndMakeVisible (c_iconToEditor.get());
    c_iconToEditor->setName ("c_iconToEditor");

    c_iconClearWav.reset (new VASTDrawableButton ("c_iconClearWav",close_svg, close_svgSize, "Clear sampler sound"));
    addAndMakeVisible (c_iconClearWav.get());
    c_iconClearWav->setName ("c_iconClearWav");

    c_iconNormalizeWav.reset (new VASTDrawableButton ("c_iconNormalizeWav",normalize3_svg, normalize3_svgSize, "Normalize selection"));
    addAndMakeVisible (c_iconNormalizeWav.get());
    c_iconNormalizeWav->setName ("c_iconNormalizeWav");

    c_iconMaximizeSampler.reset (new VASTDrawableButton ("c_iconMaximizeSampler", arrow_right_corner_svg, arrow_right_corner_svgSize, "Maximize area"));
    addAndMakeVisible (c_iconMaximizeSampler.get());
    c_iconMaximizeSampler->setName ("c_iconMaximizeSampler");

    c_iconZeroLoop.reset (new VASTDrawableButton ("c_iconZeroLoop",zero_find_svg, zero_find_svgSize, "Find loop points at zero crossings"));
    addAndMakeVisible (c_iconZeroLoop.get());
    c_iconZeroLoop->setName ("c_iconZeroLoop");

    label2.reset (new juce::Label ("new label",
                                   TRANS ("SNAP")));
    addAndMakeVisible (label2.get());
    label2->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain).withTypefaceStyle ("Regular"));
    label2->setJustificationType (juce::Justification::centredLeft);
    label2->setEditable (false, false, false);
    label2->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label2->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label2->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_snap.reset (new juce::ToggleButton ("c_snap"));
    addAndMakeVisible (c_snap.get());
    c_snap->setTooltip (TRANS ("Snap editor functions to zero crossings "));
    c_snap->setButtonText (juce::String());
    c_snap->addListener (this);

    drawable1 = juce::Drawable::createFromImageData (zoom_in_svg, zoom_in_svgSize);

    //[UserPreSize]
	this->setComponentID("SamplerEditorHeader");

	c_iconClearWav->addListener(myWTEditor);
	c_iconLoadWav->addListener(myWTEditor);
	c_iconToEditor->addListener(myWTEditor);
	c_iconZeroLoop->addListener(myWTEditor);
	c_iconNormalizeWav->addListener(myWTEditor);
	c_iconMaximizeSampler->addListener(myWTEditor);

	//manage parameter bindings -> set ComponentID = Name and processor
	Array<Component*> children = this->getChildren();
	for (auto child : children) {
		if (child->getName().startsWith("m_")) {
			auto* aSlider = dynamic_cast<VASTParameterSlider*> (child);
			if (aSlider != nullptr) {
				aSlider->setAudioProcessor(*myProcessor);
				aSlider->bindParameter(myEditor, aSlider->getName(), VASTGUIRuntimeModel::GUIComponents::SamplerEditorComponentHeader, 0);
			}
			auto* aCombobox = dynamic_cast<VASTParameterComboBox*> (child);
			if (aCombobox != nullptr) {
				aCombobox->setAudioProcessor(*myProcessor);
				aCombobox->bindParameter(myEditor, aCombobox->getName(), VASTGUIRuntimeModel::GUIComponents::SamplerEditorComponentHeader, 0);
			}
			auto* aButton = dynamic_cast<VASTParameterButton*> (child);
			if (aButton != nullptr) {
				aButton->setAudioProcessor(*myProcessor);
				aButton->bindParameter(myEditor, aButton->getName(), VASTGUIRuntimeModel::GUIComponents::SamplerEditorComponentHeader, 0);
			}
		}
	}

	m_iWavWTPos->setIncDecButtonsMode(Slider::incDecButtonsDraggable_Vertical);
	m_iWAVScale->setIncDecButtonsMode(Slider::incDecButtonsDraggable_Vertical);

	c_wavName->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->myDefaultFontBold, true); //after bindings
	c_wavName->onTextChange = [this]() {
		c_wavName->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_wavName.get()));
	};
	c_wavName->addListener(myWTEditor);
	c_wavName->setComponentID("textEditor"); //hack for l&f

	setOpaque(true);

    return; //dont call setSize
    //[/UserPreSize]

    setSize (800, 20);


    //[Constructor] You can add your own custom stuff here..
	//setLookAndFeel(myEditor->getCurrentVASTLookAndFeel());
    //[/Constructor]
}

VASTSamplerEditorComponentHeader::~VASTSamplerEditorComponentHeader()
{
    //[Destructor_pre]. You can add your own custom destruction code here..
	this->setLookAndFeel(nullptr);
    //[/Destructor_pre]

    m_iWAVScale = nullptr;
    c_wavName = nullptr;
    label14 = nullptr;
    m_iWavWTPos = nullptr;
    label16 = nullptr;
    c_iconLoadWav = nullptr;
    c_iconToEditor = nullptr;
    c_iconClearWav = nullptr;
    c_iconNormalizeWav = nullptr;
    c_iconMaximizeSampler = nullptr;
    c_iconZeroLoop = nullptr;
    label2 = nullptr;
    c_snap = nullptr;
    drawable1 = nullptr;


    //[Destructor]. You can add your own custom destruction code here..
    //[/Destructor]
}

//==============================================================================
void VASTSamplerEditorComponentHeader::paint (juce::Graphics& g)
{
    //[UserPrePaint] Add your own custom painting code here..
    //[/UserPrePaint]

    g.fillAll (juce::Colour (0xff323e44));

    {
        int x = 0, y = 0, width = getWidth() - 0, height = getHeight() - 0;
        juce::Colour fillColour1 = juce::Colour (0x4fa2a7b5), fillColour2 = juce::Colour (0xbd141618);
        //[UserPaintCustomArguments] Customize the painting arguments here..
    		fillColour1 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colWTEditorHeaderBackgroundGradientFrom);
    		fillColour2 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colWTEditorHeaderBackgroundGradientTo);
        //[/UserPaintCustomArguments]
        g.setGradientFill (juce::ColourGradient (fillColour1,
                                             static_cast<float> (proportionOfWidth (-0.0200f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (-0.4000f)) - 0.0f + y,
                                             fillColour2,
                                             static_cast<float> (proportionOfWidth (1.0200f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (1.6000f)) - 0.0f + y,
                                             false));
        g.fillRect (x, y, width, height);
    }

    {
        int x = proportionOfWidth (0.8730f), y = proportionOfHeight (0.0500f), width = proportionOfWidth (0.0150f), height = proportionOfHeight (0.8500f);
        //[UserPaintCustomArguments] Customize the painting arguments here..
        //[/UserPaintCustomArguments]
        g.setColour (juce::Colours::black);
        jassert (drawable1 != nullptr);
        if (drawable1 != nullptr)
            drawable1->drawWithin (g, juce::Rectangle<int> (x, y, width, height).toFloat(),
                                   juce::RectanglePlacement::centred, 1.000f);
    }

    //[UserPaint] Add your own custom painting code here..
    //[/UserPaint]
}

void VASTSamplerEditorComponentHeader::resized()
{
    //[UserPreResize] Add your own custom resize code here..
    //[/UserPreResize]

    m_iWAVScale->setBounds (proportionOfWidth (0.8938f), proportionOfHeight (0.1000f), proportionOfWidth (0.0788f), proportionOfHeight (0.8000f));
    c_wavName->setBounds (proportionOfWidth (0.2213f), proportionOfHeight (0.1500f), proportionOfWidth (0.3500f), proportionOfHeight (0.7500f));
    label14->setBounds (proportionOfWidth (0.1225f), proportionOfHeight (0.2000f), proportionOfWidth (0.0900f), proportionOfHeight (0.6000f));
    m_iWavWTPos->setBounds (proportionOfWidth (0.7063f), proportionOfHeight (0.1000f), proportionOfWidth (0.0788f), proportionOfHeight (0.8000f));
    label16->setBounds (proportionOfWidth (0.7500f), proportionOfHeight (0.0000f), proportionOfWidth (0.0775f), proportionOfHeight (0.0000f));
    c_iconLoadWav->setBounds (proportionOfWidth (0.0037f), proportionOfHeight (0.0500f), proportionOfWidth (0.0437f), proportionOfHeight (0.8500f));
    c_iconToEditor->setBounds (proportionOfWidth (0.6763f), proportionOfHeight (0.0500f), proportionOfWidth (0.0250f), proportionOfHeight (0.8500f));
    c_iconClearWav->setBounds (proportionOfWidth (0.0037f) + proportionOfWidth (0.0437f), proportionOfHeight (0.0500f), proportionOfWidth (0.0437f), proportionOfHeight (0.8500f));
    c_iconNormalizeWav->setBounds (proportionOfWidth (0.8300f), proportionOfHeight (0.0000f), proportionOfWidth (0.0250f), proportionOfHeight (0.8500f));
    c_iconMaximizeSampler->setBounds (getWidth() - 1 - proportionOfWidth (0.0150f), 1, proportionOfWidth (0.0150f), proportionOfHeight (0.6000f));
    c_iconZeroLoop->setBounds ((proportionOfWidth (0.0037f) + proportionOfWidth (0.0437f)) + proportionOfWidth (0.0437f), proportionOfHeight (0.0500f), proportionOfWidth (0.0437f), proportionOfHeight (0.8500f));
    label2->setBounds (proportionOfWidth (0.6012f), proportionOfHeight (0.2000f), proportionOfWidth (0.0775f), proportionOfHeight (0.6000f));
    c_snap->setBounds (proportionOfWidth (0.5825f), proportionOfHeight (0.0500f), proportionOfWidth (0.0187f), proportionOfHeight (0.8500f));
    //[UserResized] Add your own custom resize handling here..

	//c_editorOscilloscope->resized();


	//myWTEditor->m_samplerviewport->setZoomFactor(m_iWAVScale.get()->getValue());
	m_iWavWTPos->setTextBoxStyle(Slider::TextBoxLeft, true, m_iWavWTPos.get()->getWidth() * 0.45f, m_iWavWTPos.get()->getHeight());
	m_iWAVScale->setTextBoxStyle(Slider::TextBoxLeft, true, m_iWAVScale.get()->getWidth() * 0.45f, m_iWAVScale.get()->getHeight());
	c_wavName->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_wavName.get()));
    //[/UserResized]
}

void VASTSamplerEditorComponentHeader::sliderValueChanged (juce::Slider* sliderThatWasMoved)
{
    //[UsersliderValueChanged_Pre]
    //[/UsersliderValueChanged_Pre]

    if (sliderThatWasMoved == m_iWAVScale.get())
    {
        //[UserSliderCode_m_iWAVScale] -- add your slider handling code here..
		if (myWTEditor->m_samplerviewport != nullptr) //happend with mellow chop loop preset
			myWTEditor->m_samplerviewport->setZoomFactor(m_iWAVScale.get()->getValue());
		return; //dont update UI
        //[/UserSliderCode_m_iWAVScale]
    }
    else if (sliderThatWasMoved == m_iWavWTPos.get())
    {
        //[UserSliderCode_m_iWavWTPos] -- add your slider handling code here..
        //[/UserSliderCode_m_iWavWTPos]
    }

    //[UsersliderValueChanged_Post]
    //[/UsersliderValueChanged_Post]
}

void VASTSamplerEditorComponentHeader::buttonClicked (juce::Button* buttonThatWasClicked)
{
    //[UserbuttonClicked_Pre]
    //[/UserbuttonClicked_Pre]

    if (buttonThatWasClicked == c_snap.get())
    {
        //[UserButtonCode_c_snap] -- add your button handler code here..
		myWTEditor->m_samplerviewport->updateContentAsync();
        //[/UserButtonCode_c_snap]
    }

    //[UserbuttonClicked_Post]
    //[/UserbuttonClicked_Post]
}

void VASTSamplerEditorComponentHeader::visibilityChanged()
{
    //[UserCode_visibilityChanged] -- Add your code here...
	if (this->isVisible()) { //skip on close
		if (myWTEditor->m_samplerviewport != nullptr)
			myWTEditor->m_samplerviewport->setZoomFactor(m_iWAVScale.get()->getValue());
	}
    //[/UserCode_visibilityChanged]
}



//[MiscUserCode] You can add your own definitions of your custom methods or any other code here...
void VASTSamplerEditorComponentHeader::lookAndFeelChanged() {
	c_wavName->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_wavName.get()));
	c_wavName->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_wavName->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
}
//[/MiscUserCode]


//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="VASTSamplerEditorComponentHeader"
                 componentName="" parentClasses="public Component" constructorParams="VASTAudioProcessorEditor *editor, VASTAudioProcessor* processor, VASTWaveTableEditorComponent *wteditor"
                 variableInitialisers="myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor), myWTEditor(wteditor)"
                 snapPixels="8" snapActive="1" snapShown="1" overlayOpacity="0.330"
                 fixedSize="1" initialWidth="800" initialHeight="20">
  <METHODS>
    <METHOD name="visibilityChanged()"/>
  </METHODS>
  <BACKGROUND backgroundColour="ff323e44">
    <RECT pos="0 0 0M 0M" fill="linear: -2% -40%, 102% 160%, 0=4fa2a7b5, 1=bd141618"
          hasStroke="0"/>
    <IMAGE pos="87.3% 5% 1.5% 85%" resource="zoom_in_svg" opacity="1.0"
           mode="1"/>
  </BACKGROUND>
  <SLIDER name="m_iWAVScale" id="230e5f41174ef54a" memberName="m_iWAVScale"
          virtualName="VASTParameterSlider" explicitFocusOrder="0" pos="89.375% 10% 7.875% 80%"
          tooltip="Display scaling of wav file" min="1.0" max="256.0" int="1.0"
          style="IncDecButtons" textBoxPos="TextBoxLeft" textBoxEditable="1"
          textBoxWidth="28" textBoxHeight="20" skewFactor="1.0" needsCallback="1"/>
  <TEXTEDITOR name="c_wavName" id="5aaa5d00cb7f957f" memberName="c_wavName"
              virtualName="" explicitFocusOrder="0" pos="22.125% 15% 35% 75%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="0"
              scrollbars="0" caret="1" popupmenu="1"/>
  <LABEL name="new label" id="6ffa73d39d534afe" memberName="label14" virtualName=""
         explicitFocusOrder="0" pos="12.25% 20% 9% 60%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="WAV" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <SLIDER name="m_iWavWTPos" id="1e174a6e2d3b3dff" memberName="m_iWavWTPos"
          virtualName="VASTParameterSlider" explicitFocusOrder="0" pos="70.625% 10% 7.875% 80%"
          tooltip="Number of positions to create from wav file" min="1.0"
          max="256.0" int="1.0" style="IncDecButtons" textBoxPos="TextBoxLeft"
          textBoxEditable="1" textBoxWidth="28" textBoxHeight="20" skewFactor="1.0"
          needsCallback="1"/>
  <LABEL name="new label" id="a6f4bd268565f12a" memberName="label16" virtualName=""
         explicitFocusOrder="0" pos="75% 0% 7.75% 0%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="FIT" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="33"/>
  <GENERICCOMPONENT name="c_iconLoadWav" id="910821e4edd1f116" memberName="c_iconLoadWav"
                    virtualName="" explicitFocusOrder="0" pos="0.375% 5% 4.375% 85%"
                    class="VASTDrawableButton" params="&quot;c_iconLoadWav&quot;,load_svg, load_svgSize, &quot;Load wav file to sampler&quot;"/>
  <GENERICCOMPONENT name="c_iconToEditor" id="707388016693c14f" memberName="c_iconToEditor"
                    virtualName="" explicitFocusOrder="0" pos="67.625% 5% 2.5% 85%"
                    class="VASTDrawableButton" params="&quot;c_iconToEditor&quot;, to_editor_svg, to_editor_svgSize, &quot;Resample wav to wavetables&quot;"/>
  <GENERICCOMPONENT name="c_iconClearWav" id="fb23372ad91f711f" memberName="c_iconClearWav"
                    virtualName="" explicitFocusOrder="0" pos="0R 5% 4.375% 85%"
                    posRelativeX="910821e4edd1f116" class="VASTDrawableButton" params="&quot;c_iconClearWav&quot;,close_svg, close_svgSize, &quot;Clear sampler sound&quot;"/>
  <GENERICCOMPONENT name="c_iconNormalizeWav" id="9b8db803e32ff61f" memberName="c_iconNormalizeWav"
                    virtualName="" explicitFocusOrder="0" pos="83% 0% 2.5% 85%" class="VASTDrawableButton"
                    params="&quot;c_iconNormalizeWav&quot;,normalize3_svg, normalize3_svgSize, &quot;Normalize selection&quot;"/>
  <GENERICCOMPONENT name="c_iconMaximizeSampler" id="ded548631676712b" memberName="c_iconMaximizeSampler"
                    virtualName="" explicitFocusOrder="0" pos="1Rr 1 1.5% 60%" class="VASTDrawableButton"
                    params="&quot;c_iconMaximizeSampler&quot;, arrow_right_corner_svg, arrow_right_corner_svgSize, &quot;Maximize area&quot;"/>
  <GENERICCOMPONENT name="c_iconZeroLoop" id="dd518adb93fb7363" memberName="c_iconZeroLoop"
                    virtualName="" explicitFocusOrder="0" pos="0R 5% 4.375% 85%"
                    posRelativeX="fb23372ad91f711f" class="VASTDrawableButton" params="&quot;c_iconZeroLoop&quot;,zero_find_svg, zero_find_svgSize, &quot;Find loop points at zero crossings&quot;"/>
  <LABEL name="new label" id="bc0c315892ddf7cb" memberName="label2" virtualName=""
         explicitFocusOrder="0" pos="60.125% 20% 7.75% 60%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="SNAP" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="33"/>
  <TOGGLEBUTTON name="c_snap" id="ec7ed958fca494e8" memberName="c_snap" virtualName=""
                explicitFocusOrder="0" pos="58.25% 5% 1.875% 85%" tooltip="Snap editor functions to zero crossings "
                buttonText="" connectedEdges="0" needsCallback="1" radioGroupId="0"
                state="0"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif

//==============================================================================
// Binary resources - be careful not to edit any of these sections!

VAST_ICON(VASTSamplerEditorComponentHeader, close)
VAST_ICON(VASTSamplerEditorComponentHeader, load)
VAST_ICON(VASTSamplerEditorComponentHeader, normalize3)
VAST_ICON(VASTSamplerEditorComponentHeader, to_editor)
VAST_ICON(VASTSamplerEditorComponentHeader, zero_find)
VAST_ICON(VASTSamplerEditorComponentHeader, zoom_in)
VAST_ICON(VASTSamplerEditorComponentHeader, arrow_right_corner)
//[EndFile] You can add extra defines here...
//[/EndFile]

