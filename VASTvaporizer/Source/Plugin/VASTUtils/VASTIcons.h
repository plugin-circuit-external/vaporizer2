/*
The pictures of the buttons, drawn for this port on a field of 20 x 20
*/
#pragma once

#include "JuceHeader.h"

#define VAST_SVG(shapes) "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"20\" height=\"20\" viewBox=\"0 0 20 20\">" \
	"<rect width=\"20\" height=\"20\" fill=\"none\"/>" \
	"<g fill=\"none\" stroke=\"#ffffff\" stroke-width=\"1.6\" stroke-linecap=\"round\" stroke-linejoin=\"round\">" shapes "</g></svg>"
#define VAST_LINE(d) "<path d=\"" d "\"/>"
#define VAST_THIN(d) "<path d=\"" d "\" stroke-width=\"1\" stroke-opacity=\"0.55\"/>"
#define VAST_FILL(d) "<path d=\"" d "\" fill=\"#ffffff\" stroke-width=\"0.8\"/>"
#define VAST_WAVE(d) VAST_SVG(VAST_THIN("M2 10 H18") VAST_LINE(d))

namespace VASTIcons
{
	//files
	constexpr char load[] = VAST_SVG(VAST_LINE("M10 3 V11 M6.5 8 L10 11.5 L13.5 8") VAST_LINE("M3 12 V16.5 H17 V12"));
	constexpr char save[] = VAST_SVG(VAST_LINE("M10 11.5 V3.5 M6.5 6.5 L10 3 L13.5 6.5") VAST_LINE("M3 12 V16.5 H17 V12"));
	constexpr char folder_fill[] = VAST_SVG(VAST_FILL("M2.5 4.5 H8 L9.8 6.5 H17.5 V15.5 H2.5 Z"));
	constexpr char record[] = VAST_SVG("<circle cx=\"10\" cy=\"10\" r=\"7\"/><circle cx=\"10\" cy=\"10\" r=\"3.2\" fill=\"#ffffff\"/>");
	constexpr char close[] = VAST_SVG(VAST_LINE("M4.5 4.5 L15.5 15.5 M15.5 4.5 L4.5 15.5"));
	constexpr char to_editor[] = VAST_SVG(VAST_LINE("M2.5 10 H11 M8 6.5 L11.5 10 L8 13.5") VAST_LINE("M10.5 3.5 H17.5 V16.5 H10.5"));

	//editing
	constexpr char add[] = VAST_SVG(VAST_LINE("M4 3 V17") VAST_LINE("M12.5 5.5 V14.5 M8 10 H17"));
	constexpr char plus[] = VAST_SVG(VAST_LINE("M10 4 V16 M4 10 H16"));
	constexpr char minus[] = VAST_SVG(VAST_LINE("M3.5 4 V16 M10 4 V16 M16.5 4 V16") VAST_LINE("M7.5 7.5 L12.5 12.5 M12.5 7.5 L7.5 12.5"));
	constexpr char delete_[] = VAST_SVG(VAST_LINE("M3.5 5.5 H16.5 M8 5.5 V3.2 H12 V5.5") VAST_LINE("M5 5.5 L6 17 H14 L15 5.5 M8.5 8.5 V14 M11.5 8.5 V14"));
	constexpr char cut[] = VAST_SVG("<circle cx=\"5.5\" cy=\"15\" r=\"2.2\"/><circle cx=\"14.5\" cy=\"15\" r=\"2.2\"/>" VAST_LINE("M6.7 13.1 L13.5 3 M13.3 13.1 L6.5 3"));
	constexpr char copy[] = VAST_SVG(VAST_LINE("M3 3 H11.5 V13 H3 Z") VAST_LINE("M14 7 H17 V17 H8.5 V15.5"));
	constexpr char paste[] = VAST_SVG(VAST_LINE("M7 4.5 H4 V17 H16 V4.5 H13 M7 3 H13 V6 H7 Z") VAST_LINE("M10 8.5 V14 M7.5 11.7 L10 14.2 L12.5 11.7"));
	constexpr char duplicate[] = VAST_SVG(VAST_LINE("M3 6 H8 V14 H3 Z M12 6 H17 V14 H12 Z") VAST_LINE("M5.5 3 H14.5 M14.5 3 L13 1.8 M14.5 3 L13 4.2"));
	constexpr char select_all[] = VAST_SVG("<rect x=\"3\" y=\"3\" width=\"14\" height=\"14\" stroke-dasharray=\"2.4 2.4\"/>" VAST_FILL("M7 7 H13 V13 H7 Z"));
	constexpr char apply[] = VAST_SVG(VAST_LINE("M3.5 10.5 L8 15 L16.5 5"));
	constexpr char generate[] = VAST_SVG(VAST_LINE("M2.5 10 Q4.2 3 6 10 T9.5 10") VAST_LINE("M12 5 H17.5 M12 10 H17.5 M12 15 H17.5"));

	//values
	constexpr char invert[] = VAST_SVG(VAST_THIN("M2 10 H18") VAST_LINE("M6 8 V3 M3.7 5.2 L6 2.8 L8.3 5.2 M14 12 V17 M11.7 14.8 L14 17.2 L16.3 14.8"));
	constexpr char reverse[] = VAST_SVG(VAST_THIN("M10 2 V18") VAST_LINE("M8 6 H3 M5.2 3.7 L2.8 6 L5.2 8.3 M12 14 H17 M14.8 11.7 L17.2 14 L14.8 16.3"));
	constexpr char normalize[] = VAST_SVG(VAST_LINE("M3 3 H17 M10 16.5 V6 M6.8 9 L10 5.8 L13.2 9"));
	constexpr char normalize2[] = VAST_SVG(VAST_LINE("M3 17 H17 M10 3.5 V14 M6.8 11 L10 14.2 L13.2 11"));
	constexpr char normalize3[] = VAST_SVG(VAST_LINE("M3 2.8 H17 M3 17.2 H17") VAST_LINE("M10 5.5 V14.5 M7.5 8 L10 5.5 L12.5 8 M7.5 12 L10 14.5 L12.5 12"));
	constexpr char ramp[] = VAST_SVG(VAST_LINE("M3 16 L17 4"));
	constexpr char ramp_connect[] = VAST_SVG("<circle cx=\"4\" cy=\"15.5\" r=\"1.8\"/><circle cx=\"16\" cy=\"4.5\" r=\"1.8\"/>" VAST_LINE("M5.4 14.2 L14.6 5.8"));
	constexpr char rampconnect[] = VAST_SVG("<circle cx=\"4\" cy=\"15.5\" r=\"1.8\"/><circle cx=\"16\" cy=\"4.5\" r=\"1.8\"/>" VAST_LINE("M5.4 14.2 L14.6 5.8"));
	constexpr char arc_connect[] = VAST_SVG("<circle cx=\"4\" cy=\"15.5\" r=\"1.8\"/><circle cx=\"16\" cy=\"4.5\" r=\"1.8\"/>" VAST_LINE("M4 13.6 Q4.5 5 14.1 4.5"));
	constexpr char zero_find[] = VAST_SVG(VAST_THIN("M2 10 H18") VAST_LINE("M3 15 Q6 15 10 10 T17 5") "<circle cx=\"10\" cy=\"10\" r=\"2.6\"/>");

	//view
	constexpr char zoom_in[] = VAST_SVG("<circle cx=\"8.5\" cy=\"8.5\" r=\"5.5\"/>" VAST_LINE("M12.7 12.7 L17 17 M8.5 6 V11 M6 8.5 H11"));
	constexpr char zoom_out[] = VAST_SVG("<circle cx=\"8.5\" cy=\"8.5\" r=\"5.5\"/>" VAST_LINE("M12.7 12.7 L17 17 M6 8.5 H11"));
	constexpr char arrow_right_corner[] = VAST_SVG(VAST_LINE("M11 3.5 H16.5 V9 M16.5 3.5 L10.5 9.5 M9 16.5 H3.5 V11 M3.5 16.5 L9.5 10.5"));
	constexpr char sidepanel[] = VAST_SVG(VAST_LINE("M3 4 H17 V16 H3 Z") VAST_FILL("M12 4 H17 V16 H12 Z"));

	//to drag effects, rows of the matrix and modulation sources
	constexpr char move_grabber[] = VAST_SVG(VAST_LINE("M4 6 H16 M4 10 H16 M4 14 H16"));
	constexpr char dragdrop[] = VAST_SVG(VAST_FILL("M10 1.8 L12.6 5 H7.4 Z M10 18.2 L7.4 15 H12.6 Z M1.8 10 L5 7.4 V12.6 Z M18.2 10 L15 12.6 V7.4 Z") VAST_LINE("M10 5 V15 M5 10 H15"));
	constexpr char dragdrop_over[] = VAST_SVG(VAST_FILL("M10 1 L13.2 5 H6.8 Z M10 19 L6.8 15 H13.2 Z M1 10 L5 6.8 V13.2 Z M19 10 L15 13.2 V6.8 Z") VAST_LINE("M10 5 V15 M5 10 H15"));

	//one cycle each
	constexpr char waves_sine[] = VAST_WAVE("M2 10 C4.9 1.3 7.1 1.3 10 10 S15.1 18.7 18 10");
	constexpr char waves_halfsine[] = VAST_WAVE("M2 15 C5 2 15 2 18 15");
	constexpr char waves_triangle[] = VAST_WAVE("M2 10 L6 4 L14 16 L18 10");
	constexpr char waves_saw[] = VAST_WAVE("M2 10 L10 4 V16 L18 10");
	constexpr char waves_ramp[] = VAST_WAVE("M2 16 L18 4 V16");
	constexpr char waves_square[] = VAST_WAVE("M2 10 V4 H10 V16 H18 V10");
	constexpr char waves_sinc[] = VAST_WAVE("M2 10 Q3.5 13 5 10 T7.4 10 Q10 -5.5 12.6 10 T15 10 T18 10");
	constexpr char waves_random[] = VAST_WAVE("M2 10 L3.8 5 L5.4 13 L7 8 L8.8 16 L10.6 4 L12.4 12 L14 7 L16 14 L18 10");
	constexpr char waves_samplehold[] = VAST_WAVE("M2 12 H5.2 V6 H8.4 V15 H11.6 V8 H14.8 V4 H18");
	constexpr char waves_zeros[] = VAST_SVG(VAST_LINE("M2 10 H18"));

	//for buttons that take an image and give it their colour
	inline juce::Image getImage(const char* svg) {
		juce::Image image(juce::Image::ARGB, 64, 64, true);
		juce::Graphics g(image);
		if (const auto xml = juce::parseXML(svg))
			if (const auto drawable = juce::Drawable::createFromSVG(*xml))
				drawable->drawWithin(g, image.getBounds().toFloat(), juce::RectanglePlacement::centred, 1.f);
		return image;
	}
}


//the names that the original's components use
#define VAST_ICON_AS(component, name, icon) \
	const char* component::name##_svg = VASTIcons::icon; \
	const int component::name##_svgSize = int(sizeof(VASTIcons::icon) - 1);
#define VAST_ICON(component, name) VAST_ICON_AS(component, name, name)
