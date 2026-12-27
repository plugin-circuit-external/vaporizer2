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
#include "../Engine/VASTEngineHeader.h"
#include "VASTAudioProcessor.h"
#include "VASTAudioProcessorEditor.h"
#include "VASTControls/VASTParameterComboBox.h"
#include "VASTControls/VASTParameterSlider.h"
#include "VASTControls/VASTParameterButton.h"
#include "VASTWaveTableEditorComponent.h"

#ifdef VASTCOMMERCIAL
	#include "VASTCommercial/VASTLicenseEditor.h"
#endif

//[/Headers]

#include "VASTHeaderComponent.h"


//[MiscUserDefs] You can add your own user definitions and misc code here...
//[/MiscUserDefs]

//==============================================================================
VASTHeaderComponent::VASTHeaderComponent (AudioProcessorEditor *editor, AudioProcessor* processor)
    : myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor)
{
    //[Constructor_pre] You can add your own custom stuff here..
    //[/Constructor_pre]

    c_Preset.reset (new VASTComboPreset ("c_Preset"));
    addAndMakeVisible (c_Preset.get());
    c_Preset->setTooltip (TRANS ("Choose presets"));
    c_Preset->setEditableText (false);
    c_Preset->setJustificationType (juce::Justification::centredLeft);
    c_Preset->setTextWhenNothingSelected (TRANS ("no preset"));
    c_Preset->setTextWhenNoChoicesAvailable (TRANS ("no presets"));
    c_Preset->addListener (this);

    c_ReloadPresets.reset (new juce::TextButton ("c_ReloadPresets"));
    addAndMakeVisible (c_ReloadPresets.get());
    c_ReloadPresets->setTooltip (TRANS ("Reload presets from folder"));
    c_ReloadPresets->setButtonText (TRANS ("Reload"));
    c_ReloadPresets->addListener (this);

    c_SavePreset.reset (new juce::TextButton ("c_SavePreset"));
    addAndMakeVisible (c_SavePreset.get());
    c_SavePreset->setTooltip (TRANS ("Save preset"));
    c_SavePreset->setButtonText (TRANS ("Save"));
    c_SavePreset->addListener (this);

    c_PresetUp.reset (new juce::TextButton ("c_PresetUp"));
    addAndMakeVisible (c_PresetUp.get());
    c_PresetUp->setTooltip (TRANS ("Preset Up (Shortcut PgUp)"));
    c_PresetUp->setButtonText (TRANS (">"));
    c_PresetUp->addListener (this);

    c_PresetDown.reset (new juce::TextButton ("c_PresetDown"));
    addAndMakeVisible (c_PresetDown.get());
    c_PresetDown->setTooltip (TRANS ("Preset Down (Shortcut PgDwn)"));
    c_PresetDown->setButtonText (TRANS ("<"));
    c_PresetDown->addListener (this);

    c_Undo.reset (new juce::TextButton ("c_Undo"));
    addAndMakeVisible (c_Undo.get());
    c_Undo->setTooltip (TRANS ("Undo last change"));
    c_Undo->setButtonText (TRANS ("Undo"));
    c_Undo->addListener (this);

    c_Redo.reset (new juce::TextButton ("c_Redo"));
    addAndMakeVisible (c_Redo.get());
    c_Redo->setTooltip (TRANS ("Redo last undo"));
    c_Redo->setButtonText (TRANS ("Redo"));
    c_Redo->addListener (this);

    c_LabelLicense.reset (new juce::Label ("c_LabelLicense",
                                           TRANS ("Free version")));
    addAndMakeVisible (c_LabelLicense.get());
    c_LabelLicense->setFont (juce::Font ("Syntax", 11.00f, juce::Font::plain).withTypefaceStyle ("Regular"));
    c_LabelLicense->setJustificationType (juce::Justification::centred);
    c_LabelLicense->setEditable (false, false, false);
    c_LabelLicense->setColour (juce::Label::textColourId, juce::Colour (0xff838d95));
    c_LabelLicense->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    c_LabelLicense->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    c_InitPreset.reset (new juce::TextButton ("c_InitPreset"));
    addAndMakeVisible (c_InitPreset.get());
    c_InitPreset->setButtonText (TRANS ("Init"));
    c_InitPreset->addListener (this);

    c_Randomize.reset (new juce::TextButton ("c_Randomize"));
    addAndMakeVisible (c_Randomize.get());
    c_Randomize->setTooltip (TRANS ("Randomize preset"));
    c_Randomize->setButtonText (TRANS ("Random"));
    c_Randomize->addListener (this);


    //[UserPreSize]
	c_PresetUp->addShortcut(KeyPress(KeyPress::pageUpKey));
	c_PresetUp->setRepaintsOnMouseActivity(false);
	c_PresetDown->addShortcut(KeyPress(KeyPress::pageDownKey));
	c_PresetDown->setRepaintsOnMouseActivity(false);
	c_Preset->setScrollWheelEnabled(true);

	//manage parameter bindings -> set ComponentID = Name and processor
	c_Preset->setAudioProcessor(*myProcessor);
	c_LabelLicense->setEnabled(false);
	c_LabelLicense->setComponentID("Headertext");

	Array<Component*> children = this->getChildren();
	for (auto child : children) {
		if (child->getName().startsWith("m_")) {
			auto* aSlider = dynamic_cast<VASTParameterSlider*> (child);
			if (aSlider != nullptr) {
				aSlider->setAudioProcessor(*myProcessor);
				aSlider->bindParameter(myEditor, aSlider->getName(), VASTGUIRuntimeModel::GUIComponents::HeaderComponent, 0);
			}
			auto* aCombobox = dynamic_cast<VASTParameterComboBox*> (child);
			if (aCombobox != nullptr) {
				aCombobox->setAudioProcessor(*myProcessor);
				aCombobox->bindParameter(myEditor, aCombobox->getName(), VASTGUIRuntimeModel::GUIComponents::HeaderComponent, 0);
			}
			auto* aButton = dynamic_cast<VASTParameterButton*> (child);
			if (aButton != nullptr) {
				aButton->setAudioProcessor(*myProcessor);
				aButton->bindParameter(myEditor, aButton->getName(), VASTGUIRuntimeModel::GUIComponents::HeaderComponent, 0);
			}
		}
	}
	setOpaque(true);

	c_LabelLicense->addMouseListener(this, true);

	String presetdisplay = myProcessor->m_presetData.getCurPatchData().category + " " + myProcessor->m_presetData.getCurPatchData().presetname;
	c_Preset->setText(presetdisplay, juce::NotificationType::dontSendNotification);

    return; //dont call setSize
    //[/UserPreSize]

    setSize (325, 76);


    //[Constructor] You can add your own custom stuff here..
    //[/Constructor]
}

VASTHeaderComponent::~VASTHeaderComponent()
{
    //[Destructor_pre]. You can add your own custom destruction code here..
    //[/Destructor_pre]

    c_Preset = nullptr;
    c_ReloadPresets = nullptr;
    c_SavePreset = nullptr;
    c_PresetUp = nullptr;
    c_PresetDown = nullptr;
    c_Undo = nullptr;
    c_Redo = nullptr;
    c_LabelLicense = nullptr;
    c_InitPreset = nullptr;
    c_Randomize = nullptr;


    //[Destructor]. You can add your own custom destruction code here..
    //[/Destructor]
}

//==============================================================================
void VASTHeaderComponent::paint (juce::Graphics& g)
{
    //[UserPrePaint] Add your own custom painting code here..
    //[/UserPrePaint]

    g.fillAll (juce::Colour (0xff323e44));

    {
        int x = 0, y = 0, width = getWidth() - 0, height = getHeight() - 0;
        juce::Colour fillColour1 = juce::Colour (0xff212527), fillColour2 = juce::Colour (0xff0b0b0b);
        //[UserPaintCustomArguments] Customize the painting arguments here..
    		fillColour1 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colHeaderComponentBackgroundGradientFrom);
    		fillColour2 = myEditor->getCurrentVASTLookAndFeel()->findVASTColour(VASTColours::colHeaderComponentBackgroundGradientTo);
        //[/UserPaintCustomArguments]
        g.setGradientFill (juce::ColourGradient (fillColour1,
                                             static_cast<float> (proportionOfWidth (-0.4677f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (-0.4210f)) - 0.0f + y,
                                             fillColour2,
                                             static_cast<float> (proportionOfWidth (1.0092f)) - 0.0f + x,
                                             static_cast<float> (proportionOfHeight (1.0526f)) - 0.0f + y,
                                             false));
        g.fillRect (x, y, width, height);
    }

    //[UserPaint] Add your own custom painting code here..
    //[/UserPaint]
}

void VASTHeaderComponent::resized()
{
    //[UserPreResize] Add your own custom resize code here..
    //[/UserPreResize]

    c_Preset->setBounds (proportionOfWidth (0.0154f), proportionOfHeight (0.3947f), proportionOfWidth (0.7754f), proportionOfHeight (0.2368f));
    c_ReloadPresets->setBounds (proportionOfWidth (0.3415f), proportionOfHeight (0.7237f), proportionOfWidth (0.1600f), proportionOfHeight (0.2368f));
    c_SavePreset->setBounds (proportionOfWidth (0.0154f), proportionOfHeight (0.7237f), proportionOfWidth (0.1600f), proportionOfHeight (0.2368f));
    c_PresetUp->setBounds (proportionOfWidth (0.8985f), proportionOfHeight (0.3947f), proportionOfWidth (0.0923f), proportionOfHeight (0.2368f));
    c_PresetDown->setBounds (proportionOfWidth (0.8031f), proportionOfHeight (0.3947f), proportionOfWidth (0.0923f), proportionOfHeight (0.2368f));
    c_Undo->setBounds (proportionOfWidth (0.5046f), proportionOfHeight (0.7237f), proportionOfWidth (0.1600f), proportionOfHeight (0.2368f));
    c_Redo->setBounds (proportionOfWidth (0.6677f), proportionOfHeight (0.7237f), proportionOfWidth (0.1600f), proportionOfHeight (0.2368f));
    c_LabelLicense->setBounds (proportionOfWidth (0.0092f), proportionOfHeight (0.1579f), proportionOfWidth (0.9815f), proportionOfHeight (0.1184f));
    c_InitPreset->setBounds (proportionOfWidth (0.1785f), proportionOfHeight (0.7237f), proportionOfWidth (0.1600f), proportionOfHeight (0.2368f));
    c_Randomize->setBounds (proportionOfWidth (0.8308f), proportionOfHeight (0.7237f), proportionOfWidth (0.1600f), proportionOfHeight (0.2368f));
    //[UserResized] Add your own custom resize handling here..
    //[/UserResized]
}

void VASTHeaderComponent::comboBoxChanged (juce::ComboBox* comboBoxThatHasChanged)
{
    //[UsercomboBoxChanged_Pre]
    //[/UsercomboBoxChanged_Pre]

    if (comboBoxThatHasChanged == c_Preset.get())
    {
        //[UserComboBoxCode_c_Preset] -- add your combo box handling code here..
        //[/UserComboBoxCode_c_Preset]
    }

    //[UsercomboBoxChanged_Post]
    //[/UsercomboBoxChanged_Post]
}

void VASTHeaderComponent::buttonClicked (juce::Button* buttonThatWasClicked)
{
    //[UserbuttonClicked_Pre]
    //[/UserbuttonClicked_Pre]

    if (buttonThatWasClicked == c_ReloadPresets.get())
    {
        //[UserButtonCode_c_ReloadPresets] -- add your button handler code here..
        myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();

        String lid = myProcessor->m_presetData.getCurPatchData().internalid;

        myProcessor->m_presetData.reloadPresetArray();

        int lindnex = myProcessor->m_presetData.getIndexInPresetArray(lid);
        if (lindnex >= 0)
            myProcessor->setCurrentProgram(lindnex);

        myEditor->vaporizerComponent->updateAll();
        myProcessor->requestUIPresetReloadUpdate();
        //[/UserButtonCode_c_ReloadPresets]
    }
    else if (buttonThatWasClicked == c_SavePreset.get())
    {
        //[UserButtonCode_c_SavePreset] -- add your button handler code here..
		myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();
		String m_UserPresetFolder = myProcessor->m_UserPresetRootFolder;
		String presetFilename = myProcessor->m_presetData.getCurPatchData().category + " " + myProcessor->m_presetData.getCurPatchData().presetname + ".vvp";
		File initialFile;

#ifdef JUCE_WINDOWS
		initialFile = File(m_UserPresetFolder + "\\" + presetFilename);
#else
		initialFile = File(m_UserPresetFolder + "/" + presetFilename);
#endif
		if ((!myProcessor->m_presetData.getCurPatchData().isFactory) && (!myProcessor->m_presetData.getCurPatchData().internalid.equalsIgnoreCase("init")) && (myProcessor->m_presetData.getCurPatchData().internalid != "")) {
			if (File(myProcessor->m_presetData.getCurPatchData().internalid).existsAsFile())
				initialFile = myProcessor->m_presetData.getCurPatchData().internalid;
		}

        savePreset(initialFile);
        //[/UserButtonCode_c_SavePreset]
    }
    else if (buttonThatWasClicked == c_PresetUp.get())
    {
        //[UserButtonCode_c_PresetUp] -- add your button handler code here..
		myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();
		int idx = 0;
		const VASTPresetElement* lcurPatchData = &myProcessor->m_presetData.getCurPatchData();
		int ll = myProcessor->m_presetData.getIndexInSearchArray(lcurPatchData->internalid);
		if (ll != -1)
		{
            if (ll < myProcessor->m_presetData.getSearchArray().size() - 1)
                ll++;
            else
                ll = 0;
			String intid = myProcessor->m_presetData.getSearchArray()[ll]->internalid;
			idx = myProcessor->m_presetData.getIndexInPresetArray(intid);
			vassert(idx >= 0);
			myProcessor->setCurrentProgram(idx);
		}
		else {
			idx = myProcessor->m_presetData.getCurPatchData().presetarrayindex;
			idx++;
			if (idx > myProcessor->getNumPrograms() - 1) idx = myProcessor->getNumPrograms() - 1;
			myProcessor->setCurrentProgram(idx);
		}
		//myEditor->vaporizerComponent->updateAll();
        //[/UserButtonCode_c_PresetUp]
    }
    else if (buttonThatWasClicked == c_PresetDown.get())
    {
        //[UserButtonCode_c_PresetDown] -- add your button handler code here..
		myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();
		int idx = 0;
		const VASTPresetElement* lcurPatchData = &myProcessor->m_presetData.getCurPatchData();
		int ll = myProcessor->m_presetData.getIndexInSearchArray(lcurPatchData->internalid);
		if (ll != -1)
		{
            if (ll > 0)
                ll--;
            else
                ll = myProcessor->m_presetData.getSearchArray().size() - 1;
			String intid = myProcessor->m_presetData.getSearchArray()[ll]->internalid;
			idx = myProcessor->m_presetData.getIndexInPresetArray(intid);
			vassert(idx >= 0);
			myProcessor->setCurrentProgram(idx);
		}
		else {
			idx = myProcessor->m_presetData.getCurPatchData().presetarrayindex;
			idx--;
			if (idx < 0) idx = 0;
			myProcessor->setCurrentProgram(idx);
		}
		//myEditor->vaporizerComponent->updateAll();
        //[/UserButtonCode_c_PresetDown]
    }
    else if (buttonThatWasClicked == c_Undo.get())
    {
        //[UserButtonCode_c_Undo] -- add your button handler code here..
		myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();
		bool success = myProcessor->doUndo();

        if (success == false) {
            AlertWindow::showMessageBoxAsync(AlertWindow::InfoIcon,
                "",
                TRANS("Could not undo last changes."), String(), c_Undo.get()); //empty is deprecated
        }
		myEditor->vaporizerComponent->updateAll();
        //[/UserButtonCode_c_Undo]
    }
    else if (buttonThatWasClicked == c_Redo.get())
    {
        //[UserButtonCode_c_Redo] -- add your button handler code here..
		myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();
		bool success = myProcessor->m_parameterState.undoManager->redo();
		if (success == false) {
			AlertWindow::showMessageBoxAsync(AlertWindow::InfoIcon,
				"",
				TRANS("Could not redo last changes."), String(), c_Redo.get()); //empty is deprecated
		}
		myEditor->vaporizerComponent->updateAll();
        //[/UserButtonCode_c_Redo]
    }
    else if (buttonThatWasClicked == c_InitPreset.get())
    {
        //[UserButtonCode_c_InitPreset] -- add your button handler code here..
		myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();
		myProcessor->setCurrentProgram(0); //this is async
        //[/UserButtonCode_c_InitPreset]
    }
    else if (buttonThatWasClicked == c_Randomize.get())
    {
        //[UserButtonCode_c_Randomize] -- add your button handler code here..
        myEditor->vaporizerComponent->getWaveTableEditorComponent()->stopWTRecording();
        myEditor->randomizePatch();
        myEditor->vaporizerComponent->updateAll();
        //[/UserButtonCode_c_Randomize]
    }

    //[UserbuttonClicked_Post]
    //[/UserbuttonClicked_Post]
}

//a page can't show the user's folder: a name is asked for, and the file goes there or to the browser's downloads
void VASTHeaderComponent::savePreset (const File& initialFile)
{
	auto* window = new AlertWindow(TRANS("Save preset"), TRANS("Two letters for the category, a space and the name, e.g. LD My Lead"), MessageBoxIconType::NoIcon, this);
	window->addTextEditor("name", initialFile.getFileNameWithoutExtension().trim());
	window->addButton(TRANS("Save"), 1, KeyPress(KeyPress::returnKey));
	window->addButton(TRANS("Download"), 2);
	window->addButton(TRANS("Cancel"), 0, KeyPress(KeyPress::escapeKey));
	window->enterModalState(true, ModalCallbackFunction::create([this, safe = SafePointer<Component>(this), window](int result) {
		const String name = File::createLegalFileName(window->getTextEditorContents("name").trim()).substring(0, 120);
		if (safe == nullptr || result == 0 || name.isEmpty())
			return;
		const File file = File(myProcessor->m_UserPresetRootFolder).getChildFile(name + ".vvp");
		if (result == 2) {
			myChooser = std::make_unique<FileChooser>(TRANS("Please specify name and location of the preset file you want to save ..."), file, "*.vvp");
			myChooser->launchAsync(FileBrowserComponent::saveMode | FileBrowserComponent::canSelectFiles, [this](const FileChooser& fileChooser) {
				File presetFile(fileChooser.getResult());
				if (presetFile != File()) {
					setNameFrom(presetFile);
					myProcessor->savePatchXML(&presetFile);
				}
			});
		}
		else if (file.existsAsFile())
			AlertWindow::showOkCancelBox(MessageBoxIconType::QuestionIcon, TRANS("Save preset"), TRANS("There is a preset with this name already. Do you want to replace it?"), TRANS("Replace"), TRANS("Cancel"), this,
				ModalCallbackFunction::create([this, safe, file](int ok) { if (safe != nullptr && ok != 0) writePreset(file); }));
		else
			writePreset(file);
	}), true);
}

void VASTHeaderComponent::setNameFrom (const File& presetFile)
{
	const String filename = presetFile.getFileNameWithoutExtension();
	VASTPresetElement lElem = myProcessor->m_presetData.getCurPatchData();
	const bool withCategory = filename.indexOfChar(' ') == 2;
	if (withCategory)
		lElem.category = filename.substring(0, 2);
	lElem.presetname = withCategory ? filename.substring(3).trim() : filename;
	myProcessor->m_presetData.exchangeCurPatchData(lElem);
}

void VASTHeaderComponent::writePreset (File presetFile)
{
	setNameFrom(presetFile);
	myProcessor->savePatchXML(&presetFile);
	myProcessor->m_presetData.reloadPresetArray();
	const int index = myProcessor->m_presetData.getIndexInPresetArray(presetFile.getFullPathName());
	if (index >= 0)
		myProcessor->setCurrentProgram(index);
	myEditor->vaporizerComponent->updateAll();
}

void VASTHeaderComponent::filesDropped (const juce::StringArray& filenames, int mouseX, int mouseY)
{
    //[UserCode_filesDropped] -- Add your code here...
    if (filenames.size() < 1)
        return;
    String filename = filenames[0];
    File presetfile = File(filename);
    if ((!presetfile.existsAsFile()) || (!presetfile.getFileExtension().equalsIgnoreCase(".vvp")))
        return;
    myProcessor->loadPresetFile(presetfile);
    //[/UserCode_filesDropped]
}

void VASTHeaderComponent::mouseDown (const juce::MouseEvent& e)
{
    //[UserCode_mouseDown] -- Add your code here...
	if (e.eventComponent == c_LabelLicense.get()) {
#ifdef VASTCOMMERCIAL
		l_veditor.reset(new VASTLicenseEditor(myProcessor, myEditor));
		l_veditor->setLookAndFeel(myEditor->getCurrentVASTLookAndFeel());
		l_veditor->setSize(600.f * myProcessor->getPluginScaleWidthFactor(), 350.f * myProcessor->getPluginScaleHeightFactor());
		l_veditor->setOpaque(true);

		Point<float> cPoint = myEditor->vaporizerComponent->getLocalPoint(c_LabelLicense.get(), Point<float>(0.f, 0.f));
		juce::Rectangle<int> newBounds = juce::Rectangle<int>(cPoint.getX(), cPoint.getY(), c_LabelLicense->getWidth(), c_LabelLicense->getHeight());


		myEditor->vaporizerComponent->addChildComponent(l_veditor.get());
		l_veditor->setCentreRelative(0.5f, 0.4f);
		l_veditor->setVisible(true);
        l_veditor->grabKeyboardFocus();
#endif
		//juce::CallOutBox::launchAsynchronously(l_veditor, newBounds, myEditor->vaporizerComponent);
	}
    //[/UserCode_mouseDown]
}



//[MiscUserCode] You can add your own definitions of your custom methods or any other code here...
bool VASTHeaderComponent::isInterestedInFileDrag(const juce::StringArray& filenames)
{
    if (filenames.size() < 1)
        return false;
    String filename = filenames[0];
    File presetfile = File(filename);
    if ((!presetfile.existsAsFile()) || (!presetfile.getFileExtension().equalsIgnoreCase(".vvp")))
        return false;
    return true;
}
//[/MiscUserCode]


//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="VASTHeaderComponent" componentName=""
                 parentClasses="public Component, public FileDragAndDropTarget"
                 constructorParams="AudioProcessorEditor *editor, AudioProcessor* processor"
                 variableInitialisers="myEditor((VASTAudioProcessorEditor*)editor), myProcessor((VASTAudioProcessor*)processor)"
                 snapPixels="8" snapActive="1" snapShown="1" overlayOpacity="0.330"
                 fixedSize="1" initialWidth="325" initialHeight="76">
  <METHODS>
    <METHOD name="mouseDown (const juce::MouseEvent&amp; e)"/>
    <METHOD name="filesDropped (const juce::StringArray&amp; filenames, int mouseX, int mouseY)"/>
  </METHODS>
  <BACKGROUND backgroundColour="ff323e44">
    <RECT pos="0 0 0M 0M" fill="linear: -46.769% -42.105%, 100.923% 105.263%, 0=ff212527, 1=ff0b0b0b"
          hasStroke="0"/>
  </BACKGROUND>
  <COMBOBOX name="c_Preset" id="c3c628918ce03fc3" memberName="c_Preset" virtualName="VASTComboPreset"
            explicitFocusOrder="0" pos="1.538% 39.474% 77.538% 23.684%" tooltip="Choose presets"
            editable="0" layout="33" items="" textWhenNonSelected="no preset"
            textWhenNoItems="no presets"/>
  <TEXTBUTTON name="c_ReloadPresets" id="2beb983bf4e05d5e" memberName="c_ReloadPresets"
              virtualName="" explicitFocusOrder="0" pos="34.154% 72.368% 16% 23.684%"
              tooltip="Reload presets from folder" buttonText="Reload" connectedEdges="0"
              needsCallback="1" radioGroupId="0"/>
  <TEXTBUTTON name="c_SavePreset" id="bcde0cceb53adcad" memberName="c_SavePreset"
              virtualName="" explicitFocusOrder="0" pos="1.538% 72.368% 16% 23.684%"
              tooltip="Save preset" buttonText="Save" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <TEXTBUTTON name="c_PresetUp" id="8f9bd8b448847d40" memberName="c_PresetUp"
              virtualName="" explicitFocusOrder="0" pos="89.846% 39.474% 9.231% 23.684%"
              tooltip="Preset Up (Shortcut PgUp)" buttonText="&gt;" connectedEdges="0"
              needsCallback="1" radioGroupId="0"/>
  <TEXTBUTTON name="c_PresetDown" id="b58b0ccbb24d70e6" memberName="c_PresetDown"
              virtualName="" explicitFocusOrder="0" pos="80.308% 39.474% 9.231% 23.684%"
              tooltip="Preset Down (Shortcut PgDwn)" buttonText="&lt;" connectedEdges="0"
              needsCallback="1" radioGroupId="0"/>
  <TEXTBUTTON name="c_Undo" id="d59a8914e3d9c513" memberName="c_Undo" virtualName=""
              explicitFocusOrder="0" pos="50.462% 72.368% 16% 23.684%" tooltip="Undo last change"
              buttonText="Undo" connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <TEXTBUTTON name="c_Redo" id="edd3483ee43ce979" memberName="c_Redo" virtualName=""
              explicitFocusOrder="0" pos="66.769% 72.368% 16% 23.684%" tooltip="Redo last undo"
              buttonText="Redo" connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <LABEL name="c_LabelLicense" id="a925086450924204" memberName="c_LabelLicense"
         virtualName="" explicitFocusOrder="0" pos="0.923% 15.789% 98.154% 11.842%"
         textCol="ff838d95" edTextCol="ff000000" edBkgCol="0" labelText="Free version"
         editableSingleClick="0" editableDoubleClick="0" focusDiscardsChanges="0"
         fontname="Syntax" fontsize="11.0" kerning="0.0" bold="0" italic="0"
         justification="36"/>
  <TEXTBUTTON name="c_InitPreset" id="54ad2f2aaf6eafff" memberName="c_InitPreset"
              virtualName="" explicitFocusOrder="0" pos="17.846% 72.368% 16% 23.684%"
              buttonText="Init" connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <TEXTBUTTON name="c_Randomize" id="9ec3048bf2785b4c" memberName="c_Randomize"
              virtualName="" explicitFocusOrder="0" pos="83.077% 72.368% 16% 23.684%"
              tooltip="Randomize preset" buttonText="Random" connectedEdges="0"
              needsCallback="1" radioGroupId="0"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif

//==============================================================================
// Binary resources - be careful not to edit any of these sections!

//[EndFile] You can add extra defines here...
//[/EndFile]

