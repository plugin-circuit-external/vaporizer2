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
#include "VASTAudioProcessor.h"
#include "VASTAudioProcessorEditor.h"
#include "VASTControls/VASTComboBox.h"
//[/Headers]

#include "VASTPresetEditorComponent.h"


//[MiscUserDefs] You can add your own user definitions and misc code here...
//[/MiscUserDefs]

//==============================================================================
VASTPresetEditorComponent::VASTPresetEditorComponent (AudioProcessorEditor *editor, AudioProcessor* processor)
    : myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor)
{
    //[Constructor_pre] You can add your own custom stuff here..
    //[/Constructor_pre]

    groupComponent2.reset (new juce::GroupComponent ("new group",
                                                     TRANS ("SETTINGS")));
    addAndMakeVisible (groupComponent2.get());
    groupComponent2->setTextLabelPosition (juce::Justification::centredLeft);

    groupComponent.reset (new juce::GroupComponent ("new group",
                                                    TRANS ("PRESET DATA")));
    addAndMakeVisible (groupComponent.get());
    groupComponent->setTextLabelPosition (juce::Justification::centredLeft);

    c_presetAuthor.reset (new juce::TextEditor ("c_presetAuthor"));
    addAndMakeVisible (c_presetAuthor.get());
    c_presetAuthor->setExplicitFocusOrder (4);
    c_presetAuthor->setMultiLine (false);
    c_presetAuthor->setReturnKeyStartsNewLine (false);
    c_presetAuthor->setReadOnly (false);
    c_presetAuthor->setScrollbarsShown (false);
    c_presetAuthor->setCaretVisible (true);
    c_presetAuthor->setPopupMenuEnabled (true);
    c_presetAuthor->setText (juce::String());

    label4.reset (new juce::Label ("new label",
                                   TRANS ("AUTHOR")));
    addAndMakeVisible (label4.get());
    label4->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label4->setJustificationType (juce::Justification::centredRight);
    label4->setEditable (false, false, false);
    label4->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label4->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label4->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_presetName.reset (new juce::TextEditor ("c_presetName"));
    addAndMakeVisible (c_presetName.get());
    c_presetName->setExplicitFocusOrder (1);
    c_presetName->setMultiLine (false);
    c_presetName->setReturnKeyStartsNewLine (false);
    c_presetName->setReadOnly (false);
    c_presetName->setScrollbarsShown (false);
    c_presetName->setCaretVisible (true);
    c_presetName->setPopupMenuEnabled (true);
    c_presetName->setText (juce::String());

    c_presetTag.reset (new juce::TextEditor ("c_presetTag"));
    addAndMakeVisible (c_presetTag.get());
    c_presetTag->setTooltip (TRANS ("Add several tags separated by space ( ) or comma (,) or hashtag (#). Tags can be used to filter in the preset browser."));
    c_presetTag->setExplicitFocusOrder (3);
    c_presetTag->setMultiLine (false);
    c_presetTag->setReturnKeyStartsNewLine (false);
    c_presetTag->setReadOnly (false);
    c_presetTag->setScrollbarsShown (false);
    c_presetTag->setCaretVisible (true);
    c_presetTag->setPopupMenuEnabled (true);
    c_presetTag->setText (juce::String());

    label3.reset (new juce::Label ("new label",
                                   TRANS ("TAG")));
    addAndMakeVisible (label3.get());
    label3->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label3->setJustificationType (juce::Justification::centredRight);
    label3->setEditable (false, false, false);
    label3->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label3->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label3->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    label2.reset (new juce::Label ("new label",
                                   TRANS ("CATEGORY")));
    addAndMakeVisible (label2.get());
    label2->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label2->setJustificationType (juce::Justification::centredRight);
    label2->setEditable (false, false, false);
    label2->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label2->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label2->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    label13.reset (new juce::Label ("new label",
                                    TRANS ("PRESET NAME")));
    addAndMakeVisible (label13.get());
    label13->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label13->setJustificationType (juce::Justification::centredRight);
    label13->setEditable (false, false, false);
    label13->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label13->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label13->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_presetFolder.reset (new juce::TextEditor ("c_presetFolder"));
    addAndMakeVisible (c_presetFolder.get());
    c_presetFolder->setMultiLine (false);
    c_presetFolder->setReturnKeyStartsNewLine (false);
    c_presetFolder->setReadOnly (true);
    c_presetFolder->setScrollbarsShown (false);
    c_presetFolder->setCaretVisible (false);
    c_presetFolder->setPopupMenuEnabled (true);
    c_presetFolder->setText (juce::String());

    label7.reset (new juce::Label ("new label",
                                   TRANS ("PRESETS")));
    addAndMakeVisible (label7.get());
    label7->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label7->setJustificationType (juce::Justification::centredRight);
    label7->setEditable (false, false, false);
    label7->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label7->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label7->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_folderSelect.reset (new juce::TextButton ("c_folderSelect"));
    addAndMakeVisible (c_folderSelect.get());
    c_folderSelect->setExplicitFocusOrder (8);
    c_folderSelect->setButtonText (TRANS ("Select Preset Folder"));
    c_folderSelect->addListener (this);

    c_pluginWidth.reset (new juce::TextEditor ("c_pluginWidth"));
    addAndMakeVisible (c_pluginWidth.get());
    c_pluginWidth->setMultiLine (false);
    c_pluginWidth->setReturnKeyStartsNewLine (false);
    c_pluginWidth->setReadOnly (true);
    c_pluginWidth->setScrollbarsShown (false);
    c_pluginWidth->setCaretVisible (false);
    c_pluginWidth->setPopupMenuEnabled (true);
    c_pluginWidth->setText (juce::String());

    label8.reset (new juce::Label ("new label",
                                   TRANS ("WIDTH")));
    addAndMakeVisible (label8.get());
    label8->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label8->setJustificationType (juce::Justification::centredRight);
    label8->setEditable (false, false, false);
    label8->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label8->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label8->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_pluginHeight.reset (new juce::TextEditor ("c_pluginHeight"));
    addAndMakeVisible (c_pluginHeight.get());
    c_pluginHeight->setMultiLine (false);
    c_pluginHeight->setReturnKeyStartsNewLine (false);
    c_pluginHeight->setReadOnly (true);
    c_pluginHeight->setScrollbarsShown (false);
    c_pluginHeight->setCaretVisible (false);
    c_pluginHeight->setPopupMenuEnabled (true);
    c_pluginHeight->setText (juce::String());

    label9.reset (new juce::Label ("new label",
                                   TRANS ("HEIGHT")));
    addAndMakeVisible (label9.get());
    label9->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label9->setJustificationType (juce::Justification::centredRight);
    label9->setEditable (false, false, false);
    label9->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label9->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label9->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_currentSize.reset (new juce::TextButton ("c_currentSize"));
    addAndMakeVisible (c_currentSize.get());
    c_currentSize->setExplicitFocusOrder (11);
    c_currentSize->setButtonText (TRANS ("Select Size"));
    c_currentSize->addListener (this);

    c_defaultSize.reset (new juce::TextButton ("c_defaultSize"));
    addAndMakeVisible (c_defaultSize.get());
    c_defaultSize->setExplicitFocusOrder (12);
    c_defaultSize->setButtonText (TRANS ("Use Default Size"));
    c_defaultSize->addListener (this);

    c_wavetableFolder.reset (new juce::TextEditor ("c_wavetableFolder"));
    addAndMakeVisible (c_wavetableFolder.get());
    c_wavetableFolder->setMultiLine (false);
    c_wavetableFolder->setReturnKeyStartsNewLine (false);
    c_wavetableFolder->setReadOnly (true);
    c_wavetableFolder->setScrollbarsShown (false);
    c_wavetableFolder->setCaretVisible (false);
    c_wavetableFolder->setPopupMenuEnabled (true);
    c_wavetableFolder->setText (juce::String());

    label5.reset (new juce::Label ("new label",
                                   TRANS ("WAVETABLES")));
    addAndMakeVisible (label5.get());
    label5->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label5->setJustificationType (juce::Justification::centredRight);
    label5->setEditable (false, false, false);
    label5->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label5->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label5->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_folderWTSelect.reset (new juce::TextButton ("c_folderWTSelect"));
    addAndMakeVisible (c_folderWTSelect.get());
    c_folderWTSelect->setExplicitFocusOrder (9);
    c_folderWTSelect->setButtonText (TRANS ("Select WT Folder"));
    c_folderWTSelect->addListener (this);

    c_wavFolder.reset (new juce::TextEditor ("c_wavFolder"));
    addAndMakeVisible (c_wavFolder.get());
    c_wavFolder->setMultiLine (false);
    c_wavFolder->setReturnKeyStartsNewLine (false);
    c_wavFolder->setReadOnly (true);
    c_wavFolder->setScrollbarsShown (false);
    c_wavFolder->setCaretVisible (false);
    c_wavFolder->setPopupMenuEnabled (true);
    c_wavFolder->setText (juce::String());

    label6.reset (new juce::Label ("new label",
                                   TRANS ("SAMPLES")));
    addAndMakeVisible (label6.get());
    label6->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label6->setJustificationType (juce::Justification::centredRight);
    label6->setEditable (false, false, false);
    label6->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label6->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label6->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_folderWavSelect.reset (new juce::TextButton ("c_folderWavSelect"));
    addAndMakeVisible (c_folderWavSelect.get());
    c_folderWavSelect->setExplicitFocusOrder (10);
    c_folderWavSelect->setButtonText (TRANS ("Select WAV Folder"));
    c_folderWavSelect->addListener (this);

    c_presetComments.reset (new juce::TextEditor ("c_presetComments"));
    addAndMakeVisible (c_presetComments.get());
    c_presetComments->setExplicitFocusOrder (5);
    c_presetComments->setMultiLine (false);
    c_presetComments->setReturnKeyStartsNewLine (false);
    c_presetComments->setReadOnly (false);
    c_presetComments->setScrollbarsShown (false);
    c_presetComments->setCaretVisible (true);
    c_presetComments->setPopupMenuEnabled (true);
    c_presetComments->setText (juce::String());

    label10.reset (new juce::Label ("new label",
                                    TRANS ("COMMENTS")));
    addAndMakeVisible (label10.get());
    label10->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label10->setJustificationType (juce::Justification::centredRight);
    label10->setEditable (false, false, false);
    label10->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label10->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label10->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_presetCategoryCombo.reset (new VASTComboBox ("c_presetCategoryCombo"));
    addAndMakeVisible (c_presetCategoryCombo.get());
    c_presetCategoryCombo->setExplicitFocusOrder (2);
    c_presetCategoryCombo->setEditableText (false);
    c_presetCategoryCombo->setJustificationType (juce::Justification::centredLeft);
    c_presetCategoryCombo->setTextWhenNothingSelected (juce::String());
    c_presetCategoryCombo->setTextWhenNoChoicesAvailable (TRANS ("(no choices)"));
    c_presetCategoryCombo->addItem (TRANS ("AR Arpeggio "), 1);
    c_presetCategoryCombo->addItem (TRANS ("AT Atmosphere"), 2);
    c_presetCategoryCombo->addItem (TRANS ("BA Bass"), 3);
    c_presetCategoryCombo->addItem (TRANS ("BR Brass "), 4);
    c_presetCategoryCombo->addItem (TRANS ("BL Bell"), 5);
    c_presetCategoryCombo->addItem (TRANS ("CH Chord"), 6);
    c_presetCategoryCombo->addItem (TRANS ("DK Drum kit"), 7);
    c_presetCategoryCombo->addItem (TRANS ("DR Drum"), 8);
    c_presetCategoryCombo->addItem (TRANS ("DL Drum loop"), 9);
    c_presetCategoryCombo->addItem (TRANS ("FX Effect"), 10);
    c_presetCategoryCombo->addItem (TRANS ("GT Guitar"), 11);
    c_presetCategoryCombo->addItem (TRANS ("IN Instrument"), 12);
    c_presetCategoryCombo->addItem (TRANS ("KB Keyboard"), 13);
    c_presetCategoryCombo->addItem (TRANS ("LD Lead"), 14);
    c_presetCategoryCombo->addItem (TRANS ("MA Mallet"), 15);
    c_presetCategoryCombo->addItem (TRANS ("OR Organ"), 16);
    c_presetCategoryCombo->addItem (TRANS ("OC Orchestral"), 17);
    c_presetCategoryCombo->addItem (TRANS ("PD Pad"), 18);
    c_presetCategoryCombo->addItem (TRANS ("PN Piano"), 19);
    c_presetCategoryCombo->addItem (TRANS ("PL Plucked"), 20);
    c_presetCategoryCombo->addItem (TRANS ("RI Riser"), 21);
    c_presetCategoryCombo->addItem (TRANS ("RD Reed"), 22);
    c_presetCategoryCombo->addItem (TRANS ("ST String"), 23);
    c_presetCategoryCombo->addItem (TRANS ("SY Synth"), 24);
    c_presetCategoryCombo->addItem (TRANS ("SQ Sequence / Split"), 25);
    c_presetCategoryCombo->addItem (TRANS ("TG Trancegate"), 26);
    c_presetCategoryCombo->addItem (TRANS ("VC Vocal / Voice"), 27);
    c_presetCategoryCombo->addItem (TRANS ("WW Woodwind"), 28);
    c_presetCategoryCombo->addListener (this);

    label11.reset (new juce::Label ("new label",
                                    TRANS ("SKIN")));
    addAndMakeVisible (label11.get());
    label11->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label11->setJustificationType (juce::Justification::centredRight);
    label11->setEditable (false, false, false);
    label11->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label11->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label11->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_uiThemeCombo.reset (new VASTComboBox ("c_uiThemeCombo"));
    addAndMakeVisible (c_uiThemeCombo.get());
    c_uiThemeCombo->setTooltip (TRANS ("Ui colour and display theme"));
    c_uiThemeCombo->setExplicitFocusOrder (13);
    c_uiThemeCombo->setEditableText (false);
    c_uiThemeCombo->setJustificationType (juce::Justification::centredLeft);
    c_uiThemeCombo->setTextWhenNothingSelected (juce::String());
    c_uiThemeCombo->setTextWhenNoChoicesAvailable (TRANS ("(no choices)"));
    c_uiThemeCombo->addItem (TRANS ("Classic"), 1);
    c_uiThemeCombo->addItem (TRANS ("IceCubes"), 2);
    c_uiThemeCombo->addItem (TRANS ("BloodTech"), 3);
    c_uiThemeCombo->addItem (TRANS ("Dark"), 4);
    c_uiThemeCombo->addListener (this);

    label12.reset (new juce::Label ("new label",
                                    TRANS ("WAVET. MODE")));
    addAndMakeVisible (label12.get());
    label12->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label12->setJustificationType (juce::Justification::centredRight);
    label12->setEditable (false, false, false);
    label12->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label12->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label12->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_WTmode.reset (new VASTComboBox ("c_WTmode"));
    addAndMakeVisible (c_WTmode.get());
    c_WTmode->setTooltip (TRANS ("Wavetable frequency calculation mode - Sharp (ideal), Soft (butterworth), Dull (linear)"));
    c_WTmode->setExplicitFocusOrder (16);
    c_WTmode->setEditableText (false);
    c_WTmode->setJustificationType (juce::Justification::centredLeft);
    c_WTmode->setTextWhenNothingSelected (juce::String());
    c_WTmode->setTextWhenNoChoicesAvailable (TRANS ("(no choices)"));
    c_WTmode->addItem (TRANS ("Sharp"), 1);
    c_WTmode->addItem (TRANS ("Soft"), 2);
    c_WTmode->addItem (TRANS ("Dull"), 3);
    c_WTmode->addListener (this);

    c_iconMaximizeEditor.reset (new VASTDrawableButton ("c_iconMaximize", arrow_right_corner_svg, arrow_right_corner_svgSize, "Maximize area"));
    addAndMakeVisible (c_iconMaximizeEditor.get());
    c_iconMaximizeEditor->setName ("c_iconMaximizeEditor");

    label14.reset (new juce::Label ("new label",
                                    TRANS ("DISABLE GFX")));
    addAndMakeVisible (label14.get());
    label14->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label14->setJustificationType (juce::Justification::centredRight);
    label14->setEditable (false, false, false);
    label14->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label14->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label14->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_disableGFX.reset (new juce::ToggleButton ("c_disableGFX"));
    addAndMakeVisible (c_disableGFX.get());
    c_disableGFX->setTooltip (TRANS ("Disable openGL graphics to improve performance on older systems (oscilloscope on top)"));
    c_disableGFX->setExplicitFocusOrder (15);
    c_disableGFX->setButtonText (juce::String());
    c_disableGFX->addListener (this);

    label15.reset (new juce::Label ("new label",
                                    TRANS ("MPE MODE")));
    addAndMakeVisible (label15.get());
    label15->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label15->setJustificationType (juce::Justification::centredRight);
    label15->setEditable (false, false, false);
    label15->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label15->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label15->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    label16.reset (new juce::Label ("new label",
                                    TRANS ("FONT SIZE")));
    addAndMakeVisible (label16.get());
    label16->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label16->setJustificationType (juce::Justification::centredRight);
    label16->setEditable (false, false, false);
    label16->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label16->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label16->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_uiFontSize.reset (new VASTComboBox ("c_uiFontSize"));
    addAndMakeVisible (c_uiFontSize.get());
    c_uiFontSize->setTooltip (TRANS ("Font size"));
    c_uiFontSize->setExplicitFocusOrder (14);
    c_uiFontSize->setEditableText (false);
    c_uiFontSize->setJustificationType (juce::Justification::centredLeft);
    c_uiFontSize->setTextWhenNothingSelected (juce::String());
    c_uiFontSize->setTextWhenNoChoicesAvailable (TRANS ("(no choices)"));
    c_uiFontSize->addItem (TRANS ("Normal"), 1);
    c_uiFontSize->addItem (TRANS ("Larger"), 2);
    c_uiFontSize->addItem (TRANS ("Smaller"), 3);
    c_uiFontSize->addListener (this);

    label17.reset (new juce::Label ("new label",
                                    TRANS ("MPE PRESET")));
    addAndMakeVisible (label17.get());
    label17->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label17->setJustificationType (juce::Justification::centredRight);
    label17->setEditable (false, false, false);
    label17->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label17->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label17->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_presetMPE.reset (new juce::ToggleButton ("c_presetMPE"));
    addAndMakeVisible (c_presetMPE.get());
    c_presetMPE->setTooltip (TRANS ("Enable MIDI Polyphonic Expression (MPE) mode for supported controllers for preset"));
    c_presetMPE->setExplicitFocusOrder (6);
    c_presetMPE->setButtonText (juce::String());
    c_presetMPE->addListener (this);

    c_MPEmode.reset (new VASTComboBox ("c_MPEmode"));
    addAndMakeVisible (c_MPEmode.get());
    c_MPEmode->setTooltip (TRANS ("Enable MIDI Polyphonic Expression (MPE) mode for supported controllers always per default"));
    c_MPEmode->setExplicitFocusOrder (17);
    c_MPEmode->setEditableText (false);
    c_MPEmode->setJustificationType (juce::Justification::centredLeft);
    c_MPEmode->setTextWhenNothingSelected (juce::String());
    c_MPEmode->setTextWhenNoChoicesAvailable (TRANS ("(no choices)"));
    c_MPEmode->addItem (TRANS ("From preset"), 1);
    c_MPEmode->addItem (TRANS ("Always on"), 2);
    c_MPEmode->addItem (TRANS ("Always off"), 3);
    c_MPEmode->addListener (this);

    c_presetBendRange.reset (new VASTSlider ("c_presetBendRange"));
    addAndMakeVisible (c_presetBendRange.get());
    c_presetBendRange->setTooltip (TRANS ("MPE pitch bend sensitivity"));
    c_presetBendRange->setExplicitFocusOrder (7);
    c_presetBendRange->setRange (1, 96, 1);
    c_presetBendRange->setSliderStyle (juce::Slider::IncDecButtons);
    c_presetBendRange->setTextBoxStyle (juce::Slider::TextBoxLeft, false, 28, 20);
    c_presetBendRange->addListener (this);

    label18.reset (new juce::Label ("new label",
                                    TRANS ("MPE BEND RANGE")));
    addAndMakeVisible (label18.get());
    label18->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label18->setJustificationType (juce::Justification::centredRight);
    label18->setEditable (false, false, false);
    label18->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label18->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label18->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_tuning.reset (new juce::TextEditor ("c_tuning"));
    addAndMakeVisible (c_tuning.get());
    c_tuning->setTooltip (TRANS ("AnaMark Tuning file (.TUN) for custom tuning"));
    c_tuning->setMultiLine (false);
    c_tuning->setReturnKeyStartsNewLine (false);
    c_tuning->setReadOnly (true);
    c_tuning->setScrollbarsShown (false);
    c_tuning->setCaretVisible (false);
    c_tuning->setPopupMenuEnabled (true);
    c_tuning->setText (juce::String());

    label19.reset (new juce::Label ("new label",
                                    TRANS ("TUNING")));
    addAndMakeVisible (label19.get());
    label19->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label19->setJustificationType (juce::Justification::centredRight);
    label19->setEditable (false, false, false);
    label19->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label19->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label19->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_tuningSelect.reset (new juce::TextButton ("c_tuningSelect"));
    addAndMakeVisible (c_tuningSelect.get());
    c_tuningSelect->setExplicitFocusOrder (18);
    c_tuningSelect->setButtonText (TRANS ("Select .TUN File"));
    c_tuningSelect->addListener (this);

    c_tuningRemove.reset (new juce::TextButton ("c_tuningRemove"));
    addAndMakeVisible (c_tuningRemove.get());
    c_tuningRemove->setExplicitFocusOrder (19);
    c_tuningRemove->setButtonText (TRANS ("Use Default Tuning"));
    c_tuningRemove->addListener (this);

    c_permaLink.reset (new VASTComboBox ("c_permaLink"));
    addAndMakeVisible (c_permaLink.get());
    c_permaLink->setTooltip (TRANS ("Permanently link Modulation Wheel to Custom Modulators"));
    c_permaLink->setExplicitFocusOrder (20);
    c_permaLink->setEditableText (false);
    c_permaLink->setJustificationType (juce::Justification::centredLeft);
    c_permaLink->setTextWhenNothingSelected (juce::String());
    c_permaLink->setTextWhenNoChoicesAvailable (TRANS ("(no choices)"));
    c_permaLink->addItem (TRANS ("---"), 1);
    c_permaLink->addItem (TRANS ("CUSTOM MODULATOR 1"), 2);
    c_permaLink->addItem (TRANS ("CUSTOM MODULATOR 2"), 3);
    c_permaLink->addItem (TRANS ("CUSTOM MODULATOR 3"), 4);
    c_permaLink->addItem (TRANS ("CUSTOM MODULATOR 4"), 5);
    c_permaLink->addListener (this);

    label20.reset (new juce::Label ("new label",
                                    TRANS ("MOD.WHEEL PERM.\n")));
    addAndMakeVisible (label20.get());
    label20->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label20->setJustificationType (juce::Justification::centredRight);
    label20->setEditable (false, false, false);
    label20->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label20->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label20->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_midiKeyboardLayoutString.reset (new juce::TextEditor ("c_midiKeyboardLayoutString"));
    addAndMakeVisible (c_midiKeyboardLayoutString.get());
    c_midiKeyboardLayoutString->setTooltip (TRANS ("Plugin keyboard key mapping - keyboard characters starting from C, C#. D to B"));
    c_midiKeyboardLayoutString->setExplicitFocusOrder (21);
    c_midiKeyboardLayoutString->setMultiLine (false);
    c_midiKeyboardLayoutString->setReturnKeyStartsNewLine (false);
    c_midiKeyboardLayoutString->setReadOnly (false);
    c_midiKeyboardLayoutString->setScrollbarsShown (false);
    c_midiKeyboardLayoutString->setCaretVisible (true);
    c_midiKeyboardLayoutString->setPopupMenuEnabled (true);
    c_midiKeyboardLayoutString->setText (TRANS ("ysxdcvgbhnjmq2w3er5t6z7"));

    label21.reset (new juce::Label ("new label",
                                    TRANS ("KEY LAYOUT")));
    addAndMakeVisible (label21.get());
    label21->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label21->setJustificationType (juce::Justification::centredRight);
    label21->setEditable (false, false, false);
    label21->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label21->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label21->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    label22.reset (new juce::Label ("new label",
                                    TRANS ("KEY BASE OCTAVE")));
    addAndMakeVisible (label22.get());
    label22->setFont (juce::Font ("Code Pro Demo", 11.00f, juce::Font::plain));
    label22->setJustificationType (juce::Justification::centredRight);
    label22->setEditable (false, false, false);
    label22->setColour (juce::Label::textColourId, juce::Colour (0xffe2e2e2));
    label22->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    label22->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_midiKeyboardBaseOctave.reset (new VASTSlider ("c_midiKeyboardBaseOctave"));
    addAndMakeVisible (c_midiKeyboardBaseOctave.get());
    c_midiKeyboardBaseOctave->setTooltip (TRANS ("Plugin keyboard key mapping base octave - first char i c0, c1 ... c6"));
    c_midiKeyboardBaseOctave->setExplicitFocusOrder (22);
    c_midiKeyboardBaseOctave->setRange (-2, 8, 1);
    c_midiKeyboardBaseOctave->setSliderStyle (juce::Slider::IncDecButtons);
    c_midiKeyboardBaseOctave->setTextBoxStyle (juce::Slider::TextBoxLeft, false, 28, 20);
    c_midiKeyboardBaseOctave->addListener (this);

    c_midiKeyboardReset.reset (new juce::TextButton ("c_midiKeyboardReset"));
    addAndMakeVisible (c_midiKeyboardReset.get());
    c_midiKeyboardReset->setExplicitFocusOrder (23);
    c_midiKeyboardReset->setButtonText (TRANS ("Use Default Mapping"));
    c_midiKeyboardReset->addListener (this);


    //[UserPreSize]
	setOpaque(true);

	c_presetTag->addListener(this);
	c_presetAuthor->addListener(this);
	c_presetComments->addListener(this);
	c_presetName->addListener(this);
	c_presetFolder->addListener(this);
	c_wavetableFolder->addListener(this);
	c_wavFolder->addListener(this);
	c_pluginWidth->addListener(this);
	c_pluginHeight->addListener(this);
    c_midiKeyboardLayoutString->addListener(this);

    c_presetBendRange->setIncDecButtonsMode(Slider::incDecButtonsDraggable_Vertical);
    c_presetBendRange->setAudioProcessor(*myProcessor);
	c_iconMaximizeEditor->addListener(this);

	c_uiThemeCombo->setSelectedItemIndex(myProcessor->m_activeLookAndFeel, NotificationType::dontSendNotification); //dont send
	c_WTmode->setSelectedItemIndex(myProcessor->getWTmode(), NotificationType::dontSendNotification); //dont send
	c_uiFontSize->setSelectedItemIndex(myProcessor->m_uiFontSize, NotificationType::dontSendNotification); //dont send

#ifdef VASTLOG
    logEditorComponent = std::make_unique<CodeEditorComponent>(myProcessor->logCodeDocument, nullptr);
    addAndMakeVisible(*logEditorComponent, -1);
    logEditorComponent->setAlwaysOnTop(true);
    logEditorComponent->setOpaque(true);
#endif

    return; //dont call setSize
    //[/UserPreSize]

    setSize (800, 575);


    //a page has no folders to choose from
	c_folderSelect->setEnabled(false);
	c_folderWTSelect->setEnabled(false);
	c_folderWavSelect->setEnabled(false);
	c_disableGFX->setEnabled(false); //there is no OpenGL

    //[Constructor] You can add your own custom stuff here..
    //[/Constructor]
}

VASTPresetEditorComponent::~VASTPresetEditorComponent()
{
    //[Destructor_pre]. You can add your own custom destruction code here..
    VDBG("Destructing VASTPresetEditorComponent");
	this->setLookAndFeel(nullptr);
    //[/Destructor_pre]

    groupComponent2 = nullptr;
    groupComponent = nullptr;
    c_presetAuthor = nullptr;
    label4 = nullptr;
    c_presetName = nullptr;
    c_presetTag = nullptr;
    label3 = nullptr;
    label2 = nullptr;
    label13 = nullptr;
    c_presetFolder = nullptr;
    label7 = nullptr;
    c_folderSelect = nullptr;
    c_pluginWidth = nullptr;
    label8 = nullptr;
    c_pluginHeight = nullptr;
    label9 = nullptr;
    c_currentSize = nullptr;
    c_defaultSize = nullptr;
    c_wavetableFolder = nullptr;
    label5 = nullptr;
    c_folderWTSelect = nullptr;
    c_wavFolder = nullptr;
    label6 = nullptr;
    c_folderWavSelect = nullptr;
    c_presetComments = nullptr;
    label10 = nullptr;
    c_presetCategoryCombo = nullptr;
    label11 = nullptr;
    c_uiThemeCombo = nullptr;
    label12 = nullptr;
    c_WTmode = nullptr;
    c_iconMaximizeEditor = nullptr;
    label14 = nullptr;
    c_disableGFX = nullptr;
    label15 = nullptr;
    label16 = nullptr;
    c_uiFontSize = nullptr;
    label17 = nullptr;
    c_presetMPE = nullptr;
    c_MPEmode = nullptr;
    c_presetBendRange = nullptr;
    label18 = nullptr;
    c_tuning = nullptr;
    label19 = nullptr;
    c_tuningSelect = nullptr;
    c_tuningRemove = nullptr;
    c_permaLink = nullptr;
    label20 = nullptr;
    c_midiKeyboardLayoutString = nullptr;
    label21 = nullptr;
    label22 = nullptr;
    c_midiKeyboardBaseOctave = nullptr;
    c_midiKeyboardReset = nullptr;


    //[Destructor]. You can add your own custom destruction code here..
    //[/Destructor]
}

//==============================================================================
void VASTPresetEditorComponent::paint (juce::Graphics& g)
{
    //[UserPrePaint] Add your own custom painting code here..
    //[/UserPrePaint]

    g.fillAll (juce::Colour (0xff323e44));

    {
        int x = 0, y = 0, width = getWidth() - 0, height = getHeight() - 0;
        juce::Colour fillColour1 = juce::Colour (0x4f616d7e), fillColour2 = juce::Colour (0xbd03070a);
        //[UserPaintCustomArguments] Customize the painting arguments here..
    		fillColour1 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colPresetEditorBackgroundGradientFrom);
    		fillColour2 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colPresetEditorBackgroundGradientTo);
        //[/UserPaintCustomArguments]
        g.setGradientFill (juce::ColourGradient (fillColour1,
                                             static_cast<float> (proportionOfWidth (-0.0400f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (-0.0154f)) - 0.0f + y,
                                             fillColour2,
                                             static_cast<float> (proportionOfWidth (1.0200f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (1.0200f)) - 0.0f + y,
                                             false));
        g.fillRect (x, y, width, height);
    }

    //[UserPaint] Add your own custom painting code here..

    //[/UserPaint]
}

void VASTPresetEditorComponent::resized()
{
    //[UserPreResize] Add your own custom resize code here..
#ifdef VASTLOG
    logEditorComponent->setBounds(proportionOfWidth(0.0f), proportionOfHeight(0.0f), proportionOfWidth(1.0f), proportionOfHeight(1.0f));
#endif
    //[/UserPreResize]

    groupComponent2->setBounds (proportionOfWidth (0.0100f), proportionOfHeight (0.3791f), proportionOfWidth (0.9800f), proportionOfHeight (0.6087f));
    groupComponent->setBounds (proportionOfWidth (0.0100f), proportionOfHeight (0.0139f), proportionOfWidth (0.9800f), proportionOfHeight (0.3478f));
    c_presetAuthor->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.1861f), proportionOfWidth (0.3013f), proportionOfHeight (0.0244f));
    label4->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.1896f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_presetName->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.0626f), proportionOfWidth (0.3038f), proportionOfHeight (0.0244f));
    c_presetTag->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.1478f), proportionOfWidth (0.7812f), proportionOfHeight (0.0244f));
    label3->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.1513f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    label2->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.1096f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    label13->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.0661f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_presetFolder->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.4261f), proportionOfWidth (0.3912f), proportionOfHeight (0.0244f));
    label7->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.4296f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_folderSelect->setBounds (proportionOfWidth (0.6088f), proportionOfHeight (0.4261f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    c_pluginWidth->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.5565f), proportionOfWidth (0.1313f), proportionOfHeight (0.0244f));
    label8->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.5583f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_pluginHeight->setBounds (proportionOfWidth (0.4300f), proportionOfHeight (0.5565f), proportionOfWidth (0.1313f), proportionOfHeight (0.0244f));
    label9->setBounds (proportionOfWidth (0.3000f), proportionOfHeight (0.5583f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_currentSize->setBounds (proportionOfWidth (0.6088f), proportionOfHeight (0.5583f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    c_defaultSize->setBounds (proportionOfWidth (0.7900f), proportionOfHeight (0.5583f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    c_wavetableFolder->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.4644f), proportionOfWidth (0.3912f), proportionOfHeight (0.0244f));
    label5->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.4678f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_folderWTSelect->setBounds (proportionOfWidth (0.6088f), proportionOfHeight (0.4644f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    c_wavFolder->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.5026f), proportionOfWidth (0.3912f), proportionOfHeight (0.0244f));
    label6->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.5061f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_folderWavSelect->setBounds (proportionOfWidth (0.6088f), proportionOfHeight (0.5026f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    c_presetComments->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.2243f), proportionOfWidth (0.7812f), proportionOfHeight (0.0244f));
    label10->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.2278f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_presetCategoryCombo->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.1043f), proportionOfWidth (0.1313f), proportionOfHeight (0.0261f));
    label11->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.5965f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_uiThemeCombo->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.5948f), proportionOfWidth (0.2300f), proportionOfHeight (0.0261f));
    label12->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.7217f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_WTmode->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.7183f), proportionOfWidth (0.1313f), proportionOfHeight (0.0261f));
    c_iconMaximizeEditor->setBounds (getWidth() - 1 - proportionOfWidth (0.0150f), 1, proportionOfWidth (0.0150f), proportionOfHeight (0.0209f));
    label14->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.6730f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_disableGFX->setBounds (proportionOfWidth (0.1650f), proportionOfHeight (0.6661f), proportionOfWidth (0.0213f), proportionOfHeight (0.0296f));
    label15->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.7600f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    label16->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.6348f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_uiFontSize->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.6330f), proportionOfWidth (0.1313f), proportionOfHeight (0.0261f));
    label17->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.2748f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_presetMPE->setBounds (proportionOfWidth (0.1650f), proportionOfHeight (0.2696f), proportionOfWidth (0.0213f), proportionOfHeight (0.0296f));
    c_MPEmode->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.7548f), proportionOfWidth (0.1313f), proportionOfHeight (0.0261f));
    c_presetBendRange->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.3078f), proportionOfWidth (0.0750f), proportionOfHeight (0.0313f));
    label18->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.3130f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_tuning->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.8035f), proportionOfWidth (0.3912f), proportionOfHeight (0.0244f));
    label19->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.8052f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_tuningSelect->setBounds (proportionOfWidth (0.6100f), proportionOfHeight (0.8070f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    c_tuningRemove->setBounds (proportionOfWidth (0.7900f), proportionOfHeight (0.8035f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    c_permaLink->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.8400f), proportionOfWidth (0.2300f), proportionOfHeight (0.0261f));
    label20->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.8452f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_midiKeyboardLayoutString->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.8974f), proportionOfWidth (0.3912f), proportionOfHeight (0.0244f));
    label21->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.8991f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    label22->setBounds (proportionOfWidth (0.0300f), proportionOfHeight (0.9391f), proportionOfWidth (0.1288f), proportionOfHeight (0.0191f));
    c_midiKeyboardBaseOctave->setBounds (proportionOfWidth (0.1688f), proportionOfHeight (0.9339f), proportionOfWidth (0.0750f), proportionOfHeight (0.0313f));
    c_midiKeyboardReset->setBounds (proportionOfWidth (0.7900f), proportionOfHeight (0.8974f), proportionOfWidth (0.1600f), proportionOfHeight (0.0244f));
    //[UserResized] Add your own custom resize handling here..
	updateAll();
    //[/UserResized]
}

void VASTPresetEditorComponent::buttonClicked (juce::Button* buttonThatWasClicked)
{
    //[UserbuttonClicked_Pre]
	if (buttonThatWasClicked == c_iconMaximizeEditor.get()) {
		if (!myEditor->vaporizerComponent->isTabConcertinaMaximized()) {
			myEditor->vaporizerComponent->maximizeTabConcertina();
		}
		else {
			myEditor->vaporizerComponent->defaultConcertina();
		}
		return;
	}
    //[/UserbuttonClicked_Pre]

    if (buttonThatWasClicked == c_folderSelect.get())
    {
        //[UserButtonCode_c_folderSelect] -- add your button handler code here..

        /*
        FileChooser fc(TRANS("Choose root folder for user presets. All subfolders will be scanned for .vvp files."),
            File(myProcessor->m_UserPresetRootFolder),
            "*.",
            true);
        */

        myChooser = std::make_unique<FileChooser>(TRANS("Choose root folder for user presets. All subfolders will be scanned for .vvp files."), File(myProcessor->m_UserPresetRootFolder), "*.");
        myChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectDirectories,
            [this](const FileChooser& fileChooser) {

            //if (fc.browseForDirectory())
            File chosenDirectory(fileChooser.getResult());

            if (chosenDirectory.isDirectory() == true) {

                AlertWindow::showMessageBoxAsync(AlertWindow::InfoIcon,
                    "",
                    TRANS("Preset root folder changed and user presets are reloaded."), String(), c_folderSelect.get());

                myProcessor->m_UserPresetRootFolder = chosenDirectory.getFullPathName();
                myProcessor->writeSettingsToFile(); //not async
                myProcessor->m_presetData.reloadPresetArray();
            }

            c_presetFolder->setText(myProcessor->m_UserPresetRootFolder, false);
        });
        //[/UserButtonCode_c_folderSelect]
    }
    else if (buttonThatWasClicked == c_currentSize.get())
    {
        //[UserButtonCode_c_currentSize] -- add your button handler code here..
		myEditor->vaporizerComponent->selectSizeMenu();
		/*
		myProcessor->m_iUserTargetPluginWidth = myEditor->getWidth();
		myProcessor->m_iUserTargetPluginHeight = myEditor->getHeight();
		c_pluginWidth->setText(String(myProcessor->m_iUserTargetPluginWidth));
		c_pluginHeight->setText(String(myProcessor->m_iUserTargetPluginHeight));
		myProcessor->writeSettingsToFile();
		*/
        //[/UserButtonCode_c_currentSize]
    }
    else if (buttonThatWasClicked == c_defaultSize.get())
    {
        //[UserButtonCode_c_defaultSize] -- add your button handler code here..
		myProcessor->m_iUserTargetPluginWidth = myProcessor->m_iDefaultPluginWidth; //default size from projucer
		myProcessor->m_iUserTargetPluginHeight = myProcessor->m_iDefaultPluginHeight; //default size from projucer
		c_pluginWidth->setText(String(myProcessor->m_iUserTargetPluginWidth));
		c_pluginHeight->setText(String(myProcessor->m_iUserTargetPluginHeight));
		myProcessor->writeSettingsToFile();

		myEditor->setSize(myProcessor->m_iUserTargetPluginWidth, myProcessor->m_iUserTargetPluginHeight);
        //[/UserButtonCode_c_defaultSize]
    }
    else if (buttonThatWasClicked == c_folderWTSelect.get())
    {
        //[UserButtonCode_c_folderWTSelect] -- add your button handler code here..
        /*
		FileChooser fc(TRANS("Choose root folder for wavetables. All subfolders will be scanned for .wav and .aif files."),
			File(myProcessor->m_UserWavetableRootFolder),
			"*.",
			true);
		if (fc.browseForDirectory())
            */

        myChooser = std::make_unique<FileChooser>(TRANS("Choose root folder for wavetables. All subfolders will be scanned for .wav and .aif files."), File(myProcessor->m_UserWavetableRootFolder), "*.");
        myChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectDirectories,
            [this](const FileChooser& fileChooser) {
            File chosenDirectory(fileChooser.getResult());

            if (chosenDirectory.isDirectory() == true) {

                myProcessor->m_UserWavetableRootFolder = chosenDirectory.getFullPathName();
                myProcessor->writeSettingsToFile();
            }

            c_wavetableFolder->setText(myProcessor->m_UserWavetableRootFolder, false);
        });
        //[/UserButtonCode_c_folderWTSelect]
    }
    else if (buttonThatWasClicked == c_folderWavSelect.get())
    {
        //[UserButtonCode_c_folderWavSelect] -- add your button handler code here..
        /*
		FileChooser fc(TRANS("Choose root folder for sample. All subfolders will be scanned for .wav and .aif files."),
			File(myProcessor->m_UserWavRootFolder),
			"*.",
			true);
		if (fc.browseForDirectory())
		{
			File chosenDirectory = fc.getResult();
            */
        myChooser = std::make_unique<FileChooser>(TRANS("Choose root folder for sample. All subfolders will be scanned for .wav and .aif files."), File(myProcessor->m_UserWavRootFolder), "*.");
        myChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectDirectories,
            [this](const FileChooser& fileChooser) {
            File chosenDirectory(fileChooser.getResult());

            if (chosenDirectory.isDirectory() == true) {

                myProcessor->m_UserWavRootFolder = chosenDirectory.getFullPathName();
                myProcessor->writeSettingsToFile();
            }
            c_wavFolder->setText(myProcessor->m_UserWavRootFolder, false);
        });
        //[/UserButtonCode_c_folderWavSelect]
    }
    else if (buttonThatWasClicked == c_disableGFX.get())
    {
        //[UserButtonCode_c_disableGFX] -- add your button handler code here..
		myProcessor->m_disableOpenGLGFX = c_disableGFX->getToggleState();
		myProcessor->writeSettingsToFile();
		myEditor->vaporizerComponent->updateAll();
		myEditor->repaint();
        //[/UserButtonCode_c_disableGFX]
    }
    else if (buttonThatWasClicked == c_presetMPE.get())
    {
        //[UserButtonCode_c_presetMPE] -- add your button handler code here..
        VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
        lElem.mpepreset = c_presetMPE->getToggleState();
        myProcessor->m_presetData.exchangeCurPatchData(lElem);
        myEditor->vaporizerComponent->updateAll();
        //[/UserButtonCode_c_presetMPE]
    }
    else if (buttonThatWasClicked == c_tuningSelect.get())
    {
        //[UserButtonCode_c_tuningSelect] -- add your button handler code here..
        myChooser = std::make_unique<FileChooser>(TRANS("Choose AnaMark .tun tuning file."), File(myProcessor->getVSTPath()), "*.tun"); //check - use a different starting path?
        myChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
            [this](const FileChooser& fileChooser) {
                File chosenFile(fileChooser.getResult());

                if (chosenFile.existsAsFile()) {
                    const File kept = File(myProcessor->m_UserPresetRootFolder).getSiblingFile("Tunings").getChildFile(chosenFile.getFileName()); //the chosen one is the browser's copy
                    kept.getParentDirectory().createDirectory();
                    chosenFile.copyFileTo(kept);
                    myProcessor->setUserTuningFile(kept.getFullPathName());
                    myProcessor->writeSettingsToFile();
                }
                c_tuning->setText(myProcessor->m_UserTuningFile, false);
            });
        //[/UserButtonCode_c_tuningSelect]
    }
    else if (buttonThatWasClicked == c_tuningRemove.get())
    {
        //[UserButtonCode_c_tuningRemove] -- add your button handler code here..

        myProcessor->setUserTuningFile("");
        myProcessor->writeSettingsToFile();
        c_tuning->setText(myProcessor->m_UserTuningFile, false);
        //[/UserButtonCode_c_tuningRemove]
    }
    else if (buttonThatWasClicked == c_midiKeyboardReset.get())
    {
        //[UserButtonCode_c_midiKeyboardReset] -- add your button handler code here..
        myProcessor->setMidiKeyboardCharLayout("ysxdcvgbhnjmq2w3er5t6z7"); //FL Studio setup
        myProcessor->setMidiKeyboardBaseOctave(2); //FL Studio setup
        myProcessor->writeSettingsToFile();
        c_midiKeyboardLayoutString->setText(myProcessor->getMidiKeyboardCharLayout(), false);
        c_midiKeyboardBaseOctave->setValue(myProcessor->getMidiKeyboardBaseOctave());

        //[/UserButtonCode_c_midiKeyboardReset]
    }

    //[UserbuttonClicked_Post]
    //[/UserbuttonClicked_Post]
}

void VASTPresetEditorComponent::comboBoxChanged (juce::ComboBox* comboBoxThatHasChanged)
{
    //[UsercomboBoxChanged_Pre]
    //[/UsercomboBoxChanged_Pre]

    if (comboBoxThatHasChanged == c_presetCategoryCombo.get())
    {
        //[UserComboBoxCode_c_presetCategoryCombo] -- add your combo box handling code here..
		VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
		lElem.category = c_presetCategoryCombo->getText().dropLastCharacters(c_presetCategoryCombo->getText().length() -  2);
		myProcessor->m_presetData.exchangeCurPatchData(lElem);
		myEditor->vaporizerComponent->updateAll();
        //[/UserComboBoxCode_c_presetCategoryCombo]
    }
    else if (comboBoxThatHasChanged == c_uiThemeCombo.get())
    {
        //[UserComboBoxCode_c_uiThemeCombo] -- add your combo box handling code here..
		int val = c_uiThemeCombo->getSelectedItemIndex();
		if (val >= 0) {
			myEditor->setActiveLookAndFeel(val);
			myProcessor->writeSettingsToFile();
			myEditor->vaporizerComponent->updateAll();
			myEditor->vaporizerComponent->repaint();
		}

        //[/UserComboBoxCode_c_uiThemeCombo]
    }
    else if (comboBoxThatHasChanged == c_WTmode.get())
    {
        //[UserComboBoxCode_c_WTmode] -- add your combo box handling code here..
		int val = c_WTmode->getSelectedItemIndex();
        if (myProcessor->getWTmode() != val) {
            myProcessor->setWTmode(val);
            myProcessor->writeSettingsToFile();
        }
        //[/UserComboBoxCode_c_WTmode]
    }
    else if (comboBoxThatHasChanged == c_uiFontSize.get())
    {
        //[UserComboBoxCode_c_uiFontSize] -- add your combo box handling code here..
		int val = c_uiFontSize->getSelectedItemIndex();
        if (myProcessor->getUIFontSize() != val) {
            myProcessor->setUIFontSize(val);
            myProcessor->writeSettingsToFile();
        }
        //[/UserComboBoxCode_c_uiFontSize]
    }
    else if (comboBoxThatHasChanged == c_MPEmode.get())
    {
        //[UserComboBoxCode_c_MPEmode] -- add your combo box handling code here..
        int val = c_MPEmode->getSelectedItemIndex();
        if (myProcessor->getMPEmode() != val) {
            myProcessor->setMPEmode(val);
            myProcessor->writeSettingsToFile();
        }
        //[/UserComboBoxCode_c_MPEmode]
    }
    else if (comboBoxThatHasChanged == c_permaLink.get())
    {
        //[UserComboBoxCode_c_permaLink] -- add your combo box handling code here..
        int val = c_permaLink->getSelectedItemIndex();
        if (myProcessor->getModWheelPermaLink() != val) {
            myProcessor->setModWheelPermaLink(val);
            myProcessor->writeSettingsToFile();
        }
        //[/UserComboBoxCode_c_permaLink]
    }

    //[UsercomboBoxChanged_Post]
    //[/UsercomboBoxChanged_Post]
}

void VASTPresetEditorComponent::sliderValueChanged (juce::Slider* sliderThatWasMoved)
{
    //[UsersliderValueChanged_Pre]
    //[/UsersliderValueChanged_Pre]

    if (sliderThatWasMoved == c_presetBendRange.get())
    {
        //[UserSliderCode_c_presetBendRange] -- add your slider handling code here..
        VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
        lElem.mpebendrange = c_presetBendRange->getValue();
        myProcessor->m_presetData.exchangeCurPatchData(lElem);
        myProcessor->m_pVASTXperience.m_Poly.getSynthesizer()->initValues();
        myEditor->vaporizerComponent->updateAll();
        //[/UserSliderCode_c_presetBendRange]
    }
    else if (sliderThatWasMoved == c_midiKeyboardBaseOctave.get())
    {
        //[UserSliderCode_c_midiKeyboardBaseOctave] -- add your slider handling code here..
        myProcessor->setMidiKeyboardBaseOctave(c_midiKeyboardBaseOctave->getValue());
        myProcessor->writeSettingsToFile(); //not async
        //[/UserSliderCode_c_midiKeyboardBaseOctave]
    }

    //[UsersliderValueChanged_Post]
    //[/UsersliderValueChanged_Post]
}



//[MiscUserCode] You can add your own definitions of your custom methods or any other code here...
void VASTPresetEditorComponent::textEditorTextChanged(TextEditor& textEditorThatWasChanged) {
	if (&textEditorThatWasChanged == c_presetName.get())
	{
		VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
		lElem.presetname = c_presetName->getText();
        lElem.internalid = ""; //a new file has to be selected
		myProcessor->m_presetData.exchangeCurPatchData(lElem);
		myEditor->vaporizerComponent->updateAll();
	}
	else if (&textEditorThatWasChanged == c_presetAuthor.get())
	{
		VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
		lElem.authorname = c_presetAuthor->getText();
		myProcessor->m_presetData.exchangeCurPatchData(lElem);
	}
	else if (&textEditorThatWasChanged == c_presetTag.get())
	{
		VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
		lElem.freetag = c_presetTag->getText();
		myProcessor->m_presetData.exchangeCurPatchData(lElem);
	}
	else if (&textEditorThatWasChanged == c_presetComments.get())
	{
		VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
		lElem.comments = c_presetComments->getText();
		myProcessor->m_presetData.exchangeCurPatchData(lElem);
	}
	else if (&textEditorThatWasChanged == c_pluginWidth.get())
	{
	}
	else if (&textEditorThatWasChanged == c_pluginHeight.get())
	{
	}
    else if (&textEditorThatWasChanged == c_midiKeyboardLayoutString.get())
    {
        myProcessor->setMidiKeyboardCharLayout(c_midiKeyboardLayoutString->getText());
        myProcessor->writeSettingsToFile(); //not async
    }
}

void VASTPresetEditorComponent::updateAll() {
	c_presetName->setText(myProcessor->m_presetData.getCurPatchData().presetname, false);
	//c_presetCategoryCombo->setText(myProcessor->m_curPatchData.category, NotificationType::sendNotification);
	c_presetCategoryCombo->setText(myProcessor->m_presetData.getCurPatchData().category, NotificationType::dontSendNotification);
	for (int i = 0; i < c_presetCategoryCombo->getNumItems(); i++)
		if (c_presetCategoryCombo->getItemText(i).startsWithIgnoreCase(myProcessor->m_presetData.getCurPatchData().category.dropLastCharacters(myProcessor->m_presetData.getCurPatchData().category.length() - 2))) {
			c_presetCategoryCombo->setSelectedItemIndex(i, NotificationType::dontSendNotification);
			break;
		}

	c_uiThemeCombo->setSelectedItemIndex(myProcessor->m_activeLookAndFeel, NotificationType::dontSendNotification); //dont send
	c_uiThemeCombo->repaint();
	c_uiFontSize->setSelectedItemIndex(myProcessor->m_uiFontSize, NotificationType::dontSendNotification); //dont send
	c_uiFontSize->repaint();
	c_disableGFX->setToggleState(myProcessor->m_disableOpenGLGFX, NotificationType::dontSendNotification);
	c_WTmode->setSelectedItemIndex(myProcessor->getWTmode(), NotificationType::dontSendNotification);
	c_WTmode->repaint();
    c_MPEmode->setSelectedItemIndex(myProcessor->getMPEmode(), NotificationType::dontSendNotification);
    c_MPEmode->repaint();
    c_permaLink->setSelectedItemIndex(myProcessor->getModWheelPermaLink(), NotificationType::dontSendNotification);
    c_permaLink->repaint();

	c_presetAuthor->setText(myProcessor->m_presetData.getCurPatchData().authorname, NotificationType::dontSendNotification);
	c_presetTag->setText(myProcessor->m_presetData.getCurPatchData().freetag, NotificationType::dontSendNotification);
	c_presetComments->setText(myProcessor->m_presetData.getCurPatchData().comments, NotificationType::dontSendNotification);
    c_presetMPE->setToggleState(myProcessor->m_presetData.getCurPatchData().mpepreset, NotificationType::dontSendNotification);
    c_presetBendRange->setValue(myProcessor->m_presetData.getCurPatchData().mpebendrange, NotificationType::dontSendNotification);

    c_midiKeyboardLayoutString->setText(myProcessor->getMidiKeyboardCharLayout(), NotificationType::dontSendNotification);
    c_midiKeyboardBaseOctave->setValue(myProcessor->getMidiKeyboardBaseOctave(), NotificationType::dontSendNotification);

	c_presetFolder->setText(myProcessor->m_UserPresetRootFolder, false);
	c_wavetableFolder->setText(myProcessor->m_UserWavetableRootFolder, false);
	c_wavFolder->setText(myProcessor->m_UserWavRootFolder, false);
	c_pluginWidth->setText(String(myProcessor->m_iUserTargetPluginWidth), false);
	c_pluginHeight->setText(String(myProcessor->m_iUserTargetPluginHeight), false);
    c_tuning->setText(myProcessor->m_UserTuningFile, false);

	c_presetTag->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_presetTag.get()));
	c_presetTag->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_presetTag->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_presetAuthor->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_presetAuthor.get()));
	c_presetAuthor->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_presetAuthor->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_presetComments->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_presetComments.get()));
	c_presetComments->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_presetComments->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_presetName->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_presetName.get()));
	c_presetName->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_presetName->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_presetFolder->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_presetFolder.get()));
	c_presetFolder->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_presetFolder->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_wavetableFolder->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_wavetableFolder.get()));
	c_wavetableFolder->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_wavetableFolder->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_wavFolder->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_wavFolder.get()));
	c_wavFolder->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_wavFolder->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_pluginWidth->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_pluginWidth.get()));
	c_pluginWidth->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_pluginWidth->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
	c_pluginHeight->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_pluginHeight.get()));
	c_pluginHeight->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
	c_pluginHeight->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
    c_tuning->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_pluginHeight.get()));
    c_tuning->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
    c_tuning->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
    c_midiKeyboardLayoutString->applyFontToAllText(myEditor->getCurrentVASTLookAndFeel()->getTextEditorFont(*c_midiKeyboardLayoutString.get()));
    c_midiKeyboardLayoutString->applyColourToAllText(myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxText), true);
    c_midiKeyboardLayoutString->setColour(TextEditor::backgroundColourId, myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colBoxTextBackground));
}

void VASTPresetEditorComponent::lookAndFeelChanged() {
	updateAll();
	repaint();
}

//[/MiscUserCode]


//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="VASTPresetEditorComponent"
                 componentName="" parentClasses="public Component, public TextEditor::Listener"
                 constructorParams="AudioProcessorEditor *editor, AudioProcessor* processor"
                 variableInitialisers="myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor)"
                 snapPixels="8" snapActive="1" snapShown="1" overlayOpacity="0.330"
                 fixedSize="1" initialWidth="800" initialHeight="575">
  <BACKGROUND backgroundColour="ff323e44">
    <RECT pos="0 0 0M 0M" fill="linear: -4% -1.538%, 102% 102%, 0=4f616d7e, 1=bd03070a"
          hasStroke="0"/>
  </BACKGROUND>
  <GROUPCOMPONENT name="new group" id="9f561b343cc39aba" memberName="groupComponent2"
                  virtualName="" explicitFocusOrder="0" pos="1% 37.913% 98% 60.87%"
                  title="SETTINGS" textpos="33"/>
  <GROUPCOMPONENT name="new group" id="adbdb33ee5d20e2" memberName="groupComponent"
                  virtualName="" explicitFocusOrder="0" pos="1% 1.391% 98% 34.783%"
                  title="PRESET DATA" textpos="33"/>
  <TEXTEDITOR name="c_presetAuthor" id="3c4f0c34b8ceb2d" memberName="c_presetAuthor"
              virtualName="" explicitFocusOrder="4" pos="16.875% 18.609% 30.125% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="0"
              scrollbars="0" caret="1" popupmenu="1"/>
  <LABEL name="new label" id="bad1b011078023ef" memberName="label4" virtualName=""
         explicitFocusOrder="0" pos="3% 18.957% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="AUTHOR" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTEDITOR name="c_presetName" id="1f7770d839b337bf" memberName="c_presetName"
              virtualName="" explicitFocusOrder="1" pos="16.875% 6.261% 30.375% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="0"
              scrollbars="0" caret="1" popupmenu="1"/>
  <TEXTEDITOR name="c_presetTag" id="4e6693506aa08477" memberName="c_presetTag"
              virtualName="" explicitFocusOrder="3" pos="16.875% 14.783% 78.125% 2.435%"
              tooltip="Add several tags separated by space ( ) or comma (,) or hashtag (#). Tags can be used to filter in the preset browser."
              initialText="" multiline="0" retKeyStartsLine="0" readonly="0"
              scrollbars="0" caret="1" popupmenu="1"/>
  <LABEL name="new label" id="f9de9a64cb5680c" memberName="label3" virtualName=""
         explicitFocusOrder="0" pos="3% 15.13% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="TAG" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <LABEL name="new label" id="52416f90bd037bdb" memberName="label2" virtualName=""
         explicitFocusOrder="0" pos="3% 10.957% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="CATEGORY" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <LABEL name="new label" id="7969f6422cf2ee4e" memberName="label13" virtualName=""
         explicitFocusOrder="0" pos="3% 6.609% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="PRESET NAME" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTEDITOR name="c_presetFolder" id="c7d11561c951f260" memberName="c_presetFolder"
              virtualName="" explicitFocusOrder="0" pos="16.875% 42.609% 39.125% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="1"
              scrollbars="0" caret="0" popupmenu="1"/>
  <LABEL name="new label" id="5b623b6fb0e5875c" memberName="label7" virtualName=""
         explicitFocusOrder="0" pos="3% 42.957% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="PRESETS" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTBUTTON name="c_folderSelect" id="c633b69850f3dd2" memberName="c_folderSelect"
              virtualName="" explicitFocusOrder="8" pos="60.875% 42.609% 16% 2.435%"
              buttonText="Select Preset Folder" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <TEXTEDITOR name="c_pluginWidth" id="33e2ae6172940bd" memberName="c_pluginWidth"
              virtualName="" explicitFocusOrder="0" pos="16.875% 55.652% 13.125% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="1"
              scrollbars="0" caret="0" popupmenu="1"/>
  <LABEL name="new label" id="edd83ca64b70f0a5" memberName="label8" virtualName=""
         explicitFocusOrder="0" pos="3% 55.826% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="WIDTH" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTEDITOR name="c_pluginHeight" id="3249bf568d5f01c5" memberName="c_pluginHeight"
              virtualName="" explicitFocusOrder="0" pos="43% 55.652% 13.125% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="1"
              scrollbars="0" caret="0" popupmenu="1"/>
  <LABEL name="new label" id="602703543afea8c3" memberName="label9" virtualName=""
         explicitFocusOrder="0" pos="30% 55.826% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="HEIGHT" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTBUTTON name="c_currentSize" id="23af12fcb694b640" memberName="c_currentSize"
              virtualName="" explicitFocusOrder="11" pos="60.875% 55.826% 16% 2.435%"
              buttonText="Select Size" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <TEXTBUTTON name="c_defaultSize" id="3b68b9b95f0e3bd4" memberName="c_defaultSize"
              virtualName="" explicitFocusOrder="12" pos="79% 55.826% 16% 2.435%"
              buttonText="Use Default Size" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <TEXTEDITOR name="c_wavetableFolder" id="77306cec023b8bd" memberName="c_wavetableFolder"
              virtualName="" explicitFocusOrder="0" pos="16.875% 46.435% 39.125% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="1"
              scrollbars="0" caret="0" popupmenu="1"/>
  <LABEL name="new label" id="dbc0f2492bd981bf" memberName="label5" virtualName=""
         explicitFocusOrder="0" pos="3% 46.783% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="WAVETABLES" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTBUTTON name="c_folderWTSelect" id="86a30ff78b399d56" memberName="c_folderWTSelect"
              virtualName="" explicitFocusOrder="9" pos="60.875% 46.435% 16% 2.435%"
              buttonText="Select WT Folder" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <TEXTEDITOR name="c_wavFolder" id="4b184295c8681b8b" memberName="c_wavFolder"
              virtualName="" explicitFocusOrder="0" pos="16.875% 50.261% 39.125% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="1"
              scrollbars="0" caret="0" popupmenu="1"/>
  <LABEL name="new label" id="7ada2650fc012320" memberName="label6" virtualName=""
         explicitFocusOrder="0" pos="3% 50.609% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="SAMPLES" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTBUTTON name="c_folderWavSelect" id="1a550cfe683bb8d5" memberName="c_folderWavSelect"
              virtualName="" explicitFocusOrder="10" pos="60.875% 50.261% 16% 2.435%"
              buttonText="Select WAV Folder" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <TEXTEDITOR name="c_presetComments" id="d90330acdd589ba9" memberName="c_presetComments"
              virtualName="" explicitFocusOrder="5" pos="16.875% 22.435% 78.125% 2.435%"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="0"
              scrollbars="0" caret="1" popupmenu="1"/>
  <LABEL name="new label" id="4ab03e1b1bb99acd" memberName="label10" virtualName=""
         explicitFocusOrder="0" pos="3% 22.783% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="COMMENTS" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <COMBOBOX name="c_presetCategoryCombo" id="90780feb0180733d" memberName="c_presetCategoryCombo"
            virtualName="VASTComboBox" explicitFocusOrder="2" pos="16.875% 10.435% 13.125% 2.609%"
            editable="0" layout="33" items="AR Arpeggio &#10;AT Atmosphere&#10;BA Bass&#10;BR Brass &#10;BL Bell&#10;CH Chord&#10;DK Drum kit&#10;DR Drum&#10;DL Drum loop&#10;FX Effect&#10;GT Guitar&#10;IN Instrument&#10;KB Keyboard&#10;LD Lead&#10;MA Mallet&#10;OR Organ&#10;OC Orchestral&#10;PD Pad&#10;PN Piano&#10;PL Plucked&#10;RI Riser&#10;RD Reed&#10;ST String&#10;SY Synth&#10;SQ Sequence / Split&#10;TG Trancegate&#10;VC Vocal / Voice&#10;WW Woodwind"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <LABEL name="new label" id="413a9c4a8fbe5523" memberName="label11" virtualName=""
         explicitFocusOrder="0" pos="3% 59.652% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="SKIN" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <COMBOBOX name="c_uiThemeCombo" id="c0e2623a507c7127" memberName="c_uiThemeCombo"
            virtualName="VASTComboBox" explicitFocusOrder="13" pos="16.875% 59.478% 23% 2.609%"
            tooltip="Ui colour and display theme" editable="0" layout="33"
            items="Classic&#10;IceCubes&#10;BloodTech&#10;Dark" textWhenNonSelected=""
            textWhenNoItems="(no choices)"/>
  <LABEL name="new label" id="5c44d4c6bdd0b7a4" memberName="label12" virtualName=""
         explicitFocusOrder="0" pos="3% 72.174% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="WAVET. MODE" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <COMBOBOX name="c_WTmode" id="e8666c43909ab931" memberName="c_WTmode" virtualName="VASTComboBox"
            explicitFocusOrder="16" pos="16.875% 71.826% 13.125% 2.609%"
            tooltip="Wavetable frequency calculation mode - Sharp (ideal), Soft (butterworth), Dull (linear)"
            editable="0" layout="33" items="Sharp&#10;Soft&#10;Dull" textWhenNonSelected=""
            textWhenNoItems="(no choices)"/>
  <GENERICCOMPONENT name="c_iconMaximizeEditor" id="ded548631676712b" memberName="c_iconMaximizeEditor"
                    virtualName="" explicitFocusOrder="0" pos="1Rr 1 1.5% 2.087%"
                    class="VASTDrawableButton" params="&quot;c_iconMaximize&quot;, arrow_right_corner_svg, arrow_right_corner_svgSize, &quot;Maximize area&quot;"/>
  <LABEL name="new label" id="6e81c839abaf8532" memberName="label14" virtualName=""
         explicitFocusOrder="0" pos="3% 67.304% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="DISABLE GFX" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TOGGLEBUTTON name="c_disableGFX" id="ec7ed958fca494e8" memberName="c_disableGFX"
                virtualName="" explicitFocusOrder="15" pos="16.5% 66.609% 2.125% 2.957%"
                tooltip="Disable openGL graphics to improve performance on older systems (oscilloscope on top)"
                buttonText="" connectedEdges="0" needsCallback="1" radioGroupId="0"
                state="0"/>
  <LABEL name="new label" id="531603d21f1ea7f2" memberName="label15" virtualName=""
         explicitFocusOrder="0" pos="3% 76% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="MPE MODE" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <LABEL name="new label" id="990b2f73bff98ed0" memberName="label16" virtualName=""
         explicitFocusOrder="0" pos="3% 63.478% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="FONT SIZE" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <COMBOBOX name="c_uiFontSize" id="76e4de2cba671461" memberName="c_uiFontSize"
            virtualName="VASTComboBox" explicitFocusOrder="14" pos="16.875% 63.304% 13.125% 2.609%"
            tooltip="Font size" editable="0" layout="33" items="Normal&#10;Larger&#10;Smaller"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <LABEL name="new label" id="340b1b596a8a2d05" memberName="label17" virtualName=""
         explicitFocusOrder="0" pos="3% 27.478% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="MPE PRESET" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TOGGLEBUTTON name="c_presetMPE" id="e617562d313f1f14" memberName="c_presetMPE"
                virtualName="" explicitFocusOrder="6" pos="16.5% 26.957% 2.125% 2.957%"
                tooltip="Enable MIDI Polyphonic Expression (MPE) mode for supported controllers for preset"
                buttonText="" connectedEdges="0" needsCallback="1" radioGroupId="0"
                state="0"/>
  <COMBOBOX name="c_MPEmode" id="b9dfd606cbcb0dff" memberName="c_MPEmode"
            virtualName="VASTComboBox" explicitFocusOrder="17" pos="16.875% 75.478% 13.125% 2.609%"
            tooltip="Enable MIDI Polyphonic Expression (MPE) mode for supported controllers always per default"
            editable="0" layout="33" items="From preset&#10;Always on&#10;Always off"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <SLIDER name="c_presetBendRange" id="6a281b071d356eaa" memberName="c_presetBendRange"
          virtualName="VASTSlider" explicitFocusOrder="7" pos="16.875% 30.783% 7.5% 3.13%"
          tooltip="MPE pitch bend sensitivity" min="1.0" max="96.0" int="1.0"
          style="IncDecButtons" textBoxPos="TextBoxLeft" textBoxEditable="1"
          textBoxWidth="28" textBoxHeight="20" skewFactor="1.0" needsCallback="1"/>
  <LABEL name="new label" id="5cac5c0ea9033608" memberName="label18" virtualName=""
         explicitFocusOrder="0" pos="3% 31.304% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="MPE BEND RANGE"
         editableSingleClick="0" editableDoubleClick="0" focusDiscardsChanges="0"
         fontname="Code Pro Demo" fontsize="11.0" kerning="0.0" bold="0"
         italic="0" justification="34"/>
  <TEXTEDITOR name="c_tuning" id="55645c16f0147aa6" memberName="c_tuning" virtualName=""
              explicitFocusOrder="0" pos="16.875% 80.348% 39.125% 2.435%" tooltip="AnaMark Tuning file (.TUN) for custom tuning"
              initialText="" multiline="0" retKeyStartsLine="0" readonly="1"
              scrollbars="0" caret="0" popupmenu="1"/>
  <LABEL name="new label" id="639d4b3c348badbd" memberName="label19" virtualName=""
         explicitFocusOrder="0" pos="3% 80.522% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="TUNING" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <TEXTBUTTON name="c_tuningSelect" id="226d55cecbcaa147" memberName="c_tuningSelect"
              virtualName="" explicitFocusOrder="18" pos="61% 80.696% 16% 2.435%"
              buttonText="Select .TUN File" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <TEXTBUTTON name="c_tuningRemove" id="2188ea1bfef98d5d" memberName="c_tuningRemove"
              virtualName="" explicitFocusOrder="19" pos="79% 80.348% 16% 2.435%"
              buttonText="Use Default Tuning" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <COMBOBOX name="c_permaLink" id="142ebf586a1b0644" memberName="c_permaLink"
            virtualName="VASTComboBox" explicitFocusOrder="20" pos="16.875% 84% 23% 2.609%"
            tooltip="Permanently link Modulation Wheel to Custom Modulators"
            editable="0" layout="33" items="---&#10;CUSTOM MODULATOR 1&#10;CUSTOM MODULATOR 2&#10;CUSTOM MODULATOR 3&#10;CUSTOM MODULATOR 4"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <LABEL name="new label" id="9259004066f0bc20" memberName="label20" virtualName=""
         explicitFocusOrder="0" pos="3% 84.522% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="MOD.WHEEL PERM.&#10;"
         editableSingleClick="0" editableDoubleClick="0" focusDiscardsChanges="0"
         fontname="Code Pro Demo" fontsize="11.0" kerning="0.0" bold="0"
         italic="0" justification="34"/>
  <TEXTEDITOR name="c_midiKeyboardLayoutString" id="25b7f307c69ebaf9" memberName="c_midiKeyboardLayoutString"
              virtualName="" explicitFocusOrder="21" pos="16.875% 89.739% 39.125% 2.435%"
              tooltip="Plugin keyboard key mapping - keyboard characters starting from C, C#. D to B"
              initialText="ysxdcvgbhnjmq2w3er5t6z7" multiline="0" retKeyStartsLine="0"
              readonly="0" scrollbars="0" caret="1" popupmenu="1"/>
  <LABEL name="new label" id="4dff46d8d041bc9a" memberName="label21" virtualName=""
         explicitFocusOrder="0" pos="3% 89.913% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="KEY LAYOUT" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Code Pro Demo"
         fontsize="11.0" kerning="0.0" bold="0" italic="0" justification="34"/>
  <LABEL name="new label" id="f2af8fec7da01aed" memberName="label22" virtualName=""
         explicitFocusOrder="0" pos="3% 93.913% 12.875% 1.913%" textCol="ffe2e2e2"
         edTextCol="ff000000" edBkgCol="0" labelText="KEY BASE OCTAVE"
         editableSingleClick="0" editableDoubleClick="0" focusDiscardsChanges="0"
         fontname="Code Pro Demo" fontsize="11.0" kerning="0.0" bold="0"
         italic="0" justification="34"/>
  <SLIDER name="c_midiKeyboardBaseOctave" id="a9346c3f240ff960" memberName="c_midiKeyboardBaseOctave"
          virtualName="VASTSlider" explicitFocusOrder="22" pos="16.875% 93.391% 7.5% 3.13%"
          tooltip="Plugin keyboard key mapping base octave - first char i c0, c1 ... c6"
          min="-2.0" max="8.0" int="1.0" style="IncDecButtons" textBoxPos="TextBoxLeft"
          textBoxEditable="1" textBoxWidth="28" textBoxHeight="20" skewFactor="1.0"
          needsCallback="1"/>
  <TEXTBUTTON name="c_midiKeyboardReset" id="e92f00152d4fb412" memberName="c_midiKeyboardReset"
              virtualName="" explicitFocusOrder="23" pos="79% 89.739% 16% 2.435%"
              buttonText="Use Default Mapping" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif

//==============================================================================
// Binary resources - be careful not to edit any of these sections!

VAST_ICON(VASTPresetEditorComponent, arrow_right_corner)
//[EndFile] You can add extra defines here...
//[/EndFile]

