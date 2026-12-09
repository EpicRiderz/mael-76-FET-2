#include "PluginEditor.h"
#include <cmath>

using juce::Colour;
using juce::Graphics;
using juce::Rectangle;

namespace
{
constexpr float kPi = juce::MathConstants<float>::pi;

juce::Font makeFont (float size, bool bold, float spacingPx = 0.0f)
{
    juce::Font f (juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain));
    if (spacingPx != 0.0f)
        f.setExtraKerningFactor (spacingPx / size);
    return f;
}

void centredText (Graphics& g, const juce::String& t, float x, float y, float size, bool bold, float spacing, Colour col)
{
    g.setFont (makeFont (size, bold, spacing));
    g.setColour (col);
    g.drawText (t, Rectangle<float> (260.0f, 24.0f).withCentre ({ x, y }), juce::Justification::centred, false);
}
} // namespace

// ------------------------------------------------------------------ Knob
void Knob::paint (Graphics& g)
{
    const auto c = getLocalBounds().toFloat().getCentre();
    const float R = (float) r + 12.0f;
    const float capR = R - 10.0f;
    auto circle = [&] (float rad, float dy = 0.0f)
    {
        return Rectangle<float> (rad * 2.0f, rad * 2.0f).withCentre ({ c.x, c.y + dy });
    };

    g.setColour (Colour (0xff7a463f));
    g.fillEllipse (circle (R + 4.0f));
    g.setColour (Colour (0xffe9b39b));
    g.fillEllipse (circle (R + 3.0f));
    {
        juce::ColourGradient bg (Colour (0xff2f1429), c.x, c.y, Colour (0xff12060f), c.x + R, c.y, true);
        bg.clearColours();
        bg.addColour (0.0, Colour (0xff12060f));
        bg.addColour (0.55, Colour (0xff12060f));
        bg.addColour (1.0, Colour (0xff2f1429));
        g.setGradientFill (bg);
        g.fillEllipse (circle (R));
    }
    {   // dotted bezel ring
        juce::Path ring, dashed;
        ring.addEllipse (circle (R - 1.0f));
        const float dash[] = { 2.0f, 3.0f };
        juce::PathStrokeType (2.0f).createDashedStroke (dashed, ring, dash, 2);
        g.setColour (Colour (0xffff7cb8));
        g.fillPath (dashed);
    }
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillEllipse (circle (capR, 6.0f));
    g.setColour (hot ? Colour (0xffc2166f) : Colour (0xffe6a9c8));
    g.fillEllipse (circle (capR));
    for (int i = 0; i < 72; ++i)   // knurled edge
    {
        const float a = (float) i * 2.0f * kPi / 72.0f;
        g.setColour (i % 2 != 0 ? juce::Colours::white.withAlpha (0.35f) : juce::Colours::black.withAlpha (0.22f));
        g.drawLine (c.x + (capR - 4.0f) * std::sin (a), c.y - (capR - 4.0f) * std::cos (a),
                    c.x + capR * std::sin (a), c.y - capR * std::cos (a), 1.3f);
    }
    g.setColour (hot ? Colour (0xff7a0b44) : Colour (0xffb46a92));
    g.drawEllipse (circle (capR + 1.0f), 2.0f);

    const float faceR = capR * 0.66f;
    {
        juce::ColourGradient fg (hot ? Colour (0xffffb3d9) : Colour (0xffffffff), c.x - faceR * 0.5f, c.y - faceR * 0.6f,
                                 hot ? Colour (0xff8c0a4b) : Colour (0xffc987ae), c.x + faceR, c.y + faceR, true);
        g.setGradientFill (fg);
        g.fillEllipse (circle (faceR));
        g.setColour (Colour (0x66320019));
        g.drawEllipse (circle (faceR), 1.0f);
    }

    const double prop = valueToProportionOfLength (getValue());
    const float angle = juce::degreesToRadians (-135.0f + 270.0f * (float) prop);
    g.saveState();
    g.addTransform (juce::AffineTransform::rotation (angle, c.x, c.y));
    const float ih = (float) r * 0.34f;
    const Rectangle<float> ind (c.x - 2.0f, c.y - capR + 4.0f, 4.0f, ih);
    g.setColour (juce::Colours::white.withAlpha (0.3f));
    g.fillRoundedRectangle (ind.expanded (2.0f), 3.0f);
    g.setColour (Colour (0xffffe3f0));
    g.fillRoundedRectangle (ind, 2.0f);
    g.restoreState();

    if (dim)
    {
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.fillEllipse (circle (R + 4.0f));
    }
}

// ------------------------------------------------------------------ PadButton
void PadButton::paintButton (Graphics& g, bool, bool down)
{
    const bool pressed = active || down;
    const float dy = pressed ? 4.0f : 0.0f;
    if (! pressed)
    {
        g.setColour (Colour (0xff170715));
        g.fillRoundedRectangle (Rectangle<float> (0.0f, 5.0f, 48.0f, 28.0f), 9.0f);
    }
    const Rectangle<float> face (0.0f, dy, 48.0f, 28.0f);
    if (active)
    {
        g.setColour (Colour (0x66ff4fa3));
        g.fillRoundedRectangle (face.expanded (3.0f), 11.0f);
        g.setGradientFill (juce::ColourGradient (Colour (0xffff7fbf), 0.0f, face.getY(), Colour (0xffe0338a), 0.0f, face.getBottom(), false));
    }
    else
    {
        g.setGradientFill (juce::ColourGradient (Colour (0xff5a2c55), 0.0f, face.getY(), Colour (0xff3a1a35), 0.0f, face.getBottom(), false));
    }
    g.fillRoundedRectangle (face, 9.0f);
    g.setFont (makeFont (12.0f, true, 1.0f));
    g.setColour (active ? juce::Colours::white : Colour (0xffff7cb8));
    g.drawText (getButtonText(), face, juce::Justification::centred, false);
}

// ------------------------------------------------------------------ PowerSwitch
void PowerSwitch::paintButton (Graphics& g, bool, bool)
{
    const bool on = getToggleState();
    const auto pill = Rectangle<float> (30.0f, 58.0f).withCentre (getLocalBounds().toFloat().getCentre());
    g.setColour (Colour (0xffe9b39b));
    g.fillRoundedRectangle (pill.expanded (2.0f), 17.0f);
    g.setColour (on ? Colour (0xffff4fa3) : Colour (0xfff3a6cb));
    g.fillRoundedRectangle (pill, 15.0f);
    const float ty = on ? pill.getY() + 4.0f : pill.getY() + 30.0f;
    const Rectangle<float> thumb (pill.getX() + 3.0f, ty, 24.0f, 24.0f);
    g.setGradientFill (juce::ColourGradient (Colour (0xffffffff), thumb.getX() + 8.0f, thumb.getY() + 7.0f,
                                             Colour (0xffe8a0c6), thumb.getRight(), thumb.getBottom(), true));
    g.fillEllipse (thumb);
}

// ------------------------------------------------------------------ Editor
MaelEditor::MaelEditor (MaelProcessor& p) : AudioProcessorEditor (&p), proc (p)
{
    for (auto* k : { &inK, &outK, &atK, &reK })
        addAndMakeVisible (*k);

    aIn  = std::make_unique<SA> (p.apvts, "input", inK);
    aOut = std::make_unique<SA> (p.apvts, "output", outK);
    aAtk = std::make_unique<SA> (p.apvts, "attack", atK);
    aRel = std::make_unique<SA> (p.apvts, "release", reK);

    static const char* ratioLabels[4] = { "20", "12", "8", "4" };
    static const int ratioIndex[4] = { 3, 2, 1, 0 };           // choice index: 0=4, 1=8, 2=12, 3=20
    static const char* meterLabels[4] = { "GR", "+8", "+6", "+4" };
    for (int i = 0; i < 4; ++i)
    {
        auto* rb = ratioB.add (new PadButton (ratioLabels[i]));
        addAndMakeVisible (rb);
        rb->onClick = [this, i] { setChoice ("ratio", ratioIndex[i]); };
        auto* mb = meterB.add (new PadButton (meterLabels[i]));
        addAndMakeVisible (mb);
        mb->onClick = [this, i] { setChoice ("meter", i); };
    }
    addAndMakeVisible (power);
    aPow = std::make_unique<BA> (p.apvts, "power", power);

    buildBackground();
    setResizable (false, false);
    setSize (1120, 280);   // last: resized() needs all children to exist
    startTimerHz (30);
}

MaelEditor::~MaelEditor() { stopTimer(); }

void MaelEditor::setChoice (const char* id, int index)
{
    if (auto* prm = proc.apvts.getParameter (id))
    {
        prm->beginChangeGesture();
        prm->setValueNotifyingHost (prm->convertTo0to1 ((float) index));
        prm->endChangeGesture();
    }
}

void MaelEditor::resized()
{
    if (ratioB.size() < 4 || meterB.size() < 4)
        return;
    inK.setBounds  (Rectangle<int> (124, 124).withCentre ({ 190, 128 }));
    outK.setBounds (Rectangle<int> (124, 124).withCentre ({ 410, 128 }));
    atK.setBounds  (Rectangle<int> (80, 80).withCentre ({ 560, 78 }));
    reK.setBounds  (Rectangle<int> (80, 80).withCentre ({ 560, 174 }));
    const int ys[4] = { 76, 110, 144, 178 };
    for (int i = 0; i < 4; ++i)
    {
        ratioB[i]->setBounds (650, ys[i], 48, 36);
        meterB[i]->setBounds (952, ys[i], 48, 36);
    }
    power.setBounds (1021, 120, 34, 62);
}

void MaelEditor::timerCallback()
{
    if (ratioB.size() < 4 || meterB.size() < 4)
        return;
    const int ratioChoice = (int) std::lround (proc.apvts.getRawParameterValue ("ratio")->load());
    const int meterChoice = (int) std::lround (proc.apvts.getRawParameterValue ("meter")->load());
    for (int i = 0; i < 4; ++i)
    {
        ratioB[i]->active = (3 - i) == ratioChoice;
        meterB[i]->active = i == meterChoice;
        ratioB[i]->repaint();
        meterB[i]->repaint();
    }
    const bool on = proc.apvts.getRawParameterValue ("power")->load() > 0.5f;
    if (on != powerOn)
    {
        powerOn = on;
        for (auto* k : { &inK, &outK, &atK, &reK }) { k->dim = ! on; k->repaint(); }
        repaint (1021, 69, 34, 34);
    }

    float target = -50.0f;
    if (on)
    {
        if (meterChoice == 0)   // gain reduction: rests at the right, swings left
            target = 50.0f - juce::jlimit (0.0f, 24.0f, proc.grDb.load()) / 24.0f * 100.0f;
        else                    // output level in VU; 0 VU reference rises with the +8/+6/+4 setting
        {
            const float ref = -18.0f + (float) (meterChoice == 1 ? 4 : meterChoice == 2 ? 2 : 0);
            const float vu = proc.outLevelDb.load() - ref;
            target = -50.0f + juce::jlimit (0.0f, 1.0f, (vu + 20.0f) / 23.0f) * 100.0f;
        }
    }
    needle += (target - needle) * 0.25f;
    repaint (726, 70, 204, 118);
}

void MaelEditor::buildBackground()
{
    background = juce::Image (juce::Image::ARGB, 1120, 280, true);
    Graphics g (background);

    {   // outer pink body
        juce::ColourGradient body (Colour (0xffffe0ee), 480.0f, 0.0f, Colour (0xffc23a82), 640.0f, 280.0f, false);
        body.addColour (0.5, Colour (0xfff27fb7));
        g.setGradientFill (body);
        g.fillRoundedRectangle (Rectangle<float> (0.0f, 0.0f, 1120.0f, 280.0f), 28.0f);
        g.setColour (juce::Colours::white.withAlpha (0.35f));
        g.drawRoundedRectangle (Rectangle<float> (1.0f, 1.0f, 1118.0f, 278.0f), 28.0f, 2.0f);
    }
    {   // rose-gold inner frame
        juce::ColourGradient fr (Colour (0xfff9d3bc), 16.0f, 14.0f, Colour (0xfff2bda3), 1104.0f, 266.0f, false);
        fr.addColour (0.28, Colour (0xffdc9582));
        fr.addColour (0.5, Colour (0xfffde3d0));
        fr.addColour (0.76, Colour (0xffc3736e));
        g.setGradientFill (fr);
        g.fillRoundedRectangle (Rectangle<float> (16.0f, 14.0f, 1088.0f, 252.0f), 20.0f);
    }
    {   // dark control panel with double rim
        const Rectangle<float> panel (44.0f, 40.0f, 1032.0f, 190.0f);
        g.setColour (Colour (0xff8f5049));
        g.fillRoundedRectangle (panel.expanded (4.0f), 26.0f);
        g.setColour (Colour (0xffedbfa8));
        g.fillRoundedRectangle (panel.expanded (2.0f), 24.0f);
        juce::ColourGradient pg (Colour (0xff4a2245), 0.0f, panel.getY(), Colour (0xff1c0b20), 0.0f, panel.getBottom(), false);
        pg.addColour (0.6, Colour (0xff25102a));
        g.setGradientFill (pg);
        g.fillRoundedRectangle (panel, 22.0f);
        const float sx[2] = { panel.getX() + 14.0f, panel.getRight() - 14.0f };
        const float sy[2] = { panel.getY() + 14.0f, panel.getBottom() - 14.0f };
        for (float x : sx)
            for (float y : sy)
            {
                g.setColour (Colour (0xffc98878));
                g.fillEllipse (Rectangle<float> (9.0f, 9.0f).withCentre ({ x, y }));
                g.setColour (Colour (0xffffe6d4));
                g.fillEllipse (Rectangle<float> (3.0f, 3.0f).withCentre ({ x, y }));
            }
    }
    {   // cherry-blossom tree growing from the frame
        juce::Path trunk;
        trunk.startNewSubPath (20.0f, 274.0f);
        trunk.cubicTo (22.0f, 220.0f, 14.0f, 180.0f, 22.0f, 130.0f);
        trunk.cubicTo (26.0f, 100.0f, 20.0f, 80.0f, 24.0f, 58.0f);
        g.setColour (Colour (0x55460a28));
        g.strokePath (trunk, juce::PathStrokeType (10.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded), juce::AffineTransform::translation (3.0f, 4.0f));
        g.setColour (Colour (0xff5a2a46));
        g.strokePath (trunk, juce::PathStrokeType (8.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (Colour (0xffd6a0b8).withAlpha (0.7f));
        g.strokePath (trunk, juce::PathStrokeType (1.6f), juce::AffineTransform::translation (-1.5f, 0.0f));
        juce::Path upper, lower;
        upper.startNewSubPath (24.0f, 58.0f);
        upper.cubicTo (50.0f, 26.0f, 110.0f, 24.0f, 190.0f, 28.0f);
        upper.cubicTo (250.0f, 32.0f, 300.0f, 22.0f, 350.0f, 26.0f);
        lower.startNewSubPath (21.0f, 268.0f);
        lower.cubicTo (60.0f, 260.0f, 100.0f, 266.0f, 150.0f, 256.0f);
        g.setColour (Colour (0xff4a2040));
        g.strokePath (upper, juce::PathStrokeType (4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.strokePath (lower, juce::PathStrokeType (4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        struct Blossom { float x, y, s; };
        static const Blossom blossoms[] = {
            { 60, 28, 1.3f }, { 95, 24, 1.5f }, { 135, 27, 1.4f }, { 175, 24, 1.5f }, { 215, 28, 1.3f }, { 255, 27, 1.5f },
            { 295, 24, 1.4f }, { 335, 26, 1.5f }, { 14, 200, 1.2f }, { 30, 150, 1.3f }, { 12, 110, 1.2f }, { 30, 80, 1.3f },
            { 18, 56, 1.5f }, { 60, 266, 1.1f }, { 100, 262, 1.2f }, { 140, 258, 1.1f }, { 40, 40, 1.4f } };
        const float off[5][2] = { { 0.0f, -3.6f }, { 3.4f, -1.1f }, { 2.1f, 2.9f }, { -2.1f, 2.9f }, { -3.4f, -1.1f } };
        for (const auto& b : blossoms)
        {
            for (const auto& o : off)
            {
                const auto rect = Rectangle<float> (6.4f * b.s, 6.4f * b.s).withCentre ({ b.x + o[0] * b.s, b.y + o[1] * b.s });
                g.setGradientFill (juce::ColourGradient (Colour (0xffffffff), rect.getX() + 2.0f * b.s, rect.getY() + 1.5f * b.s,
                                                         Colour (0xffe060a0), rect.getRight(), rect.getBottom(), true));
                g.fillEllipse (rect);
                g.setColour (Colour (0xffe57aae));
                g.drawEllipse (rect, 0.4f);
            }
            g.setColour (Colour (0xffc2166f));
            g.fillEllipse (Rectangle<float> (2.6f * b.s, 2.6f * b.s).withCentre ({ b.x, b.y }));
        }
    }
    {   // VU meter window
        const Rectangle<float> w (726.0f, 70.0f, 204.0f, 118.0f);
        g.setColour (Colour (0xff7a463f));
        g.fillRoundedRectangle (w.expanded (4.0f), 15.0f);
        g.setColour (Colour (0xffe9b39b));
        g.fillRoundedRectangle (w.expanded (3.0f), 14.0f);
        juce::ColourGradient vg (Colour (0xfffff6ea), w.getCentreX(), w.getBottom() + 20.0f, Colour (0xfff2a3c6), w.getCentreX(), w.getY(), true);
        vg.clearColours();
        vg.addColour (0.0, Colour (0xfffff6ea));
        vg.addColour (0.6, Colour (0xffffd9e8));
        vg.addColour (1.0, Colour (0xfff2a3c6));
        g.setGradientFill (vg);
        g.fillRoundedRectangle (w, 12.0f);
    }
}

void MaelEditor::drawLabels (Graphics& g)
{
    const Colour pink (0xffffc2dd);
    struct KnobLabels { const Knob* k; Rectangle<int> b; int cx, cy; bool big; };
    static const char* bigLabels[9] = { "\xE2\x88\x9E", "48", "36", "30", "24", "18", "12", "6", "0" };
    static const char* smallLabels[7] = { "1", "2", "3", "4", "5", "6", "7" };
    const KnobLabels defs[4] = { { &inK, {}, 190, 128, true }, { &outK, {}, 410, 128, true }, { &atK, {}, 560, 78, false }, { &reK, {}, 560, 174, false } };
    for (const auto& d : defs)
    {
        const int n = d.big ? 9 : 7;
        const float LR = (float) d.k->r + (d.k->r > 30 ? 26.0f : 21.0f);
        for (int i = 0; i < n; ++i)
        {
            const float th = juce::degreesToRadians (-135.0f + (float) i * 270.0f / (float) (n - 1));
            centredText (g, juce::String (juce::CharPointer_UTF8 (d.big ? bigLabels[i] : smallLabels[i])),
                         (float) d.cx + LR * std::sin (th), (float) d.cy - LR * std::cos (th), 11.0f, false, 0.0f, pink);
        }
    }
    centredText (g, "RATIO", 674, 60, 11, true, 2, pink);
    centredText (g, "METER", 976, 60, 11, true, 2, pink);
    centredText (g, "POWER", 1038, 208, 11, true, 2, pink);
    centredText (g, "INPUT", 190, 208, 11, true, 2, pink);
    centredText (g, "OUTPUT", 410, 208, 11, true, 2, pink);
    centredText (g, "ATTACK", 560, 127, 10, true, 2, pink);
    centredText (g, "RELEASE", 560, 224, 10, true, 2, pink);
    centredText (g, "MAEL76 LIMITING AMPLIFIER", 828, 208, 10, false, 2, pink);
    g.setFont (makeFont (13.0f, true, 3.0f));
    g.setColour (Colour (0xfff2a58f));
    g.drawText ("MAEL76", Rectangle<float> (80.0f, 42.0f, 200.0f, 20.0f), juce::Justification::centredLeft, false);
    centredText (g, "3ael on Spotify", 560, 250, 12, true, 2, Colour (0xff5a1f40));
}

void MaelEditor::drawMeter (Graphics& g)
{
    g.saveState();
    g.addTransform (juce::AffineTransform::translation (726.0f, 70.0f));
    g.reduceClipRegion (Rectangle<int> (0, 0, 204, 118));
    const float cx = 102.0f, cy = 112.0f;
    for (int i = 0; i <= 28; ++i)   // scale ticks along the arc
    {
        const float a = juce::degreesToRadians (-49.6f + (float) i * 99.2f / 28.0f);
        const bool red = i >= 22, major = i % 4 == 0;
        g.setColour (red ? Colour (0xffd81b7a) : Colour (0xff6b3a54));
        const float r0 = 80.0f - (major ? 8.0f : 4.0f), r1 = 80.0f;
        g.drawLine (cx + r0 * std::sin (a), cy - r0 * std::cos (a), cx + r1 * std::sin (a), cy - r1 * std::cos (a), major ? 2.0f : 1.2f);
    }
    centredText (g, "VU", 102, 96, 10, true, 0, Colour (0xff8a2c5e));
    g.setColour (Colour (0xff25102a));
    g.saveState();
    g.addTransform (juce::AffineTransform::rotation (juce::degreesToRadians (needle), cx, cy));
    g.drawLine (cx, cy, cx, 26.0f, 1.8f);
    g.restoreState();
    g.fillEllipse (Rectangle<float> (14.0f, 14.0f).withCentre ({ cx, cy }));
    g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.5f), 0.0f, 0.0f, juce::Colours::transparentWhite, 0.0f, 59.0f, false));
    g.fillRect (Rectangle<float> (0.0f, 0.0f, 204.0f, 59.0f));
    g.restoreState();
}

void MaelEditor::paint (Graphics& g)
{
    g.drawImageAt (background, 0, 0);
    drawLabels (g);
    drawMeter (g);
    // power lamp
    const Rectangle<float> lamp (1021.0f, 69.0f, 34.0f, 34.0f);
    g.setColour (Colour (0xff7a463f));
    g.fillEllipse (lamp.expanded (4.0f));
    g.setColour (Colour (0xffe9b39b));
    g.fillEllipse (lamp.expanded (3.0f));
    if (powerOn)
    {
        g.setColour (Colour (0x66ff4fa3));
        g.fillEllipse (lamp.expanded (8.0f));
        g.setGradientFill (juce::ColourGradient (Colour (0xffffffff), lamp.getX() + 12.0f, lamp.getY() + 10.0f, Colour (0xffff4fa3), lamp.getRight(), lamp.getBottom(), true));
    }
    else
        g.setGradientFill (juce::ColourGradient (Colour (0xffa0679a), lamp.getX() + 12.0f, lamp.getY() + 10.0f, Colour (0xff4a2447), lamp.getRight(), lamp.getBottom(), true));
    g.fillEllipse (lamp);
}
