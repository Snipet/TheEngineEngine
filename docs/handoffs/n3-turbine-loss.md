# N3: what a turbocharger's turbine takes from the exhaust's firing tone, from measurements (31 Dec)

The lead's question of 10:49 UTC, after N1's page (`n1-turbo-air.md`): the turbo costs `first.json`'s exhaust 14 dB in the 125 Hz band, floored. Is that inside what real turbines do?
Sources only: nothing of the simulator was run, and no mend is proposed. **Values off a printed curve are my reading by eye, good to about 1 dB.**

## 1. In short

- **Two different things are called a turbine's loss.** One is its **transmission loss**: the wave that arrives against the wave that leaves, in one running turbine. The other is what a listener has:
  **the same engine with and without a turbo.** N1's 14 dB is the second kind.
- **Transmission loss at the firing frequency, measured: 5 to 13 dB** on car turbines at work. A two litre four with a fixed housing: **some 6 to 13 dB at 3000 rpm (100 Hz) and at 6000 (200 Hz)**.
  Only a variable turbine with its vanes nearly shut goes higher, to some 17, and that is a checked model's figure.
- **With and without, measured: 2 dB in the firing band**, 4.5 dB(A) overall, on the one pair of sister engines I found. A design rule allows 6 dB overall.
- **So 14 dB is not inside.** As a transmission loss it is a little over the top of the range for a fixed housing. As a with-and-without figure it is far over the one pair measured.
  N1's blown engine also makes twice the torque, so its turbine is given more to pass on, and must be taking more than the 14.
- **What this does not settle:** one pair of 14 litre truck diesels is thin evidence for a two litre four; pipes tuned for one engine and not the other move such a figure by several dB.
  The straight test is in section 5.

## 2. Transmission loss, measured on running turbines

| who, what, how | state | loss downstream, 100 to 300 Hz |
|---|---|---|
| **Tiikoja, Rämmal, Åbom, Bodén, SAE 2011-01-1525**, fig. 11. Garrett GT1749V, variable vanes; cold rig, loudspeakers, up to 1600 Hz. **Read whole** (reprinted in Tiikoja's thesis, Tallinn 2014) | vanes shut, pressure ratio 1.5 to 3.3 | 11 to 13 dB |
| the same | vanes half or fully open, 1.4 to 1.9 | 5 to 7.5 |
| the same, and a GT1752 with a fixed housing | no flow, wheel still | 1 to 3 |
| **Kabral et al., ETC2017-363**, fig. 5. The twin-scroll turbine of a BMW petrol six; cold rig, 0.2 kg/s, 80 to 2250 Hz. **Read whole** | gate nearly shut, ratio 1.78 | 11 to 13 at 80 to 150 Hz, some 15 at 300 |
| the same | gate wide open, ratio 1.18 | 7 to 9 at 80 to 150 Hz, some 11 at 300 |
| **Soler Blanco, thesis, Valencia 2020**, ch. 5, fig. 5.16. A variable turbine, one entry. A model, checked against six pulsed runs at 1500 to 3500 rpm of a four. **Those chapters read** | ratio 2; vanes 10, 40, 90 % open | some 14 to 15, 11 to 12, 8 to 9 |
| the same, over all ratios from 1.1 to 2.6 | vanes 10, 40, 90 % open | 11 to 17, 9 to 13, 6 to 12 |
| the same thesis, ch. 3, figs. 3.15 and 3.16. A twin-scroll turbine, strong pulses into ONE scroll, cold and hot | 48 runs, 90,000 to 150,000 rpm | the pulse's height leaves at 0.09 to 0.43 of itself: 21 to 7 dB |

- **On frequency:** flat up to some 400 to 600 Hz, as the first paper says, then rising to a peak of 20 to 35 dB near 1 kHz. So the low orders are what a turbine passes best.
- **On load:** the first paper finds the loss growing with the flow. The Valencia model finds it greatest at a ratio of 1.4 to 1.6 and 1 to 4 dB LESS by 2.6. These disagree; the turbine's opening matters more than either.
- **The gate open costs less:** 4 dB less loss in the one test of it.
- **Hot or cold:** ch. 3 finds both in the same range. The rigs' tones are small (under 1 % of the pressure); an engine's are not, and ch. 3 says its pulses were beyond the linear.
- **The last row is not a four's case.** One scroll pulses and the other runs steady, so half the outlet's flow carries no pulse. It reads high for an engine whose every pulse goes through one housing.
- **Not used:** the first paper's fig. 13 has more curves, among them the fixed GT1752 at work, but it mixes compressors with turbines and I could not tell which is which.

**A check of my own, by arithmetic.** For a wave long against the turbine, passing a choked throat with a steady outlet: at a pressure ratio of 2 and an outlet at Mach 0.2 the loss of power is 14 dB between equal pipes, 11 into an outlet of twice the area.
At Mach 0.3 it is 10 and 7; at Mach 0.1, 20 and 17. So the law gives the measured size, and **the outlet pipe's speed is a strong lever**: a wide, slow outlet raises the loss. A real turbine is not choked all through a pulse, so this is the high side.

## 3. The same engine with and without

- **DOT-TSC-OST-74-5, "Noise control handbook for diesel-powered vehicles" (1974), fig. 4.3 and p. 66. Those pages read.** Unmuffled exhausts at 50 ft, 2100 rpm, firing at 105 Hz.
  Cummins NHC-250 (unblown) against NTC-350 (turbocharged):

| octave band, Hz | 63 | **125** | 250 | 500 | 1000 | 2000 | 4000 | 8000 |
|---|---|---|---|---|---|---|---|---|
| unblown | 89 | **100.5** | 94.5 | 92.5 | 90 | 97.5 | 93 | 84 |
| turbocharged | 85 | **98.5** | 93.5 | 89.5 | 88 | 91 | 88 | 77.5 |
| less by | 4 | **2** | 1 | 3 | 2 | 6.5 | 5 | 6.5 |

  - **The firing band loses the least and the high bands the most: the other way about from our `first.json`**, which loses 14 dB at 125 Hz and gains 2 to 4 above 1 kHz.
  - The book gives 4.5 dB(A) overall, and says that with mufflers fitted the difference seemed to be gone. It does not state the load. By their names 350 hp against 250; I take them for sisters of one size from a truck registry, not from the maker.
  - The same figure has a third engine, Mack's turbocharged ENDT-675: 89.5 dB in that band, 11 under the unblown Cummins. It is another engine, so not a pair, but it shows the spread.
- **UFC 3-450-02 (US Army), eq. 2-3 and its text, read:** 6 dB off the overall level for a turbo, because it "takes energy out of the discharge gases". The octave split is the same table for blown and unblown, so 6 dB in the firing band too. A rule, not a measurement.
- **A silencer maker's allowance for a turbo:** I found none with a figure.
- **No measured pair for a car's petrol engine was found.**

## 4. What I could not read whole

- **Peat, Torregrosa, Broatch and Fernández, J. Sound Vib. 295 (2006) 60-75,** the paper N1 names: not even its abstract. Others say of it that the loss varies with flow and pressure ratio, mainly upstream. **SAE 2010-01-1424 is not Peat's:** it is Rämmal, Åbom, Tiikoja and Bodén, on the KTH rig; abstract only.
- **An earlier paper of Peat's (Loughborough) read whole:** a model, not a measurement, for a 12 litre diesel at 1000 to 1500 rpm. Its figure runs from 0 to 10 dB. It says it is unproven.
- **Ruppert et al., SAE 2019-01-1488,** abstract: four turbochargers, gate and vanes varied; the low band's loss "increasing considerably with mass flow and pressure ratio". No figures. It would be the best to buy.
- **Veloso et al., SAE 2012-01-1560,** abstract only. KTH's own thesis server refuses automatic downloads; I left it alone.

## 5. For N4 and G

1. **The two sorts must not be crossed.** The table of section 2 is to be held against the simulator's own transmission loss: the forward wave just before `first.json`'s turbine and just after it, at the firing frequency, at 3000 and 6000 rpm floored. N1's tailpipe pair is to be held against section 3. I can run the first if asked.
2. **If the housing itself reads 6 to 13 dB,** the turbine is right, and the rest of the 14 is elsewhere: the pipes after it, or the unblown engine being loud on pipes sized for the turbo. **If it reads well over 13,** the housing passes too little.
3. **The high bands are the second clue.** The one pair measured loses 5 to 6 dB from 2 to 8 kHz, where ours gains. N1's item 4 (the hiss) and this point the same way.

## Sources
- Tiikoja's thesis with SAE 2011-01-1525: https://digikogu.taltech.ee/en/Download/f817b3ba-f185-4a4d-aeff-f059e315c995
- Kabral et al.: https://www.euroturbo.eu/paper/ETC2017-363.pdf
- Soler Blanco: https://riunet.upv.es/handle/10251/141609
- DOT-TSC-OST-74-5: https://ntlrepository.blob.core.windows.net/lib/50000/50200/50222/DOT-TSC-OST-74-05.pdf
- UFC 3-450-02, the page read: https://buildingcriteria2.tpub.com/ufc_3_450_02/ufc_3_450_020017.htm
- Peat, Elsari, Dequand: https://academy.edu.ly/ar/publications/77/download-file
- SAE 2010-01-1424, 2012-01-1560, 2019-01-1488: abstracts, through OpenAlex and SAE's pages
