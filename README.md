# Well Level Sensor

A small solar sensor that you can print and build yourself. It sits on the cover of a well or borewell and measures how high the water stands, with a bought steel level sender that hangs in the water on its own cable. It warns when the water stays low. It sends by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).
>
> Have someone qualified check the fixing before you use it.

> [!WARNING]
> **Nobody climbs into a well for this, and nobody leans over an open one.** The air in a well can kill within minutes, without any smell or warning. The sensor is made to be fitted from the top, on a solid cover. If something or somebody falls in, do not go after it: call people who are trained and equipped for wells, or the emergency services.

## What it does

- **Looks at the water every 5 minutes** and reports every 15: the level in percent, and how far down the water is.
- **Warns when the water stays low.** The first setting is below 20% for 15 minutes, so that a short run of the pump does not set it off. It also tells when the water is back.
- **Works to 30 m below the cover.** The sender can hang that deep. How much rise of water it can follow depends on the sender you buy: 5 m for the one in our parts list, more with others. See [Choosing the sender](#choosing-the-sender).
- **Notices a cut cable** or a dead sender, and says so instead of showing a wrong level.
- **Only bought parts are in the water:** the stainless steel sender and its cable. No printed part reaches the water.
- **Made so that parts cannot follow each other into the well.** The plate is four times as wide as the hole, and holds the cable before the sender goes in.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  P[Level sender in the water] -- cable --> A[Solar case on the cover]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Is your well suitable?](#is-your-well-suitable) · [Choosing the sender](#choosing-the-sender) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Fitting it to the well](#fitting-it-to-the-well) · [Setting it up](#setting-it-up) · [Check it](#check-it) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the well level sensor on a well cover: the solar case on its stand, the plate that closes the hole, the cable held by its gland, and the steel sender hanging in the water](docs/images/cutaway.png)

![Exploded view of the well level sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model, with the cable shown short and the hand-wired boards inside. Small details on the bought parts are simplified, and yours may look different.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## How it works

The sender feels the weight of the water above it. Each metre of water adds about 9.8 kPa. A thin tube inside its cable lets it feel the air pressure too, so the weather does not change the reading.

It answers with a current: 4 mA with no water above it, and 20 mA at the top of its range. A current does not weaken along a long cable. The sender needs 12 V or more, so the program switches on a small step-up board that gives 15 V, waits until the current holds still, and switches it off again. That should take under a second, and never more than three. The current passes through a 100 Ω resistor, and the XIAO reads the voltage across it: 0.4 to 2 V.

A current below 3.6 mA or above 21 mA cannot come from a healthy sender in its range. After two such looks in a row the sensor reports a fault.

## Is your well suitable?

The sensor needs a **solid cover or cap**, at least 150 mm across around the hole: a concrete slab, a steel plate, or a borewell cap that has room for it. Many borewell caps do not.

- **An open well, or one with only a grille,** needs a proper cover first, fitted by people who do that work. Do not put the sensor on a plank or a loose sheet.
- **The cover must stay able to carry people** after a 35 mm hole is made in it. For a concrete slab, ask a builder where to drill, away from its edges and its steel.
- **A borewell** also needs room for the sender beside the pump's pipe. Have the pump installer fit a separate narrow pipe for the sender, with holes near its lower end, so that the cable cannot wind around the pump's pipe or cable.
- **Never leave a well or a borewell open**, not even for a few minutes. Children have fallen into both.

## Choosing the sender

Buy a **submersible level sender** (also called a hydrostatic or throw-in level transmitter) with **two wires, 4 to 20 mA, a supply range that includes 12 to 15 V, a stainless steel 316L body, and a vented cable** of up to 8 mm.

| What to choose | How |
|---|---|
| **Cable length** | From the cover down to where the sender hangs, and about 1 m more. In one piece: do not join a cable that hangs in a well. At most 30 m here |
| **Range** | More than the **highest** water you can ever have above the sender, also after heavy rain. 0 to 5 m, 0 to 10 m or 0 to 20 m of water are common |
| **Where it hangs** | Below the lowest water you want to see, and at least 0.5 m above the bottom, out of the mud |
| **Width** | Under 32 mm, to pass the 35 mm hole |

For example, a well is 18 m deep. In summer the water stands at 16 m, and after the rains at 9 m. Hang the sender at 17 m on 18 m of cable. Up to 8 m of water can stand above it, so take the 0 to 10 m range.

Our parts list has a DFRobot KIT0139: 0 to 5 m of water, **with only 5 m of cable**, so it suits a shallow well or a trial. For a deeper well, order a sender with the range and the cable length you need. We saw one for 0 to 10 m listed at about ₹12,500.

**Drinking water: not confirmed.** Stainless steel 316L is widely used for drinking water, but we found no drinking water certificate for this sender, its seals or its cable. **If people drink from the well, ask the seller for a certificate for all three before you buy, and do not hang it in the well without one.**

## Parts and cost

With the 5 m sender it costs about **₹8,650**, of which the sender is about ₹5,650. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. Making the hole or a new cover comes on top. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,065** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| MT3608 step-up board, adjustable ([Robocraze](https://robocraze.com/products/mt3608-dc-dc-boost-module-2v-24v)) | 1 | 35 |
| SS8550 transistor, the 25 V 1.5 A kind ([Quartz Components](https://quartzcomponents.com/collections/newest-products/products/ss8550-pnp-transistor-1-5a)) | 1 | 3 |
| BC547 transistor | 1 | 2 (est.) |
| Resettable fuse, 50 mA, 60 V, such as RXEF005 | 1 | 30 (est.) |
| P6KE18A surge diode. The two-way [P6KE18CA](https://www.dnatechindia.com/electronic_components_ic/tvs-diode-p6ke18ca-buy-in-india.html) also works, either way round | 1 | 5 |
| Resistors 100 Ω 1%, 470 Ω, 10 kΩ (2), 47 kΩ, 100 kΩ; capacitor 100 nF | | 15 (est.) |
| **Level sender**, DFRobot KIT0139, 0 to 5 m, 5 m cable ([Tanotis](https://www.tanotis.com/products/dfrobot-kit0139-liquid-level-transmitter-throw-in-type-arduino-uno-r3-board-gravity-series)) | 1 | **5,654** |
| **Fixing to the cover** | | **230** |
| PG9 nylon cable gland, 4 to 8 mm ([Flyrobo](https://www.flyrobo.in/pg9-waterproof-ip68-nylon-plastic-cable-gland-connector)) | 1 | 14 |
| EPDM rubber sheet, 2 mm, 150 × 150 mm | 1 | 80 (est.) |
| Stainless screws for the cover and the stand, wall plugs, 3 m of outdoor cord, outdoor cable ties | | 136 (est.) |
| **Printing and assembly** | | **700 (est.)** |
| ASA filament, about 250 g; small screws as below; neutral-cure silicone, foam tape and soft foam that do not conduct, insulating tape, thin wire, heat-shrink | | 700 |

**Screws**, all stainless steel:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 4 | Hood |
| M2.5 × 12 mm countersunk, with plain nuts | 4 | Sunshade to hood |
| M2.5 × 14 mm pan head | 4 | Stand to base, from below. Longer ones can come through beside the battery |
| 4 × 20 mm pan head, for plastic | 4 | Stand to plate. Longer ones can break through the plate. If one touches the bottom before its head is down, put a thin washer under the head |
| 5 mm pan head | 4 | Plate to the cover. 5 × 50 mm with wall plugs for concrete, or M5 × 20 mm into threads in steel at least 4 mm thick. No countersunk heads: they can split the plate |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. The two 3MF files hold everything on two plates of 256 × 256 mm, with the settings below: [plate 1](hardware/printed_parts_plate_1.3mf) and [plate 2](hardware/printed_parts_plate_2.3mf). [The STEP file](hardware/well_sensor.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `well_plate` | 1 | **6, 50%** | Closes the hole and holds the cable. 140 mm across. Prints upside down |
| `stand` | 1 | **6, 50%** | Carries the case. Prints lying on its back, so that its layers run around the bends |
| `base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors. This base has an 8.5 mm cable hole, so do not take one from another sensor |
| `hood` | 1 | 4, 20% | |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle, 0.2 mm layers and ASA, which stands the sun. The plate and the stand carry the load, so do not print them with fewer walls or less infill, and do not use one whose layers come apart.

**Cut the gasket** from the rubber sheet: a disc of 140 mm with a 38 mm hole in the middle. Lay the printed plate on it to mark the four screw holes, and punch them 6 mm wide.

## Wiring

There are two ways to build it: wire it by hand as shown here, or use the [circuit board](#circuit-board). The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. They would spoil the reading.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery socket's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder a wire to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

If the pin is not cut, the sensor should report `sensor_fault` and no level. We checked that by calculation only.

### Connections

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad, and SS8550 emitter (E) |
| Battery −, through the plug | XIAO BAT− pad |
| 10 kΩ | Between SS8550 base (B) and emitter |
| SS8550 base | 470 Ω, then BC547 collector (C) |
| SS8550 collector (C) | Step-up board VIN+ |
| D6 | 10 kΩ, then BC547 base (B) |
| 100 kΩ | Between BC547 base and GND |
| BC547 emitter (E) | GND |
| Step-up board VIN− and VOUT− | GND |
| Step-up board VOUT+ | Resettable fuse, then the sender's + wire, often red |
| P6KE18A, striped end | Sender's + wire, after the fuse |
| P6KE18A, plain end | GND |
| Sender's − wire, often black | 100 Ω, then GND |
| Sender's − wire | 47 kΩ, then the wire on D0 |
| 100 nF | Between D0 and GND |
| Cable's screen, if it has one | GND |

> [!CAUTION]
> **Take the switched supply from the battery's + and never from 3V3.** And **never let the 15 V touch D0, 3V3 or the battery**: it can destroy the XIAO and set a lithium cell on fire. Cover every joint with heat-shrink. Transistor legs and sender wire colours differ between makers, so go by your parts' own sheets.

The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [further up, beside the other pictures of the product](#how-it-fits-together).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. **Use version 0.3.** In version 0.1, two pins came too close to the tray's screws, and version 0.2 has only one of the two surge diodes. The version is printed on the back.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/well_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring**

- The step-up converter is on the board, and two resistors set it to 15 V. There is no screw to turn.
- The D0 pin does not have to be cut, because D0 is not joined to the LoRa board here.
- A transistor (AO3401A) is meant to keep a reversed battery away from the XIAO. Still check the polarity with a meter.
- The surge diode is an SMAJ16A (D4) in place of the P6KE18A. A second one (D5) guards the cable's return wire, which the hand wiring does not have. Both are meant for static and distant lightning, not for a direct or near strike. Every plug has its own size or number of pins.

**Files**, all in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `well_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Editing in KiCad 9 |
| [`fabrication/well_sensor_gerbers.zip`](hardware/pcb/fabrication/well_sensor_gerbers.zip) | The board maker |
| [`well_sensor_parts_list.csv`](hardware/pcb/fabrication/well_sensor_parts_list.csv), [`well_sensor_placement.csv`](hardware/pcb/fabrication/well_sensor_placement.csv) | Assembly. Whoever orders fills in the shop's part numbers and looks at each part's direction in the maker's preview |
| [`well_sensor_schematic.pdf`](hardware/pcb/fabrication/well_sensor_schematic.pdf), [`well_sensor_assembly_drawing.pdf`](hardware/pcb/fabrication/well_sensor_assembly_drawing.pdf) | Reviewing and building |
| `well_sensor.step` | The board in 3D |
| `board.py`, `fit.json` | How the board was made and checked against the case |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The maker can fit the small parts. The plugs and the two radio boards are soldered by hand.

**Plugs:**

| Plug | Type | For |
|---|---|---|
| J1 BATTERY | JST PH, 2 pins | The battery. Its + and − are printed beside it |
| J2 SOLAR | JST XH, 2 pins | The panel |
| J3 HEAT SW | JST XH, 3 pins | The heat switch, on the two outer pins |
| J4 SENDER | JST XH, 4 pins | The sender: **+**, one pin left empty, **−**, and **SCR** for the cable's screen |

**Putting it together**

1. Solder the small parts, or have the board maker do it, then the four sockets.
2. **Measure the 15 V before the radio boards go on.** Feed the battery socket from a bench supply at 3.7 V, limited to 0.3 A, plus to +. Join the hole of the XIAO's D6 pin to the supply's + for a moment. Between J4's + and SCR there should be 14.4 to 15.6 V. Take the wire away, and it should fall towards 0 V. If it does not, stop and look for the fault. Then take the supply off.
3. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
4. Solder two 1 × 7 pin rows for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it by USB first, without the battery, and load the program. Then unplug the USB, check the battery's polarity with a meter, and plug the battery in.

**In the case:** use no screws for the board, because the battery is right below. The tray's cable tie slots cannot hold it either: use tape and a foam pad.

1. Cut every pin under the board to 2 mm or less. Put insulating tape over the heads of the tray's three steel screws. Two of them lie right under the board, and a long pin that touches one could cause a short.
2. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. The wires come up through the opening in the corner that the board leaves free.
3. Stick a pad of soft foam that does not conduct, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board. It goes between the two rows of pin tips, at the end away from the button. In our 3D model the gap from there to the hood's roof is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker than your gap.
4. Close the hood. It should touch the pad lightly and so keep the board down. If you have to press the hood to close it, the pad is too thick.

The hood from 25 December 2026, 23:00 India time, is 3 mm taller to give the board room: `hood.stl` here is 38.4 mm high.

In [Assembly](#assembly), leave out steps 1 to 3. In step 10, put in the board as above in place of the loose ones, and press the plug onto the sender's cable **after** the cable is through the base, because the plug does not pass the hole.

**Not confirmed from a maker's drawing:** the height of the LoRa board's sockets (we took 8.5 mm), the thickness of both radio boards (1.2 mm), the pins of the fuse (5.1 mm apart), and the order of the SS8550's legs (1 B, 2 E, 3 C). Compare them with your parts before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **On a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. Always fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/well_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

On a hand-wired unit, first [cut the D0 pin](#first-cut-the-d0-pin). Load the firmware. **Do all of this on a table and not at the well.** Finish all soldering before the battery goes into the case. If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

**The step-up board**

1. Solder the transistors, resistors, fuse and diode, and cover each joint with heat-shrink. **Do not join any of it to the XIAO, the battery's wires or the sender yet.**
2. **Set it to 15 V. It is not sold set to that.** Feed the switched side from a bench supply at 3.7 V, limited to 0.3 A: + to the SS8550's emitter, − to GND. Touch the loose end of the 10 kΩ resistor for D6 to the supply's +. Measure between VOUT+ and VOUT−, and turn the small screw until it shows **15.0 V**. It can take many turns. When you take the resistor away, the output should fall towards 0 V.
3. Put a drop of nail varnish on the screw. Then join the circuit to the XIAO and the battery socket's wires, and the resistor to D6.

**The cable, plate and case**

4. Mark on the cable how deep the sender has to hang, measured from **the top of the cover to the sender's tip**. The gland grips the cable about 30 mm above the cover, so add that much.
5. From the cable's free end, slide on in this order: the gasket, the gland's nut, the plate, and the gland's body with its cap. The free end's thin air tube must not be crushed.
6. Put the gland through the plate and tighten its nut, then tighten the cap on the cable at your mark. Pull **two outdoor cable ties** tight around the cable directly above the cap. They are meant to stop the cable if the gland slips.
7. **Pull test.** Lay the plate across two trestles and tie a 5 kg weight to the cable below it, a hand's width above the floor, for an hour. Keep feet away. If the cable has moved in the gland, or the plate has bent or cracked, do not use it.
8. Slide the stand and then the base onto the free end. Screw the base to the stand from below with four **M2.5 × 14 mm**, and the stand to the plate with four **4 × 20 mm** screws. Turn them until snug and no further.
9. Leave enough cable inside to connect it, and put a cable tie around it inside the case, so that a pull does not reach the solder. **Leave the air tube open and without a kink**, in the dry case.
10. Connect the sender. Put the step-up board and the radio stack side by side on the tray: strap down the radio stack with a cable tie through the slots beside it, and stick the step-up board on foam tape that does not conduct. The other pair of slots is blocked by the battery's wall, so hold the step-up board down with a pad of soft foam that does not conduct, on the flat top of its coil and clear of the small screw and the sunshade's nuts. The hood's roof is 22 mm above the tray. Measure from the tray to the top of the coil, take that from 22 mm, and use foam 1 to 1.5 mm thicker than the rest.
11. When all soldering is done, tape the battery to the base with the heat switch touching it. Screw the tray over them with **three M2.5 × 14 mm** screws.
12. Stick the LoRa antenna flat inside the hood's long wall.
13. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve, the screws and the cable's hole with neutral-cure silicone. **Keep silicone away from the air tube.** Let it dry for a day.
14. Check the battery's + and − with a meter, plug it in, and close the hood with four M2.5 × 10 mm screws.
15. [Set it up](#setting-it-up) and [check it](#check-it) now, before it goes to the well.

## Fitting it to the well

> [!WARNING]
> **Work with two people, from the top, standing on firm ground and not on the cover or the well's edge.** If the cover has to come off, have it done by people who handle such covers, and guard the opening the whole time with a barrier that a child cannot pass.

**Making the hole**

1. **Make the holes with the cover lifted off and laid down away from the well**, so that no chips, dust or tools fall in. Use a battery drill, eye protection, and a dust mask for concrete. If the cover cannot be lifted, do not drill over the water: have a well or borewell worker do it their way.
2. Make one hole of **35 mm**. Smooth its edge, so that it cannot cut the cable. Use the plate to mark its four screw holes and make those too: for wall plugs in concrete, or threaded in steel. On steel, paint the bare edges with a paint made for drinking water tanks and let it dry fully.
3. Clean the cover, and put it back.

**Lowering the sender**

4. **Switch the pump off at its isolator and lock or tape it,** so that nobody can start it. The pump must have a working earth and earth leakage protection (RCCB): a faulty pump can make the water, and so the sender, live. Do not work in a thunderstorm.
5. Take off anything that can fall: phone, glasses, keys, things in shirt pockets. Put tools on the ground, tied to a cord.
6. **Tie a cord around the stand's arch and fix its other end to something solid outside the well.** Leave it tied until the last screw is in.
7. **Clean what goes into the water.** Wipe the sender and all of the cable that will hang in the well with clean cloths and unscented household bleach, thinned as its label says for disinfecting. Wear gloves and eye protection, never mix it with other cleaners, and rinse everything with drinking water. Then keep it off the ground.
8. Lay the cable out in loose loops on the ground, and keep your feet out of them. Wear gloves. Let the sender down through the hole slowly, hand under hand, while the second person holds the case and plate. The plate is too wide to follow it through the hole.
9. **Do not let it drop.** The jerk at the end can be far more than the plate and the gland are meant to take. If it does happen, pull it up and fit a new plate and gland. Keep it clear of the pump's pipe, cable and inlet. If it stops early, do not push or shake it: pull it up and look.
10. Lay the gasket and the plate flat, and tighten the four 5 mm screws by hand, evenly. Then take off the cord, or leave it tied to a screw of the cover as one more hold.
11. **Check that nothing of the well is left open.** Switch the pump back on.
12. If people drink from the well, disinfect it and have the water tested, as after any work on a well, before anybody drinks from it.

**Before you touch the sensor again later,** switch the pump off at its isolator first. To take it out: pump off, cord on, screws out, and pull the sender up by its cable and not by the case. Close the hole at once with a screwed-down plate.

Do not stand or sit on it, lift the cover by it, or lean on it. If people or vehicles pass over the cover, put it elsewhere or guard it.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. **For a well deeper than 10 m, load the receiver's current firmware first.** Versions from before 25 December 2026 accept distances of up to 10 m only.
2. Open the card's settings, give it a name, and set these:

| Setting | At first | What it does |
|---|---|---|
| `empty_mm` | 10000 | **From the top of the cover down to the sender's tip**, in millimetres. This is 0% |
| `full_mm` | 6000 | From the top of the cover down to the water when the well is full. This is 100% |
| `scale_per_mille` | 5000 | **Your sender's range in millimetres of water:** 5000 for 0 to 5 m, 10000 for 10 m, 20000 for 20 m |
| `offset` | 0 | Millimetres to add to the water, for the zero |
| `threshold` | 20 | Warn below this level in percent. 0 turns the warning off |
| `alarm_delay_min` | 15 | How many minutes it has to stay low |
| `period_s` | 900 | Seconds between reports. Warnings come sooner |

`full_mm` must be smaller than `empty_mm`, or there is no level and no low warning. For the well in the example above: `empty_mm` 17000, `full_mm` 9000, `scale_per_mille` 10000.

**The first settings do not fit your well.** Until you have set them, the numbers mean nothing.

It reports:

| Name | Meaning |
|---|---|
| `level_percent` | How full the well is, between your two marks |
| `distance_mm` | From the top of the cover down to the water |
| `water_low` | The level has stayed low. It ends when the level is 5% above the limit |
| `sensor_fault` | No sensible answer from the sender: a cut or wet cable, a short, no 15 V, more water than its range, or a D0 pin that was not cut. The level is then left out |
| `voltage_mv` | Across the 100 Ω resistor: 400 mV with no water, 2000 mV at the top of the range |
| `temperature_c` | Inside the case |
| `battery_mv`, `charging`, `battery_low` | Its battery |

**At 0% the water is at the sender or below it.** The sensor cannot see how far below, and `distance_mm` then just shows `empty_mm`.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set empty_mm 17000`. Close the Serial Monitor and the sensor starts again with them. After 15 minutes it starts again by itself. Settings that were answered with OK are kept.

## Check it

Do the first three before it goes to the well.

1. **Set the zero.** With the sender hanging in the air and dry, `voltage_mv` should be close to 400. If it is not, work out `offset`: each mV too many stands for 1/1600 of the range, which is about 3 mm for a 5 m sender and 6 mm for a 10 m one. With 410 mV on a 5 m sender, set −31.
2. **Try it in water.** Stand an upright pipe of about 1.2 m, closed at its lower end and wide enough for the sender, on the ground outdoors. Hang the sender in it to the bottom, and fill it with clean water until 1 m stands above the sender's tip. For a moment, set `empty_mm` to 2000 and `full_mm` to 500. `distance_mm` should then be near 1000.
3. **Try the fault.** Unplug the battery, take off one wire of the sender, and plug the battery in again. After about five to ten minutes `sensor_fault` should be yes. Do the same with the other wire.
4. **At the well,** the pump's worker often knows the water's depth, or measures it with a dip meter through the cover's own opening. Compare. Do not lift a cover only for this.
5. **Look at the first weeks.** The level should fall when the pump runs and come back afterwards. A level that never moves means that something is wrong.
6. **Twice a year,** look at the gland, the two cable ties, the screws and the print. Replace a plate or a stand that has cracked, bent or turned chalky.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 30}` | `00 01 90 1C` | Minutes between reports, 1 to 720 |
| `{"empty_mm": 18500}` | `00 02 88 A1 02` | The sender hangs 18.5 m down |
| `{"full_mm": 9000}` | `00 03 D0 8C 01` | Full is 9 m down |
| `{"scale_per_mille": 10000}` | `00 06 A0 9C 01` | For a sender of 0 to 10 m |
| `{"offset": -40}` | `00 05 4F` | Takes 40 mm off the water |
| `{"threshold": 30}` | `00 07 3C` | Warn below 30% |
| `{"alarm_delay_min": 20}` | `00 1A 28` | But only after 20 minutes |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Battery life

**These are estimates. Nothing has been measured.** Looking at the water every 5 minutes should use about 3 mAh a day, sending every 15 minutes about 3 mAh, and sleep a little more: about 7 mAh in all. A 500 mAh cell would then last **roughly two months without any sun**, allowing for some loss. If your sender needs the full three seconds each time, count on about one month. This assumes that the [D0 pin is cut](#first-cut-the-d0-pin). In direct sun the panel should refill a day's use within an hour. Under trees it may not keep up, so look at `battery_mv` in the first weeks. LoRaWAN over a long distance uses more.

Below 3.55 V it reports only once an hour, but still sends warnings. Below 3.3 V it leaves the sender off, **sends nothing and gives no warnings** until the sun has charged it. So look into it when the receiver has not heard from it for a while. To charge by USB, take the hood off in a dry place. The heat switch stops charging by the sun above 40 °C, but not charging by USB.

If the program hangs, a watchdog in the chip restarts it within 15 minutes, which also switches the sender off.

## Limits and cautions

- **Not a safety device.** Do not let it switch a pump, and do not rely on it to protect one. Reports can get lost. A pump needs its own dry-run protection.
- **It does not watch the well.** It cannot tell that a cover is open, that somebody is in danger or that the water is clean.
- **Water only.** Never use it for fuel, sewage or a place with gas that can burn. It is not made for explosive air.
- **Accuracy.** The sender's maker gives ±0.5% of its range, which is 25 mm for 5 m. The resistor and the XIAO add to that. We expect it to be within about 10 cm on the 5 m range after you set the zero. We have not measured it.
- **More water than the range** gives `sensor_fault` and no level. After heavy rain, take a fault as a possible high level. Much more water than the sender withstands can destroy it.
- **Hard or muddy water** can block the small holes at the sender's tip, and the level then stops moving. Clean it once a year with water and a soft brush, and never poke into the holes.
- **Salty water** eats even 316L steel over time. Ask the seller for titanium instead.
- **Lightning.** The surge diodes are meant for small surges only. A strike near the well can destroy the sensor, and we have not tested any surge.
- **Water in the cable's air tube** makes the readings drift. The case sheds rain but is not sealed, and well air is damp. A maker would add a drying cartridge.
- **The hole is closed by a rubber gasket and a nylon gland.** That should keep out rain, dirt and insects. It is not a certified sanitary well seal, and it does not hold back a flood. Water drops that form under the cover can touch the plate's printed neck and fall into the well. If that is not acceptable for drinking water, have the plate made from a food-grade material.
- **Strength is only simulated,** for ASA prints at 60 °C with the settings above. Our goal was an estimated margin of 2, and the weakest results were 2.3 for a brief push of 100 N (about 10 kg) on the case, 3.7 for a brief pull of 200 N on the cable, and 2.2 for 3 kg hanging on it for ten years. No print was tested, and one with badly bonded layers can break at once at less than that push. The grip of the gland on your cable, the screws, the plugs, the cover and the case were left out. That is why the pull test and the two cable ties matter.
- **Weight.** The sender and its cable may weigh up to 3 kg together. Weigh them.
- **Battery.** Do not use a swollen, dented or unprotected cell.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the well level sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 375 x 270 x 175 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The reading against a dip meter, over the whole range, in several wells, and again after some months.
- The step-up board and the transistor on a low battery, and the time the sender really needs.
- The gland on the real cable: weeks of hanging weight at 60 °C, and a sudden pull.
- The plate and the stand, printed, loaded until they break, and after a year in the sun.
- Rain, a hot day, radio range beside a steel cover, and battery life in shade.

**Improve**

- Use a sender with a drinking water certificate and a low-voltage digital output (RS-485 or SDI-12, 3.6 V). That does away with the 15 V.
- Hang the sender on a stainless steel wire, so that the cable carries no weight, and add a steel clamp to the plate.
- Make the plate from stainless steel or moulded food-grade plastic, with a certified well seal and locks against tampering.
- Add a drying cartridge for the air tube, a sealed plug for the cable, and proper surge protection with an earth.
- Learn how fast each well refills, and tell the best time to pump. Warn when the water falls from year to year.
- Make one board with its own certified radio module, in place of the carrier board and the two bought ones. Give every unit its own radio key at the factory.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Level and pressure instruments | IEC 61298 for testing, IEC 60770 for transmitters, calibration by an NABL laboratory in India |
| Parts in drinking water | NSF/ANSI/CAN 61, BS 6920 |
| Drinking water quality | IS 10500 in India, the WHO guidelines |
| Wells and borewells | The rules of your state and of the Central Ground Water Authority in India, and its safety rules for open borewells |
| Water and dust | IEC 60529 (IP rating) |
| Surges | IEC 61000-4-5 |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Electrical safety and EMC | IEC 62368-1, EN 301 489 |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/well_sensor`](firmware/well_sensor) | The program. `well_sensor.ino` and `well_math.h` are about the well. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
