# MAEL76: 1176-stijl compressor (VST3)

Dit project bevat de plugin-broncode (DSP + interface van je MAEL76-design) en een script waarmee GitHub
de Windows-VST3 voor je bouwt. Je hoeft niets te installeren.

## Optie A: gratis laten bouwen door GitHub (aanbevolen, ca. 10 minuten)
1. Maak een gratis account op github.com en maak een nieuwe repository (bijv. `mael76`, mag private).
2. Upload de INHOUD van deze map (Source, CMakeLists.txt, .github, README.md). Let op: de map `.github` moet mee.
   Op de GitHub-pagina: "Add file" > "Upload files", sleep alles erin, "Commit changes".
   Komt `.github` er niet mee (verborgen map)? Kies dan "Add file" > "Create new file", typ als naam
   `.github/workflows/build.yml` en plak de inhoud van het bestand `build.yml` uit deze zip.
3. Ga naar het tabblad **Actions**. Het script "Build MAEL76 VST3 (Windows)" start vanzelf
   (anders: klik erop > "Run workflow"). Het duurt ongeveer 5 tot 10 minuten.
4. Klik op de afgeronde run en download onderaan bij **Artifacts** het bestand `MAEL76-vst3-windows`.
5. Pak het uit. Je krijgt een map `MAEL76.vst3`. Kopieer die hele map naar
   `C:\Program Files\Common Files\VST3\` en scan opnieuw in REAPER.

Als de build rood wordt: open de run, kopieer de foutmelding (de regels met "error") en stuur die naar mij.
Ik pas de code dan aan. Ik kon de build hier zelf niet draaien, dus een eerste compilatiefout is mogelijk.

## Optie B: zelf bouwen
Installeer Visual Studio 2022 (Desktop development with C++) en CMake, en voer uit in deze map:

    cmake -B build
    cmake --build build --config Release --target MAEL76_VST3

Resultaat: `build\MAEL76_artefacts\Release\VST3\MAEL76.vst3`

## Wat er nu in zit
- Compressor-model v1: compressiecurve per ratio (4, 8, 12, 20), attack en release, gemeten aan jouw UAD-plugin.
- Interface naar jouw MAEL76-design: knoppen, ratio- en meterknoppen, VU-meter, power.
- Stereo-linked detectie.

## Wat nog NIET klopt (komt na de fase 4-metingen)
- Input- en outputknop: het echte verloop (dB per stand) is nog een tijdelijke aanname.
- Geen verzadiging/harmonische vervorming.
- Attack/release zijn gefit op standen 1, 4 en 7; de tussenstanden zijn geinterpoleerd.
- De VU-meter-uitslag (GR en +4/+6/+8) is mijn eigen invulling.
- Het lettertype is niet Space Grotesk (geen lettertype ingebouwd).

## Licentie
JUCE is gratis voor persoonlijk/open-source gebruik; verkoop of verspreiding van de plugin vraagt
een JUCE-licentie (zie juce.com/juce-8-licence).
